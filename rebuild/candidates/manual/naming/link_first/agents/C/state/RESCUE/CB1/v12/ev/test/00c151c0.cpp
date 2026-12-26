// Behaviour test for 0x00C151C0: PKCTRList<CSoundAtmosChannel>::Find makes one call, of the slot of the same name of the container at +4, with the arguments in order, and hands its answer back. It runs the row's own code.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#include "../src/compiled/00/c1/CTCCreatureNavigation_IsNewDestinationGoingToResetNavigation_00c151c0.cpp"
int PKCContainer_00c17b70::IsArray() { return 0; }  int PKCContainer_00c17b70::IsTree() { return 0; }  void PKCContainer_00c17b70::MorphToArray(void*) { }  void PKCContainer_00c17b70::MorphToTree(void*) { }  void PKCContainer_00c17b70::Reserve(long) { }
void PKCContainer_00c17b70::Add(void*, void*) { }  void PKCContainer_00c17b70::Remove(void*, void*) { }  void* PKCContainer_00c17b70::Find(void*, const void*) { return 0; }  void* PKCContainer_00c17b70::FindByKey(void*, const void*) { return 0; }
void* PKCContainer_00c17b70::GetItemByIndex(long) { return 0; }  long PKCContainer_00c17b70::GetCount() { return 0; }  void* PKCContainer_00c17b70::GetFirst() { return 0; }  void* PKCContainer_00c17b70::GetLast() { return 0; }  void PKCContainer_00c17b70::ForEach(void*) { }
PKCContainer_00c17b70::~PKCContainer_00c17b70() { }
class CSoundAtmosChannel { public: long w[3]; };
static int g_nBase = 0; template <class T> void PKCTRList<T>::MorphToArray() { }
template <class T> void PKCTRList<T>::MorphToTree() { }
template <class T> void PKCTRList<T>::Remove(T* item) { m_pImpl->Remove(this, item); }
template <class T> void PKCTRList<T>::Add(T* item) { m_pImpl->Add(this, item); }
template <class T> void PKCTRList<T>::ForEach(void* visitor) { m_pImpl->ForEach(visitor); }
template <class T> T* PKCTRList<T>::GetFirst() { return static_cast<T*>(m_pImpl->GetFirst()); }
template <class T> T* PKCTRList<T>::GetLast() { return static_cast<T*>(m_pImpl->GetLast()); }
template <class T> T* PKCTRList<T>::GetItemByIndex(long index) { return static_cast<T*>(m_pImpl->GetItemByIndex(index)); }
template <class T> void PKCTRList<T>::Reserve(long count) { m_pImpl->Reserve(count); }
template <class T> long PKCTRList<T>::GetCount() { return m_pImpl->GetCount(); }
struct CRecorder : public PKCContainer_00c17b70 {       // a container that writes down which slot is called and with what
    long slot; const void* a; const void* b; long n; void* give; CRecorder() : slot(-1), a(0), b(0), n(0), give(0) { }
    int Hit(long s, const void* x, const void* y, long k) { slot = slot == -1 ? s : 99; a = x; b = y; n = k; return 0; }
    virtual int IsArray() { return Hit(0, 0, 0, 0); }  virtual int IsTree() { return Hit(1, 0, 0, 0); }  virtual void MorphToArray(void* c) { Hit(2, c, 0, 0); }  virtual void MorphToTree(void* c) { Hit(3, c, 0, 0); }
    virtual void Reserve(long k) { Hit(4, 0, 0, k); }  virtual void Add(void* c, void* i) { Hit(5, c, i, 0); }  virtual void Remove(void* c, void* i) { Hit(6, c, i, 0); }  virtual void* Find(void* c, const void* i) { Hit(7, c, i, 0); return give; }
    virtual void* FindByKey(void* c, const void* i) { Hit(8, c, i, 0); return give; }  virtual void* GetItemByIndex(long k) { Hit(9, 0, 0, k); return give; }  virtual long GetCount() { Hit(10, 0, 0, 0); return 31; }
    virtual void* GetFirst() { Hit(11, 0, 0, 0); return give; }  virtual void* GetLast() { Hit(12, 0, 0, 0); return give; }  virtual void ForEach(void* v) { Hit(13, v, 0, 0); }
};
typedef PKCTRList<CSoundAtmosChannel> TList;
struct SList : public TList { explicit SList(PKCContainer_00c17b70* impl) : TList(impl) { }  virtual int IsEqual(const void*, const void*) const { return 0; }  virtual int IsLess(const void*, const void*) const { return 0; }  virtual int IsKeyEqual(const void*, const void*) const { return 0; }  virtual int IsKeyLess(const void*, const void*) const { return 0; } };
static int Check()
{
    static CRecorder box; static CSoundAtmosChannel item, other; box.give = &other; static SList front(&box); TList* list = &front;
    CSoundAtmosChannel* answer = list->TList::Find(&item);
    if (box.slot != 7 || box.a != list || box.b != &item || answer != &other) return 1;
    box.give = 0; if (list->TList::Find(&item) != 0) return 2;
    return 0;
}
int main()
{
    int step = Check();
    if (step) { std::printf("00c151c0 FAIL step %d\n", step); return 1; }
    std::printf("PASS_00c151c0\n");
    return 0;
}
