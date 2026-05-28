#include "pch.h"
#include "CppUnitTest.h"
#include "Wrapper.h"
#include "RemoveLastCapability.h"

// Part 1
// To do: 
//    (1) Examine and learn by example from the code in RemoveLastCapability2.hpp
//    (2) Examine and learn by example from the template instantiations 
//        found in RemoveLastCapability.h that are used to create 
//        the Queue and to decorate it with the RemoveLastCapability
//    (3) Examine and learn by example from the unit tests for 'removeLast' (below)
//    (4) Build and use Test Explorer to run the tests
//    (5) Move on to Part 2 of this assignment

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace L6RP1
{
	TEST_CLASS(L6RP1)
	{
	public:
		

		TEST_METHOD(UT01RemoveLast)
		{
			IntegerQueue q1;
			Text x1;
			Integer k, y;

			Logger::WriteMessage(L"UT01RemoveLast: q1.removeLast(y);");
			Logger::WriteMessage(L"\tincoming: q1 = <15,25,35,80>");
			Logger::WriteMessage(L"\toutgoing: q1 = <15,25,35> and y = 80");

			// Test set up 
			k = 15;
			q1.enqueue(k);
			k = 25;
			q1.enqueue(k);
			k = 35;
			q1.enqueue(k);
			k = 80;
			q1.enqueue(k);

			// Execute operation: removeLast
			q1.removeLast(y);

			// Validate ensures: self = #self[0,|#self|-1)
			toText(q1, x1);
			Assert::AreEqual(L"<15,25,35>", x1, true, L"q1 = <15,25,35>");

			// Validate ensures: <x> = #self[|#self|-1,|#self|)
			Assert::AreEqual(80, (int)y, L"y = 80");
		} // UT01RemoveLast


		TEST_METHOD(UT02RemoveLast)
		{
			TextQueue q1;
			Text x1;
			Text x, y;

			Logger::WriteMessage(L"UT02RemoveLast: q1.removeLast(y);");
			Logger::WriteMessage(LR"(   incoming: q1 = <"orange","blue","yellow">)");
			Logger::WriteMessage(LR"(   outgoing: q1 = <"orange","blue">, y = "yellow")");

			// Test set up 
			x = "orange";
			q1.enqueue(x);
			x = "blue";
			q1.enqueue(x);
			x = "yellow";
			q1.enqueue(x);

			// Execute operation: removeLast
			q1.removeLast(y);

			// Validate ensures: self = #self[0,|#self|-1)
			toText(q1, x1);
			Assert::AreEqual(LR"(<"orange","blue">)", x1, true, LR"(q1 = <"orange","blue">)");

			// Validate ensures: <x> = #self[|#self|-1,|#self|)
			Assert::AreEqual(LR"(yellow)", y);
		} // UT02RemoveLast

	};
}
