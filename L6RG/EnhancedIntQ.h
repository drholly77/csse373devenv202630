#pragma once

#include "Queue/Queue1.hpp"
#include "Queue/InjectCapability1.hpp" 
#include "Queue/FindLocOfXCapability1.hpp" 

//typedef InjectCapability1<Integer, Queue1<Integer>> QueueWithInject;

static Boolean areEqualInteger(Integer& lhs, Integer& rhs)
{
	return (lhs == rhs);
}

typedef FindLocOfXCapability1<
	Integer, 
	InjectCapability1<Integer, Queue1<Integer>>, 
	areEqualInteger> IntegerQueue;

static Boolean areEqualText(Text& lhs, Text& rhs)
{
	return (lhs == rhs);
}
typedef FindLocOfXCapability1<
	Text,
	InjectCapability1<Text, Queue1<Text>>,
	areEqualText> TextQueue;