#pragma once
#include "Wrapper.h"
#include "CeramicArray/CeramicArray1.hpp"

#ifdef NDEBUG
// Release configuration
typedef CeramicArray1<Character> VertexLabelMap;
#else
// Debug configuration
#include "CeramicArray/CeramicArrayChecking.hpp"
typedef CeramicArray1<Character> VertexLabelMapBase;
typedef CeramicArrayChecking1<Character, VertexLabelMapBase> VertexLabelMap;
#endif // NDEBUG
