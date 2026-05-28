#pragma once
/*
   Queue Inject Capability 
   Author: RHIT CSSE
*/

template <class T, class QueueOfT>
class InjectCapability1 : public QueueOfT
{
public:
	void inject (T& x);
};

//------------------------------------------------------------------
// Exported Operations
//------------------------------------------------------------------

template <class T, class QueueOfT>
void InjectCapability1<T, QueueOfT>::inject(T& x) 
//! updates self
//! clears x
//! ensures: self = <#x> * #self
{
	QueueOfT t;

	t.enqueue(x);
	while (self.length() > 0) {
		//! updates self, t
		//! maintains t * self = #t * #self
		//! decreases |self|
		T y;
	
		self.dequeue(y);
		t.enqueue(y);
	} // end while
	self.transferFrom(t);
}	// inject

