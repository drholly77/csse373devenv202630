#pragma once
#include "Wrapper.h"
#include "UnlabeledUndirectedGraph/UnlabeledUndirectedGraph1.hpp"

#ifdef NDEBUG
// Release configuration
typedef UnlabeledUndirectedGraph1 UnlabeledUndirectedGraph;
#else
// Debug configuration
#include "UnlabeledUndirectedGraph/UnlabeledUndirectedGraphChecking1.hpp"
typedef UnlabeledUndirectedGraphChecking1<UnlabeledUndirectedGraph1> UnlabeledUndirectedGraph;
#endif // NDEBUG

