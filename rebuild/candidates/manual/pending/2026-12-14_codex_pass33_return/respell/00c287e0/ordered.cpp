// Supplemental event-set integration, compiled against the original caller declarations.
extern "C" void* __cdecl memmove(void*,const void*,unsigned int);
extern "C" void* (__cdecl* _imp__memmove)(void*,const void*,unsigned int)=memmove;
#ifdef FABLE_TEST_REAL_PLAYBACK
#define FABLE_RETAIL_C3DVECTOR_SWAPYZ
#endif
#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#include "00c22520.cpp"

static void checkAt(bool ok,int line) {
    if (!ok) { printf("failure line %d\n",line); exit(1); }
}
#define check(expr) checkAt((expr),__LINE__)
template<class T> static void retain(T fn) { check(fn!=0); }
static unsigned char* base;
static unsigned offset(const void* p) { return unsigned(static_cast<const unsigned char*>(p)-base); }
static unsigned step;
static bool observe;
#ifdef FABLE_TEST_LIST_OPERATIONS
template<> void PKCTRList<CUnprovenListItem_012b39b8>::MorphToArray();
template<> void PKCTRList<CUnprovenListItem_012b39b8>::MorphToTree();
template<> CUnprovenListItem_012b39b8* PKCTRList<CUnprovenListItem_012b39b8>::Find(const CUnprovenListItem_012b39b8* item);
template<> void PKCTRList<CUnprovenListItem_012b39b8>::Remove(CUnprovenListItem_012b39b8* item);
template<> void PKCTRList<CUnprovenListItem_012b39b8>::Add(CUnprovenListItem_012b39b8* item);
template<> CUnprovenListItem_012b39b8* PKCTRList<CUnprovenListItem_012b39b8>::GetFirst();
template<> CUnprovenListItem_012b39b8* PKCTRList<CUnprovenListItem_012b39b8>::GetLast();
template<> CUnprovenListItem_012b39b8* PKCTRList<CUnprovenListItem_012b39b8>::GetItemByIndex(long);
template<> void PKCTRList<CUnprovenListItem_012b39b8>::Reserve(long);
template<> long PKCTRList<CUnprovenListItem_012b39b8>::GetCount();
template<> void PKCTRList<CUnprovenListItem_012b3a38>::MorphToArray();
template<> void PKCTRList<CUnprovenListItem_012b3a38>::MorphToTree();
template<> CUnprovenListItem_012b3a38* PKCTRList<CUnprovenListItem_012b3a38>::Find(const CUnprovenListItem_012b3a38* item);
template<> void PKCTRList<CUnprovenListItem_012b3a38>::Remove(CUnprovenListItem_012b3a38* item);
template<> void PKCTRList<CUnprovenListItem_012b3a38>::Add(CUnprovenListItem_012b3a38* item);
template<> CUnprovenListItem_012b3a38* PKCTRList<CUnprovenListItem_012b3a38>::GetFirst();
template<> CUnprovenListItem_012b3a38* PKCTRList<CUnprovenListItem_012b3a38>::GetLast();
template<> CUnprovenListItem_012b3a38* PKCTRList<CUnprovenListItem_012b3a38>::GetItemByIndex(long);
template<> void PKCTRList<CUnprovenListItem_012b3a38>::Reserve(long);
template<> long PKCTRList<CUnprovenListItem_012b3a38>::GetCount();
template<> void PKCTRList<CUnprovenListItem_012b3938>::MorphToArray();
template<> void PKCTRList<CUnprovenListItem_012b3938>::MorphToTree();
template<> CUnprovenListItem_012b3938* PKCTRList<CUnprovenListItem_012b3938>::Find(const CUnprovenListItem_012b3938* item);
template<> void PKCTRList<CUnprovenListItem_012b3938>::Remove(CUnprovenListItem_012b3938* item);
template<> void PKCTRList<CUnprovenListItem_012b3938>::Add(CUnprovenListItem_012b3938* item);
template<> CUnprovenListItem_012b3938* PKCTRList<CUnprovenListItem_012b3938>::GetFirst();
template<> CUnprovenListItem_012b3938* PKCTRList<CUnprovenListItem_012b3938>::GetLast();
template<> CUnprovenListItem_012b3938* PKCTRList<CUnprovenListItem_012b3938>::GetItemByIndex(long);
template<> void PKCTRList<CUnprovenListItem_012b3938>::Reserve(long);
template<> long PKCTRList<CUnprovenListItem_012b3938>::GetCount();
template<> void PKCTRList<CUnprovenListItem_012b3978>::MorphToArray();
template<> void PKCTRList<CUnprovenListItem_012b3978>::MorphToTree();
template<> CUnprovenListItem_012b3978* PKCTRList<CUnprovenListItem_012b3978>::Find(const CUnprovenListItem_012b3978* item);
template<> void PKCTRList<CUnprovenListItem_012b3978>::Remove(CUnprovenListItem_012b3978* item);
template<> void PKCTRList<CUnprovenListItem_012b3978>::Add(CUnprovenListItem_012b3978* item);
template<> CUnprovenListItem_012b3978* PKCTRList<CUnprovenListItem_012b3978>::GetFirst();
template<> CUnprovenListItem_012b3978* PKCTRList<CUnprovenListItem_012b3978>::GetLast();
template<> CUnprovenListItem_012b3978* PKCTRList<CUnprovenListItem_012b3978>::GetItemByIndex(long);
template<> void PKCTRList<CUnprovenListItem_012b3978>::Reserve(long);
template<> long PKCTRList<CUnprovenListItem_012b3978>::GetCount();
template<> void PKCTRList<CUnprovenListItem_012b39f8>::MorphToArray();
template<> void PKCTRList<CUnprovenListItem_012b39f8>::MorphToTree();
template<> CUnprovenListItem_012b39f8* PKCTRList<CUnprovenListItem_012b39f8>::Find(const CUnprovenListItem_012b39f8* item);
template<> void PKCTRList<CUnprovenListItem_012b39f8>::Remove(CUnprovenListItem_012b39f8* item);
template<> void PKCTRList<CUnprovenListItem_012b39f8>::Add(CUnprovenListItem_012b39f8* item);
template<> CUnprovenListItem_012b39f8* PKCTRList<CUnprovenListItem_012b39f8>::GetFirst();
template<> CUnprovenListItem_012b39f8* PKCTRList<CUnprovenListItem_012b39f8>::GetLast();
template<> CUnprovenListItem_012b39f8* PKCTRList<CUnprovenListItem_012b39f8>::GetItemByIndex(long);
template<> void PKCTRList<CUnprovenListItem_012b39f8>::Reserve(long);
template<> long PKCTRList<CUnprovenListItem_012b39f8>::GetCount();
#endif
template<class T> inline void PKCTRList<T>::MorphToArray() { abort(); }
template<class T> inline void PKCTRList<T>::MorphToTree() { abort(); }
template<class T> inline T* PKCTRList<T>::Find(const T*) { abort(); return 0; }
template<class T> inline void PKCTRList<T>::Remove(T*) { abort(); }
template<class T> inline void PKCTRList<T>::Add(T*) { abort(); }
#ifdef FABLE_TEST_EVENT_VISITORS
template<> void PKCTRList<CUnprovenListItem_012b39b8>::ForEach(void*);
template<> void PKCTRList<CUnprovenListItem_012b3a38>::ForEach(void*);
template<> void PKCTRList<CUnprovenListItem_012b3938>::ForEach(void*);
template<> void PKCTRList<CUnprovenListItem_012b3978>::ForEach(void*);
template<> void PKCTRList<CUnprovenListItem_012b39f8>::ForEach(void*);
#endif
template<class T> inline void PKCTRList<T>::ForEach(void*) { abort(); }
template<class T> inline T* PKCTRList<T>::GetFirst() { abort(); return 0; }
template<class T> inline T* PKCTRList<T>::GetLast() { abort(); return 0; }
template<class T> inline T* PKCTRList<T>::GetItemByIndex(long) { abort(); return 0; }
template<class T> inline void PKCTRList<T>::Reserve(long) { abort(); }
template<class T> inline long PKCTRList<T>::GetCount() { abort(); return 0; }
#ifndef FABLE_TEST_LIST_COMPARE
inline int CVtable_012b3ec8::IsEqual(const void*,const void*) const { abort(); return 0; }
#endif
#ifndef FABLE_TEST_LIST_COMPARE
inline int CVtable_012b3ec8::IsLess(const void*,const void*) const { abort(); return 0; }
#endif
#ifndef FABLE_TEST_LIST_COMPARE
inline int CVtable_012b3ec8::IsKeyEqual(const void*,const void*) const { abort(); return 0; }
#endif
#ifndef FABLE_TEST_LIST_COMPARE
inline int CVtable_012b3ec8::IsKeyLess(const void*,const void*) const { abort(); return 0; }
#endif
#ifndef FABLE_TEST_LIST_TRANSFER
inline void CVtable_012b3ec8::TransferAllFrom(PKCTRList<CUnprovenListItem_012b3938>*) { abort(); }
#endif
#ifndef FABLE_TEST_LIST_TRANSFER
inline CUnprovenListItem_012b3938* CVtable_012b3ec8::FindByKey(const void*) { abort(); return 0; }
#endif
#ifndef FABLE_TEST_LIST_COMPARE
inline int CVtable_012b3f10::IsEqual(const void*,const void*) const { abort(); return 0; }
#endif
#ifndef FABLE_TEST_LIST_COMPARE
inline int CVtable_012b3f10::IsLess(const void*,const void*) const { abort(); return 0; }
#endif
#ifndef FABLE_TEST_LIST_COMPARE
inline int CVtable_012b3f10::IsKeyEqual(const void*,const void*) const { abort(); return 0; }
#endif
#ifndef FABLE_TEST_LIST_COMPARE
inline int CVtable_012b3f10::IsKeyLess(const void*,const void*) const { abort(); return 0; }
#endif
#ifndef FABLE_TEST_LIST_TRANSFER
inline void CVtable_012b3f10::TransferAllFrom(PKCTRList<CUnprovenListItem_012b3978>*) { abort(); }
#endif
#ifndef FABLE_TEST_LIST_TRANSFER
inline CUnprovenListItem_012b3978* CVtable_012b3f10::FindByKey(const void*) { abort(); return 0; }
#endif
#ifndef FABLE_TEST_LIST_COMPARE
inline int CVtable_012b3f58::IsEqual(const void*,const void*) const { abort(); return 0; }
#endif
#ifndef FABLE_TEST_LIST_COMPARE
inline int CVtable_012b3f58::IsLess(const void*,const void*) const { abort(); return 0; }
#endif
#ifndef FABLE_TEST_LIST_COMPARE
inline int CVtable_012b3f58::IsKeyEqual(const void*,const void*) const { abort(); return 0; }
#endif
#ifndef FABLE_TEST_LIST_COMPARE
inline int CVtable_012b3f58::IsKeyLess(const void*,const void*) const { abort(); return 0; }
#endif
#ifndef FABLE_TEST_LIST_TRANSFER
inline void CVtable_012b3f58::TransferAllFrom(PKCTRList<CUnprovenListItem_012b39b8>*) { abort(); }
#endif
#ifndef FABLE_TEST_LIST_TRANSFER
inline CUnprovenListItem_012b39b8* CVtable_012b3f58::FindByKey(const void*) { abort(); return 0; }
#endif
#ifndef FABLE_TEST_LIST_COMPARE
inline int CVtable_012b3ac8::IsEqual(const void*,const void*) const { abort(); return 0; }
#endif
#ifndef FABLE_TEST_LIST_COMPARE
inline int CVtable_012b3ac8::IsLess(const void*,const void*) const { abort(); return 0; }
#endif
#ifndef FABLE_TEST_LIST_COMPARE
inline int CVtable_012b3ac8::IsKeyEqual(const void*,const void*) const { abort(); return 0; }
#endif
#ifndef FABLE_TEST_LIST_COMPARE
inline int CVtable_012b3ac8::IsKeyLess(const void*,const void*) const { abort(); return 0; }
#endif
#ifndef FABLE_TEST_LIST_TRANSFER
inline void CVtable_012b3ac8::TransferAllFrom(PKCTRList<CUnprovenListItem_012b39b8>*) { abort(); }
#endif
#ifndef FABLE_TEST_LIST_TRANSFER
inline CUnprovenListItem_012b39b8* CVtable_012b3ac8::FindByKey(const void*) { abort(); return 0; }
#endif
#ifndef FABLE_TEST_LIST_COMPARE
inline int CVtable_012b3b10::IsEqual(const void*,const void*) const { abort(); return 0; }
#endif
#ifndef FABLE_TEST_LIST_COMPARE
inline int CVtable_012b3b10::IsLess(const void*,const void*) const { abort(); return 0; }
#endif
#ifndef FABLE_TEST_LIST_COMPARE
inline int CVtable_012b3b10::IsKeyEqual(const void*,const void*) const { abort(); return 0; }
#endif
#ifndef FABLE_TEST_LIST_COMPARE
inline int CVtable_012b3b10::IsKeyLess(const void*,const void*) const { abort(); return 0; }
#endif
#ifndef FABLE_TEST_LIST_TRANSFER
inline void CVtable_012b3b10::TransferAllFrom(PKCTRList<CUnprovenListItem_012b39b8>*) { abort(); }
#endif
#ifndef FABLE_TEST_LIST_TRANSFER
inline CUnprovenListItem_012b39b8* CVtable_012b3b10::FindByKey(const void*) { abort(); return 0; }
#endif
#ifndef FABLE_TEST_LIST_COMPARE
inline int CVtable_012b3b58::IsEqual(const void*,const void*) const { abort(); return 0; }
#endif
#ifndef FABLE_TEST_LIST_COMPARE
inline int CVtable_012b3b58::IsLess(const void*,const void*) const { abort(); return 0; }
#endif
#ifndef FABLE_TEST_LIST_COMPARE
inline int CVtable_012b3b58::IsKeyEqual(const void*,const void*) const { abort(); return 0; }
#endif
#ifndef FABLE_TEST_LIST_COMPARE
inline int CVtable_012b3b58::IsKeyLess(const void*,const void*) const { abort(); return 0; }
#endif
#ifndef FABLE_TEST_LIST_TRANSFER
inline void CVtable_012b3b58::TransferAllFrom(PKCTRList<CUnprovenListItem_012b39f8>*) { abort(); }
#endif
#ifndef FABLE_TEST_LIST_TRANSFER
inline CUnprovenListItem_012b39f8* CVtable_012b3b58::FindByKey(const void*) { abort(); return 0; }
#endif
#ifndef FABLE_TEST_LIST_COMPARE
inline int CVtable_012b3ba8::IsEqual(const void*,const void*) const { abort(); return 0; }
#endif
#ifndef FABLE_TEST_LIST_COMPARE
inline int CVtable_012b3ba8::IsLess(const void*,const void*) const { abort(); return 0; }
#endif
#ifndef FABLE_TEST_LIST_COMPARE
inline int CVtable_012b3ba8::IsKeyEqual(const void*,const void*) const { abort(); return 0; }
#endif
#ifndef FABLE_TEST_LIST_COMPARE
inline int CVtable_012b3ba8::IsKeyLess(const void*,const void*) const { abort(); return 0; }
#endif
#ifndef FABLE_TEST_LIST_TRANSFER
inline void CVtable_012b3ba8::TransferAllFrom(PKCTRList<CUnprovenListItem_012b3a38>*) { abort(); }
#endif
#ifndef FABLE_TEST_LIST_TRANSFER
inline CUnprovenListItem_012b3a38* CVtable_012b3ba8::FindByKey(const void*) { abort(); return 0; }
#endif
#ifndef FABLE_TEST_LIST_COMPARE
inline int CVtable_012b3860::IsEqual(const void*,const void*) const { abort(); return 0; }
#endif
#ifndef FABLE_TEST_LIST_COMPARE
inline int CVtable_012b3860::IsLess(const void*,const void*) const { abort(); return 0; }
#endif
#ifndef FABLE_TEST_LIST_COMPARE
inline int CVtable_012b3860::IsKeyEqual(const void*,const void*) const { abort(); return 0; }
#endif
#ifndef FABLE_TEST_LIST_COMPARE
inline int CVtable_012b3860::IsKeyLess(const void*,const void*) const { abort(); return 0; }
#endif
#ifndef FABLE_TEST_LIST_TRANSFER
inline void CVtable_012b3860::TransferAllFrom(PKCTRList<CUnprovenListItem_012b3a38>*) { abort(); }
#endif
#ifndef FABLE_TEST_LIST_TRANSFER
inline CUnprovenListItem_012b3a38* CVtable_012b3860::FindByKey(const void*) { abort(); return 0; }
#endif
#ifndef FABLE_TEST_LIST_COMPARE
inline int CVtable_012b38a8::IsEqual(const void*,const void*) const { abort(); return 0; }
#endif
#ifndef FABLE_TEST_LIST_COMPARE
inline int CVtable_012b38a8::IsLess(const void*,const void*) const { abort(); return 0; }
#endif
#ifndef FABLE_TEST_LIST_COMPARE
inline int CVtable_012b38a8::IsKeyEqual(const void*,const void*) const { abort(); return 0; }
#endif
#ifndef FABLE_TEST_LIST_COMPARE
inline int CVtable_012b38a8::IsKeyLess(const void*,const void*) const { abort(); return 0; }
#endif
#ifndef FABLE_TEST_LIST_TRANSFER
inline void CVtable_012b38a8::TransferAllFrom(PKCTRList<CUnprovenListItem_012b3a38>*) { abort(); }
#endif
#ifndef FABLE_TEST_LIST_TRANSFER
inline CUnprovenListItem_012b3a38* CVtable_012b38a8::FindByKey(const void*) { abort(); return 0; }
#endif
#ifndef FABLE_TEST_LIST_COMPARE
inline int CVtable_012b38f0::IsEqual(const void*,const void*) const { abort(); return 0; }
#endif
#ifndef FABLE_TEST_LIST_COMPARE
inline int CVtable_012b38f0::IsLess(const void*,const void*) const { abort(); return 0; }
#endif
#ifndef FABLE_TEST_LIST_COMPARE
inline int CVtable_012b38f0::IsKeyEqual(const void*,const void*) const { abort(); return 0; }
#endif
#ifndef FABLE_TEST_LIST_COMPARE
inline int CVtable_012b38f0::IsKeyLess(const void*,const void*) const { abort(); return 0; }
#endif
#ifndef FABLE_TEST_LIST_TRANSFER
inline void CVtable_012b38f0::TransferAllFrom(PKCTRList<CUnprovenListItem_012b3a38>*) { abort(); }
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

