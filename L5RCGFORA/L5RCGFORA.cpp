#include "pch.h"
#include "CppUnitTest.h"
#include "ListInstances.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace L5RCGFORA
{
	TEST_CLASS(L5RCGFORA)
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
		// List2()
		// -----------------------------------------------------------------------------------
		//! replaces self
		//! ensures: self = <>
		// -----------------------------------------------------------------------------------

		TEST_METHOD(UT01ConstructorV1)
		{
			IntegerList s1;
			Text x1;

			Logger::WriteMessage(L"List2();");
			Logger::WriteMessage(L"\toutgoing: s1 = (<>,<>)");

			// Validate ensures: self = (<>,<>)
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
		TEST_METHOD(UT02ClearV1)
		{
			IntegerList s1;
			Text x1;


			Logger::WriteMessage(L"s1.clear();");
			Logger::WriteMessage(L"\tincoming: s1 = (<>,<>)");
			Logger::WriteMessage(L"\toutgoing: s1 = (<>,<>)");

			// Execute operation: clear
			s1.clear();

			// Validate clears parameter mode: clears self
			toText(s1, x1);
			Assert::AreEqual(L"(<>,<>)", x1, true, L"s1 = (<>,<>)");
			// Inspect for incorrect number of nodes remaining
			Assert::AreEqual(0, (int)IntegerList::nodeCount, L"nodeCount = 0");
		}

		TEST_METHOD(UT03ClearV2)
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

			// Validate clears parameter mode: clears self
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

		TEST_METHOD(UT04TransferFromV1)
		{
			IntegerList s1;
			IntegerList s2;
			Text x1, x2;

			Logger::WriteMessage(L"s1.transferFrom(s2);");
			Logger::WriteMessage(L"\tincoming: s1 = (<>,<>) and s2 = (<>,<>)");
			Logger::WriteMessage(L"\toutgoing:  s1 = (<>,<>) and s2 = (<>,<>)");

			// Test set up

			// Execute operation: transferFrom
			s1.transferFrom(s2);

			// Validate ensures: self = #source
			toText(s1, x1);
			Assert::AreEqual(L"(<>,<>)", x1, true, L"s1 = (<>,<>)");

			//Verify parameter mode clears: clears source
			toText(s2, x2);
			Assert::AreEqual(L"(<>,<>)", x2, true, L"s2 = (<>,<>)");
			// Inspect for incorrect number of nodes remaining
			Assert::AreEqual(0, (int)IntegerList::nodeCount, L"nodeCount = 0");
		}

		TEST_METHOD(UT04TransferFromV2)
		{
			IntegerList s1;
			IntegerList s2;
			Text x1, x2;
			Integer k;

			Logger::WriteMessage(L"s1.transferFrom(s2);");
			Logger::WriteMessage(L"\tincoming: s1 = (<>,<>) and s2 = (<>,<44>)");
			Logger::WriteMessage(L"\toutgoing:  s1 = (<>,<44>) and s2 = (<>,<>)");

			// Test set up
			k = 44;
			s2.addRightFront(k);

			// Execute operation: transferFrom
			s1.transferFrom(s2);

			// Validate ensures: self = #source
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
		TEST_METHOD(UT05AssignmentV1)
		{
			IntegerList s1;
			IntegerList s2;
			Text x1;

			Logger::WriteMessage(L"s1 = s2;");
			Logger::WriteMessage(L"\tincoming: s1 = (<>,<>) and s2 = (<>,<>)");
			Logger::WriteMessage(L"\toutgoing: s1 = (<>,<>) and s2 = (<>,<>)");

			// Test set up

			// Execute operation:  operator =
			s1 = s2;

			// Validate ensures self = rhs
			toText(s1, x1);
			Assert::AreEqual(L"(<>,<>)", x1, true, L"s1 = (<>,<>)");
			// Validate restores parameter mode: restores rhs
			toText(s2, x1);
			Assert::AreEqual(L"(<>,<>)", x1, true, L"s2 = (<>,<>)");
			// Inspect for incorrect number of nodes remaining
			Assert::AreEqual(0, (int)IntegerList::nodeCount, L"nodeCount = 0");
		}

		TEST_METHOD(UT05AssignmentV2)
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

			// Validate ensures self = rhs
			toText(s1, x1);
			Assert::AreEqual(L"(<>,<17>)", x1, true, L"s1 = (<>,<17>)");
			// Validate restores parameter mode: restores rhs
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
		TEST_METHOD(UT06AddRightFrontV1)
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

			// Validate ensures self.left = #self.left and  self.right = <#x> * #self.right
			toText(s1, x1);
			Assert::AreEqual(L"(<>,<35,21>)", x1, true, L"s1 = (<>,<35,21>)");

			// Validate clears parameter mode: clears x
			Assert::AreEqual((int)k, 0, L"k = 0");
			// Inspect for incorrect number of nodes remaining
			Assert::AreEqual(2, (int)IntegerList::nodeCount, L"nodeCount = 2");
		}


		// -----------------------------------------------------------------------------------

		TEST_METHOD(UT16AddRightFrontV2)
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

			// Validate ensures self.left = #self.left and  self.right = <#x> * #self.right
			toText(s1, x1);
			Assert::AreEqual(L"(<21>,<35>)", x1, true, L"s1 = (<21>,<35>)");

			// Validate clears parameter mode: clears x
			Assert::AreEqual((int)k, 0, L"k = 0");
			// Inspect for incorrect number of nodes remaining
			Assert::AreEqual(2, (int)IntegerList::nodeCount, L"nodeCount = 2");
		}

		// -----------------------------------------------------------------------------------

		TEST_METHOD(UT16AddRightFrontV3)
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

			// Validate ensures self.left = #self.left and  self.right = <#x> * #self.right
			toText(s1, x1);
			Assert::AreEqual(L"(<13,17,19>,<23,29>)", x1, true, L"s1 = (<13,17,19>,<23,29>)");

			// Validate clears parameter mode: clears x
			Assert::AreEqual((int)k, 0, L"k = 0");
			// Inspect for incorrect number of nodes remaining
			Assert::AreEqual(5, (int)IntegerList::nodeCount, L"nodeCount = 5");
		}

		// -----------------------------------------------------------------------------------

		TEST_METHOD(UT16AddRightFrontV4)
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

			// Validate ensures self.left = #self.left and  self.right = <#x> * #self.right
			toText(s1, x1);
			Assert::AreEqual(L"(<13,17,19,23>,<29>)", x1, true, L"s1 = (<13,17,19,23>,<29>)");

			// Validate clears parameter mode: clears x
			Assert::AreEqual((int)k, 0, L"k = 0");
			// Inspect for incorrect number of nodes remaining
			Assert::AreEqual(5, (int)IntegerList::nodeCount, L"nodeCount = 5");
		}

		TEST_METHOD(UT16AddRightFrontV5)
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

		// -----------------------------------------------------------------------------------
		// RemoveRightFront (T& x)
		// -----------------------------------------------------------------------------------
		//! updates self.right
		//! replaces x
		//! requires: self.right /= <>
		//! ensures: self.left = #self.left  and
		//!          <x> = #self.right[0,1)  and 
		//!          self.right = #self.right[1,|#self.right|)
		// -----------------------------------------------------------------------------------
		TEST_METHOD(UT07RemoveRightFrontV1)
		{
			IntegerList s1;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"s1.removeRightFront(k);");
			Logger::WriteMessage(L"\tincoming: s1 = (<>,<11>), k = 0");
			Logger::WriteMessage(L"\toutgoing: s1 = (<>,<>), k = 11");

			//setup test
			k = 11;
			s1.addRightFront(k);

			// Execute operation:  removeRightFront
			s1.removeRightFront(k);

			// Validate ensures self.left = #self.left  and self.right = #self.right[1,|#self.right|)
			toText(s1, x1);
			Assert::AreEqual(L"(<>,<>)", x1, true, L"s1 = (<>,<>)");

			// Validate ensures <x> = #self.right[0,1)
			Assert::AreEqual((int)k, 11, L"k = 11");
			// Inspect for incorrect number of nodes remaining
			Assert::AreEqual(0, (int)IntegerList::nodeCount, L"nodeCount = 0");
		}

		TEST_METHOD(UT07RemoveRightFrontV2)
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

			// Validate ensures self.left = #self.left  and self.right = #self.right[1,|#self.right|)
			toText(s1, x1);
			Assert::AreEqual(L"(<>,<33,55,77,99>)", x1, true, L"s1 = (<>,<33,55,77,99>)");

			// Validate ensures <x> = #self.right[0,1)
			Assert::AreEqual((int)k, 11, L"k = 11");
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
		TEST_METHOD(UT08AdvanceV1)
		{
			IntegerList s1;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"s1.advance();");
			Logger::WriteMessage(L"\tincoming: s1 = (<>,<11>)");
			Logger::WriteMessage(L"\toutgoing: s1 = (<11>,<>)");

			//setup test
			k = 11;
			s1.addRightFront(k);

			// Execute operation: advance
			s1.advance();

			// Validate ensures self.left * self.right = #self.left * #self.right  and
			//!          |self.left| = |#self.left| + 1
			toText(s1, x1);
			Assert::AreEqual(L"(<11>,<>)", x1, true, L"s1 = (<11>,<>)");
			// Inspect for incorrect number of nodes remaining
			Assert::AreEqual(1, (int)IntegerList::nodeCount, L"nodeCount = 1");
		}

		TEST_METHOD(UT08AdvanceV2)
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

			// Validate ensures self.left * self.right = #self.left * #self.right  and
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
		TEST_METHOD(UT09MoveToStartV1)
		{
			IntegerList s1;
			Text x1;

			Logger::WriteMessage(L"s1.moveToStart();");
			Logger::WriteMessage(L"\tincoming: s1 = (<>,<>)");
			Logger::WriteMessage(L"\toutgoing: s1 = (<>,<>)");

			//setup test

			// Execute operation: moveToStart
			s1.moveToStart();

			// Validate ensures self.left = <>  and  self.right = #self.left * #self.right
			toText(s1, x1);
			Assert::AreEqual(L"(<>,<>)", x1, true, L"s1 = (<>,<>)");
			// Inspect for incorrect number of nodes remaining
			Assert::AreEqual(0, (int)IntegerList::nodeCount, L"nodeCount = 0");
		}

		TEST_METHOD(UT09MoveToStartV2)
		{
			IntegerList s1;
			Text x1;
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

			// Validate ensures self.left = <>  and  self.right = #self.left * #self.right
			toText(s1, x1);
			Assert::AreEqual(L"(<>,<11,33,55,77,99>)", x1, true, L"s1 = (<>,<11,33,55,77,99>)");
			// Inspect for incorrect number of nodes remaining
			Assert::AreEqual(5, (int)IntegerList::nodeCount, L"nodeCount = 5");
		}

		TEST_METHOD(UT09MoveToStartV3)
		{
			IntegerList s1;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"s1.moveToStart();");
			Logger::WriteMessage(L"\tincoming: s1 = (<11,33,55>,<>)");
			Logger::WriteMessage(L"\toutgoing: s1 = (<>,<11,33,55>)");


			//setup test
			k = 55;
			s1.addRightFront(k);
			k = 33;
			s1.addRightFront(k);
			k = 11;
			s1.addRightFront(k);

			s1.advance();
			s1.advance();
			s1.advance();

			// Execute operation: moveToStart
			s1.moveToStart();

			// Validate ensures self.left = <>  and  self.right = #self.left * #self.right
			toText(s1, x1);
			Assert::AreEqual(L"(<>,<11,33,55>)", x1, true, L"s1 = (<>,<11,33,55>)");
			// Inspect for incorrect number of nodes remaining
			Assert::AreEqual(3, (int)IntegerList::nodeCount, L"nodeCount = 3");
		}


		// -----------------------------------------------------------------------------------
		// moveToFinish
		// -----------------------------------------------------------------------------------
		//! updates self
		//! ensures: self.right = <>  and  self.left = #self.left * #self.right
		// -----------------------------------------------------------------------------------
		TEST_METHOD(UT10MoveToFinishV1)
		{
			IntegerList s1;
			Text x1;

			Logger::WriteMessage(L"s1.moveToFinish();");
			Logger::WriteMessage(L"\tincoming: s1 = (<>,<>)");
			Logger::WriteMessage(L"\toutgoing: s1 = (<>,<>)");

			//setup test

			// Execute operation: moveToFinish
			s1.moveToFinish();

			// Validate ensures self.right = <>  and  self.left = #self.left * #self.right
			toText(s1, x1);
			Assert::AreEqual(L"(<>,<>)", x1, true, L"s1 = (<>,<>)");
			// Inspect for incorrect number of nodes remaining
			Assert::AreEqual(0, (int)IntegerList::nodeCount, L"nodeCount = 0");
		}

		TEST_METHOD(UT10MoveToFinishV2)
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

			// Validate ensures self.right = <>  and  self.left = #self.left * #self.right
			toText(s1, x1);
			Assert::AreEqual(L"(<11,33,55,77,99>,<>)", x1, true, L"s1 = (<11,33,55,77,99>,<>)");
			// Inspect for incorrect number of nodes remaining
			Assert::AreEqual(5, (int)IntegerList::nodeCount, L"nodeCount = 5");
		}


		TEST_METHOD(UT10MoveToFinishV3)
		{
			IntegerList s1;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"s1.moveToFinish();");
			Logger::WriteMessage(L"\tincoming: s1 = (<11,33>,<55,77,99>)");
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
			s1.advance();
			s1.advance();

			// Execute operation: moveToFinish
			s1.moveToFinish();

			// Validate ensures self.right = <>  and  self.left = #self.left * #self.right
			toText(s1, x1);
			Assert::AreEqual(L"(<11,33,55,77,99>,<>)", x1, true, L"s1 = (<11,33,55,77,99>,<>)");
			// Inspect for incorrect number of nodes remaining
			Assert::AreEqual(5, (int)IntegerList::nodeCount, L"nodeCount = 5");
		}

		// -----------------------------------------------------------------------------------
		// replaceRightFront
		// -----------------------------------------------------------------------------------
		//! updates self.right, x
		//! requires: self.right /= <>
		//! ensures: self.left = #self.left  and
		//!          <x> = #self.right[0,1)  and
		//!          self.right = <#x> * #self.right[1, |#self.right|)
		// -----------------------------------------------------------------------------------
		TEST_METHOD(UT11ReplaceRightFrontV1)
		{
			IntegerList s1;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"s1.replaceRightFront(k);");
			Logger::WriteMessage(L"\tincoming: s1 = (<11,33>,<55,77,99>), k = 200");
			Logger::WriteMessage(L"\toutgoing: s1 = (<11,33>,<200,77,99>), k = 55");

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

			// Validate ensures: self.left = #self.left  and self.right = <#x> * #self.right[1, |#self.right|)
			toText(s1, x1);
			Assert::AreEqual(L"(<11,33>,<200,77,99>)", x1, true, L"s1 = (<11,33>,<200,77,99>)");

			// Validate ensures: <x> = #self.right[0,1)
			Assert::AreEqual((int)k, 55, L"k = 55");
			// Inspect for incorrect number of nodes remaining
			Assert::AreEqual(5, (int)IntegerList::nodeCount, L"nodeCount = 5");
		}

		TEST_METHOD(UT11ReplaceRightFrontV2)
		{
			IntegerList s1;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"s1.replaceRightFront(k);");
			Logger::WriteMessage(L"\tincoming: s1 = (<>,<55,77,99>), k = 200");
			Logger::WriteMessage(L"\toutgoing: s1 = (<>,<200,77,99>), k = 55");

			//setup test
			k = 99;
			s1.addRightFront(k);
			k = 77;
			s1.addRightFront(k);
			k = 55;
			s1.addRightFront(k);

			k = 200;

			// Execute operation: replaceRightFront
			s1.replaceRightFront(k);

			// Validate ensures: self.left = #self.left  and self.right = <#x> * #self.right[1, |#self.right|)
			toText(s1, x1);
			Assert::AreEqual(L"(<>,<200,77,99>)", x1, true, L"s1 = (<>,<200,77,99>)");

			// Validate ensures: <x> = #self.right[0,1)
			Assert::AreEqual((int)k, 55, L"k = 55");
			// Inspect for incorrect number of nodes remaining
			Assert::AreEqual(3, (int)IntegerList::nodeCount, L"nodeCount = 3");
		}

		TEST_METHOD(UT11ReplaceRightFrontV3)
		{
			IntegerList s1;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"s1.replaceRightFront(k);");
			Logger::WriteMessage(L"\tincoming: s1 = (<11,33,55,77>,<99>), k = 47");
			Logger::WriteMessage(L"\toutgoing: s1 = (<11,33,55,77>,<47>), k = 99");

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
			s1.advance();
			s1.advance();
			k = 47;

			// Execute operation: replaceRightFront
			s1.replaceRightFront(k);

			// Validate ensures: self.left = #self.left  and self.right = <#x> * #self.right[1, |#self.right|)
			toText(s1, x1);
			Assert::AreEqual(L"(<11,33,55,77>,<47>)", x1, true, L"s1 = (<11,33,55,77>,<47>)");

			// Validate ensures: <x> = #self.right[0,1)
			Assert::AreEqual((int)k, 99, L"k = 99");
			// Inspect for incorrect number of nodes remaining
			Assert::AreEqual(5, (int)IntegerList::nodeCount, L"nodeCount = 5");
		}

		// -----------------------------------------------------------------------------------
		// rightFront
		// -----------------------------------------------------------------------------------
		//! restores self
		//! requires: self.right /= <>
		//! ensures: <rightFront> = self.right[0,1)
		// -----------------------------------------------------------------------------------
		TEST_METHOD(UT12RightFrontV1)
		{
			IntegerList s1;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"s1.rightFront();");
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

			// Validate ensures: <rightFront> = self.right[0,1)
			Assert::AreEqual((int)k, 11, L"k = 11");

			// Validate restores parameter mode: restores self
			toText(s1, x1);
			Assert::AreEqual(L"(<3,7>,<11>)", x1, true, L"s1 = (<3,7>,<11>)");
			// Inspect for incorrect number of nodes remaining
			Assert::AreEqual(3, (int)IntegerList::nodeCount, L"nodeCount = 3");
		} //	


		// -----------------------------------------------------------------------------------
		// swapRights
		// -----------------------------------------------------------------------------------
		//! updates self.right, otherS.right
		//! ensures: self.left = #self.left  and  otherS.left = #otherS.left  and
		//!          otherS.right = #self.right  and  self.right = #otherS.right
		// -----------------------------------------------------------------------------------
		TEST_METHOD(UT13SwapRightsV1)
		{
			IntegerList s1, s2;
			Text x1;

			Logger::WriteMessage(L"s1.swapRights(s2);");
			Logger::WriteMessage(L"\tincoming: s1 = (<>,<>) and s2 = (<>,<>)");
			Logger::WriteMessage(L"\toutgoing: s1 = (<>,<>)) and s2 = (<>,<>)");

			//setup test

			// Execute operation: swapRights
			s1.swapRights(s2);

			// Validate ensures: self.left = #self.left  and  self.right = #otherS.right
			toText(s1, x1);
			Assert::AreEqual(x1, L"(<>,<>)", true, L"s1 = (<>,<>)");

			// Validate ensures:   otherS.left = #otherS.left  and otherS.right = #self.right  
			toText(s2, x1);
			Assert::AreEqual(L"(<>,<>)", x1, true, L"s2 = (<>,<>)");
			// Inspect for incorrect number of nodes remaining
			Assert::AreEqual(0, (int)IntegerList::nodeCount, L"nodeCount = 0");
		}

		TEST_METHOD(UT13SwapRightsV2)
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

			// Validate ensures: self.left = #self.left  and  self.right = #otherS.right
			toText(s1, x1);
			Assert::AreEqual(x1, L"(<3,7>,<55,77,99>)", true, L"s1 = (<3,7>,<55,77,99>)");

			// Validate ensures:   otherS.left = #otherS.left  and otherS.right = #self.right  
			toText(s2, x1);
			Assert::AreEqual(L"(<>,<11>)", x1, true, L"s2 = (<>,<11>)");
			// Inspect for incorrect number of nodes remaining
			Assert::AreEqual(6, (int)IntegerList::nodeCount, L"nodeCount = 6");
		}

		TEST_METHOD(UT13SwapRightsV3)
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

			// Validate ensures: self.left = #self.left  and  self.right = #otherS.right
			toText(s1, x1);
			Assert::AreEqual(x1, L"(<3,7,11>,<55,77,99>)", true, L"s1 = (<3,7,11>,<55,77,99>)");

			// Validate ensures:   otherS.left = #otherS.left  and otherS.right = #self.right  
			toText(s2, x1);
			Assert::AreEqual(L"(<>,<>)", x1, true, L"s2 = (<>,<>)");
			// Inspect for incorrect number of nodes remaining
			Assert::AreEqual(6, (int)IntegerList::nodeCount, L"nodeCount = 6");
		}

		TEST_METHOD(UT13SwapRightsV4)
		{
			IntegerList s1, s2;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"s1.swapRights(s2);");
			Logger::WriteMessage(L"\tincoming: s1 = (<3>,<7,11>) and s2 = (<55,77>,<99>)");
			Logger::WriteMessage(L"\toutgoing: s1 = (<3>,<99>) and s2 = (<55,77>,<7,11>)");

			//setup test
			k = 11;
			s1.addRightFront(k);
			k = 7;
			s1.addRightFront(k);
			k = 3;
			s1.addRightFront(k);
			s1.advance();


			k = 99;
			s2.addRightFront(k);
			k = 77;
			s2.addRightFront(k);
			k = 55;
			s2.addRightFront(k);
			s2.advance();
			s2.advance();

			// Execute operation: swapRights
			s1.swapRights(s2);

			// Validate ensures: self.left = #self.left  and  self.right = #otherS.right
			//(<3,7,11>,<55,77,99>)
			toText(s1, x1);
			Assert::AreEqual(L"(<3>,<99>)", x1, true, L"s1 = (<3>,<99>)");

			// Validate ensures:   otherS.left = #otherS.left  and otherS.right = #self.right  
			toText(s2, x1);
			Assert::AreEqual(L"(<55,77>,<7,11>)", x1, true, L"s2 = (<55,77>,<7,11>)");
			// Inspect for incorrect number of nodes remaining
			Assert::AreEqual(6, (int)IntegerList::nodeCount, L"nodeCount = 6");
		}


		// -----------------------------------------------------------------------------------
		// leftLength
		// -----------------------------------------------------------------------------------
		//! restores self
		//! ensures: leftLength = |self.left|
		// -----------------------------------------------------------------------------------
		TEST_METHOD(UT14LeftLengthV1)
		{
			IntegerList s1, s2;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"s1.leftLength();");
			Logger::WriteMessage(L"\tincoming: s1 = (<11,33>,<>)");
			Logger::WriteMessage(L"\toutgoing: s1 = (<11,33>,<>)");

			//setup test
			k = 33;
			s1.addRightFront(k);
			k = 11;
			s1.addRightFront(k);
			s1.advance();
			s1.advance();

			// Validate ensures: leftLength = |self.left|
			Assert::AreEqual((int)s1.leftLength(), 2, L"s1.leftLength() = 2");

			// Validate restores parameter mode: restores self
			toText(s1, x1);
			Assert::AreEqual(L"(<11,33>,<>)", x1, true, L"s1 = (<11,33>,<>)");
			// Inspect for incorrect number of nodes remaining
			Assert::AreEqual(2, (int)IntegerList::nodeCount, L"nodeCount = 2");
		}



		// -----------------------------------------------------------------------------------
		// rightLength
		// -----------------------------------------------------------------------------------
		//! restores self
		//! ensures: rightLength = |self.right|
		// -----------------------------------------------------------------------------------

		TEST_METHOD(UT15RightLengthV1)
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

			// Validate ensures: leftLength = |self.left|
			Assert::AreEqual((int)s1.rightLength(), 3, L"s1.rightLength() = 3");

			// Validate restores parameter mode: restores self
			toText(s1, x1);
			Assert::AreEqual(L"(<11>,<33,55,77>)", x1, true, L"s1 = (<11>,<33,55,77>)");
			// Inspect for incorrect number of nodes remaining
			Assert::AreEqual(4, (int)IntegerList::nodeCount, L"nodeCount = 4");
		}


		TEST_METHOD(UT15RightLengthV2)
		{
			IntegerList s1, s2;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"s1.rightLength();");
			Logger::WriteMessage(L"\tincoming: s1 = (<77>,<>)");
			Logger::WriteMessage(L"\toutgoing: s1 = (<77>,<>)");

			//setup test
			k = 77;
			s1.addRightFront(k);
			s1.advance();

			// Validate ensures: leftLength = |self.left|
			Assert::AreEqual((int)s1.rightLength(), 0, L"s1.rightLength() = 0");

			// Validate restores parameter mode: restores self
			toText(s1, x1);
			Assert::AreEqual(L"(<77>,<>)", x1, true, L"s1 = (<77>,<>)");
			// Inspect for incorrect number of nodes remaining
			Assert::AreEqual(1, (int)IntegerList::nodeCount, L"nodeCount = 1");
		}
	};
}
