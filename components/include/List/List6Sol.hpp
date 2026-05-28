#pragma once
#pragma warning( disable : 4716; disable : 4172 )
/*  TODO: put your name as the author
	Author:
*/
#include "List/ListKernel.hpp"
#include "PreemptableQueue/PreemptableQueue1.hpp"

//-----------------------------------------------------------------------
// template Class Specification
//-----------------------------------------------------------------------

template <class T>
class List6 : public StdOps<List6<T>>, public ListKernel<List6<T>, T>

{
public: // Standard Operations
	List6();
	List6(const List6& s) = delete;
	~List6();
	void clear(void);
	void transferFrom(List6& source);
	List6& operator = (List6& rhs);

	// List6 Specific Operations
	void moveToStart(void);
	void moveToFinish(void);
	void advance(void);
	void addRightFront(T& x);
	void removeRightFront(T& x);
	T& rightFront(void);
	void replaceRightFront(T& x);
	void swapRights(List6& otherS);
	Integer leftLength(void);
	Integer rightLength(void);

	friend wostream& operator<< <T>(wostream& os, List6<T>& s);
	//! updates os
	//! restores s

private: // Representation
	typedef PreemptableQueue1<T> PQueueOfT;

	PQueueOfT qL;
	PQueueOfT qR;
	//! correspondence:
	//! self.left = rev(qL) and self.right = qR
	//! 
	//! Example: abstract value of self = (<11,22,33>,<44,55>)
	//! qL = <33,22,11>
	//! qR = <44,55>
	//! So: self = (rev(qL),qR) = (<11,22,33>,<44,55>)
	//! 
	//! representation invariant: true

	// Private Utility Operations
	void List6<T>::outputHelper(wostream& os, List6<T>& s, Integer lengthToOutput);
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
List6<T>::List6 ()
{
}	// List6

//-----------------------------------------------------------------------

template <class T>
List6<T>::~List6 ()
{
}	// ~List6

//-----------------------------------------------------------------------

template <class T>
void List6<T>::transferFrom(List6& source)
{
	// TODO: Finish me
	qL.transferFrom(source.qL);
	qR.transferFrom(source.qR);
} // transferFrom

//-----------------------------------------------------------------------

template <class T>
List6<T>& List6<T>::operator = (List6& rhs)
{
	// TODO: Finish me
	qL = rhs.qL;
	qR = rhs.qR;
	return *this;
} // operator =

//-----------------------------------------------------------------------

template <class T>
void List6<T>::clear (void)
{
	// TODO: Finish me
	qL.clear();
	qR.clear();
}	// clear

//-----------------------------------------------------------------------

template <class T>
void List6<T>::moveToStart (void)
{
	// TODO: Finish me - Optional
	//! self = (<11,22,33>,<44,55>)
	//! qL = <33,22,11>
	//! qR = <44,55>
	while(qL.length() > 0) {
		//! updates qL, qR
		//! maintains rev(qL) * qR = rev(#qL) * #qR
		//! decreases |qL|
		T x;
		qL.dequeue(x);
		qR.inject(x);
	} // end while
	// #qL = <33,22,11> and #qR = <44,55>
	// self = (<11,22,33>,<44,55>) qL = <33,22,11> qR = <44,55> rev(qL) * qR = rev(#qL) * #qR
	// self = (<11,22>,<33,44,55>) qL = <22,11> qR = <33,44,55> rev(qL) * qR = rev(#qL) * #qR
	// self = (<11>,<22,33,44,55>) qL = <11> qR = <22,33,44,55> rev(qL) * qR = rev(#qL) * #qR
	// self = (<>,<22,33,44,55>) qL = <> qR = <11,22,33,44,55>  rev(qL) * qR = rev(#qL) * #qR
}	// moveToStart

//-----------------------------------------------------------------------

template <class T>
void List6<T>::moveToFinish (void)
{
	// TODO: Finish me - Required
	while (qR.length() > 0) {
		//! updates qL, qR
		//! maintains rev(qL) * qR = rev(#qL) * #qR
		//! decreases |qR|
		T x;
		qR.dequeue(x);
		qL.inject(x);
	} // end while
}	// moveToFinish

//-----------------------------------------------------------------------

template <class T>
void List6<T>::advance (void)
{
	// TODO: Finish me - Required
	T x;
	qR.dequeue(x);
	qL.inject(x);
}	// advance

//-----------------------------------------------------------------------

template <class T>
void List6<T>::addRightFront (T& x)
{
	// TODO: Finish me - Required
	qR.inject(x);
}	// addRightFront

//-----------------------------------------------------------------------

template <class T>
void List6<T>::removeRightFront (T& x)
{
	// TODO: Finish me
	qR.dequeue(x);
}	// removeRightFront

//-----------------------------------------------------------------------

template <class T>
T& List6<T>::rightFront(void)
{
	// TODO: Finish me
	return qR.front();  // A return is required, this one is incorrect, here only to avoid compiler error
}  // rightFront


//-----------------------------------------------------------------------

template <class T>
void List6<T>::replaceRightFront (T& x)
{
	// TODO: Finish me
	qR.replaceFront(x);
} // replaceRightFront

//-----------------------------------------------------------------------

template <class T>
void List6<T>::swapRights (List6& s)
{
	// TODO: Finish me
	PQueueOfT temp;
	temp.transferFrom(s.qR);
	s.qR.transferFrom(qR);
	qR.transferFrom(temp);
}	// swapRights

//-----------------------------------------------------------------------

template <class T>
Integer List6<T>::leftLength (void)
{
	// TODO: Finish me
	return qL.length();
}	// leftLength

//-----------------------------------------------------------------------

template <class T>
inline Integer List6<T>::rightLength (void)
{
	// TODO: Finish me
	return qR.length();
}	// rightLength

//-----------------------------------------------------------------------

template <class T>
void List6<T>::outputHelper(wostream& os, List6<T>& s, Integer lengthToOutput)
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
		// Tracing Table for outputHelper:
		// #lengthToOutput = 3
		// self = (<>,<11,22,33,44,55>), |s.left| = 0, lengthToOutput = 3
		// self = (<11>,<22,33,44,55>),  |s.left| = 1, lengthToOutput = 2
		// self = (<11,22>,<33,44,55>),  |s.left| = 2, lengthToOutput = 1
		// self = (<11,22,33>,<44,55>),  |s.left| = 3, lengthToOutput = 0
		os << s.rightFront();
		s.advance();
		if (lengthToOutput > 1) {
			os << L",";
		} // end if
		lengthToOutput--;
	} // end while
} // outputHelper

//-----------------------------------------------------------------------

template <class T>
wostream& operator<<(wostream& os, List6<T>& s)
{
	// Do not change this operation
#ifdef _DEBUG
	// When in Debug mode produce the internal representation for
	// the Lists' string representation 
	os << "[" << s.qL << "," << s.qR << "]";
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