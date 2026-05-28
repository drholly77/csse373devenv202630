#pragma once
#pragma warning( disable : 4716; disable : 4172 )
/*  TODO: put your name as the author
	Author:
*/
#include "List\ListKernel.hpp"
#include "Queue\Queue1.hpp"

//-----------------------------------------------------------------------
// template Class Specification
//-----------------------------------------------------------------------

template <class T>
class List3: public StdOps<List3<T>>, public ListKernel<List3<T>, T>
{
public: // Standard Operations
	List3();
	List3(const List3& s) = delete;
	~List3();
	void clear(void);
	void transferFrom(List3& source);
	List3& operator = (List3& rhs);

	// List3 Specific Operations
	void moveToStart(void);
	void moveToFinish(void);
	void advance(void);
	void addRightFront(T& x);
	void removeRightFront(T& x);
	T& rightFront(void);
	void replaceRightFront(T& x);
	void swapRights(List3& otherS);
	Integer leftLength(void);
	Integer rightLength(void);

	friend wostream& operator<< <T>(wostream& os, List3<T>& s);
	//! updates os
	//! restores s

private: // Representation
	typedef Queue1<T> QueueOfT;

	Integer repRZ;
	QueueOfT repQ;
	//! correspondence:
	//! 	|self.right| = repRZ
	//! 	and
	//!	    self.left = repQ[repRZ,|repQ|)
	//! 	and
	//!     self.right = repQ[0,repRZ)
	//! 
	//! Example illustrating the correspondence for an IntegerList
	//! if:
	//!    self = (<11,33>,<55,77,99>)
	//! then:
	//!    repRZ = 3
	//!    repQ = <55,77,99,11,33>

	// Private Utility Operations
	void List3<T>::outputHelper(wostream& os, List3<T>& s, Integer lengthToOutput);
};



//-----------------------------------------------------------------------
// member Function Implementations
//-----------------------------------------------------------------------

//-----------------------------------------------------------------------
// private Operations
//-----------------------------------------------------------------------



//-----------------------------------------------------------------------
// exported Operations
//-----------------------------------------------------------------------

template <class T>
List3<T>::List3()
{
	// TODO: Nothing - see slides for why
}	// List3

//-----------------------------------------------------------------------

template <class T>
List3<T>::~List3()
{
	// TODO: Nothing - see slides for why
}	// ~List3

//-----------------------------------------------------------------------

template <class T>
void List3<T>::transferFrom(List3& source)
{
	// TODO: Finish me - see slides for how
} // transferFrom

//-----------------------------------------------------------------------

template <class T>
List3<T>& List3<T>::operator = (List3& rhs)
{
	// TODO: Finish me - see slides for how

	return *this; // The last line of all operator = in C++ must be exactly like this line
} // operator =

//-----------------------------------------------------------------------

template <class T>
void List3<T>::clear(void)
{
	// TODO: Finish me - see slides for how
}	// clear

//-----------------------------------------------------------------------

template <class T>
void List3<T>::moveToStart(void)
{
	//  Reminder of correspondence - delete this entire comment before final commit/push
	//! correspondence:
	//! |self.right| = repRZ and self.left = repQ[repRZ,|repQ|) and self.right = repQ[0,repRZ)

	// TODO: Finish me
}	// moveToStart

//-----------------------------------------------------------------------

template <class T>
void List3<T>::moveToFinish(void)
{
	//  Reminder of correspondence - delete this entire comment before final commit/push
	//! correspondence:
	//! |self.right| = repRZ and self.left = repQ[repRZ,|repQ|) and self.right = repQ[0,repRZ)

	// TODO: Finish me
}	// moveToFinish

//-----------------------------------------------------------------------

template <class T>
void List3<T>::advance(void)
{
	//  Reminder of correspondence - delete this entire comment before final commit/push
	//! correspondence:
	//! |self.right| = repRZ and self.left = repQ[repRZ,|repQ|) and self.right = repQ[0,repRZ)

	// TODO: Finish me
}	// advance

//-----------------------------------------------------------------------

template <class T>
void List3<T>::addRightFront(T& x)
{
	QueueOfT temp;

	temp.enqueue(x);
	while (repQ.length() > 0) {
		//! updates repQ, temp
		//! maintaints temp * repQ = #temp * #repQ
		//! decreases |reqQ|
		T y;
		repQ.dequeue(y);
		temp.enqueue(y);
	} // end for
	repQ.transferFrom(temp);
	repRZ++;
}	// addRightFront

//-----------------------------------------------------------------------

template <class T>
void List3<T>::removeRightFront(T& x)
{
	//  Reminder of correspondence - delete this entire comment before final commit/push
	//! correspondence:
	//! |self.right| = repRZ and self.left = repQ[repRZ,|repQ|) and self.right = repQ[0,repRZ)

	// TODO: Finish me
}	// removeRightFront

//-----------------------------------------------------------------------

template <class T>
T& List3<T>::rightFront(void)
{
	//  Reminder of correspondence - delete this entire comment before final commit/push
	//! correspondence:
	//! |self.right| = repRZ and self.left = repQ[repRZ,|repQ|) and self.right = repQ[0,repRZ)

	// TODO: Finish me
	//       You must end this with a 'return' 
	// 	     See slides for guidance
	//       The return below does not provide the correct functionality for rightFront
	//       The return below is here so that this operation will compile correctly
	return T();
}  // rightFront


