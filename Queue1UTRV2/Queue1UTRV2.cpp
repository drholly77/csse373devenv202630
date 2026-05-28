#include "pch.h"
#include "CppUnitTest.h"
#include "Wrapper.h"
#include "TextQueue.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace Queue1UTRV2
{
	/* 
	Type Text displays with double quotes
	To test with type Text and not have to use the backslash escape character use the
	string literal LR prefix before strings as follows:
	LR"( ... )"
	Where ... is located, you can now have double quoted strings w/o having to escape the double qoutes
	For example: LR"(<"red">)"

	With out the R string literal prefix (which stands for Raw)
	LR"(<"red">)" would require escaping the double quotes and would be  L"(<\"red\">)"	
	*/


	TEST_CLASS(Queue1UTRV2)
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
			TextQueue q1;
			Text x1;

			Logger::WriteMessage(LR"(Queue1();)");
			Logger::WriteMessage(LR"(   outgoing: s1 = <>)");

			// Validate ensures: self = <>
			toText(q1, x1);
			Assert::AreEqual(LR"(<>)", x1);
		}

		// -----------------------------------------------------------------------------------
		// clear
		// -----------------------------------------------------------------------------------
		//! clears self
		// -----------------------------------------------------------------------------------

		TEST_METHOD(UT02Clear)
		{
			TextQueue q1;
			Text x1;

			Logger::WriteMessage(LR"(q1.clear();)");
			Logger::WriteMessage(LR"(   incoming: q1 = <>)");
			Logger::WriteMessage(LR"(   outgoing: q1 = <>)");

			// Execute operation: clear
			q1.clear();

			// Validate parameter mode clears: clears self
			toText(q1, x1);
			Assert::AreEqual(LR"(<>)", x1);
		}

		TEST_METHOD(UT03Clear)
		{
			TextQueue q1;
			Text x1;
			Text y;

			Logger::WriteMessage(LR"(q1.clear();)");
			Logger::WriteMessage(LR"(   incoming: q1 = <"red">)");
			Logger::WriteMessage(LR"(   incoming: q1 = <>")");

			// Test set up
			y = "blue";
			q1.enqueue(y);

			// Execute operation: clear
			q1.clear();

			// Validate clears parameter mode: clears self
			toText(q1, x1);
			Assert::AreEqual(LR"(<>)", x1);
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
			TextQueue q1, q2;
			Text x1, x2;

			Logger::WriteMessage(LR"(q1.transferFrom(q2);)");
			Logger::WriteMessage(LR"(   incoming: q1 = <> and q2 = <>)");
			Logger::WriteMessage(LR"(   outgoing: q1 = <> and q2 = <>)");

			// Execute operation: transferFrom
			q1.transferFrom(q2);

			// Validate ensures: self = #source
			toText(q1, x1);
			Assert::AreEqual(LR"(<>)", x1);

			// Validate clears parameter mode: clears source
			toText(q2, x2);
			Assert::AreEqual(LR"(<>)", x2);
		}

		TEST_METHOD(UT05TransferFrom)
		{
			TextQueue q1, q2;
			Text x1, x2;
			Text y;

			Logger::WriteMessage(LR"(q1.transferFrom(q2);)");
			Logger::WriteMessage(LR"(   incoming: q1 = <> and q2 = <"red">)");
			Logger::WriteMessage(LR"(   outgoing: q1 = <"red"> and q2 = <>)");

			// Test set up
			y = "red";
			q2.enqueue(y);

			// Execute operation: transferFrom
			q1.transferFrom(q2);

			// Validate ensures: self = #source
			toText(q1, x1);
			Assert::AreEqual(LR"(<"red">)", x1);

			// Validate clears parameter mode: clears source
			toText(q2, x2);
			Assert::AreEqual(LR"(<>)", x2);
		}

		TEST_METHOD(UT06TransferFrom)
		{
			TextQueue q1, q2;
			Text x1, x2;
			Text y;

			Logger::WriteMessage(LR"(q1.transferFrom(q2);)");
			Logger::WriteMessage(LR"(   incoming: q1 = <"gray"> and q2 = <>)");
			Logger::WriteMessage(LR"(   outgoing: q1 = <> and q2 = <>)");

			// Test set up
			y = "gray";
			q1.enqueue(y);

			// Execute operation: transferFrom
			q1.transferFrom(q2);

			// Validate ensures: self = #source
			toText(q1, x1);
			Assert::AreEqual(LR"(<>)", x1);

			// Validate clears parameter mode: clears source
			toText(q2, x2);
			Assert::AreEqual(LR"(<>)", x2);
		}

		TEST_METHOD(UT07TransferFrom)
		{
			TextQueue q1, q2;
			Text x1, x2;
			Text y;

			Logger::WriteMessage(LR"(q1.transferFrom(q2);)");
			Logger::WriteMessage(LR"(   incoming: q1 = <"yellow"> and q2 = <"green">)");
			Logger::WriteMessage(LR"(   outgoing: q1 = <"green"> and q2 = <>)");

			// Test set up
			y = "yellow";
			q1.enqueue(y);
			y = "green";
			q2.enqueue(y);

			// Execute operation: transferFrom
			q1.transferFrom(q2);

			// Validate ensures: self = #source
			toText(q1, x1);
			Assert::AreEqual(LR"(<"green">)", x1);

			// Validate clears parameter mode: clears source
			toText(q2, x2);
			Assert::AreEqual(LR"(<>)", x2);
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
			TextQueue q1, q2;
			Text x1, x2;

			Logger::WriteMessage(LR"(q1 = q2;)");
			Logger::WriteMessage(LR"(   incoming: q1 = <> and q2 = <>)");
			Logger::WriteMessage(LR"(   outgoing: q1 = <> and q2 = <>)");

			// Execute operation: operator =
			q1 = q2;

			// Validate ensures: self = rhs
			toText(q1, x1);
			toText(q2, x2);
			Assert::AreEqual(true, (bool)(x1 == x2), LR"(q1 = q2)");

			// Validate restores parameter mode: restores rhs
			toText(q1, x1);
			Assert::AreEqual(LR"(<>)", x1);
		}

		TEST_METHOD(UT09Assignment)
		{
			TextQueue q1, q2;
			Text x1, x2;
			Text y;

			Logger::WriteMessage(LR"(q1 = q2;)");
			Logger::WriteMessage(LR"(   incoming: q1 = <> and q2 = <"purple">)");
			Logger::WriteMessage(LR"(   outgoing: q1 = <"purple"> and q2 = <"purple">)");

			// Test set up
			y = "purple";
			q2.enqueue(y);

			// Execute operation: operator =
			q1 = q2;

			// Validate ensures: self = rhs
			toText(q1, x1);
			toText(q2, x2);
			Assert::AreEqual(true, (bool)(x1 == x2), LR"(q1 = q2)");

			// Validate restores parameter mode: restores rhs
			toText(q1, x1);
			Assert::AreEqual(LR"(<"purple">)", x1);
		}

		TEST_METHOD(UT10Assignment)
		{
			TextQueue q1, q2;
			Text x1, x2;
			Text y;

			Logger::WriteMessage(LR"(q1 = q2;)");
			Logger::WriteMessage(LR"(   incoming: q1 = <"orange"> and q2 = <>)");
			Logger::WriteMessage(LR"(   outgoing: q1 = <> and q2 = <>)");

			// Test set up
			y = "orange";
			q1.enqueue(y);

			// Execute operation: operator =
			q1 = q2;

			// Validate ensures: self = rhs
			toText(q1, x1);
			toText(q2, x2);
			Assert::AreEqual(true, (bool)(x1 == x2), LR"(q1 = q2)");

			// Validate restores parameter mode: restores rhs
			toText(q1, x1);
			Assert::AreEqual(LR"(<>)", x1);
		}

		TEST_METHOD(UT11Assignment)
		{
			TextQueue q1, q2;
			Text x1, x2;
			Text y;

			Logger::WriteMessage(LR"(q1 = q2;)");
			Logger::WriteMessage(LR"(   incoming: q1 = <"red"> and q2 = <"blue","green">)");
			Logger::WriteMessage(LR"(   outgoing: q1 = <"blue","green"> and q2 = <"blue","green">)");

			// Test set up
			y = "red";
			q1.enqueue(y);
			y = "blue";
			q2.enqueue(y);
			y = "green";
			q2.enqueue(y);

			// Execute operation: operator =
			q1 = q2;

			// Validate ensures: self = rhs
			toText(q1, x1);
			toText(q2, x2);
			Assert::AreEqual(true, (bool)(x1 == x2), LR"(q1 = q2)");

			// Validate restores parameter mode: restores rhs
			toText(q1, x1);
			Assert::AreEqual(LR"(<"blue","green">)", x1);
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
			TextQueue q1;
			Text x1;
			Text y;

			Logger::WriteMessage(LR"(q1.enqueue(y);)");
			Logger::WriteMessage(LR"(   incoming: q1 = <> and y = "black")");
			Logger::WriteMessage(LR"(   outgoing: q1 = <"black"> and y = "")");

			// Test set up
			y = "black";

			// Execute operation: enqueue
			q1.enqueue(y);

			// Validate ensures: self = #self * <#x>
			toText(q1, x1);
			Assert::AreEqual(LR"(<"black">)", x1);

			// Validate clears parameter mode: clears x
			Assert::AreEqual(LR"()", y);
		}

		TEST_METHOD(UT13Enqueue)
		{
			TextQueue q1;
			Text x1;
			Text y;

			Logger::WriteMessage(LR"(q1.enqueue(y);)");
			Logger::WriteMessage(LR"(   incoming: q1 = <"pink"> and y = "red")");
			Logger::WriteMessage(LR"(   outgoing: q1 = <"pink","red"> and y = "")");

			// Test set up
			y = "pink";
			q1.enqueue(y);

			// Execute operation: enqueue
			y = "red";
			q1.enqueue(y);

			// Validate ensures: self = #self * <#x>
			toText(q1, x1);
			Assert::AreEqual(LR"(<"pink","red">)", x1);

			// Validate clears parameter mode: clears x
			Assert::AreEqual(LR"()", y);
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
			TextQueue q1;
			Text x1;
			Text y;

			Logger::WriteMessage(LR"(q1.dequeue(y);)");
			Logger::WriteMessage(LR"(   incoming: q1 = <"teal"> and y = "")");
			Logger::WriteMessage(LR"(   outgoing: q1 = <> and y = "teal")");

			// Test set up
			y = "teal";
			q1.enqueue(y);

			// Execute operation: dequeue
			q1.dequeue(y);

			// Validate ensures: <x> = #self[0,1)
			Assert::AreEqual(LR"(teal)", y);

			// Validate ensures: self = #self[1, |#self|)
			toText(q1, x1);
			Assert::AreEqual(LR"(<>)", x1);
		}

		TEST_METHOD(UT15Dequeue)
		{
			TextQueue q1;
			Text x1;
			Text y;

			Logger::WriteMessage(LR"(q1.dequeue(y);)");
			Logger::WriteMessage(LR"(   incoming: q1 = <"brown","cyan"> and y = "")");
			Logger::WriteMessage(LR"(   outgoing: q1 = <"cyan"> and y = "brown")");

			// Test set up
			y = "brown";
			q1.enqueue(y);
			y = "cyan";
			q1.enqueue(y);

			// Execute operation: dequeue
			q1.dequeue(y);

			// Validate ensures: <x> = #self[0,1)
			Assert::AreEqual(LR"(brown)", y);

			// Validate ensures: self = #self[1, |#self|)
			toText(q1, x1);
			Assert::AreEqual(LR"(<"cyan">)", x1);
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
			TextQueue q1;
			Text x1;
			Text y;

			Logger::WriteMessage(LR"(q1.replaceFront(y);)");
			Logger::WriteMessage(LR"(   incoming: q1 = <"blue"> and y = "orange")");
			Logger::WriteMessage(LR"(   outgoing: q1 = <"orange"> and y = "blue")");

			// Test set up;
			y = "blue";
			q1.enqueue(y);

			// Execute operation: replaceFront
			y = "orange";
			q1.replaceFront(y);

			// Validate ensures: <x> = #self[0,1)
			Assert::AreEqual(LR"(blue)", y);

			// Validate ensures: self = <#x> * #self[1, |#self|)
			toText(q1, x1);
			Assert::AreEqual(LR"(<"orange">)", x1);
		}

		TEST_METHOD(UT17ReplaceFront)
		{
			TextQueue q1;
			Text x1;
			Text y;

			Logger::WriteMessage(LR"(q1.replaceFront(y);)");
			Logger::WriteMessage(LR"(   incoming: q1 = <"red","yellow"> and y = "purple")");
			Logger::WriteMessage(LR"(   outgoing: q1 = <"purple","yellow"> and y = "red")");

			// Test set up
			y = "red";
			q1.enqueue(y);
			y = "yellow";
			q1.enqueue(y);

			// Execute operation: replaceFront
			y = "purple";
			q1.replaceFront(y);

			// Validate ensures: <x> = #self[0,1)
			Assert::AreEqual(LR"(red)", y);

			// Validate ensures: self = <#x> * #self[1, |#self|)
			toText(q1, x1);
			Assert::AreEqual(LR"(<"purple","yellow">)", x1);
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
			TextQueue q1;
			Text x1;
			Text y;

			Logger::WriteMessage(LR"(q1.front();)");
			Logger::WriteMessage(LR"(   incoming: q1 = <"magenta">)");
			Logger::WriteMessage(LR"(   outgoing: q1 = <"magenta">)");

			// Test set up
			y = "magenta";
			q1.enqueue(y);

			// Validate ensures: <front> = self[0,1)
			Assert::AreEqual(LR"(magenta)", q1.front(), LR"(<front> = self[0,1))");

			// Validate restores parameter mode: restores self
			toText(q1, x1);
			Assert::AreEqual(LR"(<"magenta">)", x1);
		}

		TEST_METHOD(UT19Front)
		{
			TextQueue q1;
			Text x1;
			Text y;

			Logger::WriteMessage(LR"(q1.front();)");
			Logger::WriteMessage(LR"(   incoming: q1 = <"lime","magenta">)");
			Logger::WriteMessage(LR"(   outgoing: q1 = <"lime","magenta">)");

			// Test set up
			y = "lime";
			q1.enqueue(y);
			y = "magenta";
			q1.enqueue(y);

			// Validate ensures: <front> = self[0,1)
			Assert::AreEqual(LR"(lime)", q1.front(), LR"(<front> = self[0,1))");

			// Validate restores parameter mode: restores self
			toText(q1, x1);
			Assert::AreEqual(LR"(<"lime","magenta">)", x1);
		}

		// -----------------------------------------------------------------------------------
		// length
		// -----------------------------------------------------------------------------------
		//! restores self
		//! ensures: length = |self|
		// -----------------------------------------------------------------------------------

		TEST_METHOD(UT20Length)
		{
			TextQueue q1;
			Text x1;

			Logger::WriteMessage(LR"(q1.length();)");
			Logger::WriteMessage(LR"(   incoming: q1 = <>)");
			Logger::WriteMessage(LR"(   outgoing: q1 = <>)");

			// Validate ensures: length = |self|
			Assert::AreEqual(0, (int)q1.length(), LR"(|q1| = 0)");

			// Validate restores parameter mode: restores self
			toText(q1, x1);
			Assert::AreEqual(LR"(<>)", x1);
		}

		TEST_METHOD(UT21Length)
		{
			TextQueue q1;
			Text x1;
			Text y;

			Logger::WriteMessage(LR"(q1.length();)");
			Logger::WriteMessage(LR"(   incoming: q1 = <"ruby">)");
			Logger::WriteMessage(LR"(   outgoing: q1 = <"ruby">)");

			// Test set up
			y = "ruby";
			q1.enqueue(y);

			// Validate ensures: length = |self|
			Assert::AreEqual(1, (int)q1.length(), LR"(|q1| = 1)");

			// Validate restores parameter mode: restores self
			toText(q1, x1);
			Assert::AreEqual(LR"(<"ruby">)", x1);
		}
	};
}
