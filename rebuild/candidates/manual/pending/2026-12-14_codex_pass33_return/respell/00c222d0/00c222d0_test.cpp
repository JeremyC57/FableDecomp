#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#include "00c222d0.cpp"

static void checkAt(bool ok,int line) {
    if (!ok) { printf("failure line %d\n",line); exit(1); }
}
#define check(expr) checkAt((expr),__LINE__)
template<class T> static void retain(T fn) { check(fn!=0); }
static unsigned char* base;
static unsigned offset(const void* p) { return unsigned(static_cast<const unsigned char*>(p)-base); }
static unsigned step;
static bool observe;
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
inline int CVtable_012b3b10::IsKeyEqual(const void*,const void*) const { abort(); return 0; }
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
inline void PKCHandleBasedMemoryPool::MoveResource(void*,long,void*,void*,unsigned long) { abort(); }
inline int PKCHandleBasedMemoryPool::CanMoveResource(void*,long) { abort(); return 0; }
inline void PKCHandleBasedMemoryPool::ValidateResource(void*) { abort(); }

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
template<> inline void Pool::Return(PKCTRRedblackNode*) { abort(); }
template<> inline PKCTRRedblackNode* Pool::Take() { abort(); return 0; }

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

static unsigned events,playbacks,bytes;
inline PKCTRRedblackTree::PKCTRRedblackTree(PKCTRAllocator* a) { if (!a) visit(this); }
inline PKCTRRedblackTree::~PKCTRRedblackTree() {}
template<> inline Pool::PKCFrallocStatic(unsigned long n):m_count(n) {
    if (observe) check(n==(offset(this)==0x210 ? playbacks : offset(this)==0x48 ? 2*events : events));
    visit(this);
}
template<> inline EventPool::PKCFrallocStatic(unsigned long n):m_count(n) {
    if (observe) check(n==events);
    visit(this);
}
template<> inline Pool::~PKCFrallocStatic() throw() {}
template<> inline EventPool::~PKCFrallocStatic() {}
inline CVtable_012b3f10::CVtable_012b3f10(void* allocator)
    : PKCTRList<CUnprovenListItem_012b3978>(&m_tree), m_tree(static_cast<PKCTRAllocator*>(allocator)) {
    if (observe) check((offset(this)==0xd8 && offset(allocator)==0x48));
    visit(this);
}
inline CVtable_012b3f58::CVtable_012b3f58(void* allocator)
    : PKCTRList<CUnprovenListItem_012b39b8>(&m_tree), m_tree(static_cast<PKCTRAllocator*>(allocator)) {
    if (observe) check((offset(this)==0x108 && offset(allocator)==0x60));
    visit(this);
}
inline CVtable_012b3ac8::CVtable_012b3ac8(void* allocator)
    : PKCTRList<CUnprovenListItem_012b39b8>(&m_tree), m_tree(static_cast<PKCTRAllocator*>(allocator)) {
    if (observe) check((offset(this)==0x138 && offset(allocator)==0x78) || (offset(this)==0x168 && offset(allocator)==0x90) || (offset(this)==0x198 && offset(allocator)==0xa8));
    visit(this);
}
inline CVtable_012b3b10::CVtable_012b3b10(void* allocator)
    : PKCTRList<CUnprovenListItem_012b39b8>(&m_tree), m_tree(static_cast<PKCTRAllocator*>(allocator)) {
    if (observe) check((offset(this)==0x1c8 && offset(allocator)==0xc0));
    visit(this);
}
inline CVtable_012b3b58::CVtable_012b3b58(void* allocator)
    : PKCTRList<CUnprovenListItem_012b39f8>(&m_tree), m_tree(static_cast<PKCTRAllocator*>(allocator)) {
    if (observe) check((offset(this)==0x228 && offset(allocator)==0x210));
    visit(this);
}

#ifndef FABLE_TEST_TYPED_POOLS
template<> inline PlaybackPool::PKCFrallocStatic(unsigned long n) { if (observe) check(n==playbacks); visit(this); }
#endif
#ifndef FABLE_TEST_TYPED_POOLS
template<> inline PlaybackPool::~PKCFrallocStatic() {}
#endif
#ifndef FABLE_TEST_TYPED_POOLS
template<> inline GroupPool::PKCFrallocStatic(unsigned long n) { if (observe) check(n==events); visit(this); }
#endif
#ifndef FABLE_TEST_TYPED_POOLS
template<> inline GroupPool::~PKCFrallocStatic() {}
#endif
inline PKCHandleBasedMemoryPool::PKCHandleBasedMemoryPool() { visit(this); }
inline PKCHandleBasedMemoryPool::~PKCHandleBasedMemoryPool() {}
inline bool PKCHandleBasedMemoryPool::Initialise(unsigned long n,unsigned long flags) {
    check(n==bytes && flags==0);
    visit(this);
    return n!=0;
}
inline CSoundEventSet::~CSoundEventSet() {}
int main() {
    retain(&PKCHandleBasedMemoryPool::Initialise);
    { Pool p(0); EventPool e(0); PKCHandleBasedMemoryPool handles; PlaybackPool g(0); GroupPool s(0); }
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
    const unsigned sequence[]={8,0x30,0x48,0x60,0x78,0x90,0xa8,0xc0,0xd8,0x108,0x138,0x168,0x198,0x1c8,0x1f8,0x210,0x228,0x260,0x290,0x2c0,0x2f0,0x318,0x334,0x334};
    union { unsigned long align; unsigned char data[sizeof(CSoundEventSet)]; } image;
    base=image.data;
    for (unsigned i=0;i<4096;++i) {
        events=i&63;
        playbacks=(i>>6)&31;
        bytes=(i&2048)?i*33:0;
        memset(base,0xcc,sizeof(image));
        observe=true;
        step=0;
        CSoundEventSet* s=new(base) CSoundEventSet(events,playbacks,bytes);
        observe=false;
        check(step==24 && !memcmp(counts,sequence,sizeof(sequence)));
        check(s->m_330==0 && s->m_events.m_count==events && s->m_table210.m_count==playbacks);
        s->~CSoundEventSet();
    }
    puts("00c222d0_TEST PASS (4096 ordered event set constructions)");
    return 0;
}
