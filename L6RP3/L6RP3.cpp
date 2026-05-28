#include "pch.h"
#include "CppUnitTest.h"
#include "FindLocCapability.h"

// Part 3 - Create and test the FindLocOfXCapability1
// Note: this project will not build until you have completed the steps below. 
// You will need to create the file FindLocOfXCapability1.hpp and implement the 'findLocOfX' operation 
// before you can build and run the tests in this project.
// 
// To do:
//    (1) Successfully complete Parts 1 and 2
//    (2) The file "FindLocOfXFunctionHeader.txt" (found in the L6RP3 project folder)
//           contains the function header and external contract for 'findLocOfX'
// 		     use this when creating FindLocOfXCapability1.hpp (see next step)
//    (3) Create the file FindLocOfXCapability1.hpp and place it in:
//           csse373devenv202x30-yourID\components\include\Queue
//    (4) Implement the 'findLocOfX' operation found in FindLocOfXCapability1.hpp
//    (5) Build and use Test Explorer to run the tests
//	  (6) Commit and push your changes to GitHub with the message "L6 final commit, ready for grading"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace L6RP3
{
	TEST_CLASS(L6RP3)
	{
	public:
		
		// The unit test below is minimal.
		// It calls findLocOfX for a value in a queue where the |queue| = 1, 
		//    and of course that value's location is 0

		// A more complete set of tests would include:
		//    call findLocOfX where the |queue| > 1 
		//       and the value to be found is at location 0
		//    call findLocOfX where the |queue| > 1 
		//       and the value to be found is at some location > 0, 
		//       but not at the very rear of the queue, i.e., somewhere in the middle
		//    call findLocOfX where the |queue| > 1 
		//       and the value to be found is located at the rear of the queue
		//    Be sure to obey findLocOfX's requires clause when creating your tests

		TEST_METHOD(UT01FindLocOfX)
		{
			IntegerQueue q1;
			Text x1;
			Integer j;

			Logger::WriteMessage(L"q1.findLocOfX(j);");
			Logger::WriteMessage(L"\tincoming: q1 = <19> and j = 19");
			Logger::WriteMessage(L"\toutgoing: q1 = <19> and j = 19");

			// Test set up 
			j = 19;
			q1.enqueue(j);

			j = 19;

			// Validate ensures: q1.findLocOfX(j) = 0
			Assert::AreEqual(0, (int)q1.findLocOfX(j), L"loc = 0");

			// Validate restores parameter mode: restores self, x
			toText(q1, x1);
			Assert::AreEqual(L"<19>", x1, true, L"q1 = <19>");
			Assert::AreEqual(19, (int)j, L"j = 19");

		}
	};
}
