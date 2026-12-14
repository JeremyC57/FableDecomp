#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_LIBPK_AMBIENT_LISTS_PASS33
#include "libpk/PKCTRRedblackTree.h"

// Only the key field at +4 is needed by the comparators.
class CUnprovenListItem_012b7bc8 {
public:
    unsigned char Unrecovered[4];
    unsigned long Key;
};

typedef CUnprovenListItem_012b7bc8 Item;
static Item items[13];
static long initial, pending, readCount, added, reserves;
static void* sourceList;
static void* destinationList;

template<class T> inline void PKCTRList<T>::MorphToArray() { abort(); }
template<class T> inline void PKCTRList<T>::MorphToTree() { abort(); }
template<class T> inline T* PKCTRList<T>::Find(const T*) { abort(); return 0; }
template<class T> inline void PKCTRList<T>::Remove(T* p) { assert(this==sourceList && static_cast<void*>(p)==&items[readCount] && added==readCount); ++readCount; }
template<class T> inline void PKCTRList<T>::Add(T* p) { assert(this==destinationList && static_cast<void*>(p)==&items[added] && readCount==added+1); ++added; }
template<class T> inline void PKCTRList<T>::ForEach(void*) { abort(); }
template<class T> inline T* PKCTRList<T>::GetFirst() { assert(this==sourceList); return readCount<pending ? reinterpret_cast<T*>(&items[readCount]) : 0; }
template<class T> inline T* PKCTRList<T>::GetLast() { abort(); return 0; }
template<class T> inline T* PKCTRList<T>::GetItemByIndex(long) { abort(); return 0; }
template<class T> inline void PKCTRList<T>::Reserve(long) { abort(); }
template<class T> inline long PKCTRList<T>::GetCount() { assert(this==sourceList); return pending; }
inline int CVtable_012b7ca0::IsEqual(const void*, const void*) const { abort(); return 0; }
inline int CVtable_012b7ca0::IsLess(const void*, const void*) const { abort(); return 0; }
inline int CVtable_012b7ca0::IsKeyEqual(const void*, const void*) const { abort(); return 0; }
inline int CVtable_012b7ca0::IsKeyLess(const void*, const void*) const { abort(); return 0; }
inline int CVtable_012b7ce8::IsEqual(const void*, const void*) const { abort(); return 0; }
inline int CVtable_012b7ce8::IsLess(const void*, const void*) const { abort(); return 0; }
inline int CVtable_012b7ce8::IsKeyEqual(const void*, const void*) const { abort(); return 0; }
inline int CVtable_012b7ce8::IsKeyLess(const void*, const void*) const { abort(); return 0; }
inline void CVtable_012b7ce8::TransferAllFrom(PKCTRList<CUnprovenListItem_012b4190>*) { abort(); }
inline CUnprovenListItem_012b7bc8* CVtable_012b7ca0::FindByKey(const void*) { abort(); return 0; }
inline PKCContainer_00c17b70::~PKCContainer_00c17b70() {}
inline int PKCTRRedblackTree::IsArray() { abort(); return 0; }
inline int PKCTRRedblackTree::IsTree() { abort(); return 0; }
inline void PKCTRRedblackTree::MorphToArray(void*) { abort(); }
inline void PKCTRRedblackTree::MorphToTree(void*) { abort(); }
inline void PKCTRRedblackTree::Reserve(long n) { assert(n==initial+pending && !readCount && !added); ++reserves; }
inline void PKCTRRedblackTree::Add(void*,void*) { abort(); }
inline void PKCTRRedblackTree::Remove(void*,void*) { abort(); }
inline void* PKCTRRedblackTree::Find(void*,const void*) { abort(); return 0; }
inline void* PKCTRRedblackTree::FindByKey(void*,const void*) { abort(); return 0; }
inline void* PKCTRRedblackTree::GetItemByIndex(long) { abort(); return 0; }
inline long PKCTRRedblackTree::GetCount() { return initial; }
inline void* PKCTRRedblackTree::GetFirst() { abort(); return 0; }
inline void* PKCTRRedblackTree::GetLast() { abort(); return 0; }
inline void PKCTRRedblackTree::ForEach(void*) { abort(); }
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
inline void PKCContainer_00c17b70::ForEach(void*) { abort(); }

inline PKCTRRedblackTree::PKCTRRedblackTree(PKCTRAllocator*) {}
inline PKCTRRedblackTree::~PKCTRRedblackTree() {}
inline CVtable_012b7ca0::CVtable_012b7ca0(void* p)
    : PKCTRList<CUnprovenListItem_012b7bc8>(&m_node), m_node(static_cast<PKCTRAllocator*>(p)) { }

int main()
{
    CVtable_012b7ca0 list(0);
    CVtable_012b7ca0 source(0);
    sourceList=&source;
    destinationList=&list;
    for (unsigned j=0;j<4096;++j) {
        initial=(j/14)%67;
        pending=j%14;
        readCount=added=reserves=0;
        list.TransferAllFrom(&source);
        assert(added==pending && readCount==pending && reserves==1);
    }
    puts("00c452f0_TEST PASS 4096 list cases");
    return 0;
}
