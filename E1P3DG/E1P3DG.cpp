#include "pch.h"
#include "CppUnitTest.h"
#include "Wrapper.h"
#include "ListInstances.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace E1P3DG
{

	TEST_CLASS(E1P3G)
	{

	public:

		//********************************************
		// Unit tests for Debug mode only
		//********************************************


		// -----------------------------------------------------------------------------------
		// List6()
		// -----------------------------------------------------------------------------------
		//! replaces self
		//! ensures: self = <>
		// -----------------------------------------------------------------------------------

		TEST_METHOD(UT01Constructor)
		{
			IntegerList s1;
			Text x1;

			Logger::WriteMessage(L"List6();");
			Logger::WriteMessage(L"\toutgoing: s1 = (<>,<>)");

			// Validate ensures: self = (<>,<>)
			toText(s1, x1);
			Assert::AreEqual(L"[<>,<>]", x1, true, L"s1's internal rep = [<>,<>]");
		} // UT01Constructor

/* Optional for E1P3: clear, transferFrom, operator = */

		// -----------------------------------------------------------------------------------
		// clear
		// -----------------------------------------------------------------------------------
		//! clears self
		// -----------------------------------------------------------------------------------
		TEST_METHOD(UT02Clear)
		{
			IntegerList s1;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"s1.clear();");
			Logger::WriteMessage(L"\tincoming: s1 = (<83>,<>)");
			Logger::WriteMessage(L"\toutgoing: s1 = (<>,<>)");

			// Test set up
			k = 83;
			s1.addRightFront(k);
			s1.advance();

			// Execute operation: clear
			s1.clear();

			// Validate clears parameter mode: clears self
			toText(s1, x1);
			Assert::AreEqual(L"[<>,<>]", x1, true, L"s1's internal rep = [<>,<>]");
		} // UT02Clear

		// -----------------------------------------------------------------------------------
		TEST_METHOD(UT03Clear)
		{
			TextList s1;
			Text x1, y;

			Logger::WriteMessage(LR"(s1.clear();)");
			Logger::WriteMessage(LR"(   incoming: s1 = (<>,<"red">))");
			Logger::WriteMessage(LR"(   outgoing: s1 = (<>,<>))");

			// Test set up
			y = "red";
			s1.addRightFront(y);

			// Execute operation: clear
			s1.clear();

			// Validate clears parameter mode: clears self
			toText(s1, x1);
			Assert::AreEqual(LR"([<>,<>])", x1, true, LR"(Expected s1's internal rep = [<>,<>])");
		} // UT03Clear

		// -----------------------------------------------------------------------------------
		// TransferFrom (self & source)
		// -----------------------------------------------------------------------------------
		//! replaces self
		//! clears source
		//! ensures: self = #source
		// -----------------------------------------------------------------------------------

		TEST_METHOD(UT04TransferFrom)
		{
			IntegerList s1;
			IntegerList s2;
			Text x1, x2;
			Integer k;

			Logger::WriteMessage(L"s1.transferFrom(s2);");
			Logger::WriteMessage(L"\tincoming: s1 = (<>,<>) and s2 = (<>,<11>) ");
			Logger::WriteMessage(L"\toutgoing:  s1 = (<>,<11>) and s2 = (<>,<>)");

			// Test set up
			k = 11;
			s2.addRightFront(k);

			// Execute operation: transferFrom
			s1.transferFrom(s2);

			// Validate ensures: self = #source
			toText(s1, x1);
			Assert::AreEqual(L"[<>,<11>]", x1, true, L"s1's internal rep = [<>,<11>]");

			//Validate parameter mode clears: clears source
			toText(s2, x2);
			Assert::AreEqual(L"[<>,<>]", x2, true, L"s2's internal rep = [<>,<>]");
		} // UT04TransferFrom

		// -----------------------------------------------------------------------------------
		// = operator
		// -----------------------------------------------------------------------------------
		//! replaces self
		//! restores rhs
		//! ensures: self = rhs
		// -----------------------------------------------------------------------------------
		TEST_METHOD(UT05Assignment)
		{
			IntegerList s1;
			IntegerList s2;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"s1 = s2;");
			Logger::WriteMessage(L"\tincoming: s1 = (<>,<>) and s2 = (<>,<10>) ");
			Logger::WriteMessage(L"\toutgoing: s1 = (<>,<10>) and s2 = (<>,<10>)");

			// Test set up
			k = 10;
			s2.addRightFront(k);

			// Execute operation:  operator =
			s1 = s2;

			// Validate ensures self = rhs
			toText(s1, x1);
			Assert::AreEqual(L"[<>,<10>]", x1, true, L"s1's internal rep = [<>,<10>]");
			// Validate restores parameter mode: restores rhs
			toText(s2, x1);
			Assert::AreEqual(L"[<>,<10>]", x1, true, L"s2's internal rep = [<>,<10>]");
		} // UT05Assignment

