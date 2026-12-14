#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#define protected public
#include "00c44eb0.cpp"
#undef protected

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
inline int CVtable_012b7ca0::IsEqual(const void*, const void*) const { abort(); return 0; }
inline int CVtable_012b7ca0::IsLess(const void*, const void*) const { abort(); return 0; }
inline int CVtable_012b7ca0::IsKeyEqual(const void*, const void*) const { abort(); return 0; }
inline int CVtable_012b7ca0::IsKeyLess(const void*, const void*) const { abort(); return 0; }
inline void CVtable_012b7ca0::TransferAllFrom(PKCTRList<CUnprovenListItem_012b7bc8>*) { abort(); }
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
inline void CRegistry_00c44eb0::Slot0() { abort(); }
inline void CRegistry_00c44eb0::Slot4() { abort(); }
inline void CRegistry_00c44eb0::Slot8() { abort(); }
inline void CRegistry_00c44eb0::SlotC() { abort(); }
inline void CRegistry_00c44eb0::Slot10() { abort(); }
inline void CRegistry_00c44eb0::Slot14() { abort(); }
inline void CRegistry_00c44eb0::Slot18() { abort(); }
inline void CRegistry_00c44eb0::Slot1C() { abort(); }
inline void CRegistry_00c44eb0::Remove(CAmbientEmitter*) { abort(); }

static long count;
static CResourceWorld* current;


inline PKCTRRedblackTree::PKCTRRedblackTree(PKCTRAllocator* a) {
    if (observe && !a) check(step++==3 && offset(this)==0x58);
}
inline PKCTRRedblackTree::~PKCTRRedblackTree() {}

inline long COwnerPart_00c44eb0::Get1C() { check(step++==0); return count; }
template<> inline Pool::PKCFrallocStatic(unsigned long n) : m_count(n) {
    if (observe) check(step++==1 && offset(this)==8 && n==unsigned(count));
}
template<> inline Pool::~PKCFrallocStatic() throw() {}
inline CVtable_012b7ca0::CVtable_012b7ca0(void* p)
    : PKCTRList<CUnprovenListItem_012b7bc8>(&m_node), m_node(static_cast<PKCTRAllocator*>(p)) {
    if (observe) check(step++==2 && offset(this)==0x20 && offset(p)==8);
}

inline long CResourceTable_00c44eb0::Lookup(long key) {
    check(step++==4 && this==current->m_pResources && key==current->m_resourceKey);
    return count+4;
}
inline CPKArray::CPKArray(unsigned long n) {
    if (observe) check(step++==5 && n==unsigned(count+4) && offset(this)==0x80);
}
inline CPKArray::~CPKArray() {}
inline CAmbientEmitter::~CAmbientEmitter() {}
inline void CRegistry_00c44eb0::Register(void* item) {
    check(step++==6 && this==&current->m_registry && offset(item)==0);
}
inline void CAmbientEmitter::InitializeThingFilters() { check(step++==7 && offset(this)==0); }
inline void CAmbientEmitter::AcquireSounds() { check(step++==8 && offset(this)==0); }
int main() {
    retain(&COwnerPart_00c44eb0::Get1C);
    retain(&CResourceTable_00c44eb0::Lookup);
    retain(&CAmbientEmitter::InitializeThingFilters);
    retain(&CAmbientEmitter::AcquireSounds);
    { CVtable_012b7ce8 tree(0); CVtable_012b7ca0 list(0); Pool p(0); CPKArray arr(0); }
    CResourceWorld world;
    CResourceTable_00c44eb0 table;
    COwner_00c44eb0 owner;
    COwnerPart_00c44eb0 part;
    owner.m_pPart=&part;
    current=&world;
    world.m_pResources=&table;
    union { unsigned long align; unsigned char bytes[sizeof(CAmbientEmitter)]; } data;
    base=data.bytes;
    for (count=0;count<4096;++count) {
        step=0;
        observe=true;
        memset(data.bytes,0xcc,sizeof(data));
        world.m_resourceKey=count*33;
        CAmbientEmitter* item=new(base) CAmbientEmitter(&world,&owner);
        observe=false;
        check(step==9 && item->m_pWorld==&world && item->m_pOwner==&owner);
        check(item->m_8.m_count==unsigned(count));
        check(item->m_20.m_pImpl==&item->m_20.m_node);
        check(item->m_50.m_pImpl==&item->m_50.m_node);
        item->~CAmbientEmitter();
    }
    puts("00c44eb0_TEST PASS (4096 ordered constructions)");
    return 0;
}
