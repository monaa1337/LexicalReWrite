#include "D2D.h"
#include <unordered_map>
#include <vector>
#include <winrt/base.h>
#include <wincodec.h>
#pragma comment(lib, "windowscodecs.lib")
#include "../Client/Client.h"
#include "../SDK/Game.h"
#include "../Utils/TimerUtil.h"
#include "../Utils/Logger.h"

float D2D::deltaTime = 0.016f;

//d2d stuff
static ID2D1Factory3* d2dFactory = nullptr;
static IDWriteFactory* d2dWriteFactory = nullptr;
static ID2D1Device2* d2dDevice = nullptr;
static ID2D1DeviceContext2* d2dDeviceContext = nullptr;
static ID2D1Bitmap1* sourceBitmap = nullptr;
static ID2D1Effect* blurEffect = nullptr;

//cache
static std::unordered_map<float, winrt::com_ptr<IDWriteTextFormat>> textFormatCache;
static std::unordered_map<uint64_t, winrt::com_ptr<IDWriteTextLayout>> textLayoutCache;
static std::unordered_map<uint32_t, winrt::com_ptr<ID2D1SolidColorBrush>> colorBrushCache;
static std::unordered_map<std::wstring, winrt::com_ptr<ID2D1Bitmap>> imageBitmapCache;

//temporary cache
static std::unordered_map<uint64_t, winrt::com_ptr<IDWriteTextLayout>> textLayoutTemporary;

static int currentD2DFontSize = 25;
static std::string currentD2DFont = "Arial";
static bool isFontItalic = false;

static bool initD2D = false;

// d3d11on12 state (used by 1.26.70.3 bgfx + D3D12 path)
static ID3D11Device* d3d11On12Device = nullptr;
static ID3D11DeviceContext* d3d11On12Context = nullptr;
static ID3D11On12Device* d3d11On12Interface = nullptr;
static std::vector<ID3D11Resource*> d3d11On12WrappedBackBuffers;
static std::vector<ID2D1Bitmap1*> d3d11On12Bitmaps;
static UINT d3d11On12CurrentBuffer = 0;
static UINT d3d11On12Width = 0;
static UINT d3d11On12Height = 0;
static bool isD3D11On12 = false;

template<typename T>
void SafeRelease(T*& ptr) {
	if (ptr != nullptr) {
		ptr->Release();
		ptr = nullptr;
	}
}

std::wstring to_wide(const std::string& str);
uint64_t getTextLayoutKey(const std::string& textStr, float textSize);
IDWriteTextFormat* getTextFormat(float textSize);
IDWriteTextLayout* getTextLayout(const std::string& textStr, float textSize, bool storeTextLayout = true);
ID2D1SolidColorBrush* getSolidColorBrush(const UIColor& color);

void D2D::NewFrame(IDXGISwapChain3* swapChain, ID3D11Device* d3d11Device, float fxdpi) {
	if (!initD2D) {
		HRESULT hr = S_OK;

		hr = D2D1CreateFactory(D2D1_FACTORY_TYPE_MULTI_THREADED, &d2dFactory);
		if (FAILED(hr)) return;

		hr = DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(d2dWriteFactory), reinterpret_cast<IUnknown**>(&d2dWriteFactory));
		if (FAILED(hr)) return;

		IDXGIDevice* dxgiDevice = nullptr;
		hr = d3d11Device->QueryInterface(IID_PPV_ARGS(&dxgiDevice));
		if (FAILED(hr) || dxgiDevice == nullptr) return;

		hr = d2dFactory->CreateDevice(dxgiDevice, &d2dDevice);
		dxgiDevice->Release();
		if (FAILED(hr) || d2dDevice == nullptr) return;

		hr = d2dDevice->CreateDeviceContext(D2D1_DEVICE_CONTEXT_OPTIONS_NONE, &d2dDeviceContext);
		if (FAILED(hr) || d2dDeviceContext == nullptr) return;

		hr = d2dDeviceContext->CreateEffect(CLSID_D2D1GaussianBlur, &blurEffect);
		if (FAILED(hr) || blurEffect == nullptr) return;
		blurEffect->SetValue(D2D1_GAUSSIANBLUR_PROP_BORDER_MODE, D2D1_BORDER_MODE_HARD);
		blurEffect->SetValue(D2D1_GAUSSIANBLUR_PROP_OPTIMIZATION, D2D1_GAUSSIANBLUR_OPTIMIZATION_QUALITY);

		IDXGISurface* dxgiBackBuffer = nullptr;
		hr = swapChain->GetBuffer(0, IID_PPV_ARGS(&dxgiBackBuffer));
		if (FAILED(hr) || dxgiBackBuffer == nullptr) return;

		D2D1_BITMAP_PROPERTIES1 bitmapProperties =
			D2D1::BitmapProperties1(
				D2D1_BITMAP_OPTIONS_TARGET | D2D1_BITMAP_OPTIONS_CANNOT_DRAW,
				D2D1::PixelFormat(DXGI_FORMAT_UNKNOWN, D2D1_ALPHA_MODE_PREMULTIPLIED), fxdpi, fxdpi);

		hr = d2dDeviceContext->CreateBitmapFromDxgiSurface(dxgiBackBuffer, &bitmapProperties, &sourceBitmap);
		dxgiBackBuffer->Release();
		if (FAILED(hr) || sourceBitmap == nullptr) return;

		d2dDeviceContext->SetTarget(sourceBitmap);

		initD2D = true;
	}

	if (d2dDeviceContext)
		d2dDeviceContext->BeginDraw();
}

