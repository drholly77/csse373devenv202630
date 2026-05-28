#include "pch.h"
#include "CppUnitTest.h"
#include "Wrapper.h"
#include "IntegerQueue.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace Queue0UTD
{
	TEST_CLASS(Queue0UTD)
	{
	public:
		

		// -----------------------------------------------------------------------------------
		// Queue1()
		// -----------------------------------------------------------------------------------
		//! replaces self
		//! ensures: self = <>
		// -----------------------------------------------------------------------------------

		TEST_METHOD(UT01Constructor)
		{
			IntegerQueue q1;
			Text x1;

			Logger::WriteMessage(L"Queue1();");
			Logger::WriteMessage(L"\toutgoing: s1 = <>");

			// Validate ensures: self = <>
			toText(q1, x1);
			Assert::AreEqual(L"(0,{})", x1);

			// Inspect for incorrect number of nodes remaining
			Assert::AreEqual(0, (int)IntegerQueue::nodeCount, L"nodeCount = 0");
		}


		// -----------------------------------------------------------------------------------
		// clear
		// -----------------------------------------------------------------------------------
		//! clears self
		// -----------------------------------------------------------------------------------

		TEST_METHOD(UT02Clear)
		{
			IntegerQueue q1;
			Text x1;

			Logger::WriteMessage(L"q1.clear();");
			Logger::WriteMessage(L"\tincoming: q1 = <>");
			Logger::WriteMessage(L"\toutgoing: q1 = <>");

			// Execute operation: clear
			q1.clear();

			// Validate parameter mode clears: clears self
			toText(q1, x1);
			Assert::AreEqual(L"(0,{})", x1);

			// Inspect for incorrect number of nodes remaining
			Assert::AreEqual(0, (int)IntegerQueue::nodeCount, L"nodeCount = 0");
		}

		TEST_METHOD(UT03Clear)
		{
			IntegerQueue q1;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"q1.clear();");
			Logger::WriteMessage(L"\tincoming: q1 = <10>");
			Logger::WriteMessage(L"\toutgoing: q1 = <>");

			// Test set up
			k = 10;
			q1.enqueue(k);

			// Execute operation: clear
			q1.clear();

			// Validate clears parameter mode: clears self
			toText(q1, x1);
			Assert::AreEqual(L"(0,{})", x1);

			// Inspect for incorrect number of nodes remaining
			Assert::AreEqual(0, (int)IntegerQueue::nodeCount, L"nodeCount = 0");
		}

		// -----------------------------------------------------------------------------------
		// transferFrom
		// -----------------------------------------------------------------------------------
		//! replaces self
		//! clears source
		//! ensures: self = #source
		// -----------------------------------------------------------------------------------

		TEST_METHOD(UT04TransferFrom)
		{
			IntegerQueue q1, q2;
			Text x1, x2;

			Logger::WriteMessage(L"q1.transferFrom(q2);");
			Logger::WriteMessage(L"\tincoming: q1 = <> and q2 = <>");
			Logger::WriteMessage(L"\toutgoing: q1 = <> and q2 = <>");

			// Execute operation: transferFrom
			q1.transferFrom(q2);

			// Validate ensures: self = #source
			toText(q1, x1);
			Assert::AreEqual(L"(0,{})", x1);

			// Validate clears parameter mode: clears source
			toText(q2, x2);
			Assert::AreEqual(L"(0,{})", x2);
		}

		TEST_METHOD(UT05TransferFrom)
		{
			IntegerQueue q1, q2;
			Text x1, x2;
			Integer k;

			Logger::WriteMessage(L"q1.transferFrom(q2);");
			Logger::WriteMessage(L"\tincoming: q1 = <> and q2 = <17>");
			Logger::WriteMessage(L"\toutgoing: q1 = <17> and q2 = <>");

			// Test set up
			k = 17;
			q2.enqueue(k);

			// Execute operation: transferFrom
			q1.transferFrom(q2);

			// Validate ensures: self = #source
			toText(q1, x1);
			Assert::AreEqual(L"(1,{(1,(17,0))})", x1);

			// Validate clears parameter mode: clears source
			toText(q2, x2);
			Assert::AreEqual(L"(0,{})", x2);

			// Inspect for incorrect number of nodes remaining
			Assert::AreEqual(1, (int)IntegerQueue::nodeCount, L"nodeCount = 1");
		}

		TEST_METHOD(UT06TransferFrom)
		{
			IntegerQueue q1, q2;
			Text x1, x2;
			Integer k;

			Logger::WriteMessage(L"q1.transferFrom(q2);");
			Logger::WriteMessage(L"\tincoming: q1 = <10> and q2 = <>");
			Logger::WriteMessage(L"\toutgoing: q1 = <> and q2 = <>");

			// Test set up
			k = 10;
			q1.enqueue(k);

			// Execute operation: transferFrom
			q1.transferFrom(q2);

			// Validate ensures: self = #source
			toText(q1, x1);
			Assert::AreEqual(L"(0,{})", x1);

			// Validate clears parameter mode: clears source
			toText(q2, x2);
			Assert::AreEqual(L"(0,{})", x2);

			// Inspect for incorrect number of nodes remaining
			Assert::AreEqual(0, (int)IntegerQueue::nodeCount, L"nodeCount = 0");
		}

		TEST_METHOD(UT07TransferFrom)
		{
			IntegerQueue q1, q2;
			Text x1, x2;
			Integer k;

			Logger::WriteMessage(L"q1.transferFrom(q2);");
			Logger::WriteMessage(L"\tincoming: q1 = <10> and q2 = <25>");
			Logger::WriteMessage(L"\toutgoing: q1 = <25> and q2 = <>");

			// Test set up
			k = 10;
			q1.enqueue(k);
			k = 25;
			q2.enqueue(k);

			// Execute operation: transferFrom
			q1.transferFrom(q2);

			// Validate ensures: self = #source
			toText(q1, x1);
			Assert::AreEqual(L"(1,{(1,(25,0))})", x1);

			// Validate clears parameter mode: clears source
			toText(q2, x2);
			Assert::AreEqual(L"(0,{})", x2);

			// Inspect for incorrect number of nodes remaining
			Assert::AreEqual(1, (int)IntegerQueue::nodeCount, L"nodeCount = 1");
		}

		// -----------------------------------------------------------------------------------
		// operator =
		// -----------------------------------------------------------------------------------
		//! replaces self
		//! restores rhs
		//! ensures: self = rhs
		// -----------------------------------------------------------------------------------

		TEST_METHOD(UT08Assignment)
		{
			IntegerQueue q1, q2;
			Text x1, x2;

			Logger::WriteMessage(L"q1 = q2;");
			Logger::WriteMessage(L"\tincoming: q1 = <> and q2 = <>");
			Logger::WriteMessage(L"\toutgoing: q1 = <> and q2 = <>");

			// Execute operation: operator =
			q1 = q2;

			// Validate ensures: self = rhs
			toText(q1, x1);
			toText(q2, x2);
			Assert::AreEqual(true, (bool)(x1 == x2), L"q1 = q2");

			// Validate restores parameter mode: restores rhs
			toText(q1, x1);
			Assert::AreEqual(L"(0,{})", x1);

			// Inspect for incorrect number of nodes remaining
			Assert::AreEqual(0, (int)IntegerQueue::nodeCount, L"nodeCount = 0");
		}

		TEST_METHOD(UT09Assignment)
		{
			IntegerQueue q1, q2;
			Text x1, x2;
			Integer k;

			Logger::WriteMessage(L"q1 = q2;");
			Logger::WriteMessage(L"\tincoming: q1 = <> and q2 = <27>");
			Logger::WriteMessage(L"\toutgoing: q1 = <27> and q2 = <27>");

			// Test set up
			k = 27;
			q2.enqueue(k);

			// Execute operation: operator =
			q1 = q2;

			// Validate ensures: self = rhs
			toText(q1, x1);
			toText(q2, x2);
			Assert::AreEqual(true, (bool)(x1 == x2), L"q1 = q2");

			// Validate restores parameter mode: restores rhs
			toText(q1, x1);
			Assert::AreEqual(L"(1,{(1,(27,0))})", x1);

			// Inspect for incorrect number of nodes remaining
			Assert::AreEqual(2, (int)IntegerQueue::nodeCount, L"nodeCount = 2");
		}

		TEST_METHOD(UT10Assignment)
		{
			IntegerQueue q1, q2;
			Text x1, x2;
			Integer k;

			Logger::WriteMessage(L"q1 = q2;");
			Logger::WriteMessage(L"\tincoming: q1 = <10> and q2 = <>");
			Logger::WriteMessage(L"\toutgoing: q1 = <> and q2 = <>");

			// Test set up
			k = 10;
			q1.enqueue(k);

			// Execute operation: operator =
			q1 = q2;

			// Validate ensures: self = rhs
			toText(q1, x1);
			toText(q2, x2);
			Assert::AreEqual(true, (bool)(x1 == x2), L"q1 = q2");

			// Validate restores parameter mode: restores rhs
			toText(q1, x1);
			Assert::AreEqual(L"(0,{})", x1);

			// Inspect for incorrect number of nodes remaining
			Assert::AreEqual(0, (int)IntegerQueue::nodeCount, L"nodeCount = 0");
		}

		TEST_METHOD(UT11Assignment)
		{
			IntegerQueue q1, q2;
			Text x1, x2;
			Integer k;

			Logger::WriteMessage(L"q1 = q2;");
			Logger::WriteMessage(L"\tincoming: q1 = <10> and q2 = <27,37>");
			Logger::WriteMessage(L"\toutgoing: q1 = <27,37> and q2 = <27,37>})");

			// Test set up
			k = 10;
			q1.enqueue(k);
			k = 27;
			q2.enqueue(k);
			k = 37;
			q2.enqueue(k);

			// Execute operation: operator =
			q1 = q2;

			// Validate ensures: self = rhs
			toText(q1, x1);
			toText(q2, x2);
			Assert::AreEqual(true, (bool)(x1 == x2), L"q1 = q2");

			// Validate restores parameter mode: restores rhs
			toText(q1, x1);
			Assert::AreEqual(L"(1,{(1,(27,2)),(2,(37,0))})", x1);

			// Inspect for incorrect number of nodes remaining
			Assert::AreEqual(4, (int)IntegerQueue::nodeCount, L"nodeCount = 4");
		}



		// -----------------------------------------------------------------------------------
		// enqueue
		// -----------------------------------------------------------------------------------
		//! updates self
		//! clears x
		//! ensures: self = #self * <#x>
		// -----------------------------------------------------------------------------------

		TEST_METHOD(UT12Enqueue)
		{
			IntegerQueue q1;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"q1.enqueue(k);");
			Logger::WriteMessage(L"\tincoming: q1 = <> and k = 15");
			Logger::WriteMessage(L"\toutgoing: q1 = <15> and k = 0");

			// Test set up
			k = 15;

			// Execute operation: enqueue
			q1.enqueue(k);

			// Validate ensures: self = #self * <#x>
			toText(q1, x1);
			Assert::AreEqual(L"(1,{(1,(15,0))})", x1);

			// Validate clears parameter mode: clears x
			Assert::AreEqual(0, (int)k);

			// Inspect for incorrect number of nodes remaining
			Assert::AreEqual(1, (int)IntegerQueue::nodeCount, L"nodeCount = 1");
		}


		TEST_METHOD(UT13Enqueue)
		{
			IntegerQueue q1;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"q1.enqueue(k);");
			Logger::WriteMessage(L"\tincoming: q1 = <15> and k = 25");
			Logger::WriteMessage(L"\toutgoing: q1 = <15,25> and k = 0");

			// Test set up
			k = 15;
			q1.enqueue(k);

			// Execute operation: enqueue
			k = 25;
			q1.enqueue(k);

			// Validate ensures: self = #self * <#x>
			toText(q1, x1);
			Assert::AreEqual(L"(1,{(1,(15,2)),(2,(25,0))})", x1);

			// Validate clears parameter mode: clears x
			Assert::AreEqual(0, (int)k);

			// Inspect for incorrect number of nodes remaining
			Assert::AreEqual(2, (int)IntegerQueue::nodeCount, L"nodeCount = 2");
		}

		// -----------------------------------------------------------------------------------
		// dequeue
		// -----------------------------------------------------------------------------------
		//! updates self
		//! replaces x
		//! requires: self /= <>
		//! ensures: <x> = #self[0,1)  and  self = #self[1, |#self|)
		// -----------------------------------------------------------------------------------

		TEST_METHOD(UT14Dequeue)
		{
			IntegerQueue q1;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"q1.dequeue(k);");
			Logger::WriteMessage(L"\tincoming: q1 = <30> and k = 0");
			Logger::WriteMessage(L"\toutgoing: q1 = <> and k = 30");

			// Test set up
			k = 30;
			q1.enqueue(k);

			// Execute operation: dequeue
			q1.dequeue(k);

			// Validate ensures: <x> = #self[0,1)
			Assert::AreEqual(30, (int)k);

			// Validate ensures: self = #self[1, |#self|)
			toText(q1, x1);
			Assert::AreEqual(L"(0,{})", x1);

			// Inspect for incorrect number of nodes remaining
			Assert::AreEqual(0, (int)IntegerQueue::nodeCount, L"nodeCount = 0");
		}

		TEST_METHOD(UT15Dequeue)
		{
			IntegerQueue q1;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"q1.dequeue(k);");
			Logger::WriteMessage(L"\tincoming: q1 = <25,30> and k = 0");
			Logger::WriteMessage(L"\toutgoing: q1 = <30> and k = 25");

			// Test set up
			k = 25;
			q1.enqueue(k);
			k = 30;
			q1.enqueue(k);

			// Execute operation: dequeue
			q1.dequeue(k);

			// Validate ensures: <x> = #self[0,1)
			Assert::AreEqual(25, (int)k);

			// Validate ensures: self = #self[1, |#self|)
			toText(q1, x1);
			Assert::AreEqual(L"(1,{(1,(30,0))})", x1);

			// Inspect for incorrect number of nodes remaining
			Assert::AreEqual(1, (int)IntegerQueue::nodeCount, L"nodeCount = 1");
		}

		// -----------------------------------------------------------------------------------
		// replaceFront
		// -----------------------------------------------------------------------------------
		//! updates self, x
		//! requires: self /= <>
		//! ensures: <x> = #self[0,1)  and  self = <#x> * #self[1, |#self|)
		// -----------------------------------------------------------------------------------

		TEST_METHOD(UT16ReplaceFront)
		{
			IntegerQueue q1;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"q1.replaceFront(k);");
			Logger::WriteMessage(L"\tincoming: q1 = <50> and k = 100");
			Logger::WriteMessage(L"\toutgoing: q1 = <100> and k = 50");

			// Test set up
			k = 50;
			q1.enqueue(k);

			// Execute operation: replaceFront
			k = 100;
			q1.replaceFront(k);

			// Validate ensures: <x> = #self[0,1)
			Assert::AreEqual(50, (int)k);

			// Validate ensures: self = <#x> * #self[1, |#self|)
			toText(q1, x1);
			Assert::AreEqual(L"(1,{(1,(100,0))})", x1);

			// Inspect for incorrect number of nodes remaining
			Assert::AreEqual(1, (int)IntegerQueue::nodeCount, L"nodeCount = 1");
		}

		TEST_METHOD(UT17ReplaceFront)
		{
			IntegerQueue q1;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"q1.replaceFront(k);");
			Logger::WriteMessage(L"\tincoming: q1 = <50,55> and k = 100");
			Logger::WriteMessage(L"\toutgoing: q1 = <100,55> and k = 50");

			// Test set up
			k = 50;
			q1.enqueue(k);
			k = 55;
			q1.enqueue(k);

			// Execute operation: replaceFront
			k = 100;
			q1.replaceFront(k);

			// Validate ensures: <x> = #self[0,1)
			Assert::AreEqual(50, (int)k);

			// Validate ensures: self = <#x> * #self[1, |#self|)
			toText(q1, x1);
			Assert::AreEqual(L"(1,{(1,(100,2)),(2,(55,0))})", x1);

			// Inspect for incorrect number of nodes remaining
			Assert::AreEqual(2, (int)IntegerQueue::nodeCount, L"nodeCount = 2");
		}

		// -----------------------------------------------------------------------------------
		// front
		// -----------------------------------------------------------------------------------
		//! restores self
		//! requires: self /= <>
		//! ensures: <front> = self[0,1)
		// -----------------------------------------------------------------------------------

		TEST_METHOD(UT18Front)
		{
			IntegerQueue q1;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"q1.front();");
			Logger::WriteMessage(L"\tincoming: q1 = <75>");
			Logger::WriteMessage(L"\toutgoing: q1 = <75>");

			// Test set up
			k = 75;
			q1.enqueue(k);

			// Validate ensures: <front> = self[0,1)
			Assert::AreEqual(75, (int)q1.front(), L"<front> = self[0,1)");

			// Validate restores parameter mode: restores self
			toText(q1, x1);
			Assert::AreEqual(L"(1,{(1,(75,0))})", x1);

			// Inspect for incorrect number of nodes remaining
			Assert::AreEqual(1, (int)IntegerQueue::nodeCount, L"nodeCount = 1");
		}

		TEST_METHOD(UT19Front)
		{
			IntegerQueue q1;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"q1.front();");
			Logger::WriteMessage(L"\tincoming: q1 = <75,80>");
			Logger::WriteMessage(L"\toutgoing: q1 = <75,80>");

			// Test set up
			k = 75;
			q1.enqueue(k);
			k = 80;
			q1.enqueue(k);

			// Validate ensures: <front> = self[0,1)
			Assert::AreEqual(75, (int)q1.front(), L"<front> = self[0,1)");

			// Validate restores parameter mode: restores self
			toText(q1, x1);
			Assert::AreEqual(L"(1,{(1,(75,2)),(2,(80,0))})", x1);

			// Inspect for incorrect number of nodes remaining
			Assert::AreEqual(2, (int)IntegerQueue::nodeCount, L"nodeCount = 2");
		}

		// -----------------------------------------------------------------------------------
		// length
		// -----------------------------------------------------------------------------------
		//! restores self
		//! ensures: length = |self|
		// -----------------------------------------------------------------------------------

		TEST_METHOD(UT20Length)
		{
			IntegerQueue q1;
			Text x1;

			Logger::WriteMessage(L"q1.length();");
			Logger::WriteMessage(L"\tincoming: q1 = <>");
			Logger::WriteMessage(L"\toutgoing: q1 = <>");

			// Validate ensures: length = |self|
			Assert::AreEqual(0, (int)q1.length(), L"|q1| = 0");

			// Validate restores parameter mode: restores self
			toText(q1, x1);
			Assert::AreEqual(L"(0,{})", x1);

			// Inspect for incorrect number of nodes remaining
			Assert::AreEqual(0, (int)IntegerQueue::nodeCount, L"nodeCount = 0");
		}

		TEST_METHOD(UT21Length)
		{
			IntegerQueue q1;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"q1.length();");
			Logger::WriteMessage(L"\tincoming: q1 = <95>");
			Logger::WriteMessage(L"\toutgoing: q1 = <95>");

			// Test set up
			k = 95;
			q1.enqueue(k);

			// Validate ensures: length = |self|
			Assert::AreEqual(1, (int)q1.length(), L"|q1| = 1");

			// Validate restores parameter mode: restores self
			toText(q1, x1);
			Assert::AreEqual(L"(1,{(1,(95,0))})", x1);

			// Inspect for incorrect number of nodes remaining
			Assert::AreEqual(1, (int)IntegerQueue::nodeCount, L"nodeCount = 1");
		}

	};
}
