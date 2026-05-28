#pragma once
#include "Wrapper.h"
#include "UnlabeledUndirectedGraph/UnlabeledUndirectedGraph1.hpp"
#include "UnlabeledUndirectedGraph/UnlabeledUndirectedGraph2.hpp"
#include "UnlabeledUndirectedGraph/IncidentEdgesCapability1.hpp"

#ifdef NDEBUG
typedef IncidentEdgesCapability1<UnlabeledUndirectedGraph2> UnlabeledUndirectedGraph;
#else
#include "UnlabeledUndirectedGraph/UnlabeledUndirectedGraphChecking1.hpp"
typedef UnlabeledUndirectedGraphChecking1<UnlabeledUndirectedGraph2> UnlabeledUndirectedGraphChecked;
typedef IncidentEdgesCapability1<UnlabeledUndirectedGraphChecked> UnlabeledUndirectedGraph;
#endif // NDEBUG