#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#include "00c44f80.cpp"

static void checkAt(bool ok,int line) {
    if (!ok) { printf("failure line %d\n",line); exit(1); }
}
#define check(expr) checkAt((expr),__LINE__)
template<class T> static void retain(T fn) { check(fn!=0); }
static unsigned char* base;
static unsigned offset(const void* p) { return unsigned(static_cast<const unsigned char*>(p)-base); }
static unsigned step;
static bool observe;
#ifdef FABLE_TEST_LIST_COMPLETE
template<> void PKCTRList<CUnprovenListItem_012b7bc8>::ForEach(void*);
template<> void PKCTRList<CUnprovenListItem_012b4190>::ForEach(void*);
#endif
#ifdef FABLE_TEST_LIST_ADAPTERS
template<> void PKCTRList<CUnprovenListItem_012b7bc8>::MorphToArray();
template<> void PKCTRList<CUnprovenListItem_012b7bc8>::MorphToTree();
template<> CUnprovenListItem_012b7bc8* PKCTRList<CUnprovenListItem_012b7bc8>::Find(const CUnprovenListItem_012b7bc8* item);
template<> void PKCTRList<CUnprovenListItem_012b7bc8>::Remove(CUnprovenListItem_012b7bc8* item);
template<> void PKCTRList<CUnprovenListItem_012b7bc8>::Add(CUnprovenListItem_012b7bc8* item);
template<> void PKCTRList<CUnprovenListItem_012b4190>::MorphToArray();
template<> void PKCTRList<CUnprovenListItem_012b4190>::MorphToTree();
template<> CUnprovenListItem_012b4190* PKCTRList<CUnprovenListItem_012b4190>::Find(const CUnprovenListItem_012b4190* item);
template<> void PKCTRList<CUnprovenListItem_012b4190>::Remove(CUnprovenListItem_012b4190* item);
template<> void PKCTRList<CUnprovenListItem_012b4190>::Add(CUnprovenListItem_012b4190* item);
#endif
#ifdef FABLE_TEST_LIST_OWNERS
template<> CUnprovenListItem_012b7bc8* PKCTRList<CUnprovenListItem_012b7bc8>::GetFirst();
template<> CUnprovenListItem_012b7bc8* PKCTRList<CUnprovenListItem_012b7bc8>::GetLast();
template<> CUnprovenListItem_012b7bc8* PKCTRList<CUnprovenListItem_012b7bc8>::GetItemByIndex(long);
template<> void PKCTRList<CUnprovenListItem_012b7bc8>::Reserve(long);
template<> long PKCTRList<CUnprovenListItem_012b7bc8>::GetCount();
template<> CUnprovenListItem_012b4190* PKCTRList<CUnprovenListItem_012b4190>::GetFirst();
template<> CUnprovenListItem_012b4190* PKCTRList<CUnprovenListItem_012b4190>::GetLast();
template<> CUnprovenListItem_012b4190* PKCTRList<CUnprovenListItem_012b4190>::GetItemByIndex(long);
template<> void PKCTRList<CUnprovenListItem_012b4190>::Reserve(long);
template<> long PKCTRList<CUnprovenListItem_012b4190>::GetCount();
#endif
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
#ifndef FABLE_TEST_LIST_COMPARE
inline int CVtable_012b7ca0::IsEqual(const void*, const void*) const { abort(); return 0; }
#endif
#ifndef FABLE_TEST_LIST_COMPARE
inline int CVtable_012b7ca0::IsLess(const void*, const void*) const { abort(); return 0; }
#endif
#ifndef FABLE_TEST_LIST_COMPARE
inline int CVtable_012b7ca0::IsKeyEqual(const void*, const void*) const { abort(); return 0; }
#endif
#ifndef FABLE_TEST_LIST_COMPARE
inline int CVtable_012b7ca0::IsKeyLess(const void*, const void*) const { abort(); return 0; }
#endif
#ifndef FABLE_TEST_LIST_COMPARE
inline void CVtable_012b7ca0::TransferAllFrom(PKCTRList<CUnprovenListItem_012b7bc8>*) { abort(); }
#endif
#ifndef FABLE_TEST_LIST_COMPARE
inline int CVtable_012b7ce8::IsEqual(const void*, const void*) const { abort(); return 0; }
#endif
#ifndef FABLE_TEST_LIST_COMPARE
inline int CVtable_012b7ce8::IsLess(const void*, const void*) const { abort(); return 0; }
#endif
#ifndef FABLE_TEST_LIST_COMPLETE
inline int CVtable_012b7ce8::IsKeyEqual(const void*, const void*) const { abort(); return 0; }
#endif
#ifndef FABLE_TEST_LIST_COMPLETE
inline int CVtable_012b7ce8::IsKeyLess(const void*, const void*) const { abort(); return 0; }
#endif
#ifndef FABLE_TEST_LIST_COMPARE
inline void CVtable_012b7ce8::TransferAllFrom(PKCTRList<CUnprovenListItem_012b4190>*) { abort(); }
#endif
#ifndef FABLE_TEST_LIST_COMPARE
inline CUnprovenListItem_012b7bc8* CVtable_012b7ca0::FindByKey(const void*) { abort(); return 0; }
#endif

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

