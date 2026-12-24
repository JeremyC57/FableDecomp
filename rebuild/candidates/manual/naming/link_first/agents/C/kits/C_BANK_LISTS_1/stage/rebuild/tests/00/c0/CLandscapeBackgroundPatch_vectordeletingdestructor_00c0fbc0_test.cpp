// Behaviour test for 0x00C0FBC0: CDriverGroupList: through slot 4: the destructor runs, and the object is freed only when it is deleted. It runs the row's own code.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#include "../src/compiled/00/c0/CLandscapeBackgroundPatch_vectordeletingdestructor_00c0fbc0.cpp"
int PKCContainer_00c17b70::IsArray() { return 0; }  int PKCContainer_00c17b70::IsTree() { return 0; }  void PKCContainer_00c17b70::MorphToArray(void*) { }  void PKCContainer_00c17b70::MorphToTree(void*) { }  void PKCContainer_00c17b70::Reserve(long) { }
void PKCContainer_00c17b70::Add(void*, void*) { }  void PKCContainer_00c17b70::Remove(void*, void*) { }  void* PKCContainer_00c17b70::Find(void*, const void*) { return 0; }  void* PKCContainer_00c17b70::FindByKey(void*, const void*) { return 0; }
void* PKCContainer_00c17b70::GetItemByIndex(long) { return 0; }  long PKCContainer_00c17b70::GetCount() { return 0; }  void* PKCContainer_00c17b70::GetFirst() { return 0; }  void* PKCContainer_00c17b70::GetLast() { return 0; }  void PKCContainer_00c17b70::ForEach(void*) { }
PKCContainer_00c17b70::~PKCContainer_00c17b70() { }
struct SBox { void* items[16]; long count; };
static int g_nBoxes = 0, g_nBuilt = 0; static long g_mode[4]; static void* g_box[4]; static void* g_dead[4]; static int g_nDead = 0; static long g_nRoom = -1; static void* g_comparator = 0; static const void* g_key = 0;
static void (*g_pfnVisit)(void* visitor, void* item) = 0;
#define BOX (reinterpret_cast<SBox*>(Implementation))
PKCTRRedblackTree::PKCTRRedblackTree(PKCTRAllocator* allocator) { g_mode[g_nBuilt & 3] = reinterpret_cast<long>(allocator); g_box[g_nBuilt++ & 3] = this; ++g_nBoxes; }
PKCTRRedblackTree::~PKCTRRedblackTree() { g_dead[g_nDead++ & 3] = this; --g_nBoxes; }
#undef BOX
int PKCTRRedblackTree::IsArray() { return 0; }  int PKCTRRedblackTree::IsTree() { return 1; }  void PKCTRRedblackTree::MorphToArray(void*) { }  void PKCTRRedblackTree::MorphToTree(void*) { }  void PKCTRRedblackTree::Reserve(long) { }
void PKCTRRedblackTree::Add(void*, void*) { }  void PKCTRRedblackTree::Remove(void*, void*) { }  void* PKCTRRedblackTree::Find(void*, const void*) { return 0; }  void* PKCTRRedblackTree::FindByKey(void*, const void*) { return 0; }
void* PKCTRRedblackTree::GetItemByIndex(long) { return 0; }  long PKCTRRedblackTree::GetCount() { return 0; }  void* PKCTRRedblackTree::GetFirst() { return 0; }  void* PKCTRRedblackTree::GetLast() { return 0; }  void PKCTRRedblackTree::ForEach(void*) { }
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
typedef PKCTRKeyedList<CDriverGroup, unsigned long, &CDriverGroup::GetNumber> TList;
static int Check()
{
    static void* raw[12]; new (raw) CDriverGroupList(reinterpret_cast<PKCTRAllocator*>(1)); CTypedListBase* list = reinterpret_cast<CDriverGroupList*>(raw);
    list->~CTypedListBase();
    if (g_nDead != 1 || g_dead[0] != &raw[2] || g_nFreed) return 1;
    static void* other[12]; list = new (other) CDriverGroupList(reinterpret_cast<PKCTRAllocator*>(1));
    delete list;
    if (g_nDead != 2 || g_dead[1] != &other[2]) return 2;
    if (g_nFreed != 1 || g_freed != other) return 3;
    return 0;
}
int main()
{
    int step = Check();
    if (step) { std::printf("00c0fbc0 FAIL step %d\n", step); return 1; }
    std::printf("PASS_00c0fbc0\n");
    return 0;
}
