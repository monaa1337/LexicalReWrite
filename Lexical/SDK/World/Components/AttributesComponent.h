#pragma once

struct AttributesComponent
{
    BaseAttributeMap baseAttributeMap;
};

#ifndef _DEBUG
static_assert(sizeof(AttributesComponent) == 0x58);
#endif