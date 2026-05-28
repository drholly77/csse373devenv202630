#include "pch.h"
#include "CppUnitTest.h"
#include "QueueInstance.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace CapabilityReverseQ
{
	TEST_CLASS(CapabilityReverseQ)
	{
	public:



		TEST_METHOD(UT01Reverse)
		{
			IntegerQueue q1;
			Text x1;

			Logger::WriteMessage(L"q1.reverse();");
			Logger::WriteMessage(L"\tincoming: q1 = <>");
			Logger::WriteMessage(L"\toutgoing: q1 = <>");

			// Execute operation: reverse
			q1.reverse();

			// Validate ensures: self = rev(#self)
			toText(q1, x1);
			Assert::AreEqual(L"<>", x1, true, L"q1 = <>");
			Logger::WriteMessage(x1);
		}
		TEST_METHOD(UT02Reverse)
		{
			IntegerQueue q1;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"q1.reverse();");
			Logger::WriteMessage(L"\tincoming: q1 = <15>");
			Logger::WriteMessage(L"\toutgoing: q1 = <15>");

			// Test set up
			k = 15;
			q1.enqueue(k);

			// Execute operation: reverse
			q1.reverse();

			// Validate ensures: self = rev(#self)
			toText(q1, x1);
			Assert::AreEqual(L"<15>", x1, true, L"q1 = <15>");
		}


		TEST_METHOD(UT03Reverse)
		{
			IntegerQueue q1;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"q1.reverse();");
			Logger::WriteMessage(L"\tincoming: q1 = <15,29>");
			Logger::WriteMessage(L"\toutgoing: q1 = <29,15>");

			// Test set up
			k = 15;
			q1.enqueue(k);
			k = 29;
			q1.enqueue(k);

			// Execute operation: reverse
			q1.reverse();

			// Validate ensures: self = rev(#self)
			toText(q1, x1);
			Assert::AreEqual(L"<29,15>", x1, true, L"q1 = <29,15>");
		}

		TEST_METHOD(UT04Reverse)
		{
			IntegerQueue q1;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"q1.reverse();");
			Logger::WriteMessage(L"\tincoming: q1 = <5,10,15,20,25>");
			Logger::WriteMessage(L"\toutgoing: q1 = <25,20,15,10,5>");

			// Test set up
			for (int j = 1; j <= 5; j++) {
				Integer i = j * 5;
				q1.enqueue(i);
			}

			// Execute operation: reverse
			q1.reverse();

			// Validate ensures: self = rev(#self)
			toText(q1, x1);
			Assert::AreEqual(L"<25,20,15,10,5>", x1, true, L"q1 = <25,20,15,10,5>");
		}

		TEST_METHOD(UT05Reverse)
		{
			TextQueue q1;
			Text x1;
			Text y;

			Logger::WriteMessage(LR"(q1.reverse();)");
			Logger::WriteMessage(LR"(   outgoing: q1 = <"red","blue","green">)");
			Logger::WriteMessage(LR"(   outgoing: q1 = <"green","blue","red">)");

			// Test set up
			y = "red";
			q1.enqueue(y);
			y = "blue";
			q1.enqueue(y);
			y = "green";
			q1.enqueue(y);

			// Execute operation: reverse
			q1.reverse();

			// Validate ensures: self = rev(#self)
			toText(q1, x1);
			Assert::AreEqual(LR"(<"green","blue","red">)", x1);
		}
	};
}