// -----------------------------------------------------------------------------------
// AddRightFront (T& x)
// -----------------------------------------------------------------------------------
//! updates self.right
//! clears x
//! ensures: self.left = #self.left  and  self.right = <#x> * #self.right
// -----------------------------------------------------------------------------------

		TEST_METHOD(UT06AddRightFront)
		{
			IntegerList s1;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"s1.addRightFront(k);");
			Logger::WriteMessage(L"\tincoming: s1 = (<>,<>), k = 18 ");
			Logger::WriteMessage(L"\toutgoing: s1 = (<>,<18>), k = 0");

			// Test set up
			k = 18;

			// Execute operation:  addRightFront
			s1.addRightFront(k);

			// Validate ensures self.left = #self.left and  self.right = <#x> * #self.right
			toText(s1, x1);
			Assert::AreEqual(L"[<>,<18>]", x1, true, L"s1's internal rep = [<>,<18>]");

			// Validate clears parameter mode: clears x
			Assert::AreEqual(0., k, true, L"k = 0");
		} // UT06AddRightFront

		// -----------------------------------------------------------------------------------

		TEST_METHOD(UT07AddRightFront)
		{
			IntegerList s1;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"s1.addRightFront(k);");
			Logger::WriteMessage(L"\tincoming: s1 = (<>,<22>), k = 83");
			Logger::WriteMessage(L"\toutgoing: s1 = (<>,<83,22>), k = 0");

			// Test set up
			k = 22;
			s1.addRightFront(k);
			k = 83;

			// Execute operation:  addRightFront
			s1.addRightFront(k);

			// Validate ensures self.left = #self.left and  self.right = <#x> * #self.right
			toText(s1, x1);
			Assert::AreEqual(L"[<>,<83,22>]", x1, true, L"s1's internal rep = [<>,<83,22>]");

			// Validate clears parameter mode: clears x
			Assert::AreEqual(0., k, true, L"k = 0");
		} // UT07AddRightFront

		// -----------------------------------------------------------------------------------

		TEST_METHOD(UT08AddRightFront)
		{
			IntegerList s1;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"s1.addRightFront(k);");
			Logger::WriteMessage(L"\tincoming: s1 = (<17,2,10>,<11>), k = 83 ");
			Logger::WriteMessage(L"\toutgoing: s1 = (<17,2,10>,<83,11>), k = 0");

			// Test set up
			k = 11;
			s1.addRightFront(k);
			k = 10;
			s1.addRightFront(k);
			k = 2;
			s1.addRightFront(k);
			k = 17;
			s1.addRightFront(k);
			s1.advance();
			s1.advance();
			s1.advance();
			k = 83;
			// Execute operation:  addRightFront
			s1.addRightFront(k);

			// Validate ensures self.left = #self.left and  self.right = <#x> * #self.right
			toText(s1, x1);
			Assert::AreEqual(L"[<10,2,17>,<83,11>]", x1, true, L"s1's internal rep = [<10,2,17>,<83,11>]");

			// Validate clears parameter mode: clears x
			Assert::AreEqual(0., k, true, L"k = 0");
		} // UT08AddRightFront

		// -----------------------------------------------------------------------------------

		TEST_METHOD(UT09AddRightFront)
		{
			TextList s1;
			Text x1, y;

			Logger::WriteMessage(LR"(s1.addRightFront(y);)");
			Logger::WriteMessage(LR"(   incoming: s1 = (<"gray","cyan","blue","aqua">,<>), y = "pink")");
			Logger::WriteMessage(LR"(   outgoing: s1 = (<"gray","cyan","blue","aqua">,<"pink">), y = "")");

			// Test set up
			y = "aqua";
			s1.addRightFront(y);
			y = "blue";
			s1.addRightFront(y);
			y = "cyan";
			s1.addRightFront(y);
			y = "gray";
			s1.addRightFront(y);
			s1.advance();
			s1.advance();
			s1.advance();
			s1.advance();
			y = "pink";

			// Execute operation:  addRightFront
			s1.addRightFront(y);

			// Validate ensures self.left = #self.left and  self.right = <#x> * #self.right
			toText(s1, x1);
			Assert::AreEqual(LR"([<"aqua","blue","cyan","gray">,<"pink">])", x1, true, LR"(Expected s1's internal rep = [<"aqua","blue","cyan","gray">,<"pink">])");

			// Validate clears parameter mode: clears y
			Assert::AreEqual(LR"()", y);
		} // UT09AddRightFront

