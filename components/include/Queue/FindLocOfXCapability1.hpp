#pragma once
/*
   Queue FindLocOfX Capability 
   Author: RHIT CSSE
*/

template <class T, class QueueOfT, Boolean(*areEqual)(T&, T&)>
class FindLocOfXCapability1 : public QueueOfT
{
public:
    Integer findLocOfX(T& x);
};

//------------------------------------------------------------------
// Exported Operations
//------------------------------------------------------------------

template <class T, class QueueOfT, Boolean(*areEqual)(T&, T&)>
Integer FindLocOfXCapability1<T, QueueOfT, areEqual>::findLocOfX(T& x)
//! restores self, x
//! requires: <x> is substring of self
//! ensures: there exists k :Integer ((0 <= k < |#self|) and (<x> = #self[k,k+1)) and 
//!          (findLocationOfX = k))
{
    Integer k;
    QueueOfT temp;
 
    while (!areEqual(x, self.front())) {
        //! updates self, temp;
        //! maintains #self = temp * self  
        //!           and  k = |temp|  
        //!           and <x> is not substring of temp
        //!           and <x> is substring of self
        //! decreases |self|
        T y;
        self.dequeue(y);
        temp.enqueue(y);
        k++;
    } // end while

    while (self.length() > 0) {
        //! updates self, giver
        //! maintains self * giver = #self * #giver
        //! decreases |giver|
        T x;

        self.dequeue(x);
        temp.enqueue(x);
    } // end while
    self.transferFrom(temp);
    return k;
}