void D2D::NewFrameD3D12(IDXGISwapChain3* swapChain, ID3D12Device* d3d12Device, ID3D12CommandQueue* commandQueue, float fxdpi) {
	if (!swapChain || !d3d12Device || !commandQueue)
		return;

	DXGI_SWAP_CHAIN_DESC scDesc{};
	HRESULT descHr = swapChain->GetDesc(&scDesc);
	if (FAILED(descHr)) {
#if defined(_DEBUG) || defined(LEXICAL_DEBUG)
		static bool loggedDescFail = false;
		if (!loggedDescFail) {
			loggedDescFail = true;
			logF("[D2D] swapChain->GetDesc failed: 0x%08lX", (unsigned long)descHr);
		}
#endif
		return;
	}

	if (initD2D && isD3D11On12) {
		if (scDesc.BufferDesc.Width != d3d11On12Width ||
			scDesc.BufferDesc.Height != d3d11On12Height ||
			scDesc.BufferCount != d3d11On12WrappedBackBuffers.size()) {
			Clean();
		}
	}

	if (!initD2D || !isD3D11On12) {
		Clean();

		UINT flags = D3D11_CREATE_DEVICE_BGRA_SUPPORT;
		IUnknown* queues[] = { commandQueue };
		HRESULT hr = D3D11On12CreateDevice(
			d3d12Device,
			flags,
			nullptr,
			0,
			queues,
			1,
			0,
			&d3d11On12Device,
			&d3d11On12Context,
			nullptr
		);
		if (FAILED(hr) || !d3d11On12Device || !d3d11On12Context) {
#if defined(_DEBUG) || defined(LEXICAL_DEBUG)
			static bool loggedD3D11On12Fail = false;
			if (!loggedD3D11On12Fail) {
				loggedD3D11On12Fail = true;
				logF("[D2D] D3D11On12CreateDevice failed: 0x%08lX", (unsigned long)hr);
			}
#endif
			return;
		}

		hr = d3d11On12Device->QueryInterface(IID_PPV_ARGS(&d3d11On12Interface));
		if (FAILED(hr) || !d3d11On12Interface) {
			Clean();
			return;
		}

		hr = D2D1CreateFactory(D2D1_FACTORY_TYPE_MULTI_THREADED, &d2dFactory);
		if (FAILED(hr)) {
#if defined(_DEBUG) || defined(LEXICAL_DEBUG)
			static bool loggedFactoryFail = false;
			if (!loggedFactoryFail) {
				loggedFactoryFail = true;
				logF("[D2D] D2D1CreateFactory failed: 0x%08lX", (unsigned long)hr);
			}
#endif
			Clean();
			return;
		}

		hr = DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(d2dWriteFactory), reinterpret_cast<IUnknown**>(&d2dWriteFactory));
		if (FAILED(hr)) { Clean(); return; }

		IDXGIDevice* dxgiDevice = nullptr;
		hr = d3d11On12Device->QueryInterface(IID_PPV_ARGS(&dxgiDevice));
		if (FAILED(hr) || !dxgiDevice) { Clean(); return; }

		hr = d2dFactory->CreateDevice(dxgiDevice, &d2dDevice);
		dxgiDevice->Release();
		if (FAILED(hr) || !d2dDevice) {
#if defined(_DEBUG) || defined(LEXICAL_DEBUG)
			static bool loggedD2DDeviceFail = false;
			if (!loggedD2DDeviceFail) {
				loggedD2DDeviceFail = true;
				logF("[D2D] D2D1_CREATE_DEVICE failed: 0x%08lX", (unsigned long)hr);
			}
#endif
			Clean();
			return;
		}

		hr = d2dDevice->CreateDeviceContext(D2D1_DEVICE_CONTEXT_OPTIONS_NONE, &d2dDeviceContext);
		if (FAILED(hr) || !d2dDeviceContext) { Clean(); return; }

		hr = d2dDeviceContext->CreateEffect(CLSID_D2D1GaussianBlur, &blurEffect);
		if (FAILED(hr) || !blurEffect) { Clean(); return; }
		blurEffect->SetValue(D2D1_GAUSSIANBLUR_PROP_BORDER_MODE, D2D1_BORDER_MODE_HARD);
		blurEffect->SetValue(D2D1_GAUSSIANBLUR_PROP_OPTIMIZATION, D2D1_GAUSSIANBLUR_OPTIMIZATION_QUALITY);

		UINT bufferCount = scDesc.BufferCount;
		d3d11On12WrappedBackBuffers.resize(bufferCount, nullptr);
		d3d11On12Bitmaps.resize(bufferCount, nullptr);

		D3D11_RESOURCE_FLAGS d3d11Flags = { D3D11_BIND_RENDER_TARGET };
		D2D1_BITMAP_PROPERTIES1 bitmapProps = D2D1::BitmapProperties1(
			D2D1_BITMAP_OPTIONS_TARGET | D2D1_BITMAP_OPTIONS_CANNOT_DRAW,
			D2D1::PixelFormat(DXGI_FORMAT_UNKNOWN, D2D1_ALPHA_MODE_PREMULTIPLIED),
			fxdpi,
			fxdpi
		);

		for (UINT i = 0; i < bufferCount; i++) {
			ID3D12Resource* backBuffer = nullptr;
			if (FAILED(swapChain->GetBuffer(i, IID_PPV_ARGS(&backBuffer))) || !backBuffer) {
				Clean();
				return;
			}
			hr = d3d11On12Interface->CreateWrappedResource(
				backBuffer,
				&d3d11Flags,
				D3D12_RESOURCE_STATE_PRESENT,
				D3D12_RESOURCE_STATE_PRESENT,
				IID_PPV_ARGS(&d3d11On12WrappedBackBuffers[i])
			);
			backBuffer->Release();
			if (FAILED(hr) || !d3d11On12WrappedBackBuffers[i]) { Clean(); return; }

			IDXGISurface* surface = nullptr;
			hr = d3d11On12WrappedBackBuffers[i]->QueryInterface(IID_PPV_ARGS(&surface));
			if (FAILED(hr) || !surface) { Clean(); return; }

			hr = d2dDeviceContext->CreateBitmapFromDxgiSurface(surface, &bitmapProps, &d3d11On12Bitmaps[i]);
			surface->Release();
			if (FAILED(hr) || !d3d11On12Bitmaps[i]) { Clean(); return; }
		}

		d3d11On12Width = scDesc.BufferDesc.Width;
		d3d11On12Height = scDesc.BufferDesc.Height;
		isD3D11On12 = true;
		initD2D = true;
#if defined(_DEBUG) || defined(LEXICAL_DEBUG)
		static bool loggedInitOk = false;
		if (!loggedInitOk) {
			loggedInitOk = true;
			logF("[D2D] D3D11On12 init OK buffers=%u size=%ux%u", bufferCount, d3d11On12Width, d3d11On12Height);
		}
#endif
	}

	if (!d3d11On12Interface || !d2dDeviceContext)
		return;

	d3d11On12CurrentBuffer = swapChain->GetCurrentBackBufferIndex();
	if (d3d11On12CurrentBuffer >= d3d11On12WrappedBackBuffers.size() || d3d11On12CurrentBuffer >= d3d11On12Bitmaps.size())
		return;

	ID3D11Resource* res = d3d11On12WrappedBackBuffers[d3d11On12CurrentBuffer];
	if (!res || !d3d11On12Bitmaps[d3d11On12CurrentBuffer])
		return;

	d3d11On12Interface->AcquireWrappedResources(&res, 1);

	sourceBitmap = d3d11On12Bitmaps[d3d11On12CurrentBuffer];
	d2dDeviceContext->SetTarget(sourceBitmap);
	d2dDeviceContext->BeginDraw();
}

