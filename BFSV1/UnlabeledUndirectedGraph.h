#pragma once
#include "Wrapper.h"
#include "UnlabeledUndirectedGraph/UnlabeledUndirectedGraph1.hpp"
#include "UnlabeledUndirectedGraph/IncidentEdgesCapability1.hpp"

#ifdef NDEBUG
typedef IncidentEdgesCapability1<UnlabeledUndirectedGraph1> UnlabeledUndirectedGraph;
#else
#include "UnlabeledUndirectedGraph/UnlabeledUndirectedGraphChecking1.hpp"
typedef UnlabeledUndirectedGraphChecking1<UnlabeledUndirectedGraph1> UnlabeledUndirectedGraphChecked;
typedef IncidentEdgesCapability1<UnlabeledUndirectedGraphChecked> UnlabeledUndirectedGraph;
#endif // NDEBUG