/* Optional for E1P3: removeRightFront */

		// -----------------------------------------------------------------------------------
		// removeRightFront (T& x)
		// -----------------------------------------------------------------------------------
		//! updates self.right
		//! replaces x
		//! requires: self.right /= <>
		//! ensures: self.left = #self.left  and
		//!          <x> = #self.right[0,1)  and
		//!          self.right = #self.right[1,|#self.right|)
		// -----------------------------------------------------------------------------------
		TEST_METHOD(UT10RemoveRightFront)
		{
			IntegerList s1;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"s1.removeRightFront(k);");
			Logger::WriteMessage(L"\tincoming: s1 = (<>,<22,41,-5,33,29>), k = 0 ");
			Logger::WriteMessage(L"\toutgoing: s1 = (<>,<41,-5,33,29>), k = 22");

			//setup test
			k = 29;
			s1.addRightFront(k);
			k = 33;
			s1.addRightFront(k);
			k = -5;
			s1.addRightFront(k);
			k = 41;
			s1.addRightFront(k);
			k = 22;
			s1.addRightFront(k);

			// Execute operation:  removeRightFront
			s1.removeRightFront(k);

			// Validate ensures self.left = #self.left  and self.right = #self.right[1,|#self.right|)
			toText(s1, x1);
			Assert::AreEqual(L"[<>,<41,-5,33,29>]", x1, true, L"s1's internal rep = [<>,<41,-5,33,29>]");

			// Validate ensures <x> = #self.right[0,1)
			Assert::AreEqual(22., k, true, L"k = 22");
		} // UT10RemoveRightFront

		// -----------------------------------------------------------------------------------
		TEST_METHOD(UT11RemoveRightFront)
		{
			IntegerList s1;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"s1.removeRightFront(k);");
			Logger::WriteMessage(L"\tincoming: s1 = (<22,41>,<-5,33,29>), k = 0 ");
			Logger::WriteMessage(L"\toutgoing: s1 = (<22,41>,<33,29>), k = -5");

			//setup test
			k = 29;
			s1.addRightFront(k);
			k = 33;
			s1.addRightFront(k);
			k = -5;
			s1.addRightFront(k);
			k = 41;
			s1.addRightFront(k);
			k = 22;
			s1.addRightFront(k);
			s1.advance();
			s1.advance();
			// Execute operation:  removeRightFront
			s1.removeRightFront(k);

			// Validate ensures self.left = #self.left  and self.right = #self.right[1,|#self.right|)
			toText(s1, x1);
			Assert::AreEqual(L"[<41,22>,<33,29>]", x1, true, L"s1's internal rep = [<41,22>,<33,29>]");

			// Validate ensures <x> = #self.right[0,1)
			Assert::AreEqual(-5., k, true, L"k = -5");
		} // UT11RemoveRightFront

		// -----------------------------------------------------------------------------------

		TEST_METHOD(UT12RemoveRightFront)
		{
			TextList s1;
			Text x1, y;

			Logger::WriteMessage(LR"(s1.removeRightFront(y);)");
			Logger::WriteMessage(LR"(   incoming: s1 = (<"aqua","blue","cyan">,<"gray">), y = "pink"")");
			Logger::WriteMessage(LR"(   outgoing: s1 = (<"aqua","blue","cyan">,<>), y = "gray"")");

			//setup test
			y = "aqua";
			s1.addRightFront(y);
			s1.advance();
			y = "blue";
			s1.addRightFront(y);
			s1.advance();
			y = "cyan";
			s1.addRightFront(y);
			s1.advance();
			y = "gray";
			s1.addRightFront(y);

			y = "pink";

			// Execute operation:  removeRightFront
			s1.removeRightFront(y);

			// Validate ensures self.left = #self.left  and self.right = #self.right[1,|#self.right|)
			toText(s1, x1);
			Assert::AreEqual(LR"([<"cyan","blue","aqua">,<>])", x1, true, LR"(Expected s1's internal rep = [<"cyan","blue","aqua">,<>])");

			// Validate ensures <y> = #self.right[0,1)
			Assert::AreEqual(LR"(gray)", y);
		} // UT12RemoveRightFront


