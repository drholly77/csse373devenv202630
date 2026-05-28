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
	static int nodeCount;

private: // Local Operations
	Integer countNodes(NodeRecord* p);
	void copyNodes(NodeRecord*& toHead, NodeRecord* fromHead);
	void reclaimAllNodes(NodeRecord*& p);
	void getAddressToMove(NodeRecord* startingNode, Integer countToMoveNode, NodeRecord*& theAddress);

private: // Local helper operation for operator <<
	void outputHelper(wostream& os, List0<T>& s, Integer lengthToOutput);
};

//-----------------------------------------------------------------------
// Member Function Implementations
//-----------------------------------------------------------------------


//-----------------------------------------------------------------------
// Local Operations
//-----------------------------------------------------------------------

// Declare a public static int
// Keeps track of current number of allocated nodes
// Unit tests will check nodeCount
template <class T>
int List0<T>::nodeCount = 0;

// These macros do two jobs: 
// 1) new (or delete) a node
// 2) update the nodeCount
#define new(dataType) new dataType; nodeCount++;
#define delete(dataType) delete dataType; nodeCount--;


template <class T>
Integer List0<T>::countNodes(NodeRecord* p)
// ensures: countNodes = number of nodes in linked list starting with node located at address p;
{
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
	head = NULL;
	lengthOfLeft = 0;
}	// List0

//-----------------------------------------------------------------------

template <class T>
List0<T>::~List0 ()
{
	reclaimAllNodes(head);
}	// ~List0

//-----------------------------------------------------------------------

template <class T>
void List0<T>::clear(void)
{
	reclaimAllNodes(head);
	lengthOfLeft = 0;
	head = NULL;
}	// clear

//-----------------------------------------------------------------------

template <class T>
void List0<T>::transferFrom(List0& source)
{
	reclaimAllNodes(head);
	head = source.head;
	lengthOfLeft = source.lengthOfLeft;
	source.head = NULL;
	source.lengthOfLeft = 0;
}

//-----------------------------------------------------------------------

template <class T>
List0<T>& List0<T>::operator = (List0& rhs)
{
	reclaimAllNodes(head);
	copyNodes(head, rhs.head);
	lengthOfLeft = rhs.lengthOfLeft;
	return *this;
} // operator =

//-----------------------------------------------------------------------

template <class T>
void List0<T>::moveToStart (void)
{
	lengthOfLeft = 0;
}	// moveToStart

//-----------------------------------------------------------------------

template <class T>
void List0<T>::moveToFinish (void)
{
	lengthOfLeft = countNodes(head);
}	// moveToFinish

//-----------------------------------------------------------------------

template <class T>
void List0<T>::advance (void)
{
	lengthOfLeft++;
}	// advance

//-----------------------------------------------------------------------

template <class T>
void List0<T>::addRightFront (T& x)
{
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
	NodeRecord* oldNode;

	if (lengthOfLeft == 0) {
		oldNode = head;
		head = head->next;
	}
	else {
		Integer numNodesToHop = lengthOfLeft - 1;
		NodeRecord* p = head;

		while (numNodesToHop > 0) {
			p = p->next;
			numNodesToHop--;
		}
		oldNode = p->next;
		p->next = oldNode->next;
	}
	x.transferFrom(oldNode->value);
	delete(oldNode);
}	// removeRightFront

//-----------------------------------------------------------------------

template <class T>
T& List0<T>::rightFront(void)
{
	Integer numNodesToHop = lengthOfLeft;
	NodeRecord* p = head;

	while (numNodesToHop > 0) {
		p = p->next;
		numNodesToHop--;
	}
	return p->value;
}  // rightFront


//-----------------------------------------------------------------------

template <class T>
void List0<T>::replaceRightFront (T& x)
{
	T temp;
	NodeRecord* oldNode;

	if (lengthOfLeft == 0) {
		oldNode = head;
	}
	else {
		Integer numNodesToHop = lengthOfLeft - 1;
		NodeRecord* p = head;

		while (numNodesToHop > 0) {
			p = p->next;
			numNodesToHop--;
		}
		oldNode = p->next;
	}
	temp.transferFrom(x);
	x.transferFrom(oldNode->value);
	oldNode->value.transferFrom(temp);
} // replaceRightFront

//-----------------------------------------------------------------------
template <class T>
void List0<T>::getAddressToMove(NodeRecord* startingNode, Integer countToMoveNode, NodeRecord*& theAddress) {
	NodeRecord* p = startingNode;

	while (countToMoveNode > 0) {
		p = p->next;
		countToMoveNode--;
	}
	theAddress = p;
}

template <class T>
void List0<T>::swapRights (List0& s)
{
	NodeRecord* controllerNodeAddressToMove;
	NodeRecord* otherSNodeAddressToMove;
	getAddressToMove(head, lengthOfLeft, controllerNodeAddressToMove);
	getAddressToMove(s.head, s.lengthOfLeft, otherSNodeAddressToMove);


	if (lengthOfLeft == 0) {
		head = otherSNodeAddressToMove;
	}
	else {
		Integer numNodesToHop = lengthOfLeft - 1;
		NodeRecord* p = head;

		while (numNodesToHop > 0) {
			p = p->next;
			numNodesToHop--;
		}
		p->next = otherSNodeAddressToMove;
	}
	if (s.lengthOfLeft == 0) {
		s.head = controllerNodeAddressToMove;
	}
	else {
		Integer numNodesToHop = s.lengthOfLeft - 1;
		NodeRecord* p = s.head;

		while (numNodesToHop > 0) {
			p = p->next;
			numNodesToHop--;
		}
		p->next = controllerNodeAddressToMove;
	}
}	// swapRights

//-----------------------------------------------------------------------

template <class T>
Integer List0<T>::leftLength (void)
{
	return lengthOfLeft;
}	// leftLength

//-----------------------------------------------------------------------

template <class T>
inline Integer List0<T>::rightLength (void)
{
	return countNodes(head) - lengthOfLeft;
}	// rightLength

//-----------------------------------------------------------------------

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

	// When in Release mode produce the abstract representation for
	// the List's string representation 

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