void D2D::EndFrame() {
	if (!initD2D || !d2dDeviceContext)
		return;

	HRESULT hr = d2dDeviceContext->EndDraw();
	if (isD3D11On12 && d3d11On12Interface && d3d11On12CurrentBuffer < d3d11On12WrappedBackBuffers.size()) {
		ID3D11Resource* res = d3d11On12WrappedBackBuffers[d3d11On12CurrentBuffer];
		if (res)
			d3d11On12Interface->ReleaseWrappedResources(&res, 1);
		if (d3d11On12Context)
			d3d11On12Context->Flush();
		sourceBitmap = nullptr;
	}
	if (FAILED(hr)) {
#if defined(_DEBUG) || defined(LEXICAL_DEBUG)
		static bool loggedEndDrawFail = false;
		if (!loggedEndDrawFail) {
			loggedEndDrawFail = true;
			logF("[D2D] EndDraw failed: 0x%08lX", (unsigned long)hr);
		}
#endif
		Clean();
		return;
	}

#if defined(_DEBUG) || defined(LEXICAL_DEBUG)
	static bool loggedFirstFrame = false;
	if (!loggedFirstFrame) {
		loggedFirstFrame = true;
		logF("[D2D] first frame OK");
	}
#endif

	static CustomFont* customFontMod = ModuleManager::getModule<CustomFont>();
	if (customFontMod && ((currentD2DFont != customFontMod->getSelectedFont()) || (currentD2DFontSize != customFontMod->fontSize) || (isFontItalic != customFontMod->italic))) {
		currentD2DFont = customFontMod->getSelectedFont();
		currentD2DFontSize = customFontMod->fontSize;
		isFontItalic = customFontMod->italic;
		textFormatCache.clear();
		textLayoutCache.clear();
	}

	static float timeCounter = 0.0f;
	timeCounter += D2D::deltaTime;
	if (timeCounter > 90.f) {
		if (textFormatCache.size() > 1000)
			textFormatCache.clear();

		if (textLayoutCache.size() > 500)
			textLayoutCache.clear();

		if (colorBrushCache.size() > 2000)
			colorBrushCache.clear();

		timeCounter = 0.0f;
	}

	textLayoutTemporary.clear();
}


