#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_PK_FRALLOC_SOUND_EVENTS_PASS32
#define FABLE_RETAIL_CSOUNDEVENTSET_AGGREGATE
#define FABLE_RETAIL_LIBPK_EVENT_LISTS_PASS33
#include "libpk/CSoundEventSet.h"

class CUnprovenKey_00c24760 {
public:
    unsigned long Data[4];
};
bool __fastcall operator==(const CUnprovenKey_00c24760&, const CUnprovenKey_00c24760&);
bool __fastcall operator<(const CUnprovenKey_00c24760&, const CUnprovenKey_00c24760&);

class CUnprovenListItem_012b39b8 {
public:
    unsigned char Unrecovered[0x14];
    unsigned long Field14;
    CUnprovenKey_00c24760 Key;
};


typedef CUnprovenListItem_012b39b8 Item;
static Item items[13];
static const CUnprovenKey_00c24760* left;
static const CUnprovenKey_00c24760* right;
static unsigned calls;
inline bool __fastcall operator==(const CUnprovenKey_00c24760& a, const CUnprovenKey_00c24760& b) {
    assert(&a==left && &b==right);
    ++calls;
    return a.Data[3] == b.Data[3];
}

template<class T> inline void PKCTRList<T>::MorphToArray() { abort(); }
template<class T> inline void PKCTRList<T>::MorphToTree() { abort(); }
template<class T> inline T* PKCTRList<T>::Find(const T*) { abort(); return 0; }
template<class T> inline void PKCTRList<T>::Remove(T*) { abort(); }
template<class T> inline void PKCTRList<T>::Add(T*) { abort(); }
template<class T> inline void PKCTRList<T>::ForEach(void*) { abort(); }
template<class T> inline T* PKCTRList<T>::GetFirst() { abort(); return 0; }
template<class T> inline T* PKCTRList<T>::GetLast() { abort(); return 0; }
template<class T> inline T* PKCTRList<T>::GetItemByIndex(long) { abort(); return 0; }
template<class T> inline void PKCTRList<T>::Reserve(long) { abort(); }
template<class T> inline long PKCTRList<T>::GetCount() { abort(); return 0; }
inline int CVtable_012b3ec8::IsEqual(const void*,const void*) const { abort(); return 0; }
inline int CVtable_012b3ec8::IsLess(const void*,const void*) const { abort(); return 0; }
inline int CVtable_012b3ec8::IsKeyEqual(const void*,const void*) const { abort(); return 0; }
inline int CVtable_012b3ec8::IsKeyLess(const void*,const void*) const { abort(); return 0; }
inline void CVtable_012b3ec8::TransferAllFrom(PKCTRList<CUnprovenListItem_012b3938>*) { abort(); }
inline CUnprovenListItem_012b3938* CVtable_012b3ec8::FindByKey(const void*) { abort(); return 0; }
inline int CVtable_012b3f10::IsEqual(const void*,const void*) const { abort(); return 0; }
inline int CVtable_012b3f10::IsLess(const void*,const void*) const { abort(); return 0; }
inline int CVtable_012b3f10::IsKeyEqual(const void*,const void*) const { abort(); return 0; }
inline int CVtable_012b3f10::IsKeyLess(const void*,const void*) const { abort(); return 0; }
inline void CVtable_012b3f10::TransferAllFrom(PKCTRList<CUnprovenListItem_012b3978>*) { abort(); }
inline CUnprovenListItem_012b3978* CVtable_012b3f10::FindByKey(const void*) { abort(); return 0; }
inline int CVtable_012b3f58::IsEqual(const void*,const void*) const { abort(); return 0; }
inline int CVtable_012b3f58::IsLess(const void*,const void*) const { abort(); return 0; }
inline int CVtable_012b3f58::IsKeyEqual(const void*,const void*) const { abort(); return 0; }
inline int CVtable_012b3f58::IsKeyLess(const void*,const void*) const { abort(); return 0; }
inline void CVtable_012b3f58::TransferAllFrom(PKCTRList<CUnprovenListItem_012b39b8>*) { abort(); }
inline CUnprovenListItem_012b39b8* CVtable_012b3f58::FindByKey(const void*) { abort(); return 0; }
inline int CVtable_012b3ac8::IsEqual(const void*,const void*) const { abort(); return 0; }
inline int CVtable_012b3ac8::IsLess(const void*,const void*) const { abort(); return 0; }
inline int CVtable_012b3ac8::IsKeyEqual(const void*,const void*) const { abort(); return 0; }
inline int CVtable_012b3ac8::IsKeyLess(const void*,const void*) const { abort(); return 0; }
inline void CVtable_012b3ac8::TransferAllFrom(PKCTRList<CUnprovenListItem_012b39b8>*) { abort(); }
inline CUnprovenListItem_012b39b8* CVtable_012b3ac8::FindByKey(const void*) { abort(); return 0; }
inline int CVtable_012b3b10::IsEqual(const void*,const void*) const { abort(); return 0; }
inline int CVtable_012b3b10::IsLess(const void*,const void*) const { abort(); return 0; }
inline int CVtable_012b3b10::IsKeyLess(const void*,const void*) const { abort(); return 0; }
inline void CVtable_012b3b10::TransferAllFrom(PKCTRList<CUnprovenListItem_012b39b8>*) { abort(); }
inline CUnprovenListItem_012b39b8* CVtable_012b3b10::FindByKey(const void*) { abort(); return 0; }
inline int CVtable_012b3b58::IsEqual(const void*,const void*) const { abort(); return 0; }
inline int CVtable_012b3b58::IsLess(const void*,const void*) const { abort(); return 0; }
inline int CVtable_012b3b58::IsKeyEqual(const void*,const void*) const { abort(); return 0; }
inline int CVtable_012b3b58::IsKeyLess(const void*,const void*) const { abort(); return 0; }
inline void CVtable_012b3b58::TransferAllFrom(PKCTRList<CUnprovenListItem_012b39f8>*) { abort(); }
inline CUnprovenListItem_012b39f8* CVtable_012b3b58::FindByKey(const void*) { abort(); return 0; }
inline int CVtable_012b3ba8::IsEqual(const void*,const void*) const { abort(); return 0; }
inline int CVtable_012b3ba8::IsLess(const void*,const void*) const { abort(); return 0; }
inline int CVtable_012b3ba8::IsKeyEqual(const void*,const void*) const { abort(); return 0; }
inline int CVtable_012b3ba8::IsKeyLess(const void*,const void*) const { abort(); return 0; }
inline void CVtable_012b3ba8::TransferAllFrom(PKCTRList<CUnprovenListItem_012b3a38>*) { abort(); }
inline CUnprovenListItem_012b3a38* CVtable_012b3ba8::FindByKey(const void*) { abort(); return 0; }
inline int CVtable_012b3860::IsEqual(const void*,const void*) const { abort(); return 0; }
inline int CVtable_012b3860::IsLess(const void*,const void*) const { abort(); return 0; }
inline int CVtable_012b3860::IsKeyEqual(const void*,const void*) const { abort(); return 0; }
inline int CVtable_012b3860::IsKeyLess(const void*,const void*) const { abort(); return 0; }
inline void CVtable_012b3860::TransferAllFrom(PKCTRList<CUnprovenListItem_012b3a38>*) { abort(); }
inline CUnprovenListItem_012b3a38* CVtable_012b3860::FindByKey(const void*) { abort(); return 0; }
inline int CVtable_012b38a8::IsEqual(const void*,const void*) const { abort(); return 0; }
inline int CVtable_012b38a8::IsLess(const void*,const void*) const { abort(); return 0; }
inline int CVtable_012b38a8::IsKeyEqual(const void*,const void*) const { abort(); return 0; }
inline int CVtable_012b38a8::IsKeyLess(const void*,const void*) const { abort(); return 0; }
inline void CVtable_012b38a8::TransferAllFrom(PKCTRList<CUnprovenListItem_012b3a38>*) { abort(); }
inline CUnprovenListItem_012b3a38* CVtable_012b38a8::FindByKey(const void*) { abort(); return 0; }
inline int CVtable_012b38f0::IsEqual(const void*,const void*) const { abort(); return 0; }
inline int CVtable_012b38f0::IsLess(const void*,const void*) const { abort(); return 0; }
inline int CVtable_012b38f0::IsKeyEqual(const void*,const void*) const { abort(); return 0; }
inline int CVtable_012b38f0::IsKeyLess(const void*,const void*) const { abort(); return 0; }
inline void CVtable_012b38f0::TransferAllFrom(PKCTRList<CUnprovenListItem_012b3a38>*) { abort(); }
inline PKCContainer_00c17b70::~PKCContainer_00c17b70() {}
inline int PKCTRRedblackTree::IsArray() { abort(); return 0; }
inline int PKCTRRedblackTree::IsTree() { abort(); return 0; }
inline void PKCTRRedblackTree::MorphToArray(void*) { abort(); }
inline void PKCTRRedblackTree::MorphToTree(void*) { abort(); }
inline void PKCTRRedblackTree::Reserve(long) { abort(); }
inline void PKCTRRedblackTree::Add(void*,void*) { abort(); }
inline void PKCTRRedblackTree::Remove(void*,void*) { abort(); }
inline void* PKCTRRedblackTree::Find(void*,const void*) { abort(); return 0; }
inline void* PKCTRRedblackTree::FindByKey(void*,const void*) { abort(); return 0; }
inline void* PKCTRRedblackTree::GetItemByIndex(long) { abort(); return 0; }
inline long PKCTRRedblackTree::GetCount() { abort(); return 0; }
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

