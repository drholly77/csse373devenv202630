#include "pch.h"
#include "CppUnitTest.h"
#include "wrapper.h"
#include "StackInstance.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace CapabilitkInjectBottomStack
{
	TEST_CLASS(CapabilitkInjectBottomStack)
	{
	public:
		
		TEST_METHOD(UT01InjectBottom)
		{
			IntegerStack s1;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"s1.injectBottom(k);");
			Logger::WriteMessage(L"\tincoming: s1 = <>  and k = 37");
			Logger::WriteMessage(L"\toutgoing: s1 = <37> and k = 0");

			// Test set up
			k = 37;
			// Execute operation: injectBottom
			s1.injectBottom(k);

			// Validate ensures: self = #self * <#x>
			toText(s1, x1);
			Assert::AreEqual(L"<37>", x1, true, L"s1 = <37>");

			// Validate clears parameter mode: clears k
			Assert::AreEqual(0, (int)k);
		}


		TEST_METHOD(UT02InjectBottom)
		{
			IntegerStack s1;
			Text x1;
			Integer k;

			Logger::WriteMessage(L"s1.injectBottom(k);");
			Logger::WriteMessage(L"\tincoming: s1 = <100,17>  and k = 57");
			Logger::WriteMessage(L"\toutgoing: s1 = <100,17,57> and k = 0");

			// Test set up
			k = 17;
			s1.push(k);
			k = 100;
			s1.push(k);
			k = 57;

			// Execute operation: injectBottom
			s1.injectBottom(k);

			// Validate ensures: self = #self * <#x>
			toText(s1, x1);
			Assert::AreEqual(L"<100,17,57>", x1, true, L"s1 = <100,17,57>");

			// Validate clears parameter mode: clears k
			Assert::AreEqual(0, (int)k);
		}
	};
}
