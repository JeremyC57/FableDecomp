// Behaviour test for 0x00C158E0: through slot 4 the destructor runs, and the object is freed only when it is deleted. It runs the row's own code.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#include "../src/compiled/00/c1/CLandscapeBackgroundPatch_vectordeletingdestructor_00c158e0.cpp"
int PKCContainer_00c17b70::IsArray() { return 0; }  int PKCContainer_00c17b70::IsTree() { return 0; }  void PKCContainer_00c17b70::MorphToArray(void*) { }  void PKCContainer_00c17b70::MorphToTree(void*) { }  void PKCContainer_00c17b70::Reserve(long) { }
void PKCContainer_00c17b70::Add(void*, void*) { }  void PKCContainer_00c17b70::Remove(void*, void*) { }  void* PKCContainer_00c17b70::Find(void*, const void*) { return 0; }  void* PKCContainer_00c17b70::FindByKey(void*, const void*) { return 0; }
void* PKCContainer_00c17b70::GetItemByIndex(long) { return 0; }  long PKCContainer_00c17b70::GetCount() { return 0; }  void* PKCContainer_00c17b70::GetFirst() { return 0; }  void* PKCContainer_00c17b70::GetLast() { return 0; }  void PKCContainer_00c17b70::ForEach(void*) { }
PKCContainer_00c17b70::~PKCContainer_00c17b70() { }
static void* g_freed = 0; static int g_nFreed = 0; static int g_nTrees = 0; static void* g_treeDead = 0; static void* g_allocator = 0; static long g_nRoom = -1;
void __cdecl operator delete(void* block) { g_freed = block; ++g_nFreed; }
struct SBox { void* items[8]; long count; };
#define BOX (reinterpret_cast<SBox*>(PAllocator))
PKCTRRedblackTree::PKCTRRedblackTree(PKCTRAllocator* allocator) { g_allocator = allocator; PAllocator = reinterpret_cast<PKCTRAllocator*>(std::calloc(1, sizeof(SBox))); ++g_nTrees; }
PKCTRRedblackTree::~PKCTRRedblackTree() { g_treeDead = this; --g_nTrees; }
int PKCTRRedblackTree::IsArray() { return 0; }  int PKCTRRedblackTree::IsTree() { return 1; }  void PKCTRRedblackTree::MorphToArray(void*) { }  void PKCTRRedblackTree::MorphToTree(void*) { }
void PKCTRRedblackTree::Reserve(long count) { g_nRoom = count; }  void PKCTRRedblackTree::Add(void*, void* item) { BOX->items[BOX->count++] = item; }
void PKCTRRedblackTree::Remove(void*, void* item)
{
    for (long i = 0; i < BOX->count; ++i)
        if (BOX->items[i] == item) { for (long j = i + 1; j < BOX->count; ++j) BOX->items[j - 1] = BOX->items[j]; --BOX->count; return; }
}
void* PKCTRRedblackTree::Find(void*, const void*) { return 0; }  void* PKCTRRedblackTree::FindByKey(void*, const void*) { return 0; }
void* PKCTRRedblackTree::GetItemByIndex(long index) { return index >= 0 && index < BOX->count ? BOX->items[index] : 0; }  long PKCTRRedblackTree::GetCount() { return BOX->count; }
void* PKCTRRedblackTree::GetFirst() { return BOX->count ? BOX->items[0] : 0; }  void* PKCTRRedblackTree::GetLast() { return 0; }  void PKCTRRedblackTree::ForEach(void*) { }
template <class T> void PKCTRList<T>::MorphToArray() { }
template <class T> void PKCTRList<T>::MorphToTree() { }
template <class T> T* PKCTRList<T>::Find(const T*) { return 0; }
template <class T> void PKCTRList<T>::Remove(T* item) { m_pImpl->Remove(this, item); }
template <class T> void PKCTRList<T>::Add(T* item) { m_pImpl->Add(this, item); }
template <class T> void PKCTRList<T>::ForEach(void* visitor) { m_pImpl->ForEach(visitor); }
template <class T> T* PKCTRList<T>::GetFirst() { return static_cast<T*>(m_pImpl->GetFirst()); }
template <class T> T* PKCTRList<T>::GetLast() { return static_cast<T*>(m_pImpl->GetLast()); }
template <class T> T* PKCTRList<T>::GetItemByIndex(long index) { return static_cast<T*>(m_pImpl->GetItemByIndex(index)); }
template <class T> void PKCTRList<T>::Reserve(long count) { m_pImpl->Reserve(count); }
template <class T> long PKCTRList<T>::GetCount() { return m_pImpl->GetCount(); }
template <class T> int PKCTRUnkeyedList<T>::IsEqual(const void*, const void*) const { return 0; }
template <class T> int PKCTRUnkeyedList<T>::IsLess(const void*, const void*) const { return 0; }
template <class T> int PKCTRUnkeyedList<T>::IsKeyEqual(const void*, const void*) const { return 0; }
template <class T> int PKCTRUnkeyedList<T>::IsKeyLess(const void*, const void*) const { return 0; }
template <class T> void PKCTRUnkeyedList<T>::TransferAllFrom(PKCTRList<T>*) { }
template <class T, class V, const V& (T::*Getter)() const> int PKCTRMultiKeyedList<T, V, Getter>::IsEqual(const void*, const void*) const { return 0; }
template <class T, class V, const V& (T::*Getter)() const> int PKCTRMultiKeyedList<T, V, Getter>::IsLess(const void*, const void*) const { return 0; }
template <class T, class V, const V& (T::*Getter)() const> int PKCTRMultiKeyedList<T, V, Getter>::IsKeyEqual(const void*, const void*) const { return 0; }
template <class T, class V, const V& (T::*Getter)() const> int PKCTRMultiKeyedList<T, V, Getter>::IsKeyLess(const void*, const void*) const { return 0; }
template <class T, class V, const V& (T::*Getter)() const> void PKCTRMultiKeyedList<T, V, Getter>::TransferAllFrom(PKCTRList<T>*) { }
template <class T, class V, const V& (T::*Getter)() const> T* PKCTRMultiKeyedList<T, V, Getter>::FindByKey(const V&) { return 0; }
struct __declspec(novtable) SBare : public PKCTRMultiKeyedList<CSoundAtmosChannel, LHA::CBank*, &CSoundAtmosChannel::GetBank> { SBare() : PKCTRMultiKeyedList<CSoundAtmosChannel, LHA::CBank*, &CSoundAtmosChannel::GetBank>(0) { } };      // keeps the table its base stored
static int Check()
{
    static unsigned long raw[4]; CTypedListBase* list = new (raw) SBare; unsigned long own = raw[0]; raw[2] = 0x2222UL; g_nFreed = 0;
    list->~CTypedListBase(); if (raw[0] == own || raw[2] != 0x2222UL || g_nFreed) return 1;
    list = new (raw) SBare; g_nFreed = 0; delete list; if (g_nFreed != 1 || g_freed != raw) return 2;
    return 0;
}
int main()
{
    int step = Check();
    if (step) { std::printf("00c158e0 FAIL step %d\n", step); return 1; }
    std::printf("CLandscapeBackgroundPatch_00c158e0_TEST PASS\n");
    return 0;
}
