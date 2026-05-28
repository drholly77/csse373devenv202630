#include "pch.h"
#include "CppUnitTest.h"
#include "ListInstances.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace L5R
{

	TEST_CLASS(L5R)
	{
	public:

		TEST_METHOD_INITIALIZE(Setup)
		{
			// Test Explorer will call this initialization method before each test case is executed
			// 
			// Each test case (below) expects nodeCount to be 0 at the start of the test
			// 
			// If any test case fails and leaves nodeCount in a state where it is non-zero
			// then when the next test case starts up, the next test case will also fail 
			// because it expects nodeCount to be 0 at the start of the test case
			// 
			// This code (below) resets nodeCount to 0 at the start of each test case

			IntegerList::nodeCount = 0;
		}

		//********************************************
		// Unit tests for Release mode only
		//********************************************


		// -----------------------------------------------------------------------------------
		// List0()
		// -----------------------------------------------------------------------------------
		//! replaces self
		//! ensures: self = <>
		// -----------------------------------------------------------------------------------

		TEST_METHOD(UT01Constructor)
		{
			IntegerList s1;
			Text x1;

			Logger::WriteMessage(L"List0();");
			Logger::WriteMessage(L"\toutgoing: s1 = (<>,<>)");

			// Verify ensures: self = (<>,<>)
			toText(s1, x1);
			Assert::AreEqual(L"(<>,<>)", x1, true, L"s1 = (<>,<>)");
			// Inspect for incorrect number of nodes remaining
			Assert::AreEqual(0, (int)IntegerList::nodeCount, L"nodeCount = 0");
		}

		// -----------------------------------------------------------------------------------
		// clear
		// -----------------------------------------------------------------------------------
		//! clears self
		// -----------------------------------------------------------------------------------
		TEST_METHOD(UT02Clear)
		{
			IntegerList s1;
			Text x1;


			Logger::WriteMessage(L"s1.clear();");
			Logger::WriteMessage(L"\tincoming: s1 = (<>,<>)");
			Logger::WriteMessage(L"\toutgoing: s1 = (<>,<>)");

			// Execute operation: clear
			s1.clear();

			// Verify clears parameter mode: clears self
			toText(s1, x1);
			Assert::AreEqual(L"(<>,<>)", x1, true, L"s1 = (<>,<>)");
			// Inspect for incorrect number of nodes remaining
			Assert::AreEqual(0, (int)IntegerList::nodeCount, L"nodeCount = 0");
		}

		TEST_METHOD(UT03Clear)
		{
			IntegerList s1;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"s1.clear();");
			Logger::WriteMessage(L"\tincoming: s1 = (<>,<33>)");
			Logger::WriteMessage(L"\toutgoing: s1 = (<>,<>)");

			// Test set up
			k = 33;
			s1.addRightFront(k);

			// Execute operation: clear
			s1.clear();

			// Verify clears parameter mode: clears self
			toText(s1, x1);
			Assert::AreEqual(L"(<>,<>)", x1, true, L"s1 = (<>,<>)");
			// Inspect for incorrect number of nodes remaining
			Assert::AreEqual(0, (int)IntegerList::nodeCount, L"nodeCount = 0");
		}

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

			Logger::WriteMessage(L" s1.transferFrom(s2);");
			Logger::WriteMessage(L"\tincoming: s1 = (<>,<>) and s2 = (<>,<44>)");
			Logger::WriteMessage(L"\toutgoing:  s1 = (<>,<44>) and s2 = (<>,<>)");

			// Test set up
			k = 44;
			s2.addRightFront(k);

			// Execute operation: transferFrom
			s1.transferFrom(s2);

			// Verify ensures: self = #source
			toText(s1, x1);
			Assert::AreEqual(L"(<>,<44>)", x1, true, L"s1 = (<>,<44>)");

			//Verify parameter mode clears: clears source
			toText(s2, x2);
			Assert::AreEqual(L"(<>,<>)", x2, true, L"s2 = (<>,<>)");
			// Inspect for incorrect number of nodes remaining
			Assert::AreEqual(1, (int)IntegerList::nodeCount, L"nodeCount = 1");
		}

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
			Logger::WriteMessage(L"\tincoming: s1 = (<>,<>) and s2 = (<>,<17>)");
			Logger::WriteMessage(L"\toutgoing: s1 = (<>,<17>) and s2 = (<>,<17>)");

			// Test set up
			k = 17;
			s2.addRightFront(k);

			// Execute operation:  operator =
			s1 = s2;

			// Verify ensures self = rhs
			toText(s1, x1);
			Assert::AreEqual(L"(<>,<17>)", x1, true, L"s1 = (<>,<17>)");
			// Verify restores parameter mode: restores rhs
			toText(s2, x1);
			Assert::AreEqual(L"(<>,<17>)", x1, true, L"s2 = (<>,<17>)");
			// Inspect for incorrect number of nodes remaining
			Assert::AreEqual(2, (int)IntegerList::nodeCount, L"nodeCount = 2");
		}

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
			Logger::WriteMessage(L"\tincoming: s1 = (<>,<21>), k = 35");
			Logger::WriteMessage(L"\toutgoing: s1 = (<>,<35,21>), k = 0");

			// Test set up
			k = 21;
			s1.addRightFront(k);
			k = 35;

			// Execute operation:  addRightFront
			s1.addRightFront(k);

			// Verify ensures self.left = #self.left and  self.right = <#x> * #self.right
			toText(s1, x1);
			Assert::AreEqual(L"(<>,<35,21>)", x1, true, L"s1 = (<>,<35,21>)");

			// Verify clears parameter mode: clears x
			Assert::AreEqual(0, (int)k);
			// Inspect for incorrect number of nodes remaining
			Assert::AreEqual(2, (int)IntegerList::nodeCount, L"nodeCount = 2");
		}


		// -----------------------------------------------------------------------------------

		TEST_METHOD(UT16AddRightFront)
		{
			IntegerList s1;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"s1.addRightFront(k);");
			Logger::WriteMessage(L"\tincoming: s1 = (<21>,<>), k = 35");
			Logger::WriteMessage(L"\toutgoing: s1 = (<21>,<35>), k = 0");

			// Test set up
			k = 21;
			s1.addRightFront(k);
			k = 35;
			s1.advance();

			// Execute operation:  addRightFront
			s1.addRightFront(k);

			// Verify ensures self.left = #self.left and  self.right = <#x> * #self.right
			toText(s1, x1);
			Assert::AreEqual(L"(<21>,<35>)", x1, true, L"s1 = (<21>,<35>)");

			// Verify clears parameter mode: clears x
			Assert::AreEqual(0, (int)k);
			// Inspect for incorrect number of nodes remaining
			Assert::AreEqual(2, (int)IntegerList::nodeCount, L"nodeCount = 2");
		}

		// -----------------------------------------------------------------------------------
		// RemoveRightFront (T& x)
		// -----------------------------------------------------------------------------------
		//! updates self.right
		//! replaces x
		//! requires: self.right /= <>
		//! ensures: self.left = #self.left  and
		//!          <x> is prefix of #self.right  and 
		//!          self.right = #self.right[1,|#self.right|)
		// -----------------------------------------------------------------------------------
		TEST_METHOD(UT07RemoveRightFront)
		{
			IntegerList s1;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"s1.removeRightFront(k);");
			Logger::WriteMessage(L"\tincoming: s1 = (<>,<11,33,55,77,99>), k = 0");
			Logger::WriteMessage(L"\toutgoing: s1 = (<>,<33,55,77,99>), k = 11");

			//setup test
			k = 99;
			s1.addRightFront(k);
			k = 77;
			s1.addRightFront(k);
			k = 55;
			s1.addRightFront(k);
			k = 33;
			s1.addRightFront(k);
			k = 11;
			s1.addRightFront(k);

			// Execute operation:  removeRightFront
			s1.removeRightFront(k);

			// Verify ensures self.left = #self.left  and self.right = #self.right[1,|#self.right|)
			toText(s1, x1);
			Assert::AreEqual(L"(<>,<33,55,77,99>)", x1, true, L"s1 = (<>,<33,55,77,99>)");

			// Verify ensures <x> is prefix of #self.right
			Assert::AreEqual(11, (int)k);
			// Inspect for incorrect number of nodes remaining
			Assert::AreEqual(4, (int)IntegerList::nodeCount, L"nodeCount = 4");
		}

		// -----------------------------------------------------------------------------------
		// Advance 
		// -----------------------------------------------------------------------------------
		//! updates self
		//! requires: self.right /= <>
		//! ensures: self.left * self.right = #self.left * #self.right  and
		//!          |self.left| = |#self.left| + 1
		// -----------------------------------------------------------------------------------
		TEST_METHOD(UT08Advance)
		{
			IntegerList s1;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"s1.advance();");
			Logger::WriteMessage(L"\tincoming: s1 = (<>,<11,33,55,77,99>)");
			Logger::WriteMessage(L"\toutgoing: s1 = (<11,33>,<55,77,99>)");

			//setup test
			k = 99;
			s1.addRightFront(k);
			k = 77;
			s1.addRightFront(k);
			k = 55;
			s1.addRightFront(k);
			k = 33;
			s1.addRightFront(k);
			k = 11;
			s1.addRightFront(k);

			// Execute operation: advance
			s1.advance();
			s1.advance();

			// Verify ensures self.left * self.right = #self.left * #self.right  and
			//!          |self.left| = |#self.left| + 1
			toText(s1, x1);
			Assert::AreEqual(L"(<11,33>,<55,77,99>)", x1, true, L"s1 = (<11,33>,<55,77,99>)");
			// Inspect for incorrect number of nodes remaining
			Assert::AreEqual(5, (int)IntegerList::nodeCount, L"nodeCount = 5");
		}

		// -----------------------------------------------------------------------------------
		// moveToStart
		// -----------------------------------------------------------------------------------
		//! updates self
		//! ensures: self.left = <>  and  self.right = #self.left * #self.right
		// -----------------------------------------------------------------------------------
		TEST_METHOD(UT09MoveToStart)
		{
			IntegerList s1;
			Text x1, x3;
			Integer k;

			Logger::WriteMessage(L"s1.moveToStart();");
			Logger::WriteMessage(L"\tincoming: s1 = (<11,33>,<55,77,99>)");
			Logger::WriteMessage(L"\toutgoing: s1 = (<>,<11,33,55,77,99>)");

			//setup test
			k = 99;
			s1.addRightFront(k);
			k = 77;
			s1.addRightFront(k);
			k = 55;
			s1.addRightFront(k);
			k = 33;
			s1.addRightFront(k);
			k = 11;
			s1.addRightFront(k);
			s1.advance();
			s1.advance();

			// Execute operation: moveToStart
			s1.moveToStart();

			// Verify ensures self.left = <>  and  self.right = #self.left * #self.right
			toText(s1, x1);
			Assert::AreEqual(L"(<>,<11,33,55,77,99>)", x1, true, L"s1 = (<>,<11,33,55,77,99>)");
			// Inspect for incorrect number of nodes remaining
			Assert::AreEqual(5, (int)IntegerList::nodeCount, L"nodeCount = 5");
		}


		// -----------------------------------------------------------------------------------
		// moveToFinish
		// -----------------------------------------------------------------------------------
		//! updates self
		//! ensures: self.right = <>  and  self.left = #self.left * #self.right
		// -----------------------------------------------------------------------------------
		TEST_METHOD(UT10MoveToFinish)
		{
			IntegerList s1;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"s1.moveToFinish();");
			Logger::WriteMessage(L"\tincoming: s1 = (<>,<11,33,55,77,99>)");
			Logger::WriteMessage(L"\toutgoing: s1 = (<11,33,55,77,99>,<>)");

			//setup test
			k = 99;
			s1.addRightFront(k);
			k = 77;
			s1.addRightFront(k);
			k = 55;
			s1.addRightFront(k);
			k = 33;
			s1.addRightFront(k);
			k = 11;
			s1.addRightFront(k);

			// Execute operation: moveToFinish
			s1.moveToFinish();

			// Verify ensures self.right = <>  and  self.left = #self.left * #self.right
			toText(s1, x1);
			Assert::AreEqual(L"(<11,33,55,77,99>,<>)", x1, true, L"s1 = (<11,33,55,77,99>,<>))");
			// Inspect for incorrect number of nodes remaining
			Assert::AreEqual(5, (int)IntegerList::nodeCount, L"nodeCount = 5");
		}



		// -----------------------------------------------------------------------------------
		// replaceRightFront
		// -----------------------------------------------------------------------------------
		//! updates self.right, x
		//! requires: self.right /= <>
		//! ensures: self.left = #self.left  and
		//!          <x> is prefix of #self.right  and
		//!          self.right = <#x> * #self.right[1, |#self.right|)
		// -----------------------------------------------------------------------------------
		TEST_METHOD(UT11ReplaceRightFront)
		{
			IntegerList s1;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"s1.replaceRightFront(k);");
			Logger::WriteMessage(L"\tincoming: s1 = (<11,33>,<55,77,99>), k = 200");
			Logger::WriteMessage(L"\toutgoing: s1 = (<11,33>,<200,77,99>),k = 55");

			//setup test
			k = 99;
			s1.addRightFront(k);
			k = 77;
			s1.addRightFront(k);
			k = 55;
			s1.addRightFront(k);
			k = 33;
			s1.addRightFront(k);
			k = 11;
			s1.addRightFront(k);
			s1.advance();
			s1.advance();
			k = 200;

			// Execute operation: replaceRightFront
			s1.replaceRightFront(k);

			// Verify ensures: self.left = #self.left  and self.right = <#x> * #self.right[1, |#self.right|)
			toText(s1, x1);
			Assert::AreEqual(L"(<11,33>,<200,77,99>)", x1, true, L"s1 = (<11,33>,<200,77,99>))");

			// Verify ensures: <x> is prefix of #self.right
			Assert::AreEqual(55, (int)k);
			// Inspect for incorrect number of nodes remaining
			Assert::AreEqual(5, (int)IntegerList::nodeCount, L"nodeCount = 5");
		}

		// -----------------------------------------------------------------------------------
		// rightFront
		// -----------------------------------------------------------------------------------
		//! restores self
		//! requires: self.right /= <>
		//! ensures: <rightFront> is prefix of self.right
		// -----------------------------------------------------------------------------------
		TEST_METHOD(UT12RightFront)
		{
			IntegerList s1;
			Text x1;
			Integer k;

			Logger::WriteMessage(L" s1.rightFront();");
			Logger::WriteMessage(L"\tincoming: s1 = (<3,7>,<11>)");
			Logger::WriteMessage(L"\toutgoing: s1 = (<3,7>,<11>)");

			//setup test
			k = 11;
			s1.addRightFront(k);
			k = 7;
			s1.addRightFront(k);
			k = 3;
			s1.addRightFront(k);
			s1.advance();
			s1.advance();

			// Execute operation: replaceRightFront
			k = s1.rightFront();

			// Verify ensures: <rightFront> is prefix of self.right
			Assert::AreEqual(11, (int)k);

			// Verify restores parameter mode: restores self
			toText(s1, x1);
			Assert::AreEqual(L"(<3,7>,<11>)", x1, true, L"s1 = (<3,7>,<11>))");
			// Inspect for incorrect number of nodes remaining
			Assert::AreEqual(3, (int)IntegerList::nodeCount, L"nodeCount = 3");
		}

		// -----------------------------------------------------------------------------------
		// swapRights
		// -----------------------------------------------------------------------------------
		//! updates self.right, otherS.right
		//! ensures: self.left = #self.left  and  otherS.left = #otherS.left  and
		//!          otherS.right = #self.right  and  self.right = #otherS.right
		// -----------------------------------------------------------------------------------
		TEST_METHOD(UT13SwapRights)
		{
			IntegerList s1, s2;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"s1.swapRights(s2);");
			Logger::WriteMessage(L"\tincoming: s1 = (<3,7>,<11>) and s2 = (<>,<55,77,99>)");
			Logger::WriteMessage(L"\toutgoing: s1 = (<3,7>,<55,77,99>) and s2 = (<>,<11>)");

			//setup test
			k = 11;
			s1.addRightFront(k);
			k = 7;
			s1.addRightFront(k);
			k = 3;
			s1.addRightFront(k);

			s1.advance();
			s1.advance();

			k = 99;
			s2.addRightFront(k);
			k = 77;
			s2.addRightFront(k);
			k = 55;
			s2.addRightFront(k);

			// Execute operation: swapRights
			s1.swapRights(s2);

			// Verify ensures: self.left = #self.left  and  self.right = #otherS.right
			toText(s1, x1);
			Assert::AreEqual(x1, L"(<3,7>,<55,77,99>)", true, L"s1 = (<3,7>,<55,77,99>))");

			// Verify ensures:   otherS.left = #otherS.left  and otherS.right = #self.right  
			toText(s2, x1);
			Assert::AreEqual(L"(<>,<11>)", x1, true, L"s2 = (<>,<11>))");
			// Inspect for incorrect number of nodes remaining
			Assert::AreEqual(6, (int)IntegerList::nodeCount, L"nodeCount = 6");
		}

		TEST_METHOD(UT19SwapRights)
		{
			IntegerList s1, s2;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"s1.swapRights(s2);");
			Logger::WriteMessage(L"\tincoming: s1 = (<3,7,11>,<>) and s2 = (<>,<55,77,99>)");
			Logger::WriteMessage(L"\toutgoing: s1 = (<3,7,11>,<55,77,99>) and s2 = (<>,<>)");

			//setup test
			k = 11;
			s1.addRightFront(k);
			k = 7;
			s1.addRightFront(k);
			k = 3;
			s1.addRightFront(k);

			s1.advance();
			s1.advance();
			s1.advance();

			k = 99;
			s2.addRightFront(k);
			k = 77;
			s2.addRightFront(k);
			k = 55;
			s2.addRightFront(k);

			// Execute operation: swapRights
			s1.swapRights(s2);

			// Verify ensures: self.left = #self.left  and  self.right = #otherS.right
			toText(s1, x1);
			Assert::AreEqual(x1, L"(<3,7,11>,<55,77,99>)", true, L"s1 = (<3,7,11>,<55,77,99>))");

			// Verify ensures:   otherS.left = #otherS.left  and otherS.right = #self.right  
			toText(s2, x1);
			Assert::AreEqual(L"(<>,<>)", x1, true, L"s2 = (<>,<>))");
			// Inspect for incorrect number of nodes remaining
			Assert::AreEqual(6, (int)IntegerList::nodeCount, L"nodeCount = 6");
		}

		// -----------------------------------------------------------------------------------
		// leftLength
		// -----------------------------------------------------------------------------------
		//! restores self
		//! ensures: leftLength = |self.left|
		// -----------------------------------------------------------------------------------
		TEST_METHOD(UT14LeftLength)
		{
			IntegerList s1, s2;
			Text x1;
			Integer k;

			Logger::WriteMessage(L" s1.leftLength();");
			Logger::WriteMessage(L"\tincoming: s1 = (<11,33>,<>)");
			Logger::WriteMessage(L"\toutgoing: s1 = (<11,33>,<>)");

			//setup test
			k = 33;
			s1.addRightFront(k);
			k = 11;
			s1.addRightFront(k);
			s1.advance();
			s1.advance();

			// Verify ensures: leftLength = |self.left|
			Assert::AreEqual(2, (int)s1.leftLength());

			// Verify restores parameter mode: restores self
			toText(s1, x1);
			Assert::AreEqual(L"(<11,33>,<>)", x1, true, L"s1 = (<11,33>,<>))");
			// Inspect for incorrect number of nodes remaining
			Assert::AreEqual(2, (int)IntegerList::nodeCount, L"nodeCount = 2");
		}



		// -----------------------------------------------------------------------------------
		// rightLength
		// -----------------------------------------------------------------------------------
		//! restores self
		//! ensures: rightLength = |self.right|
		// -----------------------------------------------------------------------------------

		TEST_METHOD(UT15RightLength)
		{
			IntegerList s1, s2;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"s1.rightLength();");
			Logger::WriteMessage(L"\tincoming: s1 = (<11>,<33,55,77>)");
			Logger::WriteMessage(L"\toutgoing: s1 = (<11>,<33,55,77>)");

			//setup test
			k = 77;
			s1.addRightFront(k);
			k = 55;
			s1.addRightFront(k);
			k = 33;
			s1.addRightFront(k);
			k = 11;
			s1.addRightFront(k);
			s1.advance();

			// Verify ensures: leftLength = |self.left|
			Assert::AreEqual(3, (int)s1.rightLength());

			// Verify restores parameter mode: restores self
			toText(s1, x1);
			Assert::AreEqual(L"(<11>,<33,55,77>)", x1, true, L"s1 = (<11>,<33,55,77>))");
			// Inspect for incorrect number of nodes remaining
			Assert::AreEqual(4, (int)IntegerList::nodeCount, L"nodeCount = 4");
		}

		// -----------------------------------------------------------------------------------
		// ***** Two additional addRightFront tests *****
		// -----------------------------------------------------------------------------------
		// AddRightFront (T& x)
		// -----------------------------------------------------------------------------------
		//! updates self.right
		//! clears x
		//! ensures: self.left = #self.left  and  self.right = <#x> * #self.right
		// -----------------------------------------------------------------------------------
		TEST_METHOD(UT17AddRightFront)
		{
			IntegerList s1;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"s1.addRightFront(k);");
			Logger::WriteMessage(L"\tincoming: s1 = (<13,17,19>,<29>), k = 23");
			Logger::WriteMessage(L"\toutgoing: s1 = (<13,17,19>,<23,29>), k = 0");

			// Test set up
			k = 29;
			s1.addRightFront(k);
			k = 19;
			s1.addRightFront(k);
			k = 17;
			s1.addRightFront(k);
			k = 13;
			s1.addRightFront(k);
			s1.advance();
			s1.advance();
			s1.advance();
			k = 23;

			// Execute operation:  addRightFront
			s1.addRightFront(k);

			// Verify ensures self.left = #self.left and  self.right = <#x> * #self.right
			toText(s1, x1);
			Assert::AreEqual(L"(<13,17,19>,<23,29>)", x1, true, L"s1 = (<13,17,19>,<23,29>)");

			// Verify clears parameter mode: clears x
			Assert::AreEqual(0, (int)k);
			// Inspect for incorrect number of nodes remaining
			Assert::AreEqual(5, (int)IntegerList::nodeCount, L"nodeCount = 5");
		}

		// -----------------------------------------------------------------------------------

		TEST_METHOD(UT18AddRightFront)
		{
			IntegerList s1;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"s1.addRightFront(k);");
			Logger::WriteMessage(L"\tincoming: s1 = (<13,17,19,23>,<>), k = 29");
			Logger::WriteMessage(L"\toutgoing: s1 = (<13,17,19,23>,<29>), k = 0");

			// Test set up
			k = 23;
			s1.addRightFront(k);
			k = 19;
			s1.addRightFront(k);
			k = 17;
			s1.addRightFront(k);
			k = 13;
			s1.addRightFront(k);
			s1.advance();
			s1.advance();
			s1.advance();
			s1.advance();
			k = 29;

			// Execute operation:  addRightFront
			s1.addRightFront(k);

			// Verify ensures self.left = #self.left and  self.right = <#x> * #self.right
			toText(s1, x1);
			Assert::AreEqual(L"(<13,17,19,23>,<29>)", x1, true, L"s1 = (<13,17,19,23>,<29>)");

			// Verify clears parameter mode: clears x
			Assert::AreEqual(0, (int)k);
			// Inspect for incorrect number of nodes remaining
			Assert::AreEqual(5, (int)IntegerList::nodeCount, L"nodeCount = 5");
		}


		TEST_METHOD(UT19AddRightFront)
		{
			TextList s1;
			Text x1, y;

			Logger::WriteMessage(LR"(s1.addRightFront(y);)");
			Logger::WriteMessage(LR"(   incoming: s1 = (<"orange","blue">,<>), y = "yellow")");
			Logger::WriteMessage(LR"(   outgoing: s1 = (<"orange","blue">,<"yellow">), y = "")");

			// Test set up
			y = "orange";
			s1.addRightFront(y);
			s1.advance();
			y = "blue";
			s1.addRightFront(y);
			s1.advance();
			y = "yellow";

			// Execute operation:  addRightFront
			s1.addRightFront(y);

			// Verify ensures self.left = #self.left and  self.right = <#x> * #self.right
			toText(s1, x1);
			Assert::AreEqual(LR"((<"orange","blue">,<"yellow">))", x1, true, LR"(s1 = (<"orange","blue">,<"yellow">))");

			// Verify clears parameter mode: clears y
			Assert::AreEqual(LR"()", y);
			// Inspect for incorrect number of nodes remaining
			Assert::AreEqual(3, (int)TextList::nodeCount, L"nodeCount = 3");
		}
	};
}
