#pragma once
#include "Wrapper.h"
#include "Queue/Queue1.hpp"
#include "Queue/FindLocOfXCapability1.hpp" 

// Nothing "to do" here except examine and understand

static Boolean areEqualForInteger(Integer& lhs, Integer& rhs)
{
	return (lhs == rhs);
}

/*
	Just in time C++
	The areEqualForInteger (function defined just above), is being passed
	in as the 3rd template parameter into FindLocOfXCapability1.
	In C++ you can supply numerous different things as template parameters including:
	constants (e.g., int), functions, classes, and templates
*/

typedef FindLocOfXCapability1<Integer, Queue1<Integer>, areEqualForInteger> IntegerQueue;

