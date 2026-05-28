#pragma once
#include "Sequence\Sequence4.hpp"

// Visual Studio 
// Auto defines _DEBUG when building a project in Debug configuration
// Does not define _DEBUG when building a project in Release configuration

#ifdef _DEBUG
// Compiling in Debug configuration
#include "Sequence/SequenceChecking.hpp"
typedef SequenceChecking1 <Text, Sequence4<Text>> TextSequence;
#else
// When _DEBUG is not defined, that means: 
//   Compiling in Release Configuration = Not Debug configuration
typedef Sequence4<Text> TextSequence;
#endif