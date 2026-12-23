// Behaviour test for the unwind funclet 0x01211370, through its parent 0x00C10320: the dispatcher's destructor detaches and deletes the items of the list at +0x10, then those of the list at +0, then destroys the lists. It runs the row's own code.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#include "../src/compiled/00/c1/CNavButton_CNavButton00c10320dtor_00c10320.cpp"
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
static char g_log[256]; static void Log(char what, int id) { char s[8]; std::sprintf(s, "%c%d ", what, id); std::strcat(g_log, s); }
struct CTestTable : public CItemTable {
    unsigned long rows; CTestTable() : rows(1) { }
    virtual unsigned long GetType() { return 0; }  virtual long Insert(unsigned long, CTableEntry*) { return 0; }  virtual unsigned long GetColumnCount(unsigned long) { return 0; }
    virtual unsigned long GetRowCount() { return rows; }  virtual CTableEntry* GetAt(unsigned long, unsigned long) { return 0; }  virtual CTableEntry* GetByIndex(unsigned long) { return 0; }
    virtual void Remove(unsigned long, unsigned long) { }
};
long CItemTable::GetMaxRowCount() { return 0; }  long CItemTable::GetMaxColumnCount() { return 0; }  void CItemTable::Validate() { }  long CItemTable::Find(long, unsigned long*, unsigned long*) { return 0; }
const CString& CItem::GetName() { return *reinterpret_cast<const CString*>(this); }
struct CTestItem : public CItem {
    int id; unsigned long key, hash; bool named; CItemDispatcher* owner; CTestTable table;
    CTestItem(int i, unsigned long k, unsigned long h, bool n) : id(i), key(k), hash(h), named(n), owner(0) { }
    virtual const unsigned long& GetKey() const { return key; }  virtual const unsigned long& GetHash() const { return hash; }
    virtual void Validate() { }  virtual unsigned long GetKeyType() { return 0; }  virtual CItemTable* GetTable() { return &table; }
    virtual void Attach(CItemDispatcher*) { }
    virtual void Detach(CItemDispatcher* dispatcher) { owner = dispatcher; Log('D', id); if (named) dispatcher->m_names.Remove(this); else dispatcher->m_items.Remove(this); }
    virtual ~CTestItem() { Log('X', id); }
};
CItemDispatcher::CItemDispatcher() : m_items(1), m_names(1) { }
static int Check()
{
    static void* raw[8]; CItemDispatcher* dispatcher = new (raw) CItemDispatcher;
    CTestItem* i1 = new CTestItem(1, 1, 1, false); CTestItem* i2 = new CTestItem(2, 2, 2, false); CTestItem* i3 = new CTestItem(3, 3, 3, true); CTestItem* i4 = new CTestItem(4, 4, 4, true);
    dispatcher->m_items.Add(i1); dispatcher->m_items.Add(i2); dispatcher->m_names.Add(i3); dispatcher->m_names.Add(i4);
    void* key = raw[0]; void* hash = raw[4];
    dispatcher->CItemDispatcher::~CItemDispatcher();
    if (std::strcmp(g_log, "D3 X3 D4 X4 D1 X1 D2 X2 ")) return 1;
    if (g_nDead != 2 || g_dead[0] != &raw[6] || g_dead[1] != &raw[2]) return 2;
    if (raw[0] == key || raw[4] == hash || raw[0] != raw[4]) return 3;
    return 0;
}
int main()
{
    int step = Check();
    if (step) { std::printf("01211370 FAIL step %d\n", step); return 1; }
    std::printf("01211370_TEST PASS\n");
    return 0;
}
