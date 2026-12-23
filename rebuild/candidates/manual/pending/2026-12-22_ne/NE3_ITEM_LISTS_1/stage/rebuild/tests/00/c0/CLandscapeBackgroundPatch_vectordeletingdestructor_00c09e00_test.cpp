// Behaviour test for 0x00C09E00: PKCTRList<CItem>: through slot 4: the destructor runs, and the object is freed only when it is deleted. It runs the row's own code.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#include "../src/compiled/00/c0/CLandscapeBackgroundPatch_vectordeletingdestructor_00c09e00.cpp"
int PKCContainer_00c17b70::IsArray() { return 0; }  int PKCContainer_00c17b70::IsTree() { return 0; }  void PKCContainer_00c17b70::MorphToArray(void*) { }  void PKCContainer_00c17b70::MorphToTree(void*) { }  void PKCContainer_00c17b70::Reserve(long) { }
void PKCContainer_00c17b70::Add(void*, void*) { }  void PKCContainer_00c17b70::Remove(void*, void*) { }  void* PKCContainer_00c17b70::Find(void*, const void*) { return 0; }  void* PKCContainer_00c17b70::FindByKey(void*, const void*) { return 0; }
void* PKCContainer_00c17b70::GetItemByIndex(long) { return 0; }  long PKCContainer_00c17b70::GetCount() { return 0; }  void* PKCContainer_00c17b70::GetFirst() { return 0; }  void* PKCContainer_00c17b70::GetLast() { return 0; }  void PKCContainer_00c17b70::ForEach(void*) { }
PKCContainer_00c17b70::~PKCContainer_00c17b70() { }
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
template <class T> PKCTRList<T>::~PKCTRList() { }
static void* g_freed = 0; static int g_nFreed = 0;
void __cdecl operator delete(void* block) { g_freed = block; ++g_nFreed; }
struct SList : public PKCTRList<CItem> {      // gives the pure slots a body
    explicit SList(PKCContainer_00c17b70* impl) : PKCTRList<CItem>(impl) { }
    virtual int IsEqual(const void*, const void*) const { return 0; }  virtual int IsLess(const void*, const void*) const { return 0; }  virtual int IsKeyEqual(const void*, const void*) const { return 0; }  virtual int IsKeyLess(const void*, const void*) const { return 0; }
};
struct __declspec(novtable) SBare : public PKCTRList<CItem> { SBare() : PKCTRList<CItem>(0) { }  virtual int IsEqual(const void*, const void*) const { return 0; }  virtual int IsLess(const void*, const void*) const { return 0; }  virtual int IsKeyEqual(const void*, const void*) const { return 0; }  virtual int IsKeyLess(const void*, const void*) const { return 0; } };      // keeps the table its base stored
static int Check()
{
    static void* raw[3]; raw[2] = raw; new (raw) SList(reinterpret_cast<PKCContainer_00c17b70*>(raw)); void* own = raw[0];
    CTypedListBase* list = new (raw) SBare; if (raw[0] == own || g_nFreed) return 1;        // the table of PKCTRList<CItem> itself now
    own = raw[0]; list->~CTypedListBase();
    if (raw[0] == own || raw[2] != raw || g_nFreed) return 2;
    static void* other[2]; list = new (other) SBare; delete list;
    if (g_nFreed != 1 || g_freed != other) return 3;
    return 0;
}
int main()
{
    int step = Check();
    if (step) { std::printf("00c09e00 FAIL step %d\n", step); return 1; }
    std::printf("PASS_00c09e00\n");
    return 0;
}
