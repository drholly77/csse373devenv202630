#pragma once
#pragma warning( disable : 4716 )
/*
	Author: Dr. Holly
*/
#include "List\ListKernel.hpp"
#include "Queue\Queue1.hpp"

//-----------------------------------------------------------------------
// template Class Specification
//-----------------------------------------------------------------------

template <class T>
class List2 : public StdOps<List2<T>>, public ListKernel<List2<T>, T>

{
public: // Standard Operations
	List2();
	List2(const List2& s) = delete;
	~List2();
	void clear(void);
	void transferFrom(List2& source);
	List2& operator = (List2& rhs);

	// List2 Specific Operations
	void moveToStart(void);
	void moveToFinish(void);
	void advance(void);
	void addRightFront(T& x);
	void removeRightFront(T& x);
	T& rightFront(void);
	void replaceRightFront(T& x);
	void swapRights(List2& otherS);
	Integer leftLength(void);
	Integer rightLength(void);

	friend wostream& operator<< <T>(wostream& os, List2<T>& s);
	//! updates os
	//! restores s

private: // Representation
	typedef Queue1<T> QueueOfT;

	QueueOfT leftQ;
	QueueOfT rightQ;
	//! correspondence:
	//!	self = leftQ * rightQ
};

//-----------------------------------------------------------------------
// member Function Implementations
//-----------------------------------------------------------------------


//-----------------------------------------------------------------------
// exported Operations
//-----------------------------------------------------------------------

template <class T>
List2<T>::List2()
{
}	// List2

//-----------------------------------------------------------------------

template <class T>
List2<T>::~List2()
{
}	// ~List2

//-----------------------------------------------------------------------

template <class T>
void List2<T>::transferFrom(List2& source)
{
	//! correspondence:
	//!	self = leftQ * rightQ
	//  You get to assume it holds at the beginning of the call to this operation
	//  You must gurantee it holds at the end of the call to this operation
	//  During the execution of this operation it does not have to hold

	leftQ.transferFrom(source.leftQ);
	rightQ.transferFrom(source.rightQ);
} // transferFrom

//-----------------------------------------------------------------------

template <class T>
List2<T>& List2<T>::operator = (List2& rhs)
{
	//! correspondence:
	//!	self = leftQ * rightQ
	//  You get to assume it holds at the beginning of the call to this operation
	//  You must gurantee it holds at the end of the call to this operation
	//  During the execution of this operation it does not have to hold

	leftQ = rhs.leftQ;
	rightQ = rhs.rightQ;
	return *this;
} // operator =

//-----------------------------------------------------------------------

template <class T>
void List2<T>::clear(void)
{
	//! correspondence:
	//!	self = leftQ * rightQ
	//  You get to assume it holds at the beginning of the call to this operation
	//  You must gurantee it holds at the end of the call to this operation
	//  During the execution of this operation it does not have to hold

	leftQ.clear();
	rightQ.clear();
}	// clear

//-----------------------------------------------------------------------

template <class T>
void List2<T>::moveToStart(void)
{
	//! correspondence:
	//!	self = leftQ * rightQ
	//  You get to assume it holds at the beginning of the call to this operation
	//  You must gurantee it holds at the end of the call to this operation
	//  During the execution of this operation it does not have to hold

	for (int k = 0, z = rightQ.length(); k < z; k++) {
		T x;
		rightQ.dequeue(x);
		leftQ.enqueue(x);
	} // end for
	rightQ.transferFrom(leftQ);
}	// moveToStart

//-----------------------------------------------------------------------

template <class T>
void List2<T>::moveToFinish(void)
{
	//! correspondence:
	//!	self = leftQ * rightQ
	//  You get to assume it holds at the beginning of the call to this operation
	//  You must gurantee it holds at the end of the call to this operation
	//  During the execution of this operation it does not have to hold

	for (int k = 0, z = rightQ.length(); k < z; k++) {
		T x;
		rightQ.dequeue(x);
		leftQ.enqueue(x);
	} // end for
}	// moveToFinish

//-----------------------------------------------------------------------

template <class T>
void List2<T>::advance(void)
{
	//! correspondence:
	//!	self = leftQ * rightQ
	//  You get to assume it holds at the beginning of the call to this operation
	//  You must gurantee it holds at the end of the call to this operation
	//  During the execution of this operation it does not have to hold

	T x;
	rightQ.dequeue(x);
	leftQ.enqueue(x);
}	// advance

//-----------------------------------------------------------------------

