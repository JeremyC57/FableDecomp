// Behaviour test for the unwind funclet 0x01211AD0, through its parent 0x00C153A0: PKCTRList<CSoundAtmosChannel>: ForEach sends an adapter through the container, and the caller's visitor gets the item itself. It runs the row's own code.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#include "../src/compiled/00/c1/unattributed_Call00c153a0_00c153a0.cpp"
static int g_nVisits = 0; static void* g_seen = 0; static void* g_freed = 0; static int g_nFreed = 0;
void __cdecl operator delete(void* block) { g_freed = block; ++g_nFreed; }
class CSoundAtmosChannel { public: long w[3]; };
template <class T> void PKCTRItemAdapter<T>::Visit(void* item) { m_value->Visit(*static_cast<T**>(item)); }
typedef PKCTRItemAdapter<CSoundAtmosChannel> TAdapter;
struct SVisitor : public PKCTRItemVisitor<CSoundAtmosChannel> { virtual void Visit(CSoundAtmosChannel* item) { ++g_nVisits; g_seen = item; } };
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
struct SBoxOne : public PKCContainer_00c17b70 { void* entry; int calls; SBoxOne() : entry(0), calls(0) { }  virtual void ForEach(void* v) { ++calls; static_cast<CVtable_012b1c90*>(v)->Visit(&entry); } };
typedef PKCTRList<CSoundAtmosChannel> TList;
struct SList : public TList { explicit SList(PKCContainer_00c17b70* impl) : TList(impl) { }  virtual int IsEqual(const void*, const void*) const { return 0; }  virtual int IsLess(const void*, const void*) const { return 0; }  virtual int IsKeyEqual(const void*, const void*) const { return 0; }  virtual int IsKeyLess(const void*, const void*) const { return 0; } };
static int Check()
{
    static CSoundAtmosChannel item; static SBoxOne box; box.entry = &item; static SList front(&box); TList* list = &front; static SVisitor visitor;
    list->TList::ForEach(static_cast<PKCTRItemVisitor<CSoundAtmosChannel>*>(&visitor));
    if (box.calls != 1 || g_nVisits != 1 || g_seen != &item || g_nFreed) return 1;
    return 0;
}
int main()
{
    int step = Check();
    if (step) { std::printf("01211ad0 FAIL step %d\n", step); return 1; }
    std::printf("01211ad0_TEST PASS\n");
    return 0;
}
