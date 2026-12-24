#pragma once

#include <unordered_map>

class BaseAttributeMap
{
public:
    std::unordered_map<int, AttributeInstance> attributes;
    std::vector<uint64_t> dirtyAttributes;
};

#ifndef _DEBUG
static_assert(sizeof(BaseAttributeMap) == 0x58);
#endif