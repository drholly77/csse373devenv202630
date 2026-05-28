#pragma once
#pragma warning( disable : 4716; disable : 4172 )
#include "List/ListKernel.hpp"

/*
	Realization of List using C++ Nodes and Pointers
*/

template <class T>
class List0 : public StdOps<List0<T>>, public ListKernel<List0<T>, T>
{
public: // Standard Operations
	List0 ();
	List0(const List0& s) = delete;
	~List0 ();
	void clear (void);
	void transferFrom (List0& source);
	List0& operator = (List0& rhs);

	// List0 Specific Operations
	void moveToStart (void);
	void moveToFinish (void);
	void advance (void);
	void addRightFront (T& x);
	void removeRightFront (T& x);
	T& rightFront(void);
	void replaceRightFront (T& x);
	void swapRights (List0& otherS);
	Integer leftLength (void);
	Integer rightLength (void);

	friend wostream& operator<< <T>(wostream& os, List0<T>& s);
		//! updates os
		//! restores s

private: // Representation

	class NodeRecord {
	public:
		T value;
		NodeRecord* next;
	};

	NodeRecord* head;
	Integer lengthOfLeft;

public:
	//
	// Declare a public static int
	// Keeps track of current number of allocated nodes
	// Unit tests will check nodeCount
	//
	static int nodeCount;

private: // Local Operations

	//
	// These 3 helper operations (countNodes, copyNodes, and reclaimAllNodes) 
	// are all written using recursion
	// As part of your L5 submission, you must change thier implementation 
	// to use iteration
	//
	Integer countNodes(NodeRecord* p);
	void copyNodes(NodeRecord*& toHead, NodeRecord* fromHead);
	void reclaimAllNodes(NodeRecord*& p);

private: // Local helper operation for operator <<, do not change this operation
	void outputHelper(wostream& os, List0<T>& s, Integer lengthToOutput);
};

//-----------------------------------------------------------------------
// Member Function Implementations
//-----------------------------------------------------------------------


//-----------------------------------------------------------------------
// Local Operations
//-----------------------------------------------------------------------

// Initialize nodeCount
template <class T>
int List0<T>::nodeCount = 0;

// The new and delete macros below do two jobs: 

// new a node and increment nodeCount
#define new(dataType) new dataType; nodeCount++;
// delete a node and decrement nodeCount
#define delete(dataType) delete dataType; nodeCount--;


template <class T>
Integer List0<T>::countNodes(NodeRecord* p)
// ensures: countNodes = number of nodes in linked list starting with node located at address p;
{
	//
	// TODO: Change this from a recursive operation to an iterative operation
	//
	if (p != NULL) {
		return countNodes(p->next) + 1;
	}
	else {
		return 0;
	} // end if
}	// countNodes

//-----------------------------------------------------------------------

template <class T>
void List0<T>::copyNodes(NodeRecord*& toP, NodeRecord* fromP)
{
	//
	// TODO: Change this from a recursive operation to an iterative operation
	//
	if (fromP == NULL) {
		toP = NULL;
	}
	else {
		toP = new(NodeRecord);

		toP->value = fromP->value;
		copyNodes(toP->next, fromP->next);
	} // end if
} // copyNodes

//-----------------------------------------------------------------------

template <class T>
void List0<T>::reclaimAllNodes(NodeRecord*& p)
// ensures: p = NULL;
{
	//
	// TODO: Change this from a recursive operation to an iterative operation
	//
	if (p != NULL) {
		reclaimAllNodes(p->next);
		delete(p);
	} // end if
}	// reclaimAllNodes

//-----------------------------------------------------------------------
// Exported Operations
//-----------------------------------------------------------------------

template <class T>
List0<T>::List0 ()
{
	// TODO: Finish me
}	// List0

//-----------------------------------------------------------------------

template <class T>
List0<T>::~List0 ()
{
	// TODO: Finish me
}	// ~List0

//-----------------------------------------------------------------------

template <class T>
void List0<T>::clear(void)
{
	// TODO: Finish me
}	// clear

//-----------------------------------------------------------------------

template <class T>
void List0<T>::transferFrom(List0& source)
{
	// TODO: Finish me
}

//-----------------------------------------------------------------------

template <class T>
List0<T>& List0<T>::operator = (List0& rhs)
{
	// TODO: Finish me
	return *this;
} // operator =

//-----------------------------------------------------------------------

template <class T>
void List0<T>::moveToStart (void)
{
	// TODO: Finish me
}	// moveToStart

//-----------------------------------------------------------------------

template <class T>
void List0<T>::moveToFinish (void)
{
	// TODO: Finish me
}	// moveToFinish

//-----------------------------------------------------------------------

template <class T>
void List0<T>::advance (void)
{
	// TODO: Finish me
}	// advance

//-----------------------------------------------------------------------

template <class T>
void List0<T>::addRightFront (T& x)
{
	//
	// TODO: Nothing - this one has been completed
	//
	NodeRecord* newNode = new(NodeRecord);

	newNode->value.transferFrom(x);
	newNode->next = NULL;

	if (lengthOfLeft == 0) {
		newNode->next = head;
		head = newNode;
	}
	else {
		Integer numNodesToHop = lengthOfLeft - 1;
		NodeRecord* p = head;

		while (numNodesToHop > 0) {
			p = p->next;
			numNodesToHop--;
		}
		newNode->next = p->next;
		p->next = newNode;
	}
}	// addRightFront

//-----------------------------------------------------------------------

template <class T>
void List0<T>::removeRightFront (T& x)
{
	// TODO: Finish me
}	// removeRightFront

//-----------------------------------------------------------------------

template <class T>
T& List0<T>::rightFront(void)
{	// TODO: Finish me
	//       You must end this with a 'return' 
	//       The return below is here so that this operation will compile correctly
	return T();
}  // rightFront


//-----------------------------------------------------------------------

template <class T>
void List0<T>::replaceRightFront (T& x)
{
	// TODO: Finish me
} // replaceRightFront

//-----------------------------------------------------------------------

template <class T>
void List0<T>::swapRights (List0& s)
{
	// TODO: Finish me
}	// swapRights

//-----------------------------------------------------------------------

template <class T>
Integer List0<T>::leftLength (void)
{
	//
	// TODO: Nothing - this one has been completed
	//
	return lengthOfLeft;
}	// leftLength

//-----------------------------------------------------------------------

template <class T>
inline Integer List0<T>::rightLength (void)
{
	// TODO: Finish me
	return 0;
}	// rightLength

//-----------------------------------------------------------------------

template <class T>
void List0<T>::outputHelper(wostream& os, List0<T>& s, Integer lengthToOutput)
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
		// Tracing Table for outputHelper:
		// #lengthToOutput = 3
		// self = (<>,<11,22,33,44,55>), |s.left| = 0, lengthToOutput = 3
		// self = (<11>,<22,33,44,55>),  |s.left| = 1, lengthToOutput = 2
		// self = (<11,22>,<33,44,55>),  |s.left| = 2, lengthToOutput = 1
		// self = (<11,22,33>,<44,55>),  |s.left| = 3, lengthToOutput = 0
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
wostream& operator<<(wostream& os, List0<T>& s)
{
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
	return os;
}