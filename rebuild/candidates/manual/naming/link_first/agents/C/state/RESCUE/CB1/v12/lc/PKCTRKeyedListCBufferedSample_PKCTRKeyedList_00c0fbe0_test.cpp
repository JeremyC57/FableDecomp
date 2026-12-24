// Behaviour test for 0x00C0FBE0: PKCTRKeyedList<CBufferedSample, ...>: the constructor keeps the container it is given (+4), stores the table and touches nothing else; a call through the table reaches the container. It runs the row's own code.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#include "../src/compiled/00/c0/PKCTRKeyedListCBufferedSample_PKCTRKeyedList_00c0fbe0.cpp"
int PKCContainer_00c17b70::IsArray() { return 0; }  int PKCContainer_00c17b70::IsTree() { return 0; }  void PKCContainer_00c17b70::MorphToArray(void*) { }  void PKCContainer_00c17b70::MorphToTree(void*) { }  void PKCContainer_00c17b70::Reserve(long) { }
void PKCContainer_00c17b70::Add(void*, void*) { }  void PKCContainer_00c17b70::Remove(void*, void*) { }  void* PKCContainer_00c17b70::Find(void*, const void*) { return 0; }  void* PKCContainer_00c17b70::FindByKey(void*, const void*) { return 0; }
void* PKCContainer_00c17b70::GetItemByIndex(long) { return 0; }  long PKCContainer_00c17b70::GetCount() { return 0; }  void* PKCContainer_00c17b70::GetFirst() { return 0; }  void* PKCContainer_00c17b70::GetLast() { return 0; }  void PKCContainer_00c17b70::ForEach(void*) { }
PKCContainer_00c17b70::~PKCContainer_00c17b70() { }
struct SBox { void* items[16]; long count; };
static int g_nBoxes = 0, g_nBuilt = 0; static long g_mode[4]; static void* g_box[4]; static void* g_dead[4]; static int g_nDead = 0; static long g_nRoom = -1; static void* g_comparator = 0; static const void* g_key = 0;
static void (*g_pfnVisit)(void* visitor, void* item) = 0;
#define BOX (reinterpret_cast<SBox*>(Implementation))
PKCTRMorphable::PKCTRMorphable(long mode) { Implementation = reinterpret_cast<PKCContainer_00c17b70*>(std::calloc(1, sizeof(SBox))); g_mode[g_nBuilt & 3] = mode; g_box[g_nBuilt++ & 3] = this; ++g_nBoxes; }
PKCTRMorphable::~PKCTRMorphable() { g_dead[g_nDead++ & 3] = this; --g_nBoxes; }
int PKCTRMorphable::IsArray() { return 1; }  int PKCTRMorphable::IsTree() { return 0; }  void PKCTRMorphable::MorphToArray(void*) { }  void PKCTRMorphable::MorphToTree(void*) { }
void PKCTRMorphable::Reserve(long count) { g_nRoom = count; }
void PKCTRMorphable::Add(void* owner, void* item) { g_comparator = owner; BOX->items[BOX->count++] = item; }
void PKCTRMorphable::Remove(void* owner, void* item)
{
    g_comparator = owner;
    for (long i = 0; i < BOX->count; ++i)
        if (BOX->items[i] == item) { for (long j = i + 1; j < BOX->count; ++j) BOX->items[j - 1] = BOX->items[j]; --BOX->count; return; }
}
void* PKCTRMorphable::Find(void*, const void*) { return 0; }
void* PKCTRMorphable::FindByKey(void* comparator, const void* key) { g_comparator = comparator; g_key = key; return BOX->count ? BOX->items[0] : 0; }
void* PKCTRMorphable::GetItemByIndex(long index) { return BOX->items[index]; }  long PKCTRMorphable::GetCount() { return BOX->count; }
void* PKCTRMorphable::GetFirst() { return BOX->count ? BOX->items[0] : 0; }  void* PKCTRMorphable::GetLast() { return BOX->count ? BOX->items[BOX->count - 1] : 0; }
void PKCTRMorphable::ForEach(void* visitor) { for (long i = 0; i < BOX->count; ++i) g_pfnVisit(visitor, BOX->items[i]); }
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
template <class T, class V, const V& (T::*Getter)() const> int PKCTRKeyedList<T, V, Getter>::IsEqual(const void*, const void*) const { return 0; }
template <class T, class V, const V& (T::*Getter)() const> int PKCTRKeyedList<T, V, Getter>::IsLess(const void*, const void*) const { return 0; }
template <class T, class V, const V& (T::*Getter)() const> int PKCTRKeyedList<T, V, Getter>::IsKeyEqual(const void*, const void*) const { return 0; }
template <class T, class V, const V& (T::*Getter)() const> int PKCTRKeyedList<T, V, Getter>::IsKeyLess(const void*, const void*) const { return 0; }
template <class T, class V, const V& (T::*Getter)() const> void PKCTRKeyedList<T, V, Getter>::TransferAllFrom(PKCTRList<T>*) { }
template <class T, class V, const V& (T::*Getter)() const> T* PKCTRKeyedList<T, V, Getter>::FindByKey(const V&) { return 0; }
template <class T, class V, const V& (T::*Getter)() const> int PKCTRMultiKeyedList<T, V, Getter>::IsEqual(const void*, const void*) const { return 0; }
template <class T, class V, const V& (T::*Getter)() const> int PKCTRMultiKeyedList<T, V, Getter>::IsLess(const void*, const void*) const { return 0; }
template <class T, class V, const V& (T::*Getter)() const> int PKCTRMultiKeyedList<T, V, Getter>::IsKeyEqual(const void*, const void*) const { return 0; }
template <class T, class V, const V& (T::*Getter)() const> int PKCTRMultiKeyedList<T, V, Getter>::IsKeyLess(const void*, const void*) const { return 0; }
template <class T, class V, const V& (T::*Getter)() const> void PKCTRMultiKeyedList<T, V, Getter>::TransferAllFrom(PKCTRList<T>*) { }
template <class T, class V, const V& (T::*Getter)() const> T* PKCTRMultiKeyedList<T, V, Getter>::FindByKey(const V&) { return 0; }
static void* g_freed = 0; static int g_nFreed = 0;
void __cdecl operator delete(void* block) { g_freed = block; ++g_nFreed; }
typedef PKCTRKeyedList<CBufferedSample, unsigned long, &CBufferedSample::GetPosition> TList;
static int Check()
{
    static PKCTRMorphable box(0); static void* raw[3]; raw[2] = raw; TList* list = new (raw) TList(&box);
    if (raw[0] == 0 || raw[1] != &box || raw[2] != raw) return 1;
    if (list->GetCount() != 0) return 2;
    list->Reserve(9); if (g_nRoom != 9) return 3;
    static void* other[2]; new (other) TList(0);
    if (other[0] != raw[0] || other[1] != 0 || g_nFreed || g_nDead || g_nBuilt != 1) return 4;
    return 0;
}
int main()
{
    int step = Check();
    if (step) { std::printf("00c0fbe0 FAIL step %d\n", step); return 1; }
    std::printf("PASS_00c0fbe0\n");
    return 0;
}