typedef PKCFrallocStatic<CSoundEvent> EventPool;
typedef PKCFrallocStatic<CCodaPlayback> PlaybackPool;
typedef PKCFrallocStatic<CSoundEventGroup> GroupPool;
#ifndef FABLE_TEST_TYPED_POOLS
template<> inline void PlaybackPool::Return(CCodaPlayback*) { abort(); }
template<> inline CCodaPlayback* PlaybackPool::Take() { abort(); return 0; }
template<> inline void GroupPool::Return(CSoundEventGroup*) { abort(); }
template<> inline CSoundEventGroup* GroupPool::Take() { abort(); return 0; }
#endif
template<> inline void EventPool::Return(CSoundEvent*) { abort(); }
template<> inline CSoundEvent* EventPool::Take() { abort(); return 0; }
static unsigned counts[24];
static void visit(void* address) {
    if (!observe) return;
    check(step<sizeof(counts)/sizeof(counts[0]));
    counts[step++]=offset(address);
}

inline PKCTRRedblackTree::PKCTRRedblackTree(PKCTRAllocator*) {}
inline PKCTRRedblackTree::~PKCTRRedblackTree() { visit(this); }
#ifndef FABLE_TEST_NODE_RELEASE
template<> inline Pool::PKCFrallocStatic(unsigned long) {}
#endif
template<> inline EventPool::PKCFrallocStatic(unsigned long) {}
#ifndef FABLE_TEST_NODE_RELEASE
template<> inline Pool::~PKCFrallocStatic() throw() { visit(this); }
#endif
template<> inline EventPool::~PKCFrallocStatic() { visit(this); }
#ifndef FABLE_TEST_TYPED_POOLS
template<> inline GroupPool::~PKCFrallocStatic() { visit(this); }
#endif
#ifndef FABLE_TEST_TYPED_POOLS
template<> inline PlaybackPool::~PKCFrallocStatic() { visit(this); }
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
static unsigned bufferFrees,poolNames;
static unsigned char backing[64];
void __fastcall PoolFree(void* raw) {
    check(raw==backing && observe);
    ++bufferFrees;
}
inline CString::~CString() {
    if (!observe || offset(this)!=0x334+0x450) return;
    PKCHandleBasedMemoryPool* pool=reinterpret_cast<PKCHandleBasedMemoryPool*>(base+0x334);
    check(m_pchData==emptyText && !pool->Buffer && !pool->UnalignedBuffer);
    check(!pool->AllocatedSize && !pool->NumAllocations && !pool->LockCount && !pool->LargestFreeArea);
    check(bufferFrees==poolNames+1);
    ++poolNames;
    visit(pool);
}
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
inline PKCHandleBasedMemoryPool::PKCHandleBasedMemoryPool() {
    AllocatedSize=NumAllocations=LockCount=LargestFreeArea=0;
    Buffer=UnalignedBuffer=0;
    Handles._Myfirst=Handles._Mylast=Handles._Myend=0;
    Name=emptyText;
}
inline bool PKCHandleBasedMemoryPool::Initialise(unsigned long n, unsigned long flags) {
    check(n==1024 && !flags);
    Buffer=backing+16;
    UnalignedBuffer=backing;
    PoolSize=n;
    AllocatedSize=10;
    NumAllocations=2;
    LockCount=1;
    LargestFreeArea=64;
    if (poolNames&1) {
        Handles._Myfirst=static_cast<CHeader**>(::operator new(64));
        Handles._Mylast=Handles._Myfirst+4;
        Handles._Myend=Handles._Myfirst+16;
    }
    return true;
}
#ifndef FABLE_TEST_TYPED_POOLS
template<> inline PlaybackPool::PKCFrallocStatic(unsigned long) {}
#endif
#ifndef FABLE_TEST_TYPED_POOLS
template<> inline GroupPool::PKCFrallocStatic(unsigned long) {}
#endif
#ifndef FABLE_TEST_EVENT_PAIR
inline CSoundEventSet::CSoundEventSet(long e,long g,long)
    : m_events(e), m_table48(2*e), m_table60(e), m_table78(e), m_table90(e),
      m_tableA8(e), m_tableC0(e), m_viewD8(&m_table48), m_view108(&m_table60),
      m_view138(&m_table78), m_view168(&m_table90), m_view198(&m_tableA8),
      m_view1C8(&m_tableC0), m_playbacks(g), m_table210(g), m_view228(&m_table210),
      m_eventGroups(e), m_330(0) {}
