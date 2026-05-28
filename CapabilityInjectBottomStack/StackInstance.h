#pragma once
#include "Wrapper.h"
#include "Stack\Stack1.hpp"

#include "Stack/InjectBottomCapability1.hpp"

typedef InjectBottomCapability1<Integer, Stack1<Integer>> IntegerStack;
typedef InjectBottomCapability1<Text, Stack1<Text>> TextStack;