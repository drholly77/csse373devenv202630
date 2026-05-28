#pragma once

/*
	BoundedSequence kernel component with primary methods
*/

//-----------------------------------------------------------------------
// Template Class Specification
//-----------------------------------------------------------------------

template <class BoundedSequenceOfT, class T, int maxLength>
class BoundedSequenceKernel
		//! BoundedSequenceOfT - type BoundedSequenceX<T>, where X is an implementation number
		//! T - type of BoundedSequenceKernel entries
		//! maxLength - max size of list allowed
		//! 
		//! Mathematical Model (abstract value and abstract invariant of self):
		//! type BoundedSequenceKernel is modeled by string of T
		//! exemplar self
		//! initially 
		//!    ensures: self = <>
		//! constraint |self| <= maxLength
{
public: // BoundedSequence Specific Operations
	virtual void add(Integer pos, T& x) = 0;
	virtual void remove(Integer pos, T& x) = 0;
	virtual void replaceEntry(Integer pos, T& x) = 0;
	virtual T& entry(Integer pos) = 0;
	virtual void append(BoundedSequenceOfT& sToAppend) = 0;
	virtual void split(Integer pos, BoundedSequenceOfT& receivingS) = 0;
	virtual Integer length(void) = 0;
	virtual Integer remainingCapacity(void) = 0;
};