#endif
inline CVtable_012b3f10::CVtable_012b3f10(void* allocator)
    : PKCTRList<CUnprovenListItem_012b3978>(&m_tree), m_tree(static_cast<PKCTRAllocator*>(allocator)) {}
inline CVtable_012b3f58::CVtable_012b3f58(void* allocator)
    : PKCTRList<CUnprovenListItem_012b39b8>(&m_tree), m_tree(static_cast<PKCTRAllocator*>(allocator)) {}
inline CVtable_012b3ac8::CVtable_012b3ac8(void* allocator)
    : PKCTRList<CUnprovenListItem_012b39b8>(&m_tree), m_tree(static_cast<PKCTRAllocator*>(allocator)) {}
inline CVtable_012b3b10::CVtable_012b3b10(void* allocator)
    : PKCTRList<CUnprovenListItem_012b39b8>(&m_tree), m_tree(static_cast<PKCTRAllocator*>(allocator)) {}
inline CVtable_012b3b58::CVtable_012b3b58(void* allocator)
    : PKCTRList<CUnprovenListItem_012b39f8>(&m_tree), m_tree(static_cast<PKCTRAllocator*>(allocator)) {}
#ifdef FABLE_TEST_LIST_COMPARE
class CUnprovenKey_00c24760 {
public:
    unsigned long Data[4];
};
inline bool __fastcall operator==(const CUnprovenKey_00c24760&, const CUnprovenKey_00c24760&) { abort(); return false; }
inline bool __fastcall operator<(const CUnprovenKey_00c24760&, const CUnprovenKey_00c24760&) { abort(); return false; }
#endif
#ifdef FABLE_TEST_TYPED_POOLS
#define FABLE_RETAIL_LIBPK_POOL_ELEMENTS_PASS33
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#include "libpk/CSoundEventGroup.h"
#include "libpk/CCodaPlayback.h"
static unsigned groupsBuilt, groupsReleased, slotsBuilt, slotsReleased;
#ifndef FABLE_TEST_REAL_GROUP
inline long* CSoundEventGroup::GetIndexSlot() { abort(); return 0; }
inline void CSoundEventGroup::ResetLevel(CSoundEventManager* manager) { abort(); }
inline void CSoundEventGroup::SetUserGain(CSoundEventManager* manager,float gain) { abort(); }
inline void CSoundEventGroup::SetPlaybackParameter(CSoundEventManager* manager,float value) { abort(); }
inline void CSoundEventGroup::ResetPlaybackState(CSoundEventManager* manager) { abort(); }
inline void CSoundEventGroup::Set3DPosition(CSoundEventManager* manager,const CSoundPosition& position) { abort(); }
inline void CSoundEventGroup::SetPositionParameters(CSoundEventManager* manager,float first,float second) { abort(); }
inline void CSoundEventGroup::ApplyPan(CSoundEventManager* manager,float pan) { abort(); }
inline bool CSoundEventGroup::GetPositionFlag(CSoundEventManager* manager) { abort(); return 0; }
inline float CSoundEventGroup::GetGain(CSoundEventManager* manager, long* remaining) { abort(); return 0; }
inline long CSoundEventGroup::GetPlaybackKind(CSoundEventManager* manager) { abort(); return 0; }
inline bool CSoundEventGroup::QueryAudible(CSoundEventManager*) { abort(); return false; }
#endif
#ifdef FABLE_TEST_REAL_PLAYBACK
#include "engine/CodaPositionApi.h"
#include "engine/C3DVector.h"
#include "libpk/CCodaPlayback.h"
#include "libpk/PKCProtectionInstance.h"
static unsigned depth,entries,calls;
static long playing;
static unsigned long cursor;
static CCodaPlayback* expected;
static float value;
static void requireVoice(bool ok) { if (!ok) abort(); }
inline PKCCriticalSection::PKCCriticalSection() {}
inline PKCCriticalSection::~PKCCriticalSection() {}
PKCCriticalSection g_soundLock;
inline PKCProtectionInstance::PKCProtectionInstance(PKCCriticalSection* section)
    : m_pSection(section),m_tick(0) {
    requireVoice(!depth && section==&g_soundLock);
    ++depth;
    ++entries;
}
inline PKCProtectionInstance::~PKCProtectionInstance() {
    requireVoice(depth==1 && m_pSection==&g_soundLock);
    --depth;
}
static void received(CHANDLE source) {
    requireVoice(depth==1 && source==expected);
    ++calls;
}
extern "C" void __stdcall New_c35b10(CHANDLE, float);
extern "C" void __stdcall CODA_SetSourceVolume(CHANDLE, float);
extern "C" long __stdcall CODA_IsSourcePlaying(CHANDLE);
extern "C" unsigned long __stdcall CODA_GetSourcePosition(CHANDLE);
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();
extern "C" long __stdcall CODA_SourcePlay(CHANDLE, long);
void __stdcall ProcessQueue_00c35c50(CHANDLE, long, long);
struct CMailboxTarget;
void __stdcall NotifyTarget(CMailboxTarget*, long, long);
extern "C" void __stdcall CodaSource_SetPropertyFCUnlessAccepted(CHANDLE, float);

