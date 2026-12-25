// Behaviour test for 0x00C0F290: PKCTRList<CDeferredTrigger>: the constructor keeps the container it is given (+4), stores the table and touches nothing else; a call through the table reaches the container. It runs the row's own code.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#include "../src/compiled/00/c0/PKCTRListCDeferredTrigger_PKCTRList_00c0f290.cpp"
int PKCContainer_00c17b70::IsArray() { return 0; }  int PKCContainer_00c17b70::IsTree() { return 0; }  void PKCContainer_00c17b70::MorphToArray(void*) { }  void PKCContainer_00c17b70::MorphToTree(void*) { }  void PKCContainer_00c17b70::Reserve(long) { }
void PKCContainer_00c17b70::Add(void*, void*) { }  void PKCContainer_00c17b70::Remove(void*, void*) { }  void* PKCContainer_00c17b70::Find(void*, const void*) { return 0; }  void* PKCContainer_00c17b70::FindByKey(void*, const void*) { return 0; }
void* PKCContainer_00c17b70::GetItemByIndex(long) { return 0; }  long PKCContainer_00c17b70::GetCount() { return 5; }  void* PKCContainer_00c17b70::GetFirst() { return 0; }  void* PKCContainer_00c17b70::GetLast() { return 0; }  void PKCContainer_00c17b70::ForEach(void*) { }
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
typedef PKCTRList<CDeferredTrigger> TList;
struct __declspec(novtable) SPlain : public TList { explicit SPlain(PKCContainer_00c17b70* impl) : TList(impl) { }  virtual int IsEqual(const void*, const void*) const { return 0; }  virtual int IsLess(const void*, const void*) const { return 0; }  virtual int IsKeyEqual(const void*, const void*) const { return 0; }  virtual int IsKeyLess(const void*, const void*) const { return 0; } };
struct SContainer : public PKCContainer_00c17b70 { };
static int Check()
{
    static SContainer box; static void* raw[3]; raw[2] = raw; TList* list = new (raw) SPlain(&box);     // no table of its own: raw[0] is the one the constructor stored
    if (raw[0] == 0 || raw[1] != &box || raw[2] != raw) return 1;
    if (list->GetCount() != 5) return 2;
    static void* other[2]; new (other) SPlain(0);
    if (other[0] != raw[0] || other[1] != 0 || g_nFreed) return 3;
    return 0;
}
int main()
{
    int step = Check();
    if (step) { std::printf("00c0f290 FAIL step %d\n", step); return 1; }
    std::printf("PASS_00c0f290\n");
    return 0;
}