void D2D::Render() {
	if (!initD2D || !d2dDeviceContext || !sourceBitmap)
		return;

	// NameTags
	{
		// Prevents NamTags render override HUD and Watermark
		/*static NameTags* nameTagsMod = ModuleManager::getModule<NameTags>();
		if (nameTagsMod->isEnabled())
			nameTagsMod->Render();*/
	}

	ModuleManager::onD2DRender();
	NotificationManager::Render();

	/*
	// Debug
	{
		char textFormatDb[30];
		sprintf_s(textFormatDb, 30, "TextFormatCaches: %i", (int)(textFormatCache.size()));

		char textLayoutDb[30];
		sprintf_s(textLayoutDb, 30, "TextLayoutCaches: %i", (int)(textLayoutCache.size()));

		char colorBrushDb[30];
		sprintf_s(colorBrushDb, 30, "ColorBrushCaches: %i", (int)(colorBrushCache.size()));

		drawText(Vec2<float>(10.f, 75.f), std::string(textFormatDb), UIColor(255, 255, 255), 0.5f, false);
		drawText(Vec2<float>(10.f, 90.f), std::string(textLayoutDb), UIColor(255, 255, 255), 0.5f, false);
		drawText(Vec2<float>(10.f, 105.f), std::string(colorBrushDb), UIColor(255, 255, 255), 0.5f, false);
	}
	*/
	// ClickGUI
	{
		static ClickGUI* clickGuiMod = ModuleManager::getModule<ClickGUI>();
		if (clickGuiMod && clickGuiMod->isEnabled())
			clickGuiMod->Render();
	}

	// Eject
	{
		Vec2<float> windowSize = D2D::getWindowSize();
		static float holdTime = 0.f;
		static float holdAnim = 0.f;
		static float showDuration = 0.f;
		static float exitDuration = 0.f;
		static float exitVelocity = 0.f;

		if (showDuration > 0.1f) {
			static std::string text = "Hold Ctrl and L to eject";
			float textSize = 1.f * showDuration;
			float textPaddingX = 4.f * textSize;
			float textPaddingY = 1.f * textSize;
			float textWidth = getTextWidth(text, textSize);
			float textHeight = getTextHeight(text, textSize);

			Vec2<float> textPos = Vec2<float>((windowSize.x - textWidth) / 2.f, -30.f + (100.f * showDuration));
			Vec4<float> rectPos = Vec4<float>(textPos.x - textPaddingX, textPos.y - textPaddingY, textPos.x + textWidth + textPaddingX, textPos.y + textHeight + textPaddingY);
			Vec4<float> underlineRect = Vec4<float>(rectPos.x, rectPos.w, rectPos.z, rectPos.w + 2.f * textSize);
			Vec4<float> underlineAnim = Vec4<float>(underlineRect.x, underlineRect.y, underlineRect.x + (underlineRect.z - underlineRect.x) * holdAnim, underlineRect.w);

			fillRectangle(rectPos, UIColor(0, 0, 0, 125));
			fillRectangle(underlineRect, UIColor(0, 0, 0, 165));
			fillRectangle(underlineAnim, UIColor(255, 255, 255));
			drawText(textPos, text, UIColor(255, 255, 255), textSize);
		}

		if (Game::isKeyDown(VK_CONTROL) && Game::isKeyDown('L')) {
			holdTime += D2D::deltaTime / 2.f;
			if (holdTime > 1.f)
				holdTime = 1.f;
			exitDuration = 1.5f;
		}
		else {
			holdTime = 0.f;
			exitDuration -= D2D::deltaTime;
		}

		holdAnim += (holdTime - holdAnim) * (D2D::deltaTime * 10.f);
		if (holdAnim > 1.f)
			holdAnim = 1.f;
		if (holdAnim < 0.f)
			holdAnim = 0.f;

		if (exitDuration > 0.f) {
			showDuration += (1.f - showDuration) * (D2D::deltaTime * 8.f);
			exitVelocity = 0.f;
		}
		else {
			showDuration -= exitVelocity;
			exitVelocity += D2D::deltaTime / 4.f;
		}

		if (showDuration < 0.f)
			showDuration = 0.f;
		if (showDuration > 1.f)
			showDuration = 1.f;

		if (holdAnim > 0.99f)
			Client::shutdown();
	}
	
}