extern "C" inline void __stdcall New_c35b10(CHANDLE s,float v) { received(s); value=v; }
extern "C" inline void __stdcall CODA_SetSourceVolume(CHANDLE s,float v) { received(s); value=v; }
#pragma comment(lib,"kernel32.lib")
extern "C" inline long __stdcall CODA_IsSourcePlaying(CHANDLE s) { received(s); return playing; }
extern "C" inline unsigned long __stdcall CODA_GetSourcePosition(CHANDLE s) { received(s); return cursor; }
extern "C" inline long __stdcall CODA_SourcePlay(CHANDLE s,long x) {
    received(s); requireVoice(!x && !expected->m_loopsLeft); return 0;
}
inline void __stdcall ProcessQueue_00c35c50(CHANDLE s,long x,long y) {
    received(s); requireVoice(!x && !y && !expected->m_loopsLeft);
}
struct CMailboxTarget;
inline void __stdcall NotifyTarget(CMailboxTarget* s,long x,long y) {
    received(s); requireVoice(!x && !y && expected->m_bLooping==(playing!=0));
}
extern "C" inline void __stdcall CodaSource_SetPropertyFCUnlessAccepted(CHANDLE s,float v) { received(s); value=v; }
static C3DVector original;
inline C3DVector C3DVector::SwapYZ() const {
    C3DVector result;
    result.X=X; result.Y=Z; result.Z=Y;
    return result;
}
extern "C" inline void __stdcall CODA_3DSourceSetPosition(CHANDLE s,const CVECTOR* p) {
    received(s);
    requireVoice(p->x==original.X && p->y==original.Z && p->z==original.Y);
}
template<class T> static void keepVoice(T fn) { requireVoice(fn!=0); }
#else
inline void CCodaPlayback::SetSourceProperty20(float) { abort(); }
inline void CCodaPlayback::SetVolume(CPanel*,float) { abort(); }
inline void CCodaPlayback::GetPlayProgress(CPanel*,SPlayProgress*) { abort(); }
inline void CCodaPlayback::ResetLoopCount() { abort(); }
inline void CCodaPlayback::ResetPlayback() { abort(); }
inline void CCodaPlayback::Finish() { abort(); }
inline void CCodaPlayback::SetSourcePropertyFC(float) { abort(); }
inline void CCodaPlayback::SetPosition(const C3DVector&) { abort(); }