// -----------------------------------------------------------------------------------
// Advance 
// -----------------------------------------------------------------------------------
//! updates self
//! requires: self.right /= <>
//! ensures: self.left * self.right = #self.left * #self.right  and
//!          |self.left| = |#self.left| + 1
// -----------------------------------------------------------------------------------
		TEST_METHOD(UT13Advance)
		{
			IntegerList s1;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"s1.advance();");
			Logger::WriteMessage(L"\tincoming: s1 = (<>,<22,41,-5,33,29>) ");
			Logger::WriteMessage(L"\toutgoing: s1 = (<22,41>,<-5,33,29>)");

			//setup test
			k = 29;
			s1.addRightFront(k);
			k = 33;
			s1.addRightFront(k);
			k = -5;
			s1.addRightFront(k);
			k = 41;
			s1.addRightFront(k);
			k = 22;
			s1.addRightFront(k);

			// Execute operation: advance
			s1.advance();
			s1.advance();

			// Validate ensures self.left * self.right = #self.left * #self.right  and
			//!          |self.left| = |#self.left| + 1
			toText(s1, x1);
			Assert::AreEqual(L"[<41,22>,<-5,33,29>]", x1, true, L"s1's internal rep = [<41,22>,<-5,33,29>]");
		} // UT13Advance

		TEST_METHOD(UT14Advance)
		{
			IntegerList s1;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"s1.advance();");
			Logger::WriteMessage(L"\tincoming: s1 = (<>,<22,41>) ");
			Logger::WriteMessage(L"\toutgoing: s1 = (<22,41>,<>)");

			//setup test
			k = 41;
			s1.addRightFront(k);
			k = 22;
			s1.addRightFront(k);

			// Execute operation: advance
			s1.advance();
			s1.advance();

			// Validate ensures self.left * self.right = #self.left * #self.right  and
			//!          |self.left| = |#self.left| + 1
			toText(s1, x1);
			Assert::AreEqual(L"[<41,22>,<>]", x1, true, L"s1's internal rep = [<41,22>,<>]");
		} // UT14Advance

		// -----------------------------------------------------------------------------------
		// moveToStart
		// -----------------------------------------------------------------------------------
		//! updates self
		//! ensures: self.left = <>  and  self.right = #self.left * #self.right
		// -----------------------------------------------------------------------------------
		TEST_METHOD(UT15MoveToStart)
		{
			IntegerList s1;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"s1.moveToStart();");
			Logger::WriteMessage(L"\tincoming: s1 = (<22,41>,<-5,33,29>) ");
			Logger::WriteMessage(L"\toutgoing: s1 = (<>,<22,41,-5,33,29>)");

			//setup test
			k = 29;
			s1.addRightFront(k);
			k = 33;
			s1.addRightFront(k);
			k = -5;
			s1.addRightFront(k);
			k = 41;
			s1.addRightFront(k);
			k = 22;
			s1.addRightFront(k);
			s1.advance();
			s1.advance();

			// Execute operation: moveToStart
			s1.moveToStart();

			// Validate ensures self.left = <>  and  self.right = #self.left * #self.right
			toText(s1, x1);
			Assert::AreEqual(L"[<>,<22,41,-5,33,29>]", x1, true, L"s1's internal rep = [<>,<22,41,-5,33,29>]");
		} // UT15MoveToStart

		// -----------------------------------------------------------------------------------

		TEST_METHOD(UT16MoveToStart)
		{
			IntegerList s1;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"s1.moveToStart();");
			Logger::WriteMessage(L"\tincoming: s1 = (<22,41,-5,43,39>,<>) ");
			Logger::WriteMessage(L"\toutgoing: s1 = (<>,<22,41,-5,33,29>)");

			//setup test
			k = 39;
			s1.addRightFront(k);
			k = 43;
			s1.addRightFront(k);
			k = -5;
			s1.addRightFront(k);
			k = 41;
			s1.addRightFront(k);
			k = 22;
			s1.addRightFront(k);
			s1.advance();
			s1.advance();
			s1.advance();
			s1.advance();
			s1.advance();

			// Execute operation: moveToStart
			s1.moveToStart();

			// Validate ensures self.left = <>  and  self.right = #self.left * #self.right
			toText(s1, x1);
			Assert::AreEqual(L"[<>,<22,41,-5,43,39>]", x1, true, L"s1's internal rep = [<>,<22,41,-5,43,39>]");
		} // UT16MoveToStart

		TEST_METHOD(UT17MoveToStart)
		{
			IntegerList s1;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"s1.moveToStart();");
			Logger::WriteMessage(L"\tincoming: s1 = (<>,<22,41>) ");
			Logger::WriteMessage(L"\toutgoing: s1 = (<>,<22,41>)");

			//setup test
			k = 41;
			s1.addRightFront(k);
			k = 22;
			s1.addRightFront(k);

			// Execute operation: moveToStart
			s1.moveToStart();

			// Validate ensures self.left = <>  and  self.right = #self.left * #self.right
			toText(s1, x1);
			Assert::AreEqual(L"[<>,<22,41>]", x1, true, L"s1's internal rep = [<>,<22,41>]");
		} // UT17MoveToStart

		// -----------------------------------------------------------------------------------
		// moveToFinish
		// -----------------------------------------------------------------------------------
		//! updates self
		//! ensures: self.right = <>  and  self.left = #self.left * #self.right
		// -----------------------------------------------------------------------------------

