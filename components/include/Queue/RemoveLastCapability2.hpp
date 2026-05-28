#pragma once
/*
   Queue Remove Last Capability 
   Author: RHIT CSSE
*/

template <class T, class QueueOfT>
class RemoveLastCapability2 : public QueueOfT
{
public:
	void removeLast (T& x);
};

//------------------------------------------------------------------
// Exported Operations
//------------------------------------------------------------------

template <class T, class QueueOfT>
void RemoveLastCapability2<T, QueueOfT>::removeLast(T& x) 
//! updates self
//! replaces x
//! requires: self /= <>
//! ensures: self = #self[0,|#self|-1) and <x> = #self[|#self|-1,|#self|)
{
	QueueOfT t;

	t.transferFrom(self);
	t.dequeue(x);
	while (t.length() >= 1) {
		//! updates self, t, x
		//! maintains self * <x> * t = #self * <#x> * #t
		//! decreases |t|
		self.enqueue(x);
		t.dequeue(x);
	} // end while
}	// removeLast

