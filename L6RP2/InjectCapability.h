#pragma once
#include "Wrapper.h"
#include "Queue/Queue1.hpp"
#include "Queue/InjectCapability1.hpp"

// Nothing "to do" here except examine and understand

typedef InjectCapability1<Integer, Queue1<Integer>> IntegerQueue;

typedef InjectCapability1<Text, Queue1<Text>> TextQueue;


