#pragma once

#include "List\List1.hpp"

#define op1 swap
#define op2 operator=
#define op3 empty
#define op4 transferFrom
#define op5 append
#define op6 enqueueAtPosition
#define op7 front
#define op8 length
#define op9 clear
#define op10 dequeueAtPosition
#define op11 replaceRear
#define op12 rear
#define op13 overwriteFront


template <class T>
    class Mystery1
        //! is modeled by string of T
        //!   exemplar self
    {
    public: // Standard Operations
        Mystery1();
        //! replaces self
        //! ensures: self = <>
        ~Mystery1();
        void swap(Mystery1& x);
        //! replaces self
        //! replaces x
        //! ensures: self = #x and x = #self
        Mystery1& operator =(Mystery1& x);
        //! replaces self
        //! restores x
        //! ensures: self = x
        Boolean empty(void);
        //! restores self
        //! ensures: empty = (0 = |self|)
        void transferFrom(Mystery1& x);
        //! replaces self
        //! clears x
        //! ensures: self = #x

     // Mystery1 Specific Operations
        void append(Mystery1& x);
        //! restores self
        //! updates x
        //! ensures: x = #self * #x
        void enqueueAtPosition(T& x, Integer z);
        //! updates self
        //! restores z
        //! clears x
        //! requires: |self| >= z >= 0
        //! ensures: self = #self[0, z) * <#x> * #self[z, |#self|)
        T& front(Integer z);
        //! restores self, z
        //! requires: 0 <= z < |self|
        //! ensures: <front> = self[z,z+1)
        Integer length(void);
        //! restores self
        //! ensures: length = |self|
        void clear(void);
        //! clears self
        void dequeueAtPosition(T& x, Integer z);
        //! updates self
        //! restores z
        //! replaces x
        //! requires: |self| > z >= 0
        //! ensures: self = #self[0, z) * #self[z+1, |#self|) and <x> = #self[z, z+1)  
        void replaceRear(T& x);
        //! updates self, x
        //! requires: 0 < |self|
        //! ensures: <x> = #self[|#self|-1, |#self|)  and  self = #self[0, |#self|-1) * <#x>
        T& rear(void);
        //! restores self
        //! requires: 0 < |self|
        //! ensures: <rear> is suffix of self
        void overwriteFront(T& x);
        //! updates self
        //! clears x
        //! requires: self /= <>
        //! ensures: self = <#x> * #self[1, |#self|)

    friend wostream& operator<< <T> (wostream& os, Mystery1<T>& x);
    //! updates os
    //! restores x

private:// Representation

    typedef List1 <T> ListOfT;

    ListOfT s;

private: // Helper operations
    void moveToPosition(Integer z);

private: // Disallowed Mystery1 Operations
    Mystery1(Mystery1& actual);
    Mystery1* operator &(void) { return this; };
    const Mystery1* operator &(void) const { return this; };

};



//-----------------------------------------------------------------------
// Member Function Implementations
//-----------------------------------------------------------------------

//-----------------------------------------------------------------------
// Local Operations
//-----------------------------------------------------------------------

// leave Queue's copy constructor unimplemented.
// client cannot call it because it is a private member.
template <class T>
Mystery1<T>::Mystery1(Mystery1& actual)
{
}	// Mystery1

//-----------------------------------------------------------------------

template <class T>
void Mystery1<T>::moveToPosition(Integer z)
{
    s.moveToStart();
    if (s.rightLength() < z) wcout << "defect: z = " << z;
    for (int k = 0; k < z; k++) {
        s.advance();
    } // end if
}	// moveToPosition

//-----------------------------------------------------------------------
// Exported Operations
//-----------------------------------------------------------------------

template <class T>
Mystery1<T>::Mystery1()
{
}	// Mystery1

//-----------------------------------------------------------------------

template <class T>
Mystery1<T>::~Mystery1()
{   
}	// ~Mystery1

//-----------------------------------------------------------------------

template <class T>
void Mystery1<T>::clear(void)
{
    s.clear();
}	// clear

//-----------------------------------------------------------------------

template <class T>
void Mystery1<T>::transferFrom(Mystery1& x)
{
    s.transferFrom(x.s);
} // transferFrom

//-----------------------------------------------------------------------

template <class T>
Mystery1<T>& Mystery1<T>::operator=(Mystery1& x)
{
    s = x.s;
    return *this;
} // operator=

//-----------------------------------------------------------------------

template <class T>
void Mystery1<T>::swap (Mystery1& x)
{
    ListOfT tempS;

    tempS.transferFrom(x.s);
    x.s.transferFrom(s);
    s.transferFrom(tempS);
} // swap

//-----------------------------------------------------------------------

template <class T>
void Mystery1<T>::enqueueAtPosition(T& x, Integer z)
{
    moveToPosition(z);
    s.addRightFront(x);
}	// enqueueAtPosition

//-----------------------------------------------------------------------

template <class T>
void Mystery1<T>::dequeueAtPosition(T& x, Integer z)
{
    moveToPosition(z);
    s.removeRightFront(x);
}	// dequeueAtPosition

//-----------------------------------------------------------------------

template <class T>
void Mystery1<T>::replaceRear(T& x)
{
    s.moveToStart();
    moveToPosition(s.rightLength() - 1);
    s.addRightFront(x);
    s.advance();
    s.removeRightFront(x);
}	// replaceRear

template <class T>
void Mystery1<T>::overwriteFront(T& x)
{
    T y;
    s.moveToStart();
    s.removeRightFront(y);
    s.addRightFront(x);
} // overwriteFront

//-----------------------------------------------------------------------


template <class T>
void Mystery1<T>::append(Mystery1& x)
//! updates x
//! restores self
//! ensures: x = #self * #x
{
    ListOfT copyOfSelf;

    copyOfSelf = s;
    x.s.moveToFinish();
    copyOfSelf.moveToStart();
    x.s.swapRights(copyOfSelf);
    //wcout << "\ts = " << s << endl;
    //wcout << "\tx.s = " << x.s << endl;
} // append

//-----------------------------------------------------------------------

template <class T>
T& Mystery1<T>::front(Integer z)
{
    s.moveToStart();
    moveToPosition(z);
    return s.rightFront();
}  // front

//-----------------------------------------------------------------------

template <class T>
T& Mystery1<T>::rear(void)
{
    s.moveToStart();
    moveToPosition(s.rightLength() - 1);
    return s.rightFront();
}  // rear

//-----------------------------------------------------------------------

template <class T>
Boolean Mystery1<T>::empty(void)
{
    return (s.leftLength() + s.rightLength()) == 0;
}	// empty

//-----------------------------------------------------------------------

template <class T>
Integer Mystery1<T>::length(void)
{
    return s.leftLength() + s.rightLength();
}	// length

//-----------------------------------------------------------------------

template <class T>
wostream& operator<<(wostream& os, Mystery1<T>& s)
{
    Integer k;
    Mystery1<T> temp;
    os << L"<";
    while (!s.empty()) {
        T x;
        s.dequeueAtPosition(x, 0);
        os << x;
        temp.enqueueAtPosition(x, k);
        k++;
        if (!s.empty()) {
            os << L",";
        } // end if
    } // end for
    os << L">";
    s.transferFrom(temp);
    return os;
}