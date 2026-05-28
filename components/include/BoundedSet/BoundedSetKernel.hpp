#pragma once

/*
	BoundedSet kernel component with primary methods
*/

//-----------------------------------------------------------------------
// Template Class Specification
//-----------------------------------------------------------------------

template <class T, int maxSize>
class BoundedSetKernel
		//! T - type of SetKernel entries
		//! 
		//! Mathematical Model (abstract value and abstract invariant of self):
		//! type SetKernel is modeled by finite set of T
		//! exemplar self
		//! initially 
		//!    ensures: self = {}
{
public: // BoundedSetKernel Specific Operations
	virtual void add (T& x) = 0;
	virtual void remove (T& xFromClient, T& xFromSet) = 0;
	virtual void removeAny (T& x) = 0;
	virtual Boolean contains (T& x) = 0;
	virtual Integer size (void) = 0;
};
