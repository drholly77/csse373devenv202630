#pragma once
/*
   Queue Inject Capability 
   Author: RHIT CSSE
*/

template <class T, class StackOfT>
class InjectBottomCapability1 : public StackOfT
{
public:
	void injectBottom (T& x);
};

//------------------------------------------------------------------
// Exported Operations
//------------------------------------------------------------------

template <class T, class StackOfT>
void InjectBottomCapability1<T, StackOfT>::injectBottom(T& x)
//! updates self
//! clears x
//! ensures: self = #self * <#x>
{
	if (self.length() == 0) {
		self.push(x);
	}
	else {
		T y;
		self.pop(y);
		self.injectBottom(x);
		self.push(y);
	}
}

