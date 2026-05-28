#pragma once
#include "Set/Set1.hpp"
/*
   Get Incident Edge Capability 
   Author: RHIT CSSE
*/


template <class UnlabeledUndirectedGraph>
class IncidentEdgesCapability1 : public UnlabeledUndirectedGraph
{
private:
	static Boolean areEqual(Integer& x1, Integer& x2) { return x1 == x2; }
public:
	typedef Set1<Integer, areEqual> IntegerSet;
	void getIncidentEdges(Integer v1, IntegerSet& incidentEdges);
};

//------------------------------------------------------------------
// Exported Operations
//------------------------------------------------------------------

template <class UnlabeledUndirectedGraph>
void IncidentEdgesCapability1<UnlabeledUndirectedGraph>::
getIncidentEdges(Integer v1, IntegerSet& incidentEdges)
//! restores self, v1
//! replaces incidentEdges
//! ensures: incidentEdges contains all vertices incident with v1
{
	IntegerSet incidentEdgesLocal;
	incidentEdges.clear();
	for (int k = 0, z = UnlabeledUndirectedGraph::degree(v1); k < z; k++) {
		Integer v2, v2Copy;
		UnlabeledUndirectedGraph::removeAnyIncidentEdge(v1, v2);
		v2Copy = v2;
		incidentEdges.add(v2);
		incidentEdgesLocal.add(v2Copy);
	} // end for

	// restore self
	for (int k = 0, z = incidentEdgesLocal.size(); k < z; k++) {
		Integer v2;
		incidentEdgesLocal.removeAny(v2);
		UnlabeledUndirectedGraph::addEdge(v1, v2);
	} // end for
}	// getIncidentEdges

