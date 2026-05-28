#pragma once
#include "Wrapper.h"
#include "Queue\Queue1.hpp"

#include "Queue/ReverseCapability1.hpp"

//typedef Queue1<Integer> IntegerQueue;
//typedef Queue1<Text> TextQueue;

typedef ReverseCapability1<Integer, Queue1<Integer>> IntegerQueue;
typedef ReverseCapability1<Text, Queue1<Text>> TextQueue;