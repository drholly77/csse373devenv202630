#pragma once
#include "Wrapper.h"
#include "Queue/Queue1.hpp"

class ItemToProcess : public StdOps<ItemToProcess>
    //! is modeled by (
    //!      wordSoFar: Text
    //!      nextVertex: Integer
    //!   )
    //! exemplar self
{
public:
    Text wordSoFar;
	Integer nextVertex;

    // Standard Operations
    ItemToProcess() {}
    ItemToProcess(const ItemToProcess& s) = delete;
    ~ItemToProcess() {}

    void clear(void)
    {
        wordSoFar.clear();
        nextVertex.clear();
    } // clear

    ItemToProcess& operator = (ItemToProcess& rhs)
    {
        wordSoFar = rhs.wordSoFar;
        nextVertex = rhs.nextVertex;

        return *this;
    } // operator =

    void transferFrom(ItemToProcess& source)
    {
        wordSoFar.transferFrom(source.wordSoFar);
        nextVertex.transferFrom(source.nextVertex);
    } // transferFrom

    friend wostream& operator << (wostream& os, ItemToProcess& r)
    {
        // Output Record as a 4-tuple
        os << L"(" << r.wordSoFar << L"," << r.nextVertex << L")";
        return os;
    } // operator <<
};

typedef Queue1<ItemToProcess> BFSQueue;