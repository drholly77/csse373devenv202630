#include "wrapper.h"
#include "Mystery\Mystery1.hpp"

typedef Mystery1<Integer> MystOfInt;

/*
m1 incoming: <3,27,1>
m2 incoming: <4,17,2,1>
#1: 1
#2: <4,17,2,1>
#3: <3,27,1,4,17,2,1>
#4: <4,17,2,1>
#5: <3,27,1,6,17,2,1>
#6: <4,17,2,1>
#7: <4,17,2,0>
#8: 17
#9: <4,17,2,0>
#10: <1,17,2,0>
*/

void xyzOpV1N01(MystOfInt& x1, MystOfInt& x2)
{
	wcout << "xyzOpV1N01" << endl;
	wcout << "m1 = " << x1 << endl;
	wcout << "m2 = " << x2 << endl;
	// What is output by this wcout?
	wcout << x1.op12() << endl;
}

void xyzOpV1N02(MystOfInt& x1, MystOfInt& x2)
{
	wcout << "----------------------------------------" << endl;
	wcout << "xyzOpV1N02" << endl;
	wcout << "m1 = " << x1 << endl;
	wcout << "m2 = " << x2 << endl;
	x2.op1(x1);
	// What is output by this wcout?
	wcout << x1 << endl;
}

void xyzOpV1N03(MystOfInt& x1, MystOfInt& x2)
{
	wcout << "----------------------------------------" << endl;
	wcout << "xyzOpV1N03" << endl;
	wcout << "m1 = " << x1 << endl;
	wcout << "m2 = " << x2 << endl;
	x1.op5(x2);
	// What is output by this wcout?
	wcout << x2 << endl;
}

void xyzOpV1N04(MystOfInt& x1, MystOfInt& x2)
{
	wcout << "----------------------------------------" << endl;
	wcout << "xyzOpV1N04" << endl;
	wcout << "m1 = " << x1 << endl;
	wcout << "m2 = " << x2 << endl;

	Integer j, k;
	k = x2.op8() - 1;
	x2.op10(j, (k / 2));
	wcout << "j:" << j << endl;
	wcout << "k:" << k << endl;

	wcout << "----------------------------------------" << endl;
	wcout << "xyzOpV1N05" << endl;
	wcout << "m1 = " << x1 << endl;
	wcout << "m2 = " << x2 << endl;
	x2.op6(k, (j - 1));
	// What is output by this wcout?
	wcout << x2 << endl;
}

void xyzOpV1N06(MystOfInt& x1, MystOfInt& x2)
{
	wcout << "----------------------------------------" << endl;
	wcout << "xyzOpV1N06" << endl;
	wcout << "m1 = " << x1 << endl;
	wcout << "m2 = " << x2 << endl;
	x2.op2(x1);
	// What is output by this wcout?
	wcout << x2 << endl;
}

void xyzOpV1N07(MystOfInt& x1, MystOfInt& x2)
{
	wcout << "----------------------------------------" << endl;
	wcout << "xyzOpV1N07" << endl;
	wcout << "m1 = " << x1 << endl;
	wcout << "m2 = " << x2 << endl;
	x2.op11(x1.op7(2));
	// What is output by this wcout?
	wcout << x2 << endl;
}

void xyzOpV1N08(MystOfInt& x1, MystOfInt& x2)
{
	wcout << "----------------------------------------" << endl;
	wcout << "xyzOpV1N08" << endl;
	wcout << "m1 = " << x1 << endl;
	wcout << "m2 = " << x2 << endl;
	x1.op4(x2);
	// What is output by this wcout?
	wcout << x1 << endl;
}

void xyzOpV1N09(MystOfInt& x1, MystOfInt& x2)
{
	wcout << "----------------------------------------" << endl;
	wcout << "xyzOpV1N09" << endl;
	wcout << "m1 = " << x1 << endl;
	wcout << "m2 = " << x2 << endl;
	x1.op13(x2.op12());
	// What is output by this wcout?
	wcout << x1 << endl;
}



void loadM1AndM2(MystOfInt& m1, MystOfInt& m2, Integer a1[], Integer a2[])
{
	m1.clear();
	m2.clear();
	int k = 0;
	while (a1[k] > 0) {
		m1.op6(a1[k], k);
		k++;
	}
	k = 0;
	while (a2[k] > 0) {
		m2.op6(a2[k], k);
		k++;
	}
}

//-------------------------------------------------------------------
// main executable body
//-------------------------------------------------------------------

int main(int argc, char* argv[])
{
	MystOfInt m1, m2;


	Integer a1[] = { 18,6,4,10,-1 };
	Integer a2[] = { 3,17,5,3,-1 };
	loadM1AndM2(m1, m2, a1, a2);
	xyzOpV1N01(m1, m2);

	Integer a3[] = { 6,4,2,-1 };
	Integer a4[] = { 3,17,5,-1 };
	loadM1AndM2(m1, m2, a3, a4);
	xyzOpV1N02(m1, m2);

	Integer a5[] = { 106,401,99,33,55,-1 };
	Integer a6[] = { 23,37,-1 };
	loadM1AndM2(m1, m2, a5, a6);
	xyzOpV1N03(m1, m2);

	Integer a7[] = { 8,6,4,2,-1 };
	Integer a8[] = { 1,4,2,4,-1 };
	loadM1AndM2(m1, m2, a7, a8);
	xyzOpV1N04(m1, m2);

	Integer a9[] = { 6,4,2,-1 };
	Integer a10[] = { 3,17,5,-1 };
	loadM1AndM2(m1, m2, a9, a10);
	xyzOpV1N06(m1, m2);

	Integer a11[] = { 6,4,45,11,-1 };
	Integer a12[] = { 3,17,5,-1 };
	loadM1AndM2(m1, m2, a11, a12);
	xyzOpV1N07(m1, m2);

	Integer a13[] = { 10,10,-1 };
	Integer a14[] = { 10,10,10,-1 };
	loadM1AndM2(m1, m2, a13, a14);
	xyzOpV1N08(m1, m2);

	Integer a15[] = { 100,200,300,400,-1 };
	Integer a16[] = { 47,-1 };
	loadM1AndM2(m1, m2, a15, a16);
	xyzOpV1N09(m1, m2);
	return 0;
}	// end main