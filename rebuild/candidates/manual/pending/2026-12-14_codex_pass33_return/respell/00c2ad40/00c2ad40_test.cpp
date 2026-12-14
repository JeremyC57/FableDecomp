#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "libpk/PKCTRList.h"

class CUnprovenListItem_012b4190;
typedef CUnprovenListItem_012b4190 Item;
template<> CUnprovenListItem_012b4190* PKCTRList<CUnprovenListItem_012b4190>::Find(const CUnprovenListItem_012b4190* item);
template<class T> inline void PKCTRList<T>::MorphToArray() { abort(); }
template<class T> inline void PKCTRList<T>::MorphToTree() { abort(); }
template<class T> inline void PKCTRList<T>::Remove(T*) { abort(); }
template<class T> inline void PKCTRList<T>::Add(T*) { abort(); }
template<class T> inline void PKCTRList<T>::ForEach(void*) { abort(); }
template<class T> inline T* PKCTRList<T>::GetFirst() { abort(); return 0; }
template<class T> inline T* PKCTRList<T>::GetLast() { abort(); return 0; }
template<class T> inline T* PKCTRList<T>::GetItemByIndex(long) { abort(); return 0; }
template<class T> inline void PKCTRList<T>::Reserve(long) { abort(); }
template<class T> inline long PKCTRList<T>::GetCount() { abort(); return 0; }

struct TestList : PKCTRList<Item> {
    explicit TestList(PKCContainer_00c17b70* impl) : PKCTRList<Item>(impl) {}
    virtual int IsEqual(const void*,const void*) const { abort(); return 0; }
    virtual int IsLess(const void*,const void*) const { abort(); return 0; }
    virtual int IsKeyEqual(const void*,const void*) const { abort(); return 0; }
    virtual int IsKeyLess(const void*,const void*) const { abort(); return 0; }
};

static TestList* expectedList;
static Item* requested;
static Item* response;
static unsigned calls;
inline int PKCContainer_00c17b70::IsArray() { abort(); return 0; }
inline int PKCContainer_00c17b70::IsTree() { abort(); return 0; }
inline void PKCContainer_00c17b70::MorphToArray(void*) { abort(); }
inline void PKCContainer_00c17b70::MorphToTree(void*) { abort(); }
inline void PKCContainer_00c17b70::Reserve(long) { abort(); }
inline void PKCContainer_00c17b70::Add(void*,void*) { abort(); }
inline void PKCContainer_00c17b70::Remove(void*,void*) { abort(); }
inline void* PKCContainer_00c17b70::Find(void* owner, const void* value) {
    assert(owner==expectedList);
    assert(value==requested); ++calls; return response;
}
inline void* PKCContainer_00c17b70::FindByKey(void*,const void*) { abort(); return 0; }
inline void* PKCContainer_00c17b70::GetItemByIndex(long) { abort(); return 0; }
inline long PKCContainer_00c17b70::GetCount() { abort(); return 0; }
inline void* PKCContainer_00c17b70::GetFirst() { abort(); return 0; }
inline void* PKCContainer_00c17b70::GetLast() { abort(); return 0; }
inline void PKCContainer_00c17b70::ForEach(void*) { abort(); }
inline PKCContainer_00c17b70::~PKCContainer_00c17b70() {}

int main()
{
    int identities[67];
    PKCContainer_00c17b70 impl;
    TestList first(&impl), second(&impl);
    for (unsigned i=0;i<4096;++i) {
        TestList& list=(i&1)?first:second;
        expectedList=&list;
        requested=i%5 ? reinterpret_cast<Item*>(&identities[i%67]) : 0;
        response=i%3 ? reinterpret_cast<Item*>(&identities[(i+3)%67]) : 0;
        assert(list.Find(requested)==response);
        assert(calls==i+1);
    }
    puts("00c2ad40_TEST PASS 4096 list calls");
    return 0;
}