void D2D::Clean() {
	if (!initD2D && !d3d11On12Device && !d2dFactory)
		return;

	for (auto*& bmp : d3d11On12Bitmaps)
		SafeRelease(bmp);
	d3d11On12Bitmaps.clear();

	for (auto*& res : d3d11On12WrappedBackBuffers)
		SafeRelease(res);
	d3d11On12WrappedBackBuffers.clear();

	if (isD3D11On12)
		sourceBitmap = nullptr;

	SafeRelease(d2dFactory);
	SafeRelease(d2dWriteFactory);
	SafeRelease(d2dDevice);
	SafeRelease(d2dDeviceContext);
	SafeRelease(sourceBitmap);
	SafeRelease(blurEffect);
	SafeRelease(d3d11On12Interface);
	SafeRelease(d3d11On12Context);
	SafeRelease(d3d11On12Device);

	textFormatCache.clear();
	textLayoutCache.clear();
	colorBrushCache.clear();
	imageBitmapCache.clear();

	textLayoutTemporary.clear();

	d3d11On12Width = 0;
	d3d11On12Height = 0;
	isD3D11On12 = false;
	initD2D = false;
}

void D2D::Flush() {
	if (!d2dDeviceContext)
		return;
	d2dDeviceContext->Flush();
}

Vec2<float> D2D::getWindowSize() {
	if (!sourceBitmap)
		return Vec2<float>(0.f, 0.f);
	D2D1_SIZE_U size = sourceBitmap->GetPixelSize();
	return Vec2<float>((float)size.width, (float)size.height);
}