inline CVtable_012b3f10::CVtable_012b3f10(void* allocator)
    : PKCTRList<CUnprovenListItem_012b3978>(&m_tree), m_tree(static_cast<PKCTRAllocator*>(allocator)) { }
inline CVtable_012b3f58::CVtable_012b3f58(void* allocator)
    : PKCTRList<CUnprovenListItem_012b39b8>(&m_tree), m_tree(static_cast<PKCTRAllocator*>(allocator)) { }
inline CVtable_012b3ac8::CVtable_012b3ac8(void* allocator)
    : PKCTRList<CUnprovenListItem_012b39b8>(&m_tree), m_tree(static_cast<PKCTRAllocator*>(allocator)) { }
inline CVtable_012b3b10::CVtable_012b3b10(void* allocator)
    : PKCTRList<CUnprovenListItem_012b39b8>(&m_tree), m_tree(static_cast<PKCTRAllocator*>(allocator)) { }
inline CVtable_012b3b58::CVtable_012b3b58(void* allocator)
    : PKCTRList<CUnprovenListItem_012b39f8>(&m_tree), m_tree(static_cast<PKCTRAllocator*>(allocator)) { }
template<class T> static void retain(T fn) { assert(fn); }
int main()
{
    retain(&operator==);
    CVtable_012b3b10 list(0);
    for (unsigned j=0;j<4096;++j) {
        Item* first=&items[j%13];
        Item* second=&items[(j/13)%13];
        first->Key.Data[3]=(j&1) ? 0xffffffffUL : j%17;
        second->Key.Data[3]=(j&2) ? first->Key.Data[3] : (j&4) ? 0UL : j%31;
        CUnprovenKey_00c24760 key=first->Key;
        left=&key;
        right=&second->Key;
        assert(list.IsKeyEqual(&key,second)==(first->Key.Data[3] == second->Key.Data[3]));
        assert(calls==j+1);
    }
    puts("00c247a0_TEST PASS 4096 list cases");
    return 0;
}
