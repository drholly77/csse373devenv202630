#pragma once
#include "Set/SetKernel.hpp"
#include "StaticArray/StaticArray1.hpp"
#include "List/List1.hpp"

/*
    Hash-based Set realization layered on StaticArray and List
    - buckets implemented with StaticArray1<List1<T>, 0, numBuckets-1>
    - chaining implemented with List1<T>
    - requires caller to supply an equality function and a hash function
*/

template <class T, Boolean (*areEqual)(T&, T&), int numBuckets, unsigned (*hash)(T&)>
class Set2 : public StdOps<Set2<T, areEqual, numBuckets, hash>>, public SetKernel<T>
{
public: // Standard Operations
    Set2();
    Set2(const Set2& s) = delete;
    ~Set2();
    void clear(void);
    void transferFrom(Set2& source);
    Set2& operator = (Set2& rhs);

    // Set2 Specific Operations
    void add(T& x);
    void remove(T& xFromClient, T& xFromSet);
    void removeAny(T& x);
    Boolean contains(T& x);
    Integer size(void);

private: // Representation
    // buckets: static array of chaining lists
    StaticArray1<List1<T>, 0, (numBuckets - 1)> buckets;
    Integer sizeOfSet;

private: // Local Operations
    int getBucketIndex(T& x) {
        unsigned h = hash(x);
        return (int)(h % (unsigned)numBuckets);
    }
};

//-----------------------------------------------------------------------
// Member Function Implementations
//-----------------------------------------------------------------------

template <class T, Boolean (*areEqual)(T&, T&), int numBuckets, unsigned (*hash)(T&)>
Set2<T, areEqual, numBuckets, hash>::Set2()
{
    sizeOfSet.clear();
}

//-----------------------------------------------------------------------

template <class T, Boolean (*areEqual)(T&, T&), int numBuckets, unsigned (*hash)(T&)>
Set2<T, areEqual, numBuckets, hash>::~Set2()
{
}

//-----------------------------------------------------------------------

template <class T, Boolean (*areEqual)(T&, T&), int numBuckets, unsigned (*hash)(T&)>
void Set2<T, areEqual, numBuckets, hash>::clear(void)
{
    for (int i = 0; i < numBuckets; ++i) {
        buckets[i].clear();
    }
    sizeOfSet.clear();
}

//-----------------------------------------------------------------------

template <class T, Boolean (*areEqual)(T&, T&), int numBuckets, unsigned (*hash)(T&)>
void Set2<T, areEqual, numBuckets, hash>::transferFrom(Set2& source)
{
    buckets.transferFrom(source.buckets);
    sizeOfSet.transferFrom(source.sizeOfSet);
    source.clear();
}

//-----------------------------------------------------------------------

template <class T, Boolean (*areEqual)(T&, T&), int numBuckets, unsigned (*hash)(T&)>
Set2<T, areEqual, numBuckets, hash>& Set2<T, areEqual, numBuckets, hash>::operator = (Set2& rhs)
{
    clear();
    for (int i = 0; i < numBuckets; ++i) {
        List1<T>& bucket = rhs.buckets[i];
        int left = bucket.leftLength();
        int right = bucket.rightLength();
        int total = left + right;

        bucket.moveToStart();
        for (int k = 0; k < total; ++k) {
            T elem = bucket.rightFront();
            add(elem);
            bucket.advance();
        }
        // restore fence
        bucket.moveToStart();
        for (int k = 0; k < left; ++k) {
            bucket.advance();
        }
    }
    return *this;
}

//-----------------------------------------------------------------------

template <class T, Boolean (*areEqual)(T&, T&), int numBuckets, unsigned (*hash)(T&)>
void Set2<T, areEqual, numBuckets, hash>::add(T& x)
{
    if (contains(x)) return;
    int idx = getBucketIndex(x);
    List1<T>& bucket = buckets[idx];
    bucket.moveToFinish();
    bucket.addRightFront(x);
    sizeOfSet++;
}

//-----------------------------------------------------------------------

template <class T, Boolean (*areEqual)(T&, T&), int numBuckets, unsigned (*hash)(T&)>
void Set2<T, areEqual, numBuckets, hash>::remove(T& xFromClient, T& xFromSet)
{
    int idx = getBucketIndex(xFromClient);
    List1<T>& bucket = buckets[idx];
    int origLeft = bucket.leftLength();
    int total = origLeft + bucket.rightLength();

    bucket.moveToStart();
    for (int k = 0; k < total; ++k) {
        T temp = bucket.rightFront();
        if (areEqual(xFromClient, temp)) {
            bucket.removeRightFront(xFromSet);
            sizeOfSet--;
            bucket.moveToStart();
            for (int j = 0; j < origLeft && j < bucket.leftLength(); ++j) {
                bucket.advance();
            }
            return;
        }
        bucket.advance();
    }
}

//-----------------------------------------------------------------------

template <class T, Boolean (*areEqual)(T&, T&), int numBuckets, unsigned (*hash)(T&)>
void Set2<T, areEqual, numBuckets, hash>::removeAny(T& x)
{
    for (int i = 0; i < numBuckets; ++i) {
        List1<T>& bucket = buckets[i];
        int total = bucket.leftLength() + bucket.rightLength();
        if (total > 0) {
            bucket.moveToStart();
            bucket.removeRightFront(x);
            sizeOfSet--;
            return;
        }
    }
}

//-----------------------------------------------------------------------

template <class T, Boolean (*areEqual)(T&, T&), int numBuckets, unsigned (*hash)(T&)>
Boolean Set2<T, areEqual, numBuckets, hash>::contains(T& x)
{
    int idx = getBucketIndex(x);
    List1<T>& bucket = buckets[idx];
    int origLeft = bucket.leftLength();
    int total = origLeft + bucket.rightLength();

    bucket.moveToStart();
    for (int k = 0; k < total; ++k) {
        if (areEqual(x, bucket.rightFront())) {
            bucket.moveToStart();
            for (int j = 0; j < origLeft; ++j) {
                bucket.advance();
            }
            return true;
        }
        bucket.advance();
    }
    bucket.moveToStart();
    for (int j = 0; j < origLeft; ++j) {
        bucket.advance();
    }
    return false;
}

//-----------------------------------------------------------------------

template <class T, Boolean (*areEqual)(T&, T&), int numBuckets, unsigned (*hash)(T&)>
Integer Set2<T, areEqual, numBuckets, hash>::size(void)
{
    return sizeOfSet;
}