#endif
#ifndef FABLE_TEST_LIFETIMES
inline CSoundEventGroup::CSoundEventGroup() { ++groupsBuilt; }
inline CSoundEventGroup::~CSoundEventGroup() { ++groupsReleased; }
inline CCodaPlayback::CCodaPlayback() { ++slotsBuilt; }
inline CCodaPlayback::~CCodaPlayback() { ++slotsReleased; }
#endif
template<class T> static void checkEntries(PKCFrallocStatic<T>& pool,unsigned n) {
    check(pool.m_count==n && pool.AvailableCount==n && !pool.WriteIndex);
    for(unsigned i=0;i<n;++i) check(pool.Take()==pool.m_pData+i);
    check(!pool.Take());
    for(unsigned j=0;j<n;++j) pool.Return(pool.m_pData+j);
    check(pool.AvailableCount==n && !pool.WriteIndex);
}
#endif
int main() {
#ifdef FABLE_TEST_REAL_PLAYBACK
    { PKCProtectionInstance guard(&g_soundLock); }
    keepVoice(&New_c35b10);
    keepVoice(&CODA_SetSourceVolume);
    keepVoice(&CODA_IsSourcePlaying);
    keepVoice(&CODA_GetSourcePosition);
    keepVoice(&CODA_SourcePlay);
    keepVoice(&ProcessQueue_00c35c50);
    keepVoice(&NotifyTarget);
    keepVoice(&CodaSource_SetPropertyFCUnlessAccepted);
    keepVoice(&CODA_3DSourceSetPosition);
    keepVoice(&C3DVector::SwapYZ);
#endif
#ifdef FABLE_TEST_TYPED_POOLS
    { CSoundEventGroup g; CCodaPlayback p; }
#ifdef FABLE_TEST_LIFETIMES
    struct TestGroup : CSoundEventGroup {};
    struct TestPlayback : CCodaPlayback {};
    TestGroup group;
    TestPlayback voice;
    check(group.Index==-1 && !group.First && !voice.m_pSource);
#endif
#endif
#ifdef FABLE_TEST_LIST_COMPARE
    retain(&operator==);
    retain(&operator<);
#endif
    retain(&PKCHandleBasedMemoryPool::Initialise);
#ifdef FABLE_TEST_NODE_RELEASE
    { EventPool events(0); PKCTRRedblackTree tree(0); PKCHandleBasedMemoryPool handles; GroupPool slots(0); PlaybackPool playbacks(0); }
#else
    { Pool pool(0); EventPool events(0); PKCTRRedblackTree tree(0); PKCHandleBasedMemoryPool handles; GroupPool slots(0); PlaybackPool playbacks(0); }
#endif
#ifdef FABLE_TEST_EVENT_PAIR
    { CVtable_012b3ec8 tree; }
    { CVtable_012b3ba8 tree; }
    { CVtable_012b3860 tree; }
    { CVtable_012b38a8 tree; }
    { CVtable_012b38f0 tree; }
    { CVtable_012b3f10 view(0); }
    { CVtable_012b3f58 view(0); }
    { CVtable_012b3ac8 view(0); }
    { CVtable_012b3b10 view(0); }
    { CVtable_012b3b58 view(0); }
#endif
    const unsigned sequence[]={0x334,0x318,0x2f0,0x2c0,0x290,0x260,0x230,0x210,0x1f8,0x1d0,0x1a0,0x170,0x140,0x110,0xe0,0xc0,0xa8,0x90,0x78,0x60,0x48,0x30,8};
    union { unsigned long align; unsigned char data[sizeof(CSoundEventSet)]; } image;
    base=image.data;
    for (unsigned i=0;i<4096;++i) {
        memset(base,i,sizeof(image));
        unsigned e=i%17, g=(i/17)%33;
#ifdef FABLE_TEST_TYPED_POOLS
        slotsBuilt=slotsReleased=groupsBuilt=groupsReleased=0;
#endif
        CSoundEventSet* set=new(base) CSoundEventSet(e,g,1024);
#ifdef FABLE_TEST_NODE_RELEASE
        checkPool(&set->m_table48,2*e);
        checkPool(&set->m_table60,e);
        checkPool(&set->m_table78,e);
        checkPool(&set->m_table90,e);
        checkPool(&set->m_tableA8,e);
        checkPool(&set->m_tableC0,e);
        checkPool(&set->m_table210,g);
#ifdef FABLE_TEST_TYPED_POOLS
#ifdef FABLE_TEST_LIFETIMES
        for (unsigned m=0;m<g;++m) {
            CCodaPlayback& p=set->m_playbacks.m_pData[m];
            check(!p.PEvent && !p.Unrecovered08 && !p.m_pSource);
#ifdef FABLE_TEST_REAL_PLAYBACK
            p.m_pSource=expected=&p;
            calls=entries=0;
            p.SetSourceProperty20(float(m));
            check(value==float(m) && calls==1 && entries==1 && !depth);
            p.m_pSource=0;
#endif
        }
        for (unsigned j=0;j<e;++j) {
            CSoundEventGroup& h=set->m_eventGroups.m_pData[j];
            check(h.Index==-1 && !h.First);
#ifdef FABLE_TEST_REAL_GROUP
            check(h.GetIndexSlot()==&h.Index && !h.QueryAudible(0));
            h.ResetLevel(0);
            h.ResetPlaybackState(0);
#endif
        }
#else
        check(slotsBuilt==g && groupsBuilt==e && !slotsReleased && !groupsReleased);
#endif
        checkEntries(set->m_playbacks,g);
        checkEntries(set->m_eventGroups,e);
#endif
#endif
        step=0;
        observe=true;
        check(set->Pool.CanMoveResource(set,1)==1);
        set->Pool.ValidateResource(set);
        char copy[8]="hello";
        set->Pool.MoveResource(set,1,copy,copy+1,6);
        check(!strcmp(copy+1,"hello"));
        set->~CSoundEventSet();
        check(!set->Pool.Handles._Myfirst && !set->Pool.Handles._Mylast && !set->Pool.Handles._Myend);
        check(poolNames==i+1 && bufferFrees==i+1);
        observe=false;
#ifdef FABLE_TEST_NODE_RELEASE
        unsigned visited=0;
        for (unsigned k=0;k<23;++k) {
#ifdef FABLE_TEST_TYPED_POOLS
            if (k==1 || k==8) continue;
#endif
            if (k==7 || (k>=15 && k<=20)) continue;
            check(counts[visited++]==sequence[k]);
        }
        check(step==visited);
#if defined(FABLE_TEST_TYPED_POOLS) && !defined(FABLE_TEST_LIFETIMES)
        check(groupsReleased==e && slotsReleased==g);
#endif
#else
        check(step==23 && !memcmp(counts,sequence,sizeof(sequence)));
#endif
    }
    puts("00c287e0_GROUP PASS");
    puts("00c22520_TEST PASS (4096 ordered event set destructions)");
    return 0;
}