void D2D::drawText(const Vec2<float>& textPos, const std::string& textStr, const UIColor& color, float textSize, bool storeTextLayout) {
	if (!d2dDeviceContext)
		return;

	IDWriteTextLayout* textLayout = getTextLayout(textStr, textSize, storeTextLayout);
	if (!textLayout)
		return;

	static CustomFont* customFontMod = ModuleManager::getModule<CustomFont>();
	if (customFontMod && customFontMod->shadow) {
		ID2D1SolidColorBrush* shadowColorBrush = getSolidColorBrush(UIColor(0, 0, 0, color.a));
		if (shadowColorBrush)
			d2dDeviceContext->DrawTextLayout(D2D1::Point2F(textPos.x + 1.f, textPos.y + 1.f), textLayout, shadowColorBrush);
	}

	ID2D1SolidColorBrush* colorBrush = getSolidColorBrush(color);
	if (colorBrush)
		d2dDeviceContext->DrawTextLayout(D2D1::Point2F(textPos.x, textPos.y), textLayout, colorBrush);
}

float D2D::getTextWidth(const std::string& textStr, float textSize, bool storeTextLayout) {
	IDWriteTextLayout* textLayout = getTextLayout(textStr, textSize, storeTextLayout);
	if (!textLayout)
		return 0.f;
	DWRITE_TEXT_METRICS textMetrics;
	textLayout->GetMetrics(&textMetrics);

	return textMetrics.widthIncludingTrailingWhitespace;
}

float D2D::getTextHeight(const std::string& textStr, float textSize, bool storeTextLayout) {
	IDWriteTextLayout* textLayout = getTextLayout(textStr, textSize, storeTextLayout);
	if (!textLayout)
		return 0.f;
	DWRITE_TEXT_METRICS textMetrics;
	textLayout->GetMetrics(&textMetrics);

	return std::ceilf(textMetrics.height);
}

void D2D::drawLine(const Vec2<float>& startPos, const Vec2<float>& endPos, const UIColor& color, float width) {
	if (!d2dDeviceContext)
		return;
	ID2D1SolidColorBrush* colorBrush = getSolidColorBrush(color);
	if (!colorBrush)
		return;
	d2dDeviceContext->DrawLine(D2D1::Point2F(startPos.x, startPos.y), D2D1::Point2F(endPos.x, endPos.y), colorBrush, width);
}

void D2D::drawRectangle(const Vec4<float>& rect, const UIColor& color, float width) {
	if (!d2dDeviceContext)
		return;
	ID2D1SolidColorBrush* colorBrush = getSolidColorBrush(color);
	if (!colorBrush)
		return;
	d2dDeviceContext->DrawRectangle(D2D1::RectF(rect.x, rect.y, rect.z, rect.w), colorBrush, width);
}

void D2D::fillRectangle(const Vec4<float>& rect, const UIColor& color) {
	if (!d2dDeviceContext)
		return;
	ID2D1SolidColorBrush* colorBrush = getSolidColorBrush(color);
	if (!colorBrush)
		return;
	d2dDeviceContext->FillRectangle(D2D1::RectF(rect.x, rect.y, rect.z, rect.w), colorBrush);
}

void D2D::drawCircle(const Vec2<float>& centerPos, const UIColor& color, float radius, float width) {
	if (!d2dDeviceContext)
		return;
	ID2D1SolidColorBrush* colorBrush = getSolidColorBrush(color);
	if (!colorBrush)
		return;
	d2dDeviceContext->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(centerPos.x, centerPos.y), radius, radius), colorBrush, width);
}

void D2D::fillCircle(const Vec2<float>& centerPos, const UIColor& color, float radius) {
	if (!d2dDeviceContext)
		return;
	ID2D1SolidColorBrush* colorBrush = getSolidColorBrush(color);
	if (!colorBrush)
		return;
	d2dDeviceContext->FillEllipse(D2D1::Ellipse(D2D1::Point2F(centerPos.x, centerPos.y), radius, radius), colorBrush);
}

