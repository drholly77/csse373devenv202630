#include "pch.h"
#include "CppUnitTest.h"
#include "IntegerStack.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace Stack1UTRV1
{
	TEST_CLASS(Stack1UTRV1)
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
			IntegerStack s1;
			Text x1;

			Logger::WriteMessage(L"Queue1();");
			Logger::WriteMessage(L"\toutgoing: s1 = <>");

			// Validate ensures: self = <>
			toText(s1, x1);
			Assert::AreEqual(L"<>", x1);
		}

		// -----------------------------------------------------------------------------------
		// clear
		// -----------------------------------------------------------------------------------
		//! clears self
		// -----------------------------------------------------------------------------------

		TEST_METHOD(UT02Clear)
		{
			IntegerStack s1;
			Text x1;

			Logger::WriteMessage(L"s1.clear();");
			Logger::WriteMessage(L"\tincoming: s1 = <>");
			Logger::WriteMessage(L"\toutgoing: s1 = <>");

			// Execute operation: clear
			s1.clear();

			// Validate parameter mode clears: clears self
			toText(s1, x1);
			Assert::AreEqual(L"<>", x1);
		}

		TEST_METHOD(UT03Clear)
		{
			IntegerStack s1;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"s1.clear();");
			Logger::WriteMessage(L"\tincoming: s1 = <10>");
			Logger::WriteMessage(L"\toutgoing: s1 = <>");

			// Test set up
			k = 10;
			s1.push(k);

			// Execute operation: clear
			s1.clear();

			// Validate clears parameter mode: clears self
			toText(s1, x1);
			Assert::AreEqual(L"<>", x1);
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
			IntegerStack s1, s2;
			Text x1, x2;

			Logger::WriteMessage(L"s1.transferFrom(s2);");
			Logger::WriteMessage(L"\tincoming: s1 = <> and s2 = <>");
			Logger::WriteMessage(L"\toutgoing: s1 = <> and s2 = <>");

			// Execute operation: transferFrom
			s1.transferFrom(s2);

			// Validate ensures: self = #source
			toText(s1, x1);
			Assert::AreEqual(L"<>", x1);

			// Validate clears parameter mode: clears source
			toText(s2, x2);
			Assert::AreEqual(L"<>", x2);
		}

		TEST_METHOD(UT05TransferFrom)
		{
			IntegerStack s1, s2;
			Text x1, x2;
			Integer k;

			Logger::WriteMessage(L"s1.transferFrom(s2);");
			Logger::WriteMessage(L"\tincoming: s1 = <> and s2 = <17>");
			Logger::WriteMessage(L"\toutgoing: s1 = <17> and s2 = <>");

			// Test set up
			k = 17;
			s2.push(k);

			// Execute operation: transferFrom
			s1.transferFrom(s2);

			// Validate ensures: self = #source
			toText(s1, x1);
			Assert::AreEqual(L"<17>", x1);

			// Validate clears parameter mode: clears source
			toText(s2, x2);
			Assert::AreEqual(L"<>", x2);
		}

		TEST_METHOD(UT06TransferFrom)
		{
			IntegerStack s1, s2;
			Text x1, x2;
			Integer k;

			Logger::WriteMessage(L"s1.transferFrom(s2);");
			Logger::WriteMessage(L"\tincoming: s1 = <10> and s2 = <>");
			Logger::WriteMessage(L"\toutgoing: s1 = <> and s2 = <>");

			// Test set up
			k = 10;
			s1.push(k);

			// Execute operation: transferFrom
			s1.transferFrom(s2);

			// Validate ensures: self = #source
			toText(s1, x1);
			Assert::AreEqual(L"<>", x1);

			// Validate clears parameter mode: clears source
			toText(s2, x2);
			Assert::AreEqual(L"<>", x2);
		}

		TEST_METHOD(UT07TransferFrom)
		{
			IntegerStack s1, s2;
			Text x1, x2;
			Integer k;

			Logger::WriteMessage(L"s1.transferFrom(s2);");
			Logger::WriteMessage(L"\tincoming: s1 = <10> and s2 = <25>");
			Logger::WriteMessage(L"\toutgoing: s1 = <25> and s2 = <>");

			// Test set up
			k = 10;
			s1.push(k);
			k = 25;
			s2.push(k);

			// Execute operation: transferFrom
			s1.transferFrom(s2);

			// Validate ensures: self = #source
			toText(s1, x1);
			Assert::AreEqual(L"<25>", x1);

			// Validate clears parameter mode: clears source
			toText(s2, x2);
			Assert::AreEqual(L"<>", x2);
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
			IntegerStack s1, s2;
			Text x1, x2;

			Logger::WriteMessage(L"s1 = s2;");
			Logger::WriteMessage(L"\tincoming: s1 = <> and s2 = <>");
			Logger::WriteMessage(L"\toutgoing: s1 = <> and s2 = <>");

			// Execute operation: operator =
			s1 = s2;

			// Validate ensures: self = rhs
			toText(s1, x1);
			toText(s2, x2);
			Assert::AreEqual(true, (bool)(x1 == x2), L"s1 = s2");

			// Validate restores parameter mode: restores rhs
			toText(s1, x1);
			Assert::AreEqual(L"<>", x1);
		}

		TEST_METHOD(UT09Assignment)
		{
			IntegerStack s1, s2;
			Text x1, x2;
			Integer k;

			Logger::WriteMessage(L"s1 = s2;");
			Logger::WriteMessage(L"\tincoming: s1 = <> and s2 = <27>");
			Logger::WriteMessage(L"\toutgoing: s1 = <27> and s2 = <27>");

			// Test set up
			k = 27;
			s2.push(k);

			// Execute operation: operator =
			s1 = s2;

			// Validate ensures: self = rhs
			toText(s1, x1);
			toText(s2, x2);
			Assert::AreEqual(true, (bool)(x1 == x2), L"s1 = s2");

			// Validate restores parameter mode: restores rhs
			toText(s1, x1);
			Assert::AreEqual(L"<27>", x1);
		}

		TEST_METHOD(UT10Assignment)
		{
			IntegerStack s1, s2;
			Text x1, x2;
			Integer k;

			Logger::WriteMessage(L"s1 = s2;");
			Logger::WriteMessage(L"\tincoming: s1 = <10> and s2 = <>");
			Logger::WriteMessage(L"\toutgoing: s1 = <> and s2 = <>");

			// Test set up
			k = 10;
			s1.push(k);

			// Execute operation: operator =
			s1 = s2;

			// Validate ensures: self = rhs
			toText(s1, x1);
			toText(s2, x2);
			Assert::AreEqual(true, (bool)(x1 == x2), L"s1 = s2");

			// Validate restores parameter mode: restores rhs
			toText(s1, x1);
			Assert::AreEqual(L"<>", x1);
		}

		TEST_METHOD(UT11Assignment)
		{
			IntegerStack s1, s2;
			Text x1, x2;
			Integer k;

			Logger::WriteMessage(L"s1 = s2;");
			Logger::WriteMessage(L"\tincoming: s1 = <10> and s2 = <37,27>");
			Logger::WriteMessage(L"\toutgoing: s1 = <37,27> and s2 = <37,27>");

			// Test set up
			k = 10;
			s1.push(k);
			k = 27;
			s2.push(k);
			k = 37;
			s2.push(k);

			// Execute operation: operator =
			s1 = s2;

			// Validate ensures: self = rhs
			toText(s1, x1);
			toText(s2, x2);
			Assert::AreEqual(true, (bool)(x1 == x2), L"s1 = s2");

			// Validate restores parameter mode: restores rhs
			toText(s1, x1);
			Assert::AreEqual(L"<37,27>", x1);
		}

		// -----------------------------------------------------------------------------------
		// push
		// -----------------------------------------------------------------------------------
		//! updates self
		//! clears x
		//! ensures: self = #self * <#x>
		// -----------------------------------------------------------------------------------

		TEST_METHOD(UT12Push)
		{
			IntegerStack s1;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"s1.push(k);");
			Logger::WriteMessage(L"\tincoming: s1 = <> and k = 15");
			Logger::WriteMessage(L"\toutgoing: s1 = <15> and k = 0");

			// Test set up
			k = 15;

			// Execute operation: push
			s1.push(k);

			// Validate ensures: self = #self * <#x>
			toText(s1, x1);
			Assert::AreEqual(L"<15>", x1);

			// Validate clears parameter mode: clears x
			Assert::AreEqual(0, (int)k);
		}

		TEST_METHOD(UT13Push)
		{
			IntegerStack s1;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"s1.push(k);");
			Logger::WriteMessage(L"\tincoming: s1 = <15> and k = 25");
			Logger::WriteMessage(L"\toutgoing: s1 = <25,15> and k = 0");

			// Test set up
			k = 15;
			s1.push(k);

			// Execute operation: push
			k = 25;
			s1.push(k);

			// Validate ensures: self = #self * <#x>
			toText(s1, x1);
			Assert::AreEqual(L"<25,15>", x1);

			// Validate clears parameter mode: clears x
			Assert::AreEqual(0, (int)k);
		}

		// -----------------------------------------------------------------------------------
		// pop
		// -----------------------------------------------------------------------------------
		//! updates self
		//! replaces x
		//! requires: self /= <>
		//! ensures: <x> = #self[0,1)  and  self = #self[1, |#self|)
		// -----------------------------------------------------------------------------------

		TEST_METHOD(UT14Pop)
		{
			IntegerStack s1;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"s1.pop(k);");
			Logger::WriteMessage(L"\tincoming: s1 = <30> and k = 0");
			Logger::WriteMessage(L"\toutgoing: s1 = <> and k = 30");

			// Test set up
			k = 30;
			s1.push(k);

			// Execute operation: pop
			s1.pop(k);

			// Validate ensures: <x> = #self[0,1)
			Assert::AreEqual(30, (int)k);

			// Validate ensures: self = #self[1, |#self|)
			toText(s1, x1);
			Assert::AreEqual(L"<>", x1);
		}

		TEST_METHOD(UT15Pop)
		{
			IntegerStack s1;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"s1.pop(k);");
			Logger::WriteMessage(L"\tincoming: s1 = <30,25> and k = 0");
			Logger::WriteMessage(L"\toutgoing: s1 = <25> and k = 30");

			// Test set up
			k = 25;
			s1.push(k);
			k = 30;
			s1.push(k);

			// Execute operation: pop
			s1.pop(k);

			// Validate ensures: <x> = #self[0,1)
			Assert::AreEqual(30, (int)k);

			// Validate ensures: self = #self[1, |#self|)
			toText(s1, x1);
			Assert::AreEqual(L"<25>", x1);
		}

		// -----------------------------------------------------------------------------------
		// replaceTop
		// -----------------------------------------------------------------------------------
		//! updates self, x
		//! requires: self /= <>
		//! ensures: <x> = #self[0,1)  and  self = <#x> * #self[1, |#self|)
		// -----------------------------------------------------------------------------------

		TEST_METHOD(UT16ReplaceTop)
		{
			IntegerStack s1;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"s1.replaceTop(k);");
			Logger::WriteMessage(L"\tincoming: s1 = <50> and k = 100");
			Logger::WriteMessage(L"\toutgoing: s1 = <100> and k = 50");

			// Test set up
			k = 50;
			s1.push(k);

			// Execute operation: replaceTop
			k = 100;
			s1.replaceTop(k);

			// Validate ensures: <x> = #self[0,1)
			Assert::AreEqual(50, (int)k);

			// Validate ensures: self = <#x> * #self[1, |#self|)
			toText(s1, x1);
			Assert::AreEqual(L"<100>", x1);
		}

		TEST_METHOD(UT17ReplaceTop)
		{
			IntegerStack s1;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"s1.replaceTop(k);");
			Logger::WriteMessage(L"\tincoming: s1 = <55,50> and k = 100");
			Logger::WriteMessage(L"\toutgoing: s1 = <100,50> and k = 55");

			// Test set up
			k = 50;
			s1.push(k);
			k = 55;
			s1.push(k);

			// Execute operation: replaceTop
			k = 100;
			s1.replaceTop(k);

			// Validate ensures: <x> = #self[0,1)
			Assert::AreEqual(55, (int)k);

			// Validate ensures: self = <#x> * #self[1, |#self|)
			toText(s1, x1);
			Assert::AreEqual(L"<100,50>", x1);
		}

		// -----------------------------------------------------------------------------------
		// top
		// -----------------------------------------------------------------------------------
		//! restores self
		//! requires: self /= <>
		//! ensures: <top> = self[0,1)
		// -----------------------------------------------------------------------------------

		TEST_METHOD(UT18Top)
		{
			IntegerStack s1;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"s1.top();");
			Logger::WriteMessage(L"\tincoming: s1 = <75>");
			Logger::WriteMessage(L"\toutgoing: s1 = <75>");

			// Test set up
			k = 75;
			s1.push(k);

			// Validate ensures: <top> = self[0,1)
			Assert::AreEqual(75, (int)s1.top(), L"<top> = self[0,1)");

			// Validate restores parameter mode: restores self
			toText(s1, x1);
			Assert::AreEqual(L"<75>", x1);
		}

		TEST_METHOD(UT19Top)
		{
			IntegerStack s1;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"s1.top();");
			Logger::WriteMessage(L"\tincoming: s1 = <80,75>");
			Logger::WriteMessage(L"\toutgoing: s1 = <80,75>");

			// Test set up
			k = 75;
			s1.push(k);
			k = 80;
			s1.push(k);

			// Validate ensures: <top> = self[0,1)
			Assert::AreEqual(80, (int)s1.top(), L"<top> = self[0,1)");

			// Validate restores parameter mode: restores self
			toText(s1, x1);
			Assert::AreEqual(L"<80,75>", x1);
		}

		// -----------------------------------------------------------------------------------
		// length
		// -----------------------------------------------------------------------------------
		//! restores self
		//! ensures: length = |self|
		// -----------------------------------------------------------------------------------

		TEST_METHOD(UT20Length)
		{
			IntegerStack s1;
			Text x1;

			Logger::WriteMessage(L"s1.length();");
			Logger::WriteMessage(L"\tincoming: s1 = <>");
			Logger::WriteMessage(L"\toutgoing: s1 = <>");

			// Validate ensures: length = |self|
			Assert::AreEqual(0, (int)s1.length(), L"|s1| = 0");

			// Validate restores parameter mode: restores self
			toText(s1, x1);
			Assert::AreEqual(L"<>", x1);
		}

		TEST_METHOD(UT21Length)
		{
			IntegerStack s1;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"s1.length();");
			Logger::WriteMessage(L"\tincoming: s1 = <95>");
			Logger::WriteMessage(L"\toutgoing: s1 = <95>");

			// Test set up
			k = 95;
			s1.push(k);

			// Validate ensures: length = |self|
			Assert::AreEqual(1, (int)s1.length(), L"|s1| = 1");

			// Validate restores parameter mode: restores self
			toText(s1, x1);
			Assert::AreEqual(L"<95>", x1);
		}
	};
}