/* Optional for E1P3: moveToFinish, replaceRightFront */

		TEST_METHOD(UT18MoveToFinish)
		{
			IntegerList s1;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"s1.moveToFinish();");
			Logger::WriteMessage(L"\tincoming: s1 = (<22,41>,<-5,33,29>) ");
			Logger::WriteMessage(L"\toutgoing: s1 = (<22,41,-5,33,29>,<>)");

			//setup test
			k = 29;
			s1.addRightFront(k);
			k = 33;
			s1.addRightFront(k);
			k = -5;
			s1.addRightFront(k);
			k = 41;
			s1.addRightFront(k);
			k = 22;
			s1.addRightFront(k);
			s1.advance();
			s1.advance();

			// Execute operation: moveToFinish
			s1.moveToFinish();

			// Validate ensures self.right = <>  and  self.left = #self.left * #self.right
			toText(s1, x1);
			Assert::AreEqual(L"[<29,33,-5,41,22>,<>]", x1, true, L"s1's internal rep = [<29,33,-5,41,22>,<>]");
		} // UT18MoveToFinish

		// -----------------------------------------------------------------------------------
		// replaceRightFront
		// -----------------------------------------------------------------------------------
		//! updates self.right, x
		//! requires: self.right /= <>
		//! ensures: self.left = #self.left  and
		//!          <x> = #self.right[0,1)  and
		//!          self.right = <#x> * #self.right[1, |#self.right|)
		// -----------------------------------------------------------------------------------
		TEST_METHOD(UT19ReplaceRightFront)
		{
			TextList s1;
			Text x1, y;

			Logger::WriteMessage(LR"(s1.replaceRightFront(y);)");
			Logger::WriteMessage(LR"(   incoming: s1 = (<"aqua","blue">,<"cyan","gray">), y = "purple")");
			Logger::WriteMessage(LR"(   outgoing: s1 = (<"aqua","blue">,<"purple","gray">), y = "cyan")");

			//setup test
			y = "aqua";
			s1.addRightFront(y);
			s1.advance();
			y = "blue";
			s1.addRightFront(y);
			s1.advance();
			y = "gray";
			s1.addRightFront(y);
			y = "cyan";
			s1.addRightFront(y);

			y = "purple";

			// Execute operation: replaceRightFront
			s1.replaceRightFront(y);

			// Validate ensures: self.left = #self.left  and self.right = <#x> * #self.right[1, |#self.right|)
			toText(s1, x1);
			Assert::AreEqual(LR"([<"blue","aqua">,<"purple","gray">])", x1, true, LR"(Expected s1's internal rep = [<"blue","aqua">,<"purple","gray">])");

			// Validate ensures <y> = #self.right[0,1)
			Assert::AreEqual(LR"(cyan)", y);
		} // UT19ReplaceRightFront

