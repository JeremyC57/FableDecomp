#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#define FABLE_RETAIL_AMBIENT_VISITORS_PASS33
#include "libpk/PKCTRList.h"


class CUnprovenListItem_012b7bc8;
typedef CUnprovenListItem_012b7bc8 Item;
template<> void PKCTRList<CUnprovenListItem_012b7bc8>::ForEach(void*);
template<class T> inline void PKCTRList<T>::MorphToArray() { abort(); }
template<class T> inline void PKCTRList<T>::MorphToTree() { abort(); }
template<class T> inline T* PKCTRList<T>::Find(const T*) { abort(); return 0; }
template<class T> inline void PKCTRList<T>::Remove(T*) { abort(); }
template<class T> inline void PKCTRList<T>::Add(T*) { abort(); }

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

static void* expected;
static unsigned calls;
inline void CParam_012b7c08::Visit(void*) { abort(); }
inline int PKCContainer_00c17b70::IsArray() { abort(); return 0; }
inline int PKCContainer_00c17b70::IsTree() { abort(); return 0; }
inline void PKCContainer_00c17b70::MorphToArray(void*) { abort(); }
inline void PKCContainer_00c17b70::MorphToTree(void*) { abort(); }
inline void PKCContainer_00c17b70::Reserve(long) { abort(); }
inline void PKCContainer_00c17b70::Add(void*,void*) { abort(); }
inline void PKCContainer_00c17b70::Remove(void*,void*) { abort(); }
inline void* PKCContainer_00c17b70::Find(void*,const void*) { abort(); return 0; }
inline void* PKCContainer_00c17b70::FindByKey(void*,const void*) { abort(); return 0; }
inline void* PKCContainer_00c17b70::GetItemByIndex(long) { abort(); return 0; }
inline long PKCContainer_00c17b70::GetCount() { abort(); return 0; }
inline void* PKCContainer_00c17b70::GetFirst() { abort(); return 0; }
inline void* PKCContainer_00c17b70::GetLast() { abort(); return 0; }
inline void PKCContainer_00c17b70::ForEach(void* param) {
    assert(static_cast<CParam_012b7c08*>(param)->m_value==expected);
    ++calls;
}
inline PKCContainer_00c17b70::~PKCContainer_00c17b70() {}
int main() {
    int tokens[19];
    PKCContainer_00c17b70 impl;
    TestList list(&impl);
    CParam_012b7c08 witness(0);
    for (unsigned i=0;i<4096;++i) {
        expected=i%3 ? &tokens[i%19] : 0;
        list.ForEach(expected);
        assert(calls==i+1);
    }
    puts("00c45220_TEST PASS 4096 visitor adapters");
    return 0;
}
