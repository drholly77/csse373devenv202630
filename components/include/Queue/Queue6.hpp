#pragma once

/*
	Realization of Queue using List
	Author: Dr. Holly
*/

#include "Queue/QueueKernel.hpp"
#include "Stack/Stack1.hpp"

//-----------------------------------------------------------------------
// Template Class Specification
//-----------------------------------------------------------------------

template <class T>
class Queue6 : public StdOps<Queue6<T>>, public QueueKernel<T>
{
public: // Standard Operations
	Queue6 ();
	Queue6(const Queue6& s) = delete;
	~Queue6 ();
	void clear (void);
	void transferFrom (Queue6& source);
	Queue6& operator = (Queue6& rhs);

	// Queue6 Specific Operations
	void enqueue (T& x);
	void dequeue (T& x);
	void replaceFront (T& x);
	T& front(void);
	Integer length (void);

	friend wostream& operator<< <T> (wostream& os, Queue6<T>& q);
		//! updates os
		//! restores q

private:// Representation

	typedef Stack1 <T> StackOfT;
	StackOfT sf;
	StackOfT sr;

	// correspondence: self = rev(sf) * sr
	// representation invariant: true
	// 
	// rep invariant of true means that there are no 
	// restrictions on the values of sf and sr
	// 
	//! Example illustrating the correspondence for an IntegerQueue
	//! if:
	//!    self = <11,33,55,77,99>
	//! Try dividing up the items into sf and sr as the following:
	//! 
	//!             55
	//!    11       77
	//!    33       99
	//!   ----     ----
	//!    sf       sr
	//!
	//! Recall that Stack's model is not vertical, it's horizontal.
	//! By inspecting the contract for Stack's push an pop operations, 
	//! we see that the top of a Stack is on the left end, i.e., 
	//! push/pop work on the left end of the of the String of items
	//! 
	//! So taking the veritcal abstract values and 
	//! laying them over on their left side gives us:
	//!    sf = <11,33> 
	//!    sr = <55,77,99>
	//! 
	//! 
	//! Attempt #1) For the correspondence try: 
	//!    sf * sr
	//! So:
	//!    sf = <11,33> 
	//!    sr = <55,77,99>
	//!    sf * sr = <11,33> * <55,77,99>
	//!            = <11,33,55,77,99> 
	//!              Which is equal to our abstract queue's example value 
	//!    So far so good, but this is not the "slinky" method because 
	//!    when 55 is popped off sr and pushed onto sf, we get:
	//!    sf = <55,11,33> 
	//!    sr = <77,99>
	//! 
	//!    And using the correspondence: 
	//!    sf * sr = <55,11,33> * <77,99> 
	//!            = <33,11,55,77,99> 
	//!            /= <11,33,55,77,99> 
	//!               Which is not equal to our abstract queue's example value
	//! 
	//! So Attempt #1 fails because we cannot use the "slinky" method of simply poping off of one
	//! stack and pushing onto the other stack
	//! 
	//! 
	//! Attempt #2) For the correspondence try: 
	//!    rev(sf) * sr 
	//! So:
	//!    sf = <33,11> 
	//!    sr = <55,77,99>
	//!    rev(sf) * sr = rev(<33,11>) * <55,77,99>
	//!                 = <11,33> * <55,77,99>
	//!                 = <11,33,55,77,99> 
	//!                   Which is equal to our abstract queue's example value
	//!    So far so good, now let's try to pop sr and push onto sf, i.e., let's
	//!    apply te "slinky" method  
	//!    Popping sr gives us 55, pushing 55 onto sf gives us:
	//!    sf = <55,33,11> 
	//!    sr = <77,99>
	//!    Now apply the correspondence:
	//!    rev(sf) * sr = rev(<55,33,11>) * <77,99>
	//!                 = <11,33,55> * <77,99>
	//!                 = <11,33,55,77,99> 
	//!                   Which is equal to our abstract queue's example value
	//! Success, attempt #2 allows us to use the "slinky" method
	//! 
	//! 
	//! Attempt #3) For the correspondence try: 
	//!    sf * rev(sr)
	//! So:
	//!    sf = <11,33> 
	//!    sr = <99,77,55>
	//!    sf * rev(sr) = <11,33> * <55,77,99>
	//!                 = <11,33,55,77,99> 
	//!                   Which is equal to our abstract queue's example value
	//!    So far so good, but this is not the "slinky" method because 
	//!    when 99 is popped off sr and pushed onto sf, we get:
	//!    sf = <99,11,33> 
	//!    sr = <77,55>
	//! 
	//!    And using the correspondence: 
	//!    sf * rev(sr) = <99,11,33> * <55,77>
	//!                 = <99,11,33,55,77>
	//!                /= <11,33,55,77,99> 
	//!                   Which is not equal to our abstract queue's example value
	//! So Attempt #3 fails because we cannot use the "slinky" method of simply poping off of one
	//! stack and pushing onto the other stack


private: // Local Operations
	void readyStacksStateForDequeue(void);
};

