#pragma once
#pragma warning( disable : 4716; disable : 4172 )
/*  TODO: put your name as the author
	Author:
*/
#include "List/ListKernel.hpp"
#include "PreemptableQueue\PreemptableQueue1.hpp"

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
} // transferFrom

//-----------------------------------------------------------------------

template <class T>
List6<T>& List6<T>::operator = (List6& rhs)
{
	return *this;
} // operator =

//-----------------------------------------------------------------------

template <class T>
void List6<T>::clear (void)
{
}	// clear

//-----------------------------------------------------------------------

template <class T>
void List6<T>::moveToStart (void)
{
}	// moveToStart

//-----------------------------------------------------------------------

template <class T>
void List6<T>::moveToFinish (void)
{
}	// moveToFinish

//-----------------------------------------------------------------------

template <class T>
void List6<T>::advance (void)
{
}	// advance

//-----------------------------------------------------------------------

template <class T>
void List6<T>::addRightFront (T& x)
{
}	// addRightFront

//-----------------------------------------------------------------------

template <class T>
void List6<T>::removeRightFront (T& x)
{
}	// removeRightFront

//-----------------------------------------------------------------------

template <class T>
T& List6<T>::rightFront(void)
{
	// Modify this return statement as needed to implement the correct functionality
	return T();				 
}  // rightFront


//-----------------------------------------------------------------------

template <class T>
void List6<T>::replaceRightFront (T& x)
{
} // replaceRightFront

//-----------------------------------------------------------------------

template <class T>
void List6<T>::swapRights (List6& s)
{
}	// swapRights

//-----------------------------------------------------------------------

template <class T>
Integer List6<T>::leftLength (void)
{
	// Modify this return statement as needed to implement the correct functionality
	return -1;
}	// leftLength

//-----------------------------------------------------------------------

template <class T>
inline Integer List6<T>::rightLength (void)
{
	// Modify this return statement as needed to implement the correct functionality
	return -1;
}	// rightLength

//-----------------------------------------------------------------------
// Do not modify the operations below this line.  
// They are used in the implementation of operator<< 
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