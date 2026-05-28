#pragma once
#include "Wrapper.h"
#include "Queue/Queue1.hpp"
#include "Queue/RemoveLastCapability2.hpp"

// Nothing "to do" here except examine and understand

// Create an IntegerQueue and decorate it with removeLast capability 
// which is layered on top of Queue1<Integer>
typedef RemoveLastCapability2<Integer, Queue1<Integer>> IntegerQueue;


// Create an TextQueue and decorate it with removeLast capability 
// which is layered on top of Queue1<Text>
typedef RemoveLastCapability2<Text, Queue1<Text>> TextQueue;

// Note: we can use any implementation of QueueX, where X is 0,1,2,3,..., 
// And removeLast capability will work correctly because it depends on 
// the QueueKernel operations, which are implemented by all QueueX implementations

