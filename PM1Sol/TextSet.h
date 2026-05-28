#pragma once
#include "Wrapper.h"
#include "Set\Set1.hpp"


static Boolean areEqualForText(Text& lhs, Text& rhs)
{
	return (lhs == rhs);
}


// Release configuration
typedef Set1<Text, areEqualForText> TextSet;




