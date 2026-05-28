#pragma once
#include "Wrapper.h"

#ifdef _DEBUG
// Debug configuration
#include "UnlabeledUndirectedGraph/UnlabeledUndirectedGraph1.hpp"
#include "UnlabeledUndirectedGraph/UnlabeledUndirectedGraphChecking1.hpp"
typedef UnlabeledUndirectedGraphChecking1<UnlabeledUndirectedGraph1> UnlabeledUndirectedGraph;
#else
// Release configuration
#include "UnlabeledUndirectedGraph/UnlabeledUndirectedGraph1.hpp"
typedef UnlabeledUndirectedGraph1 UnlabeledUndirectedGraph;
#endif 