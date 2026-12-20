// Behaviour test for 0x00C152D0 PKCTRList<CEventScript>::Find (list vtable 0x012B2888 slot 7): links the row object and checks that the
// list forwards to its container implementation (+4), container slot 7, passing the list itself as the first argument.
// The libpk/PKCTRList.h members other than Find get stub bodies here (the list's vtable names them); Find comes from the row.
#include <cstdio>
#define FABLE_RETAIL_LIBPK_CONTAINER_DTOR_INLINE
#include "libpk/PKCTRList.h"
class CEventScript;               // the item type, opaque here (libpk/CEventScript.h models it under an opt-in); the list stores pointers only
static int g_slot = -1;
static const void* g_a = 0;
static const void* g_b = 0;
static long g_found = 7;           // storage standing for a CEventScript item
int PKCContainer_00c17b70::IsArray() { return 0; }          // the interface's own bodies (the list test needs only the overrides)
int PKCContainer_00c17b70::IsTree() { return 0; }
void PKCContainer_00c17b70::MorphToArray(void*) { }
void PKCContainer_00c17b70::MorphToTree(void*) { }
void PKCContainer_00c17b70::Reserve(long) { }
void PKCContainer_00c17b70::Add(void*, void*) { }
void PKCContainer_00c17b70::Remove(void*, void*) { }
void* PKCContainer_00c17b70::Find(void*, const void*) { return 0; }
void* PKCContainer_00c17b70::FindByKey(void*, const void*) { return 0; }
void* PKCContainer_00c17b70::GetItemByIndex(long) { return 0; }
long PKCContainer_00c17b70::GetCount() { return 0; }
void* PKCContainer_00c17b70::GetFirst() { return 0; }
void* PKCContainer_00c17b70::GetLast() { return 0; }
void PKCContainer_00c17b70::ForEach(void*) { }
struct CRecordingContainer : PKCContainer_00c17b70 {
    virtual int IsArray() { return 0; }
    virtual int IsTree() { return 0; }
    virtual void MorphToArray(void* c) { g_slot = 2; g_a = c; g_b = 0; }
    virtual void MorphToTree(void* c) { g_slot = 3; g_a = c; g_b = 0; }
    virtual void Reserve(long) { g_slot = 4; }
    virtual void Add(void* o, void* i) { g_slot = 5; g_a = o; g_b = i; }
    virtual void Remove(void* o, void* i) { g_slot = 6; g_a = o; g_b = i; }
    virtual void* Find(void* c, const void* i) { g_slot = 7; g_a = c; g_b = i; return &g_found; }
    virtual void* FindByKey(void*, const void*) { g_slot = 8; return 0; }
    virtual void* GetItemByIndex(long) { g_slot = 9; return 0; }
    virtual long GetCount() { g_slot = 10; return 0; }
    virtual void* GetFirst() { g_slot = 11; return 0; }
    virtual void* GetLast() { g_slot = 12; return 0; }
    virtual void ForEach(void*) { g_slot = 13; }
};
template <class T> void PKCTRList<T>::MorphToArray() { std::printf("FAIL stub MorphToArray\n"); }
template <class T> void PKCTRList<T>::MorphToTree() { std::printf("FAIL stub MorphToTree\n"); }
template <class T> void PKCTRList<T>::Remove(T*) { std::printf("FAIL stub Remove\n"); }
template <class T> void PKCTRList<T>::Add(T*) { std::printf("FAIL stub Add\n"); }
template <class T> void PKCTRList<T>::ForEach(void*) { }
template <class T> T* PKCTRList<T>::GetFirst() { return 0; }
template <class T> T* PKCTRList<T>::GetLast() { return 0; }
template <class T> T* PKCTRList<T>::GetItemByIndex(long) { return 0; }
template <class T> void PKCTRList<T>::Reserve(long) { }
template <class T> long PKCTRList<T>::GetCount() { return 0; }
struct CTestList : PKCTRList<CEventScript> {
    explicit CTestList(PKCContainer_00c17b70* impl) : PKCTRList<CEventScript>(impl) { }
    virtual int IsEqual(const void*, const void*) const { return 0; }
    virtual int IsLess(const void*, const void*) const { return 0; }
    virtual int IsKeyEqual(const void*, const void*) const { return 0; }
    virtual int IsKeyLess(const void*, const void*) const { return 0; }
};
int main()
{
    CRecordingContainer impl;
    CTestList obj(&impl);
    PKCTRList<CEventScript>* list = &obj;
    const void* base = static_cast<const void*>(list);
    long itemStorage = 3;
    CEventScript& item = *reinterpret_cast<CEventScript*>(&itemStorage);
    (void)itemStorage;
    CEventScript* r = list->Find(&item);
    if (!(g_slot == 7 && g_a == base && g_b == &item && r == (void*)&g_found)) { std::printf("FAIL slot %d\n", g_slot); return 1; }
    std::printf("PASS_00c152d0\n");
    return 0;
}
