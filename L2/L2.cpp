#include "pch.h"
#include "CppUnitTest.h"
#include "IntegerSeq.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace L2
{
	TEST_CLASS(L2)
	{
	public:
		
		TEST_METHOD(TestMethod1)
		{
			IntegerSeq s1;
			Integer x;

			x = 5;
			s1.add(0, x);


		}
	};
}