// -----------------------------------------------------------------------------------
// rightFront
// -----------------------------------------------------------------------------------
//! restores self
//! requires: self.right /= <>
//! ensures: <rightFront> = self.right[0,1)
// -----------------------------------------------------------------------------------
		TEST_METHOD(UT20RightFront)
		{
			IntegerList s1;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"s1.rightFront();");
			Logger::WriteMessage(L"\tincoming: s1 = (<3,41>,<22>)");
			Logger::WriteMessage(L"\toutgoing: s1 = (<3,41>,<22>)");

			//setup test
			k = 22;
			s1.addRightFront(k);
			k = 41;
			s1.addRightFront(k);
			k = 3;
			s1.addRightFront(k);
			s1.advance();
			s1.advance();

			// Execute operation: replaceRightFront
			k = s1.rightFront();

			// Validate ensures: <rightFront> = self.right[0,1)
			Assert::AreEqual(22., k, true, L"k = 22");

			// Validate restores parameter mode: restores self
			toText(s1, x1);
			Assert::AreEqual(L"[<41,3>,<22>]", x1, true, L"s1's internal rep = [<41,3>,<22>]");
		} // UT20RightFront

		TEST_METHOD(UT21RightFront)
		{
			IntegerList s1;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"s1.rightFront();");
			Logger::WriteMessage(L"\tincoming: s1 = (<>,<3,41,22>)");
			Logger::WriteMessage(L"\toutgoing: s1 = (<>,<3,41,22>)");

			//setup test
			k = 22;
			s1.addRightFront(k);
			k = 41;
			s1.addRightFront(k);
			k = 3;
			s1.addRightFront(k);

			// Execute operation: replaceRightFront
			k = s1.rightFront();

			// Validate ensures: <rightFront> = self.right[0,1)
			Assert::AreEqual(3., k, true, L"k = 3");

			// Validate restores parameter mode: restores self
			toText(s1, x1);
			Assert::AreEqual(L"[<>,<3,41,22>]", x1, true, L"s1's internal rep = [<>,<3,41,22>]");
		} // UT21RightFront

		// -----------------------------------------------------------------------------------
		// swapRights
		// -----------------------------------------------------------------------------------
		//! updates self.right, otherS.right
		//! ensures: self.left = #self.left  and  otherS.left = #otherS.left  and
		//!          otherS.right = #self.right  and  self.right = #otherS.right
		// -----------------------------------------------------------------------------------
		TEST_METHOD(UT22SwapRights)
		{
			IntegerList s1, s2;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"s1.swapRights(s2);");
			Logger::WriteMessage(L"\tincoming: s1 = (<3,41>,<22>) and s2 = (<>,<-5,33,29>)");
			Logger::WriteMessage(L"\toutgoing: s1 = (<3,41>,<-5,33,29>) and s2 = (<>,<22>)");

			//setup test
			k = 22;
			s1.addRightFront(k);
			k = 41;
			s1.addRightFront(k);
			k = 3;
			s1.addRightFront(k);

			s1.advance();
			s1.advance();

			k = 29;
			s2.addRightFront(k);
			k = 33;
			s2.addRightFront(k);
			k = -5;
			s2.addRightFront(k);

			// Execute operation: swapRights
			s1.swapRights(s2);

			// Validate ensures: self.left = #self.left  and  self.right = #otherS.right
			toText(s1, x1);
			Assert::AreEqual(L"[<41,3>,<-5,33,29>]", x1, true, L"s1's internal rep = [<41,3>,<-5,33,29>]");

			// Validate ensures:   otherS.left = #otherS.left  and otherS.right = #self.right  
			toText(s2, x1);
			Assert::AreEqual(L"[<>,<22>]", x1, true, L"s2's internal rep = [<>,<22>]");
		} // UT22SwapRights

				// -----------------------------------------------------------------------------------

		TEST_METHOD(UT23SwapRights)
		{
			IntegerList s1, s2;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"s1.swapRights(s2);");
			Logger::WriteMessage(L"\tincoming: s1 = (<3,41,22>,<>) and s2 = (<>,<-5,33,29>)");
			Logger::WriteMessage(L"\toutgoing: s1 = (<3,41,22>,<-5,33,29>) and s2 = (<>,<>)");

			//setup test
			k = 22;
			s1.addRightFront(k);
			k = 41;
			s1.addRightFront(k);
			k = 3;
			s1.addRightFront(k);

			s1.advance();
			s1.advance();
			s1.advance();

			k = 29;
			s2.addRightFront(k);
			k = 33;
			s2.addRightFront(k);
			k = -5;
			s2.addRightFront(k);

			// Execute operation: swapRights
			s1.swapRights(s2);

			// Validate ensures: self.left = #self.left  and  self.right = #otherS.right
			toText(s1, x1);
			Assert::AreEqual(L"[<22,41,3>,<-5,33,29>]", x1, true, L"s1's internal rep = [<22,41,3>,<-5,33,29>]");

			// Validate ensures:   otherS.left = #otherS.left  and otherS.right = #self.right  
			toText(s2, x1);
			Assert::AreEqual(L"[<>,<>]", x1, true, L"s2's internal rep = [<>,<>]");
		} // UT23SwapRights

		// -----------------------------------------------------------------------------------

		TEST_METHOD(UT24SwapRights)
		{
			IntegerList s1, s2;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"s1.swapRights(s2);");
			Logger::WriteMessage(L"\tincoming: s1 = (<>,<>) and s2 = (<>,<>)");
			Logger::WriteMessage(L"\toutgoing: s1 = (<>,<>) and s2 = (<>,<>)");

			// Execute operation: swapRights
			s1.swapRights(s2);

			// Validate ensures: self.left = #self.left  and  self.right = #otherS.right
			toText(s1, x1);
			Assert::AreEqual(L"[<>,<>]", x1, true, L"s1's internal rep = [<>,<>]");

			// Validate ensures:   otherS.left = #otherS.left  and otherS.right = #self.right  
			toText(s2, x1);
			Assert::AreEqual(L"[<>,<>]", x1, true, L"s2's internal rep = [<>,<>]");
		} // UT24SwapRights


		// -----------------------------------------------------------------------------------

		TEST_METHOD(UT25SwapRights)
		{
			IntegerList s1, s2;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"s1.swapRights(s2);");
			Logger::WriteMessage(L"\tincoming: s1 = (<>,<3,41,22>) and s2 = (<-5,33,29>,<>)");
			Logger::WriteMessage(L"\toutgoing: s1 = (<>,<>) and s2 = (<-5,33,29>,<3,41,22>)");

			//setup test
			k = 22;
			s1.addRightFront(k);
			k = 41;
			s1.addRightFront(k);
			k = 3;
			s1.addRightFront(k);

			k = 29;
			s2.addRightFront(k);
			k = 33;
			s2.addRightFront(k);
			k = -5;
			s2.addRightFront(k);
			s2.advance();
			s2.advance();
			s2.advance();

			// Execute operation: swapRights
			s1.swapRights(s2);

			// Validate ensures: self.left = #self.left  and  self.right = #otherS.right
			toText(s1, x1);
			Assert::AreEqual(L"[<>,<>]", x1, true, L"s1's internal rep = [<>,<>]");

			// Validate ensures:   otherS.left = #otherS.left  and otherS.right = #self.right  
			toText(s2, x1);
			Assert::AreEqual(L"[<29,33,-5>,<3,41,22>]", x1, true, L"s1's internal rep = [<29,33,-5>,<3,41,22>]");
		} // UT25SwapRights