void D2D::drawImage(const wchar_t* filePath, const Vec2<float>& pos, const Vec2<float>& size) {
	if (!d2dDeviceContext || !filePath)
		return;

	std::wstring key(filePath);
	auto it = imageBitmapCache.find(key);
	if (it == imageBitmapCache.end()) {
		winrt::com_ptr<IWICImagingFactory> wicFactory;
		HRESULT hr = CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(wicFactory.put()));
		if (FAILED(hr) || !wicFactory)
			return;

		winrt::com_ptr<IWICBitmapDecoder> decoder;
		hr = wicFactory->CreateDecoderFromFilename(filePath, nullptr, GENERIC_READ, WICDecodeMetadataCacheOnLoad, decoder.put());
		if (FAILED(hr) || !decoder)
			return;

		winrt::com_ptr<IWICBitmapFrameDecode> frame;
		hr = decoder->GetFrame(0, frame.put());
		if (FAILED(hr) || !frame)
			return;

		winrt::com_ptr<IWICFormatConverter> converter;
		hr = wicFactory->CreateFormatConverter(converter.put());
		if (FAILED(hr) || !converter)
			return;

		hr = converter->Initialize(frame.get(), GUID_WICPixelFormat32bppPBGRA, WICBitmapDitherTypeNone, nullptr, 0.0, WICBitmapPaletteTypeMedianCut);
		if (FAILED(hr))
			return;

		winrt::com_ptr<ID2D1Bitmap> bmp;
		hr = d2dDeviceContext->CreateBitmapFromWicBitmap(converter.get(), nullptr, bmp.put());
		if (FAILED(hr) || !bmp)
			return;

		it = imageBitmapCache.emplace(std::move(key), std::move(bmp)).first;
	}

	D2D1_RECT_F destRect = D2D1::RectF(pos.x, pos.y, pos.x + size.x, pos.y + size.y);
	d2dDeviceContext->DrawBitmap(it->second.get(), destRect);
}

void D2D::addBlur(const Vec4<float>& rect, float strength, bool flush) {
	if (!d2dDeviceContext || !sourceBitmap || !blurEffect || !d2dFactory)
		return;
	if (flush) {
		d2dDeviceContext->Flush();
	}
	ID2D1Bitmap* targetBitmap = nullptr;
	D2D1_BITMAP_PROPERTIES props = D2D1::BitmapProperties(sourceBitmap->GetPixelFormat());
	if (FAILED(d2dDeviceContext->CreateBitmap(sourceBitmap->GetPixelSize(), props, &targetBitmap)) || !targetBitmap)
		return;
	D2D1_POINT_2U destPoint = D2D1::Point2U(0, 0);
	D2D1_SIZE_U size = sourceBitmap->GetPixelSize();
	D2D1_RECT_U Rect = D2D1::RectU(0, 0, size.width, size.height);
	targetBitmap->CopyFromBitmap(&destPoint, sourceBitmap, &Rect);

	D2D1_RECT_F screenRectF = D2D1::RectF(0.f, 0.f, (float)sourceBitmap->GetPixelSize().width, (float)sourceBitmap->GetPixelSize().height);
	D2D1_RECT_F clipRectD2D = D2D1::RectF(rect.x, rect.y, rect.z, rect.w);

	blurEffect->SetInput(0, targetBitmap);
	blurEffect->SetValue(D2D1_GAUSSIANBLUR_PROP_STANDARD_DEVIATION, strength);

	ID2D1Image* outImage = nullptr;
	blurEffect->GetOutput(&outImage);
	if (!outImage) {
		targetBitmap->Release();
		return;
	}

	ID2D1ImageBrush* outImageBrush = nullptr;
	D2D1_IMAGE_BRUSH_PROPERTIES outImage_props = D2D1::ImageBrushProperties(screenRectF);
	d2dDeviceContext->CreateImageBrush(
		outImage,
		outImage_props,
		&outImageBrush
	);

	ID2D1RectangleGeometry* clipRectGeo = nullptr;
	d2dFactory->CreateRectangleGeometry(clipRectD2D, &clipRectGeo);
	if (outImageBrush && clipRectGeo)
		d2dDeviceContext->FillGeometry(clipRectGeo, outImageBrush);

	targetBitmap->Release();
	outImage->Release();
	if (outImageBrush)
		outImageBrush->Release();
	if (clipRectGeo)
		clipRectGeo->Release();
}

void D2D::lookAt(float viewMatrix[4][4], const Vec3<float>& eye, const Vec3<float>& center, const Vec3<float>& up) {
	Vec3<float> f = center.sub(eye).normalize();
	Vec3<float> s = f.cross(up).normalize();
	Vec3<float> u = s.cross(f);

	viewMatrix[0][0] = s.x;
	viewMatrix[1][0] = s.y;
	viewMatrix[2][0] = s.z;
	viewMatrix[3][0] = -s.dot(eye);

	viewMatrix[0][1] = u.x;
	viewMatrix[1][1] = u.y;
	viewMatrix[2][1] = u.z;
	viewMatrix[3][1] = -u.dot(eye);

	viewMatrix[0][2] = -f.x;
	viewMatrix[1][2] = -f.y;
	viewMatrix[2][2] = -f.z;
	viewMatrix[3][2] = f.dot(eye);

	viewMatrix[0][3] = 0.f;
	viewMatrix[1][3] = 0.f;
	viewMatrix[2][3] = 0.f;
	viewMatrix[3][3] = 1.f;
}

