#pragma once

//
// Realization of Set layered on ChainPosition
// author: Dr. Holly
//
#include "Sequence/Sequence4.hpp"
#include "StaticArray/StaticArray1.hpp"

//-----------------------------------------------------------------------
// Template Class Specification
//-----------------------------------------------------------------------

template <class T, Boolean(*areEqual)(T&, T&), Integer(*hashCode)(T&)>
class Set2 : public StdOps<Set2<T, areEqual, hashCode>>
		//! Set is modeled by FiniteSet of T
		//! exemplar self
{
public: // Standard Operations
	Set2 ();
	Set2(const Set2& s) = delete;
	~Set2 ();
	void clear (void);
	void transferFrom (Set2& source);
	Set2& operator = (Set2& rhs);

	// Set2 Specific Operations
	void add (T& x);
	void remove (T& xFromClient, T& xFromSet);
	void removeAny (T& x);
	Boolean contains (T& x);
	Integer size (void);

	friend wostream& operator<< <T, areEqual, hashCode>(wostream& os, Set2& s);
		//! updates os
		//! restores s

private: // Representation

	typedef Sequence4 <T> SequenceOfT;

	enum { lowerBound = 0, upperBound = 10882, arraySize = 10883};
	typedef StaticArray1 <SequenceOfT, lowerBound, upperBound> ArrayOfSequences;

	ArrayOfSequences map;
	Integer mapSize;
};

//-----------------------------------------------------------------------
// Member Function Implementations
//-----------------------------------------------------------------------



//-----------------------------------------------------------------------
// Exported Operations
//-----------------------------------------------------------------------


// convention: chain == smartPosition

template <class T, Boolean(*areEqual)(T&, T&), Integer(*hashCode)(T&)>
Set2<T, areEqual, hashCode>::Set2 ()
{
}	// Set2

//-----------------------------------------------------------------------

template <class T, Boolean(*areEqual)(T&, T&), Integer(*hashCode)(T&)>
Set2<T, areEqual, hashCode>::~Set2 ()
{
}	// ~Set2

//-----------------------------------------------------------------------

template <class T, Boolean(*areEqual)(T&, T&), Integer(*hashCode)(T&)>
void Set2<T, areEqual, hashCode>::clear(void)
{
	map.clear();
	mapSize = 0;
}	// clear

//-----------------------------------------------------------------------

template <class T, Boolean(*areEqual)(T&, T&), Integer(*hashCode)(T&)>
void Set2<T, areEqual, hashCode>::transferFrom(Set2& source)
{
	map.transferFrom(source.map);
	mapSize.transferFrom(source.mapSize);
} // transferFrom

//-----------------------------------------------------------------------

template <class T, Boolean(*areEqual)(T&, T&), Integer(*hashCode)(T&)>
Set2<T, areEqual, hashCode>& Set2<T, areEqual, hashCode>::operator = (Set2& rhs)
{
	map = rhs.map;
	mapSize = rhs.mapSize;

	return (*this);
} // operator =

//-----------------------------------------------------------------------

template <class T, Boolean(*areEqual)(T&, T&), Integer(*hashCode)(T&)>
void Set2<T, areEqual, hashCode>::add (T& x)
{
	Integer index = hashCode(x) % arraySize;
	//wcout << x << endl;
	map[index].add(0, x);
	mapSize++;
	if (mapSize % 1000 == 0) {
		wcout << mapSize << endl;
	}
}	// add

//-----------------------------------------------------------------------

template <class T, Boolean(*areEqual)(T&, T&), Integer(*hashCode)(T&)>
void Set2<T, areEqual, hashCode>::remove (T& xFromClient, T& xFromSet)
{
	Integer index = hashCode(xFromClient) % arraySize;
	Integer position;

	while (!areEqual(map[index].entry(position), xFromClient)) {
		position++;
	} // end while
	map[index].remove(position, xFromSet);
	mapSize--;
}	// remove

//-----------------------------------------------------------------------

template <class T, Boolean(*areEqual)(T&, T&), Integer(*hashCode)(T&)>
void Set2<T, areEqual, hashCode>::removeAny (T& x)
{
	Integer index;

	while (map[index].length() == 0) {
		index++;
	} // end while
	map[index].remove(0, x);
	mapSize--;
}	// removeAny

//-----------------------------------------------------------------------

template <class T, Boolean(*areEqual)(T&, T&), Integer(*hashCode)(T&)>
Boolean Set2<T, areEqual, hashCode>::contains (T& x)
{
	Integer index = hashCode(x) % arraySize;
	Integer bucketSize = map[index].length();
	Integer position = 0;

	while ((position < bucketSize) && !areEqual(map[index].entry(position), x)) {
		position++;
	} // end while
	return (position < bucketSize);
}	// contains

//-----------------------------------------------------------------------

template <class T, Boolean(*areEqual)(T&, T&), Integer(*hashCode)(T&)>
Integer Set2<T, areEqual, hashCode>::size (void)
{
	return mapSize;
}	// size

//-----------------------------------------------------------------------

template <class T, Boolean(*areEqual)(T&, T&), Integer(*hashCode)(T&)>
wostream& operator<<(wostream& os, Set2<T, areEqual, hashCode>& s)
{
	Set2<T, areEqual, hashCode> temp;

	os << L"{";
	for (int k = 0, z = s.size(), lastItem = z - 1; k < z; k++) {
		T x;

		s.removeAny(x);
		os << x;
		temp.add(x);
		if (k < lastItem) {
			os << L",";
		} // end if
	} // end for
	os << L"}";

	s.transferFrom(temp);
	return os;
} // operator<<