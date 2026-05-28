#pragma once
#include "UnlabeledUndirectedGraph/UnlabeledUndirectedGraphKernel.hpp"
#include "PartitionableArray/PartitionableArray1.hpp"
#include "PartitionableArray/PartitionableArrayChecking.hpp"


/*
	Realization of UnlabeledUndirectedGraph using Adjacency Matrix built on PartionableArray
	Author: Dr. Holly
*/



//-----------------------------------------------------------------------
// Template Class Specification
//-----------------------------------------------------------------------


class UnlabeledUndirectedGraph2 : public StdOps<UnlabeledUndirectedGraph2>, public UnlabeledUndirectedGraphKernel
{
public: // Standard Operations
	UnlabeledUndirectedGraph2 ();
	UnlabeledUndirectedGraph2(const UnlabeledUndirectedGraph2& s) = delete;
	~UnlabeledUndirectedGraph2 ();
	void clear (void);
	void transferFrom (UnlabeledUndirectedGraph2& source);
	UnlabeledUndirectedGraph2& operator = (UnlabeledUndirectedGraph2& rhs);

	// UnlabeledUndirectedGraph2 Specific Operations
	void setNumberOfVertices (Integer nv);
	void addEdge (Integer v1, Integer v2);
	void removeEdge (Integer v1, Integer v2);
	void removeAnyIncidentEdge (Integer v1, Integer& v2);
	void removeAnyEdge (Integer& v1, Integer& v2);
	Integer numberOfVertices ();
	Integer numberOfEdges ();
	Integer degree (Integer v);
	Boolean isEdge (Integer v1, Integer v2);

	friend wostream& operator << (wostream& os, UnlabeledUndirectedGraph2& g);
		//! updates os
		//! restores g

private: // Representation



#ifdef _DEBUG
	static Boolean isInterestingColumn(Boolean& cell) {
		return cell;
	}
	typedef PartitionableArrayChecking1<Boolean, PartitionableArray1<Boolean, isInterestingColumn>> ColumnArray;
	static Boolean isInterestingRow(ColumnArray& column) {
		return column.numberOfInterestingEntries() > 0;
	}
	typedef PartitionableArrayChecking1<ColumnArray, PartitionableArray1<ColumnArray, isInterestingRow>> TwoDArrayOfBoolean;
#else
	static Boolean isInterestingColumn(Boolean& cell) {return cell;}
	typedef PartitionableArray1<Boolean, isInterestingColumn> ColumnArray;
	static Boolean isInterestingRow(ColumnArray& column) {
		return column.numberOfInterestingEntries() > 0;
	}
	typedef PartitionableArray1<ColumnArray, isInterestingRow> TwoDArrayOfBoolean;
#endif
	TwoDArrayOfBoolean adjMatrix;
	Integer vertexCount;
	Integer edgeCount;
};


//-----------------------------------------------------------------------
// Member Function Implementations
//-----------------------------------------------------------------------

//-----------------------------------------------------------------------
// Exported Operations
//-----------------------------------------------------------------------

// convention: adjMatrix 


UnlabeledUndirectedGraph2::UnlabeledUndirectedGraph2()
{
	adjMatrix.setBounds(1, 1);
	adjMatrix[1].setBounds(1, 1);
}	// UnlabeledUndirectedGraph2

//-----------------------------------------------------------------------


UnlabeledUndirectedGraph2::~UnlabeledUndirectedGraph2()
{
}	// ~UnlabeledUndirectedGraph2

//-----------------------------------------------------------------------


void UnlabeledUndirectedGraph2::clear(void)
{
	adjMatrix.clear();
	vertexCount = 0;
	edgeCount = 0;
}	// clear

//-----------------------------------------------------------------------


void UnlabeledUndirectedGraph2::transferFrom(UnlabeledUndirectedGraph2& source)
{
	adjMatrix.transferFrom(source.adjMatrix);
	vertexCount.transferFrom(source.vertexCount);
	edgeCount.transferFrom(source.edgeCount);
} // transferFrom

//-----------------------------------------------------------------------