void D2D::perspective(float projectionMatrix[4][4], float fov, float aspect, float zNear, float zFar) {
	float tanHalfFov = tanf(fov / 2.f);
	projectionMatrix[0][0] = 1.f / (aspect * tanHalfFov);
	projectionMatrix[1][0] = 0.f;
	projectionMatrix[2][0] = 0.f;
	projectionMatrix[3][0] = 0.f;

	projectionMatrix[0][1] = 0.f;
	projectionMatrix[1][1] = 1.f / tanHalfFov;
	projectionMatrix[2][1] = 0.f;
	projectionMatrix[3][1] = 0.f;

	projectionMatrix[0][2] = 0.f;
	projectionMatrix[1][2] = 0.f;
	projectionMatrix[2][2] = zFar / (zFar - zNear);
	projectionMatrix[3][2] = -(zFar * zNear) / (zFar - zNear);

	projectionMatrix[0][3] = 0.f;
	projectionMatrix[1][3] = 0.f;
	projectionMatrix[2][3] = 1.f;
	projectionMatrix[3][3] = 0.f;
}
std::wstring to_wide(const std::string& str) {
	return std::wstring(str.begin(), str.end());
}

uint64_t getTextLayoutKey(const std::string& textStr, float textSize) {
	std::hash<std::string> textHash;
	std::hash<float> textSizeHash;
	uint64_t combinedHash = textHash(textStr) ^ textSizeHash(textSize);
	return combinedHash;
}

IDWriteTextFormat* getTextFormat(float textSize) {
	if (!d2dWriteFactory)
		return nullptr;
	if (textFormatCache[textSize].get() == nullptr) {
		std::wstring fontNameWide = to_wide(currentD2DFont);
		const WCHAR* fontName = fontNameWide.c_str();
		d2dWriteFactory->CreateTextFormat(
			fontName,
			nullptr,
			DWRITE_FONT_WEIGHT_NORMAL,
			isFontItalic ? DWRITE_FONT_STYLE_ITALIC : DWRITE_FONT_STYLE_NORMAL,		//DWRITE_FONT_STYLE_NORMAL,
			DWRITE_FONT_STRETCH_NORMAL,
			(float)currentD2DFontSize * textSize,
			L"en-us", //locale
			textFormatCache[textSize].put()
		);
	}

	return textFormatCache[textSize].get();
}

IDWriteTextLayout* getTextLayout(const std::string& textStr, float textSize, bool storeTextLayout) {
	if (!d2dWriteFactory)
		return nullptr;

	std::wstring wideText = to_wide(textStr);
	const WCHAR* text = wideText.c_str();
	IDWriteTextFormat* textFormat = getTextFormat(textSize);
	if (!textFormat)
		return nullptr;
	uint64_t textLayoutKey = getTextLayoutKey(textStr, textSize);

	if (storeTextLayout) {
		if (textLayoutCache[textLayoutKey].get() == nullptr) {
			d2dWriteFactory->CreateTextLayout(
				text,
				(UINT32)wcslen(text),
				textFormat,
				FLT_MAX,
				0.f,
				textLayoutCache[textLayoutKey].put()
			);
		}
		return textLayoutCache[textLayoutKey].get();
	}
	else {
		if (textLayoutTemporary[textLayoutKey].get() == nullptr) {
			d2dWriteFactory->CreateTextLayout(
				text,
				(UINT32)wcslen(text),
				textFormat,
				FLT_MAX,
				0.f,
				textLayoutTemporary[textLayoutKey].put()
			);
		}
		return textLayoutTemporary[textLayoutKey].get();
	}
}

ID2D1SolidColorBrush* getSolidColorBrush(const UIColor& color) {
	if (!d2dDeviceContext)
		return nullptr;
	uint32_t colorBrushKey = ColorUtil::ColorToUInt(color);
	if (colorBrushCache[colorBrushKey].get() == nullptr) {
		d2dDeviceContext->CreateSolidColorBrush(color.toD2D1Color(), colorBrushCache[colorBrushKey].put());
	}
	return colorBrushCache[colorBrushKey].get();
}