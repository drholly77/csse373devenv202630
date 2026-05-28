#pragma once
/*
   Queue Reverse Capability 
   Author: RHIT CSSE
*/

template <class T, class QueueOfT>
class ReverseCapability1 : public QueueOfT
{
public:
	void reverse ();
};

//------------------------------------------------------------------
// Exported Operations
//------------------------------------------------------------------

template <class T, class QueueOfT>
void ReverseCapability1<T, QueueOfT>::reverse() 
//! updates self
//! ensures: self = rev(#self)
//! decreases |giver|
{
	if (self.length() > 0) {
		T y;
		self.dequeue(y);
		reverse(); 
		self.enqueue(y);
	} 
}	// reverse