typedef PKCFrallocStatic<PKCTRRedblackNode> Pool;
#ifndef FABLE_TEST_NODE_RELEASE
template<> inline void Pool::Return(PKCTRRedblackNode*) { abort(); }
template<> inline PKCTRRedblackNode* Pool::Take() { abort(); return 0; }
#endif
inline void CRegistry_00c44eb0::Slot0() { abort(); }
inline void CRegistry_00c44eb0::Slot4() { abort(); }
inline void CRegistry_00c44eb0::Slot8() { abort(); }
inline void CRegistry_00c44eb0::SlotC() { abort(); }
inline void CRegistry_00c44eb0::Slot10() { abort(); }
inline void CRegistry_00c44eb0::Slot14() { abort(); }
inline void CRegistry_00c44eb0::Slot18() { abort(); }
inline void CRegistry_00c44eb0::Slot1C() { abort(); }

#ifdef FABLE_TEST_AMBIENT_PAIR
static unsigned creation;
static unsigned capacity;
static CResourceTable_00c44eb0 resourceTable;
inline void CRegistry_00c44eb0::Register(void* p) { check(creation++==2 && p==base); }
inline long COwnerPart_00c44eb0::Get1C() { check(creation++==0); return capacity; }
inline long CResourceTable_00c44eb0::Lookup(long key) { check(creation++==1 && this==&resourceTable); return key; }
inline void CAmbientEmitter::InitializeThingFilters() { check(creation++==3 && offset(this)==0); }
inline void CAmbientEmitter::AcquireSounds() { check(creation++==4 && offset(this)==0); }
#else
inline void CRegistry_00c44eb0::Register(void*) { abort(); }
inline CPKArray::CPKArray(unsigned long) {}
#endif
inline CVtable_012b7ca0::CVtable_012b7ca0(void* p)
    : PKCTRList<CUnprovenListItem_012b7bc8>(&m_node), m_node(static_cast<PKCTRAllocator*>(p)) { }
static CResourceWorld* world;
inline void CAmbientEmitter::ReleaseSounds() { check(step++==0 && offset(this)==0); }
inline void CAmbientEmitter::ClearEvents() { check(step++==1 && offset(this)==0); }
inline void CRegistry_00c44eb0::Remove(CAmbientEmitter* item) { check(step++==2 && offset(item)==0 && this==&world->m_registry); }
#ifndef FABLE_TEST_AMBIENT_PAIR
inline CPKArray::~CPKArray() { if (observe) check(step++==3 && offset(this)==0x80); }
#endif

