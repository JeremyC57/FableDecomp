// Behaviour test for 0x00C3ACD0 PKCTRList<SDriverIndexNode>::PKCTRList(impl): a concrete list built over a container keeps that container
// as its implementation (+4) and dispatches through the list vtable (the comparator slots of the derived list, the forwarders of
// PKCTRList<SDriverIndexNode>). The libpk/PKCTRList.h members the vtable names are given test bodies here.
#include <cstdio>
#define FABLE_RETAIL_PKCTRLIST_DTOR
#include "libpk/PKCTRList.h"
struct SDriverIndexNode { public: long Key; };
static int g_dtor = 0;
template <class T> PKCTRList<T>::~PKCTRList() { ++g_dtor; }
template <class T> void PKCTRList<T>::MorphToArray() { }
template <class T> void PKCTRList<T>::MorphToTree() { }
template <class T> T* PKCTRList<T>::Find(const T*) { return 0; }
template <class T> void PKCTRList<T>::Remove(T*) { }
template <class T> void PKCTRList<T>::Add(T*) { }
template <class T> void PKCTRList<T>::ForEach(void*) { }
template <class T> T* PKCTRList<T>::GetFirst() { return 0; }
template <class T> T* PKCTRList<T>::GetLast() { return 0; }
template <class T> T* PKCTRList<T>::GetItemByIndex(long) { return 0; }
template <class T> void PKCTRList<T>::Reserve(long) { }
template <class T> long PKCTRList<T>::GetCount() { return 0; }
struct CTestList : PKCTRList<SDriverIndexNode> {
    explicit CTestList(PKCContainer_00c17b70* impl) : PKCTRList<SDriverIndexNode>(impl) { }
    PKCContainer_00c17b70* Impl() const { return m_pImpl; }
    virtual int IsEqual(const void* a, const void* b) const { return ((const SDriverIndexNode*)a)->Key == ((const SDriverIndexNode*)b)->Key; }
    virtual int IsLess(const void* a, const void* b) const { return ((const SDriverIndexNode*)a)->Key < ((const SDriverIndexNode*)b)->Key; }
    virtual int IsKeyEqual(const void*, const void*) const { return 0; }
    virtual int IsKeyLess(const void*, const void*) const { return 0; }
};
int main()
{
    int fails = 0;
    PKCContainer_00c17b70* impl = (PKCContainer_00c17b70*)(void*)&fails;   // only stored, never called
    CTestList* list = new CTestList(impl);
    if (list->Impl() != impl) { std::printf("FAIL impl\n"); ++fails; }
    SDriverIndexNode a = { 3 }, b = { 3 }, c = { 4 };
    CTypedListBase* base = list;
    if (!base->IsEqual(&a, &b) || base->IsEqual(&a, &c) || !base->IsLess(&a, &c)) { std::printf("FAIL comparators\n"); ++fails; }
    delete base;
    if (g_dtor != 1) { std::printf("FAIL dtor %d\n", g_dtor); ++fails; }
    if (fails == 0) std::printf("00c3acd0_TEST PASS\n");
    return fails;
}
