#include "pch.h"
#include "CppUnitTest.h"
#include "InjectCapability.h"


// Part 2 - Create and test the InjectCapability1
// Note: this project will not build until you have completed the steps below. 
// You will need to create the file InjectCapability1.hpp and implement the 'inject' operation 
// before you can build and run the tests in this project.
// 
// To do:
//    (1) Successfully complete Part 1
//    (2) The file "InjectFunctionHeaders.txt" (found in the L6RP2 project folder)
//           contains the function header and external contract for 'inject'
//           use this when creating InjectCapability1.hpp (see next step)
//    (3) Create the file InjectCapability1.hpp and place it in:
//           csse373devenv202x30-yourID\components\include\Queue
//           Return to Part 1, reexamine RemoveLastCapability2.hpp and use it as a guide for creating InjectCapability1.hpp
//    (4) Implement the 'inject' operation found in InjectCapability1.hpp
//    (5) Build and use Test Explorer to run the tests (below)
//    (6) Move on to Part 3 of this assignment

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace L6RP2
{
	TEST_CLASS(L6RP2)
	{
	public:

		// The unit tests below are minimal.
		// They call inject to add an item into a non-empty queue where |queue| = 1	
		// 
		// I recommend that you create the following additional tests
		//    call inject where the |queue| = 0 
		//    call inject where the |queue| > 1 

		TEST_METHOD(UT01Inject)
		{
			IntegerQueue q1;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"q1.inject(k);");
			Logger::WriteMessage(L"\tincoming: q1 = <0> and k = 15");
			Logger::WriteMessage(L"\toutgoing: q1 = <15,0> and k = 0");

			// Test set up
			k = 0;
			q1.enqueue(k);
			k = 15;

			// Execute operation: inject
			q1.inject(k);

			// Validate ensures: self = <#x> * #self
			toText(q1, x1);
			Assert::AreEqual(L"<15,0>", x1, true, L"q1 = <15,0>");

			// Validate clears parameter mode: clears x
			Assert::AreEqual(0, (int)k, L"k = 0");
		}

		TEST_METHOD(UT02Inject)
		{
			TextQueue q1;
			Text x1;
			Text y;


			Logger::WriteMessage(L"q1.inject(y);");
			Logger::WriteMessage(LR"(   incoming: q1 = <"blue"> and y = "yellow")");
			Logger::WriteMessage(LR"(   outgoing: q1 = <"yellow","blue"> and y = "")");

			// Test set up

			y = "blue";
			q1.enqueue(y);
			y = "yellow";

			// Execute operation: inject
			q1.inject(y);

			// Validate ensures: self = <#x> * #self
			toText(q1, x1);
			Assert::AreEqual(LR"(<"yellow","blue">)", x1);

			// Validate clears x
			Assert::AreEqual(LR"()", y);
			}
	};
}