inline PKCTRRedblackTree::PKCTRRedblackTree(PKCTRAllocator*) {}
inline PKCTRRedblackTree::~PKCTRRedblackTree() {
    if (observe) {
#ifdef FABLE_TEST_AMBIENT_PAIR
        check((step==3 && offset(this)==0x58) || (step==4 && offset(this)==0x28));
#else
        check((step==4 && offset(this)==0x58) || (step==5 && offset(this)==0x28));
#endif
        ++step;
    }
}
#ifndef FABLE_TEST_NODE_RELEASE
template<> inline Pool::PKCFrallocStatic(unsigned long) {}
#endif
#ifndef FABLE_TEST_NODE_RELEASE
template<> inline Pool::~PKCFrallocStatic() throw() {
    if (observe) check(step++==6 && offset(this)==8);
}
#endif
#ifdef FABLE_TEST_NODE_RELEASE
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#include "engine/CString.h"
static char emptyText[1];
char* _afxPchNil=emptyText;
PFNASSERTHOOK g_pfnAssertHook=0;
inline CString& __fastcall CString::operator<<(const char*) { abort(); return *this; }
inline CString& __fastcall CString::operator<<(long) { abort(); return *this; }
inline CString::~CString() {}
inline CDebugBreak::CDebugBreak() { if (observe) abort(); }
static bool warm;
static void checkPool(Pool* pool, unsigned n) {
    if (!warm) {
        warm=true;
        CString message; CDebugBreak linkProbe;
        retain(static_cast<CString& (__fastcall CString::*)(const char*)>(&CString::operator<<));
        retain(static_cast<CString& (__fastcall CString::*)(long)>(&CString::operator<<));
    }
    check(pool->m_count==n && pool->AvailableCount==n);
    for (unsigned i=0;i<n;++i) check(pool->FreeList[i]==pool->m_pData+i);
    if (n) {
        PKCTRRedblackNode* p=pool->Take();
        check(p==pool->m_pData);
        pool->Return(p);
        check(pool->AvailableCount==n);
    }
}
#endif
#ifndef FABLE_TEST_AMBIENT_PAIR
static unsigned capacity;
inline CAmbientEmitter::CAmbientEmitter(CResourceWorld* w, void*)
    : m_pWorld(w), m_pOwner(0), m_8(capacity), m_20(&m_8), m_50(0), m_80(0) {}
#endif
int main() {
    retain(&CAmbientEmitter::ReleaseSounds);
    retain(&CAmbientEmitter::ClearEvents);
#ifndef FABLE_TEST_NODE_RELEASE
    { Pool pool(0); }
#endif
#ifdef FABLE_TEST_AMBIENT_PAIR
    retain(&COwnerPart_00c44eb0::Get1C);
    retain(&CResourceTable_00c44eb0::Lookup);
    retain(&CAmbientEmitter::InitializeThingFilters);
    retain(&CAmbientEmitter::AcquireSounds);
    COwner_00c44eb0 owner;
    COwnerPart_00c44eb0 part;
    owner.m_pPart=&part;
    { CVtable_012b7ca0 list(0); CVtable_012b7ce8 second(0); }
#else
    { CPKArray a(0); }
#endif
    CResourceWorld host;
    world=&host;
    union { unsigned long align; unsigned char bytes[sizeof(CAmbientEmitter)]; } data;
    base=data.bytes;
    for (unsigned i=0;i<4096;++i) {
        memset(base,i,sizeof(data));
        capacity=i%33;
#ifdef FABLE_TEST_AMBIENT_PAIR
        creation=0;
        world->m_pResources=&resourceTable;
        world->m_resourceKey=i%127;
        CAmbientEmitter* p=new (base) CAmbientEmitter(world,&owner);
        check(creation==5 && p->m_pWorld==world && p->m_pOwner==&owner);
        check(p->m_80.m_count==0 && p->m_80.m_capacity==i%127);
        if (p->m_80.m_capacity) p->m_80.m_pData[p->m_80.m_capacity-1]=i;
#else
        CAmbientEmitter* p=new (base) CAmbientEmitter(world,0);
#endif
#ifdef FABLE_TEST_NODE_RELEASE
        checkPool(&p->m_8,capacity);
#endif
        step=0;
        observe=true;
        p->~CAmbientEmitter();
        observe=false;
#ifdef FABLE_TEST_AMBIENT_PAIR
        check(step==5);
#elif defined(FABLE_TEST_NODE_RELEASE)
        check(step==6);
#else
        check(step==7);
#endif
    }
    puts("00c44f80_TEST PASS (4096 ordered destructions)");
    return 0;
}
