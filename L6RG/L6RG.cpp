#include "pch.h"
#include "CppUnitTest.h"
#include "wrapper.h"
#include "EnhancedIntQ.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace L6RG
{
	TEST_CLASS(L6RG)
	{
	public:


		TEST_METHOD(UT01Inject)
		{
			IntegerQueue q1;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"q1.inject(k);");
			Logger::WriteMessage(L"\tincoming: q1 = <> and k = 15");
			Logger::WriteMessage(L"\toutgoing: q1 = <15> and k = 0");

			// Test set up
			k = 15;

			// Execute operation: inject
			q1.inject(k);

			// Validate ensures: self = <#x> * #self
			toText(q1, x1);
			Assert::AreEqual(L"<15>", x1, true, L"q1 = <15>");

			// Validate clears parameter mode: clears x
			Assert::AreEqual(0, (int)k, L"k = 0");
		}


		TEST_METHOD(UT02Inject)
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
		TEST_METHOD(UT03Inject)
		{
			IntegerQueue q1;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"q1.inject(k);");
			Logger::WriteMessage(L"\tincoming: q1 = <0,0,0> and k = 15");
			Logger::WriteMessage(L"\toutgoing: q1 = <15,0,0,0> and k = 0");

			// Test set up
			for (int j = 0, zeroMax = 3; j < zeroMax; j++) {
				k = 0;
				q1.enqueue(k);
			} // end for
			k = 15;

			// Execute operation: inject
			q1.inject(k);

			// Validate ensures: self = <#x> * #self
			toText(q1, x1);
			Assert::AreEqual(L"<15,0,0,0>", x1, true, L"q1 = <15,0,0,0>");

			// Validate clears parameter mode: clears x
			Assert::AreEqual(0, (int)k, L"k = 0");
		} 



		TEST_METHOD(UT04Inject)
		{
			IntegerQueue q1;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"q1.inject(k);");
			Logger::WriteMessage(L"\tincoming: q1 = <0,1,2,3,4> and k = 15");
			Logger::WriteMessage(L"\toutgoing: q1 = <15,0,1,2,3,4> and k = 0");

			// Test set up
			for (int j = 0, zeroMax = 5; j < zeroMax; j++) {
				k = j;
				q1.enqueue(k);
			} // end for
			k = 15;

			// Execute operation: inject
			q1.inject(k);

			// Validate ensures: self = <#x> * #self
			toText(q1, x1);
			Assert::AreEqual(L"<15,0,1,2,3,4>", x1, true, L"q1 = <15,0,1,2,3,4>");

			// Validate clears parameter mode: clears x
			Assert::AreEqual(0, (int)k, L"k = 0");
		}

		TEST_METHOD(UT05Inject)
		{
			TextQueue q1;
			Text x1, y;

			Logger::WriteMessage(LR"(q1.inject(y);)");
			Logger::WriteMessage(LR"(   incoming: q1 = (<"orange","blue">), y = "yellow")");
			Logger::WriteMessage(LR"(   outgoing: q1 = (<"yellow","orange","blue">), y = "")");

			// Test set up
			y = "orange";
			q1.enqueue(y);
			y = "blue";
			q1.enqueue(y);
			y = "yellow";

			// Execute operation:  inject
			q1.inject(y);

			// Verify ensures self = <#x> * #self
			toText(q1, x1);
			Assert::AreEqual(LR"(<"yellow","orange","blue">)", x1, true, LR"(q1 = (<"yellow","orange","blue">))");
			// Verify clears parameter mode: clears y
			Assert::AreEqual(LR"()", y);
		}

		TEST_METHOD(UT06FindLocOfX)
		{
			IntegerQueue q1;
			Text x1;
			Integer j;

			Logger::WriteMessage(L"q1.findLocOfX(j);");
			Logger::WriteMessage(L"\tincoming: q1 = <15,5,35,7> and j = 35");
			Logger::WriteMessage(L"\toutgoing: q1 = <15,5,35,7> and j = 35");

			// Test set up 
			j = 15;
			q1.enqueue(j);
			j = 5;
			q1.enqueue(j);
			j = 35;
			q1.enqueue(j);
			j = 7;
			q1.enqueue(j);

			j = 35;

			// Validate ensures: q1.findLocOfX(j) = 2
			//Assert::AreEqual(0, (int)q1.length(), L"|q1| = 0");
			Assert::AreEqual(2, (int)q1.findLocOfX(j), L"loc = 2");
			int loc = q1.findLocOfX(j);

			Logger::WriteMessage(L"oh oh, look at me!:");
			toText(loc, x1);
			Logger::WriteMessage(x1);
			// Validate restores parameter mode: restores self, x
			toText(q1, x1);
			Assert::AreEqual(L"<15,5,35,7>", x1, true, L"q1 = <15,5,35,7>");
			Assert::AreEqual(35, (int)j, L"j = 35");

		}

		TEST_METHOD(UT07FindLocOfX)
		{
			IntegerQueue q1;
			Text x1;
			Integer j, loc;

			Logger::WriteMessage(L"q1.findLocOfX(j);");
			Logger::WriteMessage(L"\tincoming: q1 = <15,5,35,7> and j = 15");
			Logger::WriteMessage(L"\toutgoing: q1 = <15,5,35,7> and j = 15");

			// Test set up 
			j = 15;
			q1.enqueue(j);
			j = 5;
			q1.enqueue(j);
			j = 35;
			q1.enqueue(j);
			j = 7;
			q1.enqueue(j);

			j = 15;

			// Validate ensures: q1.findLocOfX(j) = 0
			Assert::AreEqual(0, (int)q1.findLocOfX(j), L"loc = 0");

			// Validate restores parameter mode: restores self, x
			toText(q1, x1);
			Assert::AreEqual(L"<15,5,35,7>", x1, true, L"q1 = <15,5,35,7>");
			Assert::AreEqual(15, (int)j, L"j = 15");

		} 
		TEST_METHOD(UT08FindLocOfX)
		{
			IntegerQueue q1;
			Text x1;
			Integer j, loc;

			Logger::WriteMessage(L"q1.findLocOfX(j);");
			Logger::WriteMessage(L"\tincoming: q1 = <15,5,35,7> and j = 7");
			Logger::WriteMessage(L"\toutgoing: q1 = <15,5,35,7> and j = 7");

			// Test set up 
			j = 15;
			q1.enqueue(j);
			j = 5;
			q1.enqueue(j);
			j = 35;
			q1.enqueue(j);
			j = 7;
			q1.enqueue(j);


			toText(q1, x1);
			Logger::WriteMessage(x1);

			j = 7;

			// Validate ensures: q1.findLocOfX(j) = 3
			Assert::AreEqual(3, (int)q1.findLocOfX(j), L"loc = 3");

			// Validate restores parameter mode: restores self, x
			toText(q1, x1);
			Assert::AreEqual(L"<15,5,35,7>", x1, true, L"q1 = <15,5,35,7>");
			Assert::AreEqual(7, (int)j, L"j = 7");

		} 

		TEST_METHOD(UT09FindLocOfX)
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

		TEST_METHOD(UT10FindLocOfX)
		{
			TextQueue q1;
			Text x1, y;

			Logger::WriteMessage(LR"(q1.findLocOfX(y);)");
			Logger::WriteMessage(LR"(   incoming: q1 = (<"orange","blue","yellow","red">), y = "yellow")");
			Logger::WriteMessage(LR"(   outgoing: q1 = (<"orange","blue","yellow","red">), y = "yellow")");

			// Test set up
			y = "orange";
			q1.enqueue(y);
			y = "blue";
			q1.enqueue(y);
			y = "yellow";
			q1.enqueue(y);
			y = "red";
			q1.enqueue(y);

			y = "yellow";

			// Validate ensures: q1.findLocOfX(j) = 2
			Assert::AreEqual(2, (int)q1.findLocOfX(y), L"loc = 2");

			// Validate ensures restores self
			toText(q1, x1);
			Assert::AreEqual(LR"(<"orange","blue","yellow","red">)", x1, true, LR"(q1 = (<"orange","blue","yellow","red">))");

			// Verify clears parameter mode: restores y
			Assert::AreEqual(LR"(yellow)", y);
		}

	};
}
