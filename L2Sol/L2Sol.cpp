#include "pch.h"
#include "CppUnitTest.h"
#include "IntegerSeq.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace L2
{
	TEST_CLASS(L2)
	{

		// -----------------------------------------------------------------------------------
		// Sequence4()
		// -----------------------------------------------------------------------------------
		//! replaces self
		//! ensures: self = <>
		// -----------------------------------------------------------------------------------

			TEST_METHOD(UT01Constructor)
		{
			IntegerSeq s1;
			Text x1;

			Logger::WriteMessage(L"UT01Constructor: Sequence4();");
			Logger::WriteMessage(L"\toutgoing: s1 = <>");

			// Validate ensures: self = <>
			toText(s1, x1);
			Assert::AreEqual(L"<>", x1, L"s1 = <>");
		}

		// -----------------------------------------------------------------------------------
		// clear
		// -----------------------------------------------------------------------------------
		//! clears self
		// -----------------------------------------------------------------------------------

		TEST_METHOD(UT02Clear)
		{
			IntegerSeq s1;
			Text x1;

			Logger::WriteMessage(L"UT02Clear: s1.clear();");
			Logger::WriteMessage(L"\tincoming: s1 = <>");
			Logger::WriteMessage(L"\toutgoing: s1 = <>");

			// Execute operation: clear
			s1.clear();

			// Validate parameter mode clears: clears self
			toText(s1, x1);
			Assert::AreEqual(L"<>", x1, L"s1 = <>");
		} // UT02Clear

		  // -----------------------------------------------------------------------------------
		  // transferFrom
		  // -----------------------------------------------------------------------------------
		  //! replaces self
		  //! clears source
		  //! ensures: self = #source
		  // -----------------------------------------------------------------------------------

		TEST_METHOD(UT03TransferFrom)
		{
			IntegerSeq s1, s2;
			Text x1, x2;

			Logger::WriteMessage(L"UT03TransferFrom: s1.transferFrom(s2);");
			Logger::WriteMessage(L"\tincoming: s1 = <> and s2 = <>");
			Logger::WriteMessage(L"\toutgoing: s1 = <> and s2 = <>");

			// Execute operation: transferFrom
			s1.transferFrom(s2);

			// Validate ensures: self = #source
			toText(s1, x1);
			Assert::AreEqual(L"<>", x1, L"s1 = <>");

			// Validate clears parameter mode: clears source
			toText(s2, x2);
			Assert::AreEqual(L"<>", x2, L"s2 = <>");
		} // UT03TransferFrom

		  // -----------------------------------------------------------------------------------
		  // operator =
		  // -----------------------------------------------------------------------------------
		  //! replaces self
		  //! restores rhs
		  //! ensures: self = rhs
		  // -----------------------------------------------------------------------------------

		TEST_METHOD(UT04Assignment)
		{
			IntegerSeq s1, s2;
			Text x1, x2;

			Logger::WriteMessage(L"UT04Assignment: s1 = s2;");
			Logger::WriteMessage(L"\tincoming: s1 = <> and s2 = <>");
			Logger::WriteMessage(L"\toutgoing: s1 = <> and s2 = <>");

			// Execute operation: operator =
			s1 = s2;

			// Validate ensures: self = rhs
			toText(s1, x1);
			toText(s2, x2);
			Assert::AreEqual(true, (bool)(x1 == x2), L"s1 = s2");

			// Validate restores parameter mode: restores rhs
			Assert::AreEqual(L"<>", x2, L"s2 = <>");
		} // UT04Assignment

		  // -----------------------------------------------------------------------------------
		  // add
		  // -----------------------------------------------------------------------------------
		  //! updates self
		  //! restores pos
		  //! clears x
		  //! requires: 0 <= pos <= |self|
		  //! ensures: self = #self[0, pos) * <#x> * #self[pos, |#self|)
		  // -----------------------------------------------------------------------------------

		TEST_METHOD(UT05Add)
		{
			IntegerSeq s1;
			Text x1;
			Integer pos, k;

			Logger::WriteMessage(L"UT05Add: s1.add(pos, k);");
			Logger::WriteMessage(L"\tincoming: s1 = <> and pos = 0 and k = 15");
			Logger::WriteMessage(L"\toutgoing: s1 = <15> and pos = 0 and k = 0");

			// Test set up
			k = 15;

			// Execute operation: add
			s1.add(pos, k);

			// Validate ensures: self = #self[0, pos) * <#x> * #self[pos, |#self|)
			toText(s1, x1);
			Assert::AreEqual(L"<15>", x1, L"s1 = <15>");

			// Validate clears parameter mode: clears x
			Assert::AreEqual(0, (int)k, L"k = 0");

			// Validate restores parameter mode: restores pos
			Assert::AreEqual(0, (int)pos, L"pos = 0");
		} // UT05Add

		  // -----------------------------------------------------------------------------------
		  // remove
		  // -----------------------------------------------------------------------------------
		  //! updates self
		  //! restores pos
		  //! replaces x
		  //! requires: 0 <= pos <= |self|
		  //! ensures: <x> = #self[pos, pos+1) and 
		  //!          self = #self[0, pos) * #self[pos+1, |#self|)
		  // -----------------------------------------------------------------------------------

		TEST_METHOD(UT06Remove)
		{
			IntegerSeq s1;
			Text x1;
			Integer pos, k;

			Logger::WriteMessage(L"UT06Remove: s1.remove(pos, k);");
			Logger::WriteMessage(L"\tincoming: s1 = <10,20,30> and pos = 1 and k = 0");
			Logger::WriteMessage(L"\toutgoing: s1 = <10,30> and pos = 1 and k = 20");

			// Test set up
			k = 10;
			s1.add(0, k);
			k = 20;
			s1.add(1, k);
			k = 30;
			s1.add(2, k);
			pos = 1;

			// Execute operation: remove
			s1.remove(pos, k);

			// Validate ensures: <x> = #self[pos, pos+1)
			Assert::AreEqual(20, (int)k, L"k = 0");

			// Validate ensures: self = #self[0, pos) * #self[pos+1, |#self|)
			toText(s1, x1);
			Assert::AreEqual(L"<10,30>", x1, L"s1 = <10,30>");

			// Validate restores parameter mode: restores pos
			Assert::AreEqual(1, (int)pos, L"pos = 1");
		} // UT06Remove

		  // -----------------------------------------------------------------------------------
		  // replaceEntry
		  // -----------------------------------------------------------------------------------
		  //! updates self, x
		  //! restores pos
		  //! requires: 0 <= pos <= |self|
		  //! ensures: <x> = #self[pos, pos+1) and 
		  //!          self = #self[0, pos) * <#x> * #self[pos+1, |#self|)
		  // -----------------------------------------------------------------------------------

		TEST_METHOD(UT07ReplaceEntry)
		{
			IntegerSeq s1;
			Text x1;
			Integer pos, k;

			Logger::WriteMessage(L"UT07ReplaceEntry: s1.replaceEntry(pos, k);");
			Logger::WriteMessage(L"\tincoming: s1 = <10,20,30> and pos = 2 and k = -30");
			Logger::WriteMessage(L"\toutgoing: s1 = <10,20,-30> and pos = 2 and k = 30");

			// Test set up
			k = 10;
			s1.add(0, k);
			k = 20;
			s1.add(1, k);
			k = 30;
			s1.add(2, k);
			pos = 2;
			k = -30;

			// Execute operation: replaceEntry
			s1.replaceEntry(pos, k);

			// Validate ensures: <x> = #self[pos, pos+1)
			Assert::AreEqual(30, (int)k, L"k = 30");

			// Validate ensures: self = #self[0, pos) * <#x> * #self[pos+1, |#self|)
			toText(s1, x1);
			Assert::AreEqual(L"<10,20,-30>", x1, L"s1 = <10,20,-30>");

			// Validate restores parameter mode: restores pos
			Assert::AreEqual(2, (int)pos, L"pos = 2");
		} // UT07ReplaceEntry

		  // -----------------------------------------------------------------------------------
		  // entry
		  // -----------------------------------------------------------------------------------
		  //! restores self, pos
		  //! requires: 0 <= pos <= |self|
		  //! ensures: <entry> = self[pos, pos+1)
		  // -----------------------------------------------------------------------------------

		TEST_METHOD(UT08Entry)
		{
			IntegerSeq s1;
			Text x1;
			Integer pos, k;

			Logger::WriteMessage(L"UT08Entry: s1.entry(pos);");
			Logger::WriteMessage(L"\tincoming: s1 = <10,20,30> and pos = 2");
			Logger::WriteMessage(L"\toutgoing: s1 = <10,20,30> and pos = 2");

			// Test set up
			k = 10;
			s1.add(0, k);
			k = 20;
			s1.add(1, k);
			k = 30;
			s1.add(2, k);
			pos = 2;

			// Execute operation: entry
			k = s1.entry(pos);

			// Validate ensures: <entry> = self[pos, pos+1)
			Assert::AreEqual(30, (int)k, L"<entry> = <30>");

			// Validate restores parameter mode: restores self
			toText(s1, x1);
			Assert::AreEqual(L"<10,20,30>", x1, L"s1 = <10,20,30>");

			// Validate restores parameter mode: restores pos
			Assert::AreEqual(2, (int)pos, L"pos = 2");
		} // UT08Entry

		  // -----------------------------------------------------------------------------------
		  // append
		  // -----------------------------------------------------------------------------------
		  //! updates self
		  //! clears sToAppend
		  //! ensures: self = #self * #sToAppend
		  // -----------------------------------------------------------------------------------

		TEST_METHOD(UT09Append)
		{
			IntegerSeq s1, s2;
			Text x1, x2;
			Integer k;

			Logger::WriteMessage(L"UT09Append: s2.append(s1);");
			Logger::WriteMessage(L"\tincoming: s1 = <30,40> and s2 = <10,20>");
			Logger::WriteMessage(L"\toutgoing: s1 = <> and s2 = <10,20,30,40>");

			// Test set up
			k = 30;
			s1.add(0, k);
			k = 40;
			s1.add(1, k);
			k = 10;
			s2.add(0, k);
			k = 20;
			s2.add(1, k);

			// Execute operation: append
			s2.append(s1);

			// Validate ensures: self = #self * #sToAppend
			toText(s2, x2);
			Assert::AreEqual(L"<10,20,30,40>", x2, L"s1 = <10,20,30,40>");

			// Validate clears parameter mode: clears sToAppend
			toText(s1, x1);
			Assert::AreEqual(L"<>", x1, L"s1 = <>");
		} // UT09Append

		  // -----------------------------------------------------------------------------------
		  // split
		  // -----------------------------------------------------------------------------------
		  //! updates self
		  //! restores pos
		  //! replaces receivingS
		  //! requires: 0 <= pos <= |self|
		  //! ensures:  self = #self[0, pos)  and  receivingS = #self[pos, |#self|)
		  // -----------------------------------------------------------------------------------

		TEST_METHOD(UT10Split)
		{
			IntegerSeq s1, s2;
			Text x1, x2;
			Integer pos;

			Logger::WriteMessage(L"UT10Split: s2.split(pos, s1);");
			Logger::WriteMessage(L"\tincoming: s1 = <-30> and pos = 1 and s2 = <10,20,30,40>");
			Logger::WriteMessage(L"\toutgoing: s1 = <20,30,40> and pos = 1 and s2 = <10>");

			// Test set up
			pos = -30;
			s1.add(0, pos);
			pos = 10;
			s2.add(0, pos);
			pos = 20;
			s2.add(1, pos);
			pos = 30;
			s2.add(2, pos);
			pos = 40;
			s2.add(3, pos);
			pos = 1;

			// Execute operation: split
			s2.split(pos, s1);

			// Validate ensures: self = #self[0, pos)
			toText(s2, x2);
			Assert::AreEqual(L"<10>", x2, L"s1 = <10>");


			// Validate ensures: receivingS = #self[pos, |#self|)
			toText(s1, x1);
			Assert::AreEqual(L"<20,30,40>", x1, L"s1 = <20,30,40>");

			// Validate restores parameter mode: restores pos
			Assert::AreEqual(1, (int)pos, L"pos = 1");
		} // UT10Split

		  // -----------------------------------------------------------------------------------
		  // length
		  // -----------------------------------------------------------------------------------
		  //! restores self
		  //! ensures: length = |self|
		  // -----------------------------------------------------------------------------------

		TEST_METHOD(UT11Length)
		{
			IntegerSeq s1;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"UT11Length: s1.length();");
			Logger::WriteMessage(L"\tincoming: s1 = <>");
			Logger::WriteMessage(L"\toutgoing: s1 = <>");

			// Execute operation: entry
			k = s1.length();

			// Validate ensures: length = |self|
			Assert::AreEqual(0, (int)k, L"|s1| = 0");

			// Validate restores parameter mode: restores self
			toText(s1, x1);
			Assert::AreEqual(L"<>", x1, L"s1 = <>");
		} // UT11Length
	};
}
