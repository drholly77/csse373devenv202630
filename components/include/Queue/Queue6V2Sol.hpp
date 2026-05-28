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
	// representation invariant: 
	//    (|rev(sf) * sr| > 0 -> |sf| = 1) and
	//    (|rev(sf) * sr| = 0 -> |sf| = 0)
	// 

	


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
	readyStacksStateForDequeue();
}	// enqueue

//-----------------------------------------------------------------------

template <class T>
void Queue6<T>::dequeue (T& x)
{
	sf.pop(x);
	readyStacksStateForDequeue();
}	// dequeue

//-----------------------------------------------------------------------

template <class T>
void Queue6<T>::replaceFront(T& x)
{
	sf.replaceTop(x);
}	// replaceFront

//-----------------------------------------------------------------------

template <class T>
T& Queue6<T>::front(void)
{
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