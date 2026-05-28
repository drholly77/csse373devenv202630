#pragma once
#include "Queue/Queue6.hpp"


// Visual Studio 
// Auto defines _DEBUG when building a project in Debug configuration
// Does not define _DEBUG when building a project in Release configuration

#ifdef _DEBUG
// Compiling in Debug configuration
#include "Queue/QueueChecking.hpp"
typedef QueueChecking1 <Text, Queue6<Text>> QueueOfText;
#else
// When _DEBUG is not defined, that means: 
//   Compiling in Release Configuration = Not Debug configuration
typedef Queue6<Text> QueueOfText;
#endif