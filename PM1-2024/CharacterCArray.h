#pragma once
#include "Wrapper.h"

#ifdef _DEBUG
// Debug configuration
#include "CeramicArray/CeramicArray1.hpp"
#include "CeramicArray/CeramicArrayChecking.hpp"
typedef CeramicArrayChecking1<Character, CeramicArray1<Character>> VertexLabelMap;
#else
// Release configuration
#include "CeramicArray/CeramicArray1.hpp"
typedef CeramicArray1<Character> VertexLabelMap;
#endif 