//-----------------------------------------------------------------------
// Member Function Implementations
//-----------------------------------------------------------------------

//-----------------------------------------------------------------------
// Local Operations
//-----------------------------------------------------------------------

template <class T>
void Queue6<T>::readyStacksStateForDequeue(void)
//! updates sf, sr
//! requires: |sf| + |sr| > 0
//! ensures: rev(#sf) * #sr = rev(sf) * sr and |sf| = 1
{
	if (sf.length() == 0) {
		T y;
		sr.pop(y);
		sf.push(y);
	}
	else {
		while (sf.length() > 1) {
			T y;
			sf.pop(y);
			sr.push(y);
		}
	}
}   // readyStacksStateForDequeue

//-----------------------------------------------------------------------
// Exported Operations
//-----------------------------------------------------------------------

template <class T>
Queue6<T>::Queue6()
{
}	// Queue6

//-----------------------------------------------------------------------

template <class T>
Queue6<T>::~Queue6()
{
}	// ~Queue6

//-----------------------------------------------------------------------

template <class T>
void Queue6<T>::clear(void)
{
	sf.clear();
	sr.clear();
}	// clear

//-----------------------------------------------------------------------

template <class T>
void Queue6<T>::transferFrom (Queue6& source)
{
	sf.transferFrom(source.sf);
	sr.transferFrom(source.sr);
}

//-----------------------------------------------------------------------

template <class T>
Queue6<T>& Queue6<T>::operator = (Queue6& rhs)
{
	sf = rhs.sf;
	sr = rhs.sr;
	return *this;
} // operator =

//-----------------------------------------------------------------------

template <class T>
void Queue6<T>::enqueue (T& x)
{
	while (sr.length() > 0) {
		T y;
		sr.pop(y);
		sf.push(y);
	}
	sr.push(x);
}	// enqueue

//-----------------------------------------------------------------------

template <class T>
void Queue6<T>::dequeue (T& x)
{
	readyStacksStateForDequeue();
	sf.pop(x);
}	// dequeue

//-----------------------------------------------------------------------

template <class T>
void Queue6<T>::replaceFront(T& x)
{
	readyStacksStateForDequeue();
	sf.replaceTop(x);
}	// replaceFront

//-----------------------------------------------------------------------

template <class T>
T& Queue6<T>::front(void)
{
	readyStacksStateForDequeue();
	return sf.top();
}  // front

//-----------------------------------------------------------------------

template <class T>
Integer Queue6<T>::length (void)
{
	return sf.length() + sr.length();
}	// length

//-----------------------------------------------------------------------

template <class T>
wostream& operator<<(wostream& os, Queue6<T>& q)
{
#ifdef _DEBUG
	os << "[" << q.sf << "," << q.sr << "]" << endl;
#else
	os << L"<";
	for (int k = 0, z = q.length(), lastItem = z - 1; k < z; k++) {
		T x;

		q.dequeue(x);
		os << x;
		q.enqueue(x);
		if (k < lastItem) {
			os << L",";
		} // end if
	} // end for
	os << L">";
#endif
	return os;
}

/*  Three different examples of how to divide up 
    the items of the abstract queue into sf and sr

	sf = <99,77,55,33,11>	sr = <>
	self = rev(sf) * sr = <11,33,55,77,99>

	sf = <33,11>	sr = <55,77,99>
	self = rev(sf) * sr = <11,33,55,77,99>

	sf = <>	sr = <11,33,55,77,99>
	self = rev(sf) * sr = <11,33,55,77,99> 
*/