/* Optional for E1P3: leftLength, rightLength */

		// -----------------------------------------------------------------------------------
		// leftLength
		// -----------------------------------------------------------------------------------
		//! restores self
		//! ensures: leftLength = |self.left|
		// -----------------------------------------------------------------------------------
		TEST_METHOD(UT26LeftLength)
		{
			IntegerList s1, s2;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"s1.leftLength();");
			Logger::WriteMessage(L"\tincoming: s1 = (<22,41>,<>)");
			Logger::WriteMessage(L"\toutgoing: s1 = (<22,41>,<>)");

			//setup test
			k = 41;
			s1.addRightFront(k);
			k = 22;
			s1.addRightFront(k);
			s1.advance();
			s1.advance();

			// Validate ensures: leftLength = |self.left|
			Assert::AreEqual(2., s1.leftLength(), true, L"s1.leftLength() = 2");

			// Validate restores parameter mode: restores self
			toText(s1, x1);
			Assert::AreEqual(L"[<41,22>,<>]", x1, true, L"s1's internal rep = [<41,22>,<>]");
		} // UT26LeftLength

		// -----------------------------------------------------------------------------------
		// rightLength
		// -----------------------------------------------------------------------------------
		//! restores self
		//! ensures: rightLength = |self.right|
		// -----------------------------------------------------------------------------------

		TEST_METHOD(UT27RightLength)
		{
			IntegerList s1, s2;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"s1.rightLength();");
			Logger::WriteMessage(L"\tincoming: s1 = (<22>,<41,-5,33>)");
			Logger::WriteMessage(L"\toutgoing: s1 = (<22>,<41,-5,33>)");

			//setup test
			k = 33;
			s1.addRightFront(k);
			k = -5;
			s1.addRightFront(k);
			k = 41;
			s1.addRightFront(k);
			k = 22;
			s1.addRightFront(k);
			s1.advance();

			// Validate ensures: leftLength = |self.left|
			Assert::AreEqual(3., s1.rightLength(), true, L"s1.rightLength() = 3");

			// Validate restores parameter mode: restores self
			toText(s1, x1);
			Assert::AreEqual(L"[<22>,<41,-5,33>]", x1, true, L"s1's internal rep = [<22>,<41,-5,33>]");
		} // UT27RightLength

	};
}
