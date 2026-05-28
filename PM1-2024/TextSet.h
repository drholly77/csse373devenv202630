#pragma once
#include "Wrapper.h"

static Boolean areEqual(Text& lhs, Text& rhs)
{
	return (lhs.size() == rhs.size()) && (lhs == rhs);
}

#ifdef _DEBUG
// Debug configuration
#include "Set\Set1.hpp"
#include "Set\SetChecking.hpp"

// If your executable takes a long time to load the dictionary
// then uncomment the  line with Set1 (the following line)
// and comment out the line with the SetChecking1
//typedef Set1<Text, areEqual> TextSet;
typedef SetChecking1<Text, Set1<Text, areEqual>> TextSet;
#else
// Release configuration
#include "Set\Set1.hpp"
typedef Set1<Text, areEqual> TextSet;
#endif // NDEBUG