template <class T>
void List2<T>::addRightFront(T& x)
{
	//! correspondence:
	//!	self = leftQ * rightQ
	//  You get to assume it holds at the beginning of the call to this operation
	//  You must gurantee it holds at the end of the call to this operation
	//  During the execution of this operation it does not have to hold

	QueueOfT tempQ;

	tempQ.enqueue(x);
	for (int k = 0, z = rightQ.length(); k < z; k++) {
		T x;
		rightQ.dequeue(x);
		tempQ.enqueue(x);
	} // end for
	rightQ.transferFrom(tempQ);
}	// addRightFront

//-----------------------------------------------------------------------

template <class T>
void List2<T>::removeRightFront(T& x)
{
	//! correspondence:
	//!	self = leftQ * rightQ
	//  You get to assume it holds at the beginning of the call to this operation
	//  You must gurantee it holds at the end of the call to this operation
	//  During the execution of this operation it does not have to hold

	rightQ.dequeue(x);
}	// removeRightFront

//-----------------------------------------------------------------------

template <class T>
T& List2<T>::rightFront(void)
{
	//! correspondence:
	//!	self = leftQ * rightQ
	//  You get to assume it holds at the beginning of the call to this operation
	//  You must gurantee it holds at the end of the call to this operation
	//  During the execution of this operation it does not have to hold

	return rightQ.front();
}  // rightFront


//-----------------------------------------------------------------------

template <class T>
void List2<T>::replaceRightFront(T& x)
{
	//! correspondence:
	//!	self = leftQ * rightQ
	//  You get to assume it holds at the beginning of the call to this operation
	//  You must gurantee it holds at the end of the call to this operation
	//  During the execution of this operation it does not have to hold

	rightQ.replaceFront(x);
} // replaceRightFront

//-----------------------------------------------------------------------

template <class T>
void List2<T>::swapRights(List2& otherS)
{
	//! correspondence:
	//!	self = leftQ * rightQ
	//  You get to assume it holds at the beginning of the call to this operation
	//  You must gurantee it holds at the end of the call to this operation
	//  During the execution of this operation it does not have to hold

	QueueOfT tempQ;

	tempQ.transferFrom(otherS.rightQ);
	otherS.rightQ.transferFrom(rightQ);
	rightQ.transferFrom(tempQ);
}	// swapRights

//-----------------------------------------------------------------------

template <class T>
inline Integer List2<T>::leftLength(void)
{
	//! correspondence:
	//!	self = leftQ * rightQ
	//  You get to assume it holds at the beginning of the call to this operation
	//  You must gurantee it holds at the end of the call to this operation
	//  During the execution of this operation it does not have to hold

	return leftQ.length();
}	// leftLength

//-----------------------------------------------------------------------

template <class T>
inline Integer List2<T>::rightLength(void)
{
	//! correspondence:
	//!	self = leftQ * rightQ
	//  You get to assume it holds at the beginning of the call to this operation
	//  You must gurantee it holds at the end of the call to this operation
	//  During the execution of this operation it does not have to hold

	return rightQ.length();
}	// rightLength

//-----------------------------------------------------------------------

//-----------------------------------------------------------------------

/*
ReadMe:
	The operation below overloads the stream insertion operator, i.e., the operator <<
	It is used by a client program when the client executes (for example): wcout << s1;
	Where s1 was declared from a List2 instantiation.

	It has two different implementations:
	1) When executed in Release configuration
	This operator will generate the abstract value of the List variable.
	To generate the abstract value, this operation calls 5 of List2's:
	leftLength(), moveToStart(), rightFront(), advance(), rightLength()
	If any of these 5 operations are defective or not implemented, operator << will not work correctly.

	2) When executed in Debug configuration
	This operator will generate the internal representation of the List variable.
	It will call the leftQ and rightQ's stream insertion operator, which will generate the abstract
	value for the 2 Queues.

*/

template <class T>
wostream& operator<<(wostream& os, List2<T>& s)
{
#ifdef _DEBUG
	os << "[" << s.leftQ << "," << s.rightQ << "]";
#else
	os << L"(<";
	int lengthOfLeft = s.leftLength();

	s.moveToStart();
	for (int k = 0, lastItem = lengthOfLeft - 1; k < lengthOfLeft; k++) {
		os << s.rightFront();
		s.advance();
		if (k < lastItem) {
			os << L",";
		} // end if
	}
	os << L">,<";

	int lengthOfRight = s.rightLength();
	for (int k = 0, lastItem = lengthOfRight - 1; k < lengthOfRight; k++) {
		os << s.rightFront();
		s.advance();
		if (k < lastItem) {
			os << L",";
		} // end if
	}
	os << L">)";

	// reset fence to original location
	s.moveToStart();
	for (int k = 0; k < lengthOfLeft; k++) {
		s.advance();
	}
#endif

	return os;
}