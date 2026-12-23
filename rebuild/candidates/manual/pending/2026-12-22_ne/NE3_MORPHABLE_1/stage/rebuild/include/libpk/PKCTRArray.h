// PKCTRArray -- libpk's sorted pointer array (PKCTRArray.cpp), one implementation of the container interface of libpk/PKCTRList.h.
// Identity (descriptive; libpk has no PDB or RTTI): its trace strings name ".\PKCTRArray.cpp" (0x012B4E4C) and libpk names classes after
// their files; vtable 0x012B4E80 (the interface's 15 slots). Layout from the landed rows: Entries +0x04, Capacity +0x08, Count +0x0C.
// FindValueIndex 0x00C32160 / FindKeyIndex 0x00C32220 search through the list's comparator slots 0/1 and 2/3.
#ifndef FABLE_LIBPK_PKCTRARRAY_H
#define FABLE_LIBPK_PKCTRARRAY_H
#include "libpk/PKCTRList.h"
class PKCTRArray : public PKCContainer_00c17b70 {
public:
#ifdef FABLE_RETAIL_PKCTRARRAY_CTOR
    PKCTRArray(unsigned int capacity);                          // 0x00C32BA0
#endif
    virtual int IsArray();                                      // slot 0
    virtual int IsTree();                                       // slot 1
    virtual void MorphToArray(void* comparator);                // slot 2
    virtual void MorphToTree(void* comparator);                 // slot 3  0x00C328B0
    virtual void Reserve(long count);                           // slot 4
    virtual void Add(void* owner, void* item);                  // slot 5  0x00C32CD0
    virtual void Remove(void* owner, void* item);               // slot 6  0x00C322E0
    virtual void* Find(void* comparator, const void* item);     // slot 7  0x00C32470
    virtual void* FindByKey(void* comparator, const void* key); // slot 8  0x00C324B0
    virtual void* GetItemByIndex(long index);                   // slot 9  0x00C324F0
    virtual long GetCount();                                    // slot 10
    virtual void* GetFirst();                                   // slot 11 0x00C325F0
    virtual void* GetLast();                                    // slot 12 0x00C326D0
    virtual void ForEach(void* visitor);                        // slot 13 0x00C327B0
    virtual ~PKCTRArray();                                      // slot 14
    int FindValueIndex(const CTypedListBase* comparator, const void* item, int* found) const;   // 0x00C32160
    int FindKeyIndex(const CTypedListBase* comparator, const void* key, int* found) const;      // 0x00C32220
    void ResizeAllocation(unsigned long extra);                 // 0x00C32950
protected:
    void**       Entries;                                       // +0x04
    unsigned int Capacity;                                      // +0x08
    unsigned int Count;                                         // +0x0C
};
#endif
