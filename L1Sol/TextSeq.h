#pragma once

// Array of Sequence<Text>
// Date: 3/2022

#include "Sequence/Sequence4.hpp"
#include "StaticArray/StaticArray1.hpp"

// First create a named instance of Sequence that holds Text objects
typedef Sequence4 <Text> TextSequence;

// No Magic Numbers allowed
// So use enum to give names to the array lower and upper bounds, and size
enum { lowerBound = 0, upperBound = 4, arraySize = 5 };
// Create named instance called ArrayOfSequences, which is indexed from 0..4
typedef StaticArray1 <TextSequence, lowerBound, upperBound> ArrayOfSequences;