UnlabeledUndirectedGraph2& 
UnlabeledUndirectedGraph2::operator = (UnlabeledUndirectedGraph2& rhs)
{
	adjMatrix = rhs.adjMatrix;
	vertexCount = rhs.vertexCount;
	edgeCount = rhs.edgeCount;

	return *this;
} // operator =

//-----------------------------------------------------------------------


void UnlabeledUndirectedGraph2::setNumberOfVertices(Integer nv)
{
	vertexCount = nv;
	adjMatrix.setBounds(1, nv);        // create rows
	for (int k = 1; k <= nv; k++) {
		adjMatrix[k].setBounds(1, nv); // create columns
	} // end for
} // setNumberOfVertices


void UnlabeledUndirectedGraph2::addEdge(Integer v1, Integer v2)
{
	adjMatrix[v1][v2] = true;
	adjMatrix[v2][v1] = true;
	edgeCount++;
}	// add

//-----------------------------------------------------------------------


void UnlabeledUndirectedGraph2::removeEdge(Integer v1, Integer v2)
{
	adjMatrix[v1][v2] = false;
	adjMatrix[v2][v1] = false;
	edgeCount--;
}	// remove

//-----------------------------------------------------------------------

void UnlabeledUndirectedGraph2::removeAnyIncidentEdge(Integer v1, Integer& v2)
{
	adjMatrix[v1].giveIndexOfInterestingEntry(v2);
	adjMatrix[v1][v2] = false;
	adjMatrix[v2][v1] = false;
	edgeCount--;
}	// removeAnyIncidentEdge

//-----------------------------------------------------------------------


void UnlabeledUndirectedGraph2::removeAnyEdge(Integer& v1, Integer& v2)
{
	adjMatrix.giveIndexOfInterestingEntry(v1);
	adjMatrix[v1].giveIndexOfInterestingEntry(v2);
	adjMatrix[v1][v2] = false;
	adjMatrix[v2][v1] = false;	
	edgeCount--;
}	// removeAnyEdge

//-----------------------------------------------------------------------


Integer UnlabeledUndirectedGraph2::numberOfVertices(void)
{
	return vertexCount;
}	// numberOfVertices

//-----------------------------------------------------------------------

Integer UnlabeledUndirectedGraph2::numberOfEdges(void)
{
	return edgeCount;
}	// numberOfEdges

//-----------------------------------------------------------------------

Integer UnlabeledUndirectedGraph2::degree(Integer v)
{
	return adjMatrix[v].numberOfInterestingEntries();
} // degree

//-----------------------------------------------------------------------

Boolean UnlabeledUndirectedGraph2::isEdge(Integer v1, Integer v2) {
	Integer lb, ub;
	adjMatrix.getBounds(lb, ub);
	return 
		(1 <= v1) && (v1 <= ub) &&
		(1 <= v2) && (v2 <= ub) && 
		adjMatrix[v1][v2];
} // isEdge

//-----------------------------------------------------------------------

wostream& operator<<(wostream& os, UnlabeledUndirectedGraph2& g)
{
	UnlabeledUndirectedGraph2 temp;

	os << L"({";
	for (int k = 1, z = g.numberOfVertices(), lastItem = z - 1; k <= z; k++) {
		os << k;		
		if (k <= lastItem) {
			os << L",";
		} // end if
	} // end for
	os << L"},{";

	if (g.numberOfVertices() > 0) {
		temp.setNumberOfVertices(g.numberOfVertices());
		Integer v1 = 1;
		while (g.numberOfEdges() > 0) {
			Integer v2 = 1;
			while (g.degree(v1) > 0) {
				if (g.isEdge(v1, v2)) {
					g.removeEdge(v1, v2);
					os << L"{" << v1 << L"," << v2 << L"}";
					if (g.numberOfEdges() > 0) {
						os << L",";
					} // end if
					temp.addEdge(v1, v2);
				} // end if
				v2++;
			} // end while
			v1++;
		} // end while
		g.transferFrom(temp);
	} // end while

	os << L"})";

	return os;
} // operator<<