//-----------------------------------------------------------------------

template <class T>
void List3<T>::replaceRightFront(T& x)
{
	//  Reminder of correspondence - delete this entire comment before final commit/push
	//! correspondence:
	//! |self.right| = repRZ and self.left = repQ[repRZ,|repQ|) and self.right = repQ[0,repRZ)

	// TODO: Finish me
} // replaceRightFront

//-----------------------------------------------------------------------

template <class T>
void List3<T>::swapRights(List3& otherS)
{
	//  Reminder of correspondence - delete this entire comment before final commit/push
	//! correspondence:
	//! |self.right| = repRZ and self.left = repQ[repRZ,|repQ|) and self.right = repQ[0,repRZ)

	// TODO: Finish me

	// Testing - experience shows that implementing this operation takes more thinking
	// It is recommended that you create these 13 different test cases (below) that exercise 
	// various boundaries (edge-cases). 
	// 
	// You might be saying, oh my gosh, that's a lot of test cases, and you are correct!
	// If you can motivate yourself to this level of unit testing, you will turn out
	// higher quality software. This is one path to becoming a quality Softare Engineer.
	// 
	// self                       otherS
	// ----                       ------
	// (<>,<>)                    (<>,<>)
	// 
	// (<>,<non-empty>)           (<>,<>)
	// (<>,<non-empty>)           (<>,<non-empty>)
	// (<>,<non-empty>)           (<non-empty>,<>)
	// (<>,<non-empty>)           (<non-empty>,<non-empty>)
	// 
	// (<non-empty>,<>)           (<>,<>)
	// (<non-empty>,<>)           (<>,<non-empty>)
	// (<non-empty>,<>)           (<non-empty>,<>)
	// (<non-empty>,<>)           (<non-empty>,<non-empty>)
	// 
	// (<non-empty>,<non-empty>)  (<>,<>)
	// (<non-empty>,<non-empty>)  (<>,<non-empty>)             <-- Tested by UT13SwapRightsV1 in L3R
	// (<non-empty>,<non-empty>)  (<non-empty>,<>)
	// (<non-empty>,<non-empty>)  (<non-empty>,<non-empty>)
}	// swapRights

//-----------------------------------------------------------------------

template <class T>
Integer List3<T>::leftLength(void)
{
	//  Reminder of correspondence - delete this entire comment before final commit/push
	//! correspondence:
	//! |self.right| = repRZ and self.left = repQ[repRZ,|repQ|) and self.right = repQ[0,repRZ)

	// TODO: Finish me
	return -1;
}	// leftLength

//-----------------------------------------------------------------------

template <class T>
inline Integer List3<T>::rightLength(void)
{
	//  Reminder of correspondence - delete this entire comment before final commit/push
	//! correspondence:
	//! |self.right| = repRZ and self.left = repQ[repRZ,|repQ|) and self.right = repQ[0,repRZ)

	// TODO: Finish me
	return -1;
}	// rightLength

//-----------------------------------------------------------------------

//-----------------------------------------------------------------------
// Do not modify the operations below this line.  
// They are used in the implementation of operator<< 
//-----------------------------------------------------------------------

template <class T>
void List3<T>::outputHelper(wostream& os, List3<T>& s, Integer lengthToOutput)
//! updates os, s
//! restores lengthToOutput
//! requires: 0 <= lengthToOutput <= |s.right| 
//! ensures: s.left = #s.left * #s.right[0,lengthToOutput) and
//!          s.right = #s.right[lengthToOutput,|#s.right|) and
//!          outputs to os items in s.right[0,lengthToOutput)
{
	// Do not change this operation
	while (lengthToOutput > 0) {
		//! updates s, lengthToOutput
		//! maintains s.left * s.right = #s.left * #s.right and 
		//!           |s.left| + lengthToOutput = #lengthToOutput
		//! decreases lengthToOutput

		os << s.rightFront();
		s.advance();
		if (lengthToOutput > 1) {
			os << L",";
		} // end if
		lengthToOutput--;
	} // end while
} // outputHelper

template <class T>
wostream& operator<<(wostream& os, List3<T>& s)
{
// Do not change this operation
#ifdef _DEBUG
	// Output internal representation for the list object
	os << "[" << s.repRZ << "," << s.repQ << "]";
#else

	// When in Release mode produce the abstract representation for
	// the List's string representation 

	os << L"(<";
	// Output items in s.left
	int lengthOfLeft = s.leftLength();
	s.moveToStart();
	s.outputHelper(os, s, lengthOfLeft);

	os << L">,<";
	// Output items in s.right
	int lengthOfRight = s.rightLength();
	s.outputHelper(os, s, lengthOfRight);
	os << L">)";

	// Reset List's fence to original location
	s.moveToStart();
	while (lengthOfLeft > 0) {
		//! updates s, lengthOfLeft
		//! maintains s.left * s.right = #s.left * #s.right and 
		//!           |s.left| + lengthToOutput = #lengthToOutput
		//! decreases lengthOfLeft
		s.advance();
		lengthOfLeft--;
	} // end while
#endif

	return os;
}