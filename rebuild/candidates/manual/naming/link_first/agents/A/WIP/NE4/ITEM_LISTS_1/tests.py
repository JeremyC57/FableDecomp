"""tests.py : (tree root, after edit.py's sources) tests that run the rows' own code"""
import glob,re
def t_(a): g=glob.glob('rebuild/tests/*/*/*_%s_test.cpp'%a); assert len(g)==1,(a,g); return g[0]
def s_(a): g=glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a); assert len(g)==1,(a,g); return g[0]
CAT=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read()
NEWPAT={'00c0a450':'00c0a450_TEST PASS'}      # CATALOG_EDITS.tsv: the old pattern named a class of the landscape engine
def pat(a): return NEWPAT.get(a) or re.search(r"Address = '%s'.*?PassPattern = '([^']*)'"%a,CAT,re.S)[1]
def text(a):
    t=open(s_(a)).read(); m=re.search(r'^#include "\.\./(src/[^"]+)"',t,re.M); return t+(open('rebuild/'+m[1]).read() if m else '')
MAIN='''int main()
{
    int step = Check();
    if (step) { std::printf("%s FAIL step %%d\\n", step); return 1; }
    std::printf("%s\\n");
    return 0;
}
'''
def T(a,what,body,src=None,pre=''): return '// Behaviour test for 0x%s: %s It runs the row\'s own code.\n#include <cstdio>\n#include <cstdlib>\n#include <cstring>\n#include <new>\n'%(a.upper(),what)+'#include "../%s"\n'%s_(src or a)[8:]+pre+body+MAIN%(a,pat(a))
# --- what the rows call: the container (an array in the order added), the forwarders and the comparators
IFACE='''int CLS::IsArray() { return 0; }  int CLS::IsTree() { return 0; }  void CLS::MorphToArray(void*) { }  void CLS::MorphToTree(void*) { }  void CLS::Reserve(long) { }
void CLS::Add(void*, void*) { }  void CLS::Remove(void*, void*) { }  void* CLS::Find(void*, const void*) { return 0; }  void* CLS::FindByKey(void*, const void*) { return 0; }
void* CLS::GetItemByIndex(long) { return 0; }  long CLS::GetCount() { return 0; }  void* CLS::GetFirst() { return 0; }  void* CLS::GetLast() { return 0; }  void CLS::ForEach(void*) { }
CLS::~CLS() { }
'''.replace('CLS','PKCContainer_00c17b70')
BOX=IFACE+'''struct SBox { void* items[16]; long count; };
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
'''
P='template <class T> '; Q='template <class T, class V, const V& (T::*Getter)() const> '
FW=[('PKCTRList<T>::MorphToArray',P+'void PKCTRList<T>::MorphToArray() { }'),('PKCTRList<T>::MorphToTree',P+'void PKCTRList<T>::MorphToTree() { }'),('PKCTRList<T>::Find',P+'T* PKCTRList<T>::Find(const T*) { return 0; }'),
('PKCTRList<T>::Remove',P+'void PKCTRList<T>::Remove(T* item) { m_pImpl->Remove(this, item); }'),('PKCTRList<T>::Add',P+'void PKCTRList<T>::Add(T* item) { m_pImpl->Add(this, item); }'),('PKCTRList<T>::ForEach',P+'void PKCTRList<T>::ForEach(void* visitor) { m_pImpl->ForEach(visitor); }'),
('PKCTRList<T>::GetFirst',P+'T* PKCTRList<T>::GetFirst() { return static_cast<T*>(m_pImpl->GetFirst()); }'),('PKCTRList<T>::GetLast',P+'T* PKCTRList<T>::GetLast() { return static_cast<T*>(m_pImpl->GetLast()); }'),
('PKCTRList<T>::GetItemByIndex',P+'T* PKCTRList<T>::GetItemByIndex(long index) { return static_cast<T*>(m_pImpl->GetItemByIndex(index)); }'),('PKCTRList<T>::Reserve',P+'void PKCTRList<T>::Reserve(long count) { m_pImpl->Reserve(count); }'),('PKCTRList<T>::GetCount',P+'long PKCTRList<T>::GetCount() { return m_pImpl->GetCount(); }'),
('PKCTRKeyedList<T, V, Getter>::IsEqual',Q+'int PKCTRKeyedList<T, V, Getter>::IsEqual(const void*, const void*) const { return 0; }'),('PKCTRKeyedList<T, V, Getter>::IsLess',Q+'int PKCTRKeyedList<T, V, Getter>::IsLess(const void*, const void*) const { return 0; }'),
('PKCTRKeyedList<T, V, Getter>::IsKeyEqual',Q+'int PKCTRKeyedList<T, V, Getter>::IsKeyEqual(const void*, const void*) const { return 0; }'),('PKCTRKeyedList<T, V, Getter>::IsKeyLess',Q+'int PKCTRKeyedList<T, V, Getter>::IsKeyLess(const void*, const void*) const { return 0; }'),
('PKCTRKeyedList<T, V, Getter>::TransferAllFrom',Q+'void PKCTRKeyedList<T, V, Getter>::TransferAllFrom(PKCTRList<T>*) { }'),('PKCTRKeyedList<T, V, Getter>::FindByKey',Q+'T* PKCTRKeyedList<T, V, Getter>::FindByKey(const V&) { return 0; }')]
def fw(a):
    s=text(a); inl='#define FABLE_RETAIL_PKCTRLIST_INLINE_CALLS' in s
    return ''.join(d+'\n' for n,d in FW if n+'(' not in s and not(inl and n.split('::')[-1] in('Remove','GetFirst','GetCount') and n.startswith('PKCTRList')))
ITEM='''static char g_log[256]; static void Log(char what, int id) { char s[8]; std::sprintf(s, "%c%d ", what, id); std::strcat(g_log, s); }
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
'''
O={}
H='PKCTRKeyedList<CItem, unsigned long, &CItem::GetHash>'; K='PKCTRKeyedList<CItem, unsigned long, &CItem::GetKey>'
NODISP=''
def cmp(a,C,n,w):
    same,oth=('hash','key') if w=='h' else ('key','hash')
    def it(v,o): return ('0, %s, %s, true'%((o,v) if w=='h' else (v,o)))
    call=lambda x,y:'list->TList::%s(%s, %s)'%(n,x,y)
    if n in('IsEqual','IsLess'):
        A=[('&a','&b'),('&a','&c'),('&c','&a'),('&c','&d'),('&d','&c')]; V={'IsEqual':[1,0,0,0,0],'IsLess':[0,1,0,1,0]}[n]      # a==b < c < d (above the sign bit)
        ch=''.join('    if (%s != %d) return %d;\n'%(call(x,y),v,k+1) for k,((x,y),v) in enumerate(zip(A,V)))
    else:
        A=[('&five','&a'),('&five','&c'),('&six','&a'),('&six','&d'),('&high','&a')]; V={'IsKeyEqual':[1,0,0,0,0],'IsKeyLess':[0,1,0,1,0]}[n]
        ch='    unsigned long five = 5, six = 6, high = 0x80000001UL;\n'+''.join('    if (%s != %d) return %d;\n'%(call(x,y),v,k+1) for k,((x,y),v) in enumerate(zip(A,V)))
    return T(a,'%s goes by the %s alone and compares unsigned.'%(n,same),BOX+fw(a)+ITEM+'''typedef %s TList;
static int Check()
{
    static void* raw[4]; TList* list = reinterpret_cast<TList*>(raw);
    static CTestItem a(%s), b(%s), c(%s), d(%s);
'''%(C,it('5','1'),it('5','9'),it('6','1'),it('0x80000001UL','1'))+ch+'    return 0;\n}\n')
def transfer(a,C): return T(a,'TransferAllFrom makes room for both counts and moves every item over in order.',BOX+fw(a)+ITEM+'''typedef %s TList;
static int Check()
{
    static PKCTRMorphable here(0), there(0); static TList list(&here), source(&there);
    static CTestItem i1(1, 1, 1, true), i2(2, 2, 2, true), i3(3, 3, 3, true), i4(4, 4, 4, true);
    list.Add(&i1); source.Add(&i2); source.Add(&i3); source.Add(&i4);
    list.TList::TransferAllFrom(&source);
    if (g_nRoom != 4) return 1;
    if (source.GetCount() != 0 || list.GetCount() != 4) return 2;
    if (list.GetItemByIndex(0) != &i1 || list.GetItemByIndex(1) != &i2 || list.GetItemByIndex(2) != &i3 || list.GetItemByIndex(3) != &i4) return 3;
    if (g_comparator != &list) return 4;
    list.TList::TransferAllFrom(&source);
    if (g_nRoom != 4 || list.GetCount() != 4 || g_log[0]) return 5;
    return 0;
}
'''%C)
def bykey(a,C): return T(a,'FindByKey asks the container, with the list as the comparator and the address of the key.',BOX+fw(a)+ITEM+'''typedef %s TList;
static int Check()
{
    static PKCTRMorphable box(0); static TList list(&box); static CTestItem item(1, 1, 1, true); unsigned long key = 77;
    if (list.TList::FindByKey(key) != 0) return 1;
    list.Add(&item); g_comparator = 0; g_key = 0;
    if (list.TList::FindByKey(key) != &item) return 2;
    if (g_comparator != &list || g_key != &key || key != 77) return 3;
    return 0;
}
'''%C)
FREE='static void* g_freed = 0; static int g_nFreed = 0;\nvoid __cdecl operator delete(void* block) { g_freed = block; ++g_nFreed; }\n'
def unit(a,cls,C,kind):
    U=BOX+fw(a)+FREE
    if kind=='ctor': b='''    static void* raw[6]; raw[4] = raw[5] = raw; new (raw) CLS(7);
    if (g_nBuilt != 1 || g_mode[0] != 7 || g_box[0] != &raw[2]) return 1;
    if (raw[1] != &raw[2] || raw[0] == 0 || raw[4] != raw || raw[5] != raw) return 2;
    new (raw) CLS(-1);
    if (g_nBuilt != 2 || g_mode[1] != -1 || g_nDead) return 3;
    return 0;
'''; w='the constructor hands its base the container at +8 and builds that with the mode.'
    elif kind=='dtor': b='''    static void* raw[5]; raw[4] = raw; new (raw) CLS(1); void* own = raw[0]; void* box = raw[3];
    reinterpret_cast<CLS*>(raw)->CLS::~CLS();
    if (g_nDead != 1 || g_dead[0] != &raw[2]) return 1;
    if (raw[0] == own || raw[0] == 0 || raw[1] != &raw[2] || raw[3] != box || raw[4] != raw) return 2;
    if (g_nFreed) return 3;
    return 0;
'''; w='the destructor destroys the container at +8, leaves another class table behind and frees nothing.'
    elif kind=='del': b='''    static void* raw[4]; new (raw) CLS(1); CTypedListBase* list = reinterpret_cast<CLS*>(raw);
    list->~CTypedListBase();
    if (g_nDead != 1 || g_dead[0] != &raw[2] || g_nFreed) return 1;
    static void* other[4]; list = new (other) CLS(1);
    delete list;
    if (g_nDead != 2 || g_dead[1] != &other[2]) return 2;
    if (g_nFreed != 1 || g_freed != other) return 3;
    return 0;
'''; w='through slot 4: the destructor runs, and the object is freed only when it is deleted.'
    elif kind=='mdtor': b='''    static PKCTRMorphable box(0); static void* raw[3]; raw[2] = raw; new (raw) TList(&box); void* own = raw[0];
    reinterpret_cast<TList*>(raw)->TList::~TList();
    if (raw[0] == own || raw[0] == 0 || raw[1] != &box || raw[2] != raw) return 1;
    if (g_nDead || g_nFreed) return 2;
    return 0;
'''; w='the keyed list\'s destructor leaves another class table behind and touches nothing else, the container included.'
    else: b='''    static PKCTRMorphable box(0); static void* raw[2]; CTypedListBase* list = new (raw) TList(&box); void* own = raw[0];
    list->~CTypedListBase();
    if (raw[0] == own || g_nFreed || g_nDead) return 1;
    static void* other[2]; list = new (other) TList(&box); delete list;
    if (g_nFreed != 1 || g_freed != other || g_nDead || other[1] != &box) return 2;
    return 0;
'''; w='through slot 4 of the keyed list: the destructor runs, and the object is freed only when it is deleted.'
    return T(a,cls+': '+w,U+'typedef %s TList;\nstatic int Check()\n{\n'%C+b.replace('CLS',cls)+'}\n')
VIS='static void VisitItem(void* visitor, void* item) { static_cast<CItemVisitor*>(visitor)->Visit(static_cast<CItem*>(item)); }\n'
CTOR='CItemDispatcher::CItemDispatcher() : m_items(1), m_names(1) { }\n'
def disp():
    O['00c0a6d0']=T('00c0a6d0','the dispatcher\'s constructor builds the list by key at +0 and the list by hash at +0x10, each over its own container with mode 1.',BOX+fw('00c0a6d0')+'''static int Check()
{
    static void* raw[10]; raw[8] = raw[9] = raw; new (raw) CItemDispatcher;
    if (g_nBuilt != 2 || g_mode[0] != 1 || g_mode[1] != 1) return 1;
    if (g_box[0] != &raw[2] || g_box[1] != &raw[6] || raw[1] != &raw[2] || raw[5] != &raw[6]) return 2;
    static void* key[4]; new (key) CItemKeyList(1); static void* hash[4]; new (hash) CItemList(1);
    if (raw[0] != key[0] || raw[4] != hash[0] || key[0] == hash[0]) return 3;
    if (raw[8] != raw || raw[9] != raw || g_nDead) return 4;
    return 0;
}
''')
    O['00c10320']=T('00c10320','the dispatcher\'s destructor detaches and deletes the items of the list at +0x10, then those of the list at +0, then destroys the lists.',BOX+fw('00c10320')+ITEM+CTOR+'''static int Check()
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
''')
    O['00c10400']=T('00c10400','RunAllItems runs an action on every item of the list at +0x10 and takes none out of it.',BOX+fw('00c10400')+ITEM+VIS+CTOR+'''void CCollectAllItems::Visit(CItem* item) { m_pList->Add(item); }
static CItemDispatcher* g_pOwner = 0; static int g_nWrong = 0;
CItemAction::CItemAction(CItemDispatcher* dispatcher, CItem* item) : m_pDispatcher(dispatcher), m_pItem(item) { }
void CItemAction::Run() { if (m_pDispatcher != g_pOwner) ++g_nWrong; Log('R', static_cast<CTestItem*>(m_pItem)->id); }
static int Check()
{
    g_pfnVisit = VisitItem; static void* raw[8]; CItemDispatcher* dispatcher = g_pOwner = new (raw) CItemDispatcher;
    static CTestItem i1(1, 1, 1, false), i2(2, 2, 2, true), i3(3, 3, 3, true), i4(4, 4, 4, true);
    dispatcher->RunAllItems();
    if (g_log[0] || g_nBuilt != 3 || g_nDead != 1 || g_mode[2] != 1) return 1;
    dispatcher->m_items.Add(&i1); dispatcher->m_names.Add(&i2); dispatcher->m_names.Add(&i3); dispatcher->m_names.Add(&i4);
    dispatcher->RunAllItems();
    if (std::strcmp(g_log, "R2 R3 R4 ") || g_nWrong) return 2;
    if (dispatcher->m_names.GetCount() != 3 || dispatcher->m_items.GetCount() != 1) return 3;
    if (g_nBuilt != 4 || g_nDead != 2 || g_nBoxes != 2) return 4;
    return 0;
}
''')
    O['00c104f0']=T('00c104f0','ReleaseBank asks every item of the list at +0x10 twice, once for each visitor, and detaches and deletes the ones left empty.',BOX+fw('00c104f0')+ITEM+VIS+CTOR+'''static int g_nAsked[8]; static int g_nGives[8]; static CStreamSoundBank* g_pBank = 0;      // how often each item was asked, and at which time it is empty
long CItem::ReleaseBank(CStreamSoundBank* bank) { int id = static_cast<CTestItem*>(this)->id; if (bank != g_pBank) return 0; return ++g_nAsked[id] == g_nGives[id]; }
void CCollectFreeMatchesA::Visit(CItem* item) { if (item->ReleaseBank(m_pBank)) m_pList->Add(item); }
void CCollectFreeMatchesB::Visit(CItem* item) { if (item->ReleaseBank(m_pBank)) m_pList->Add(item); }
static int Check()
{
    g_pfnVisit = VisitItem; static void* raw[8]; CItemDispatcher* dispatcher = new (raw) CItemDispatcher; g_pBank = reinterpret_cast<CStreamSoundBank*>(raw);
    CTestItem* item[6]; for (int i = 1; i < 6; ++i) item[i] = new CTestItem(i, i, i, true);
    item[5]->named = false; dispatcher->m_items.Add(item[5]); for (int j = 1; j < 5; ++j) dispatcher->m_names.Add(item[j]);
    g_nGives[1] = 2; g_nGives[2] = 1; g_nGives[4] = 1;
    dispatcher->ReleaseBank(g_pBank);
    if (std::strcmp(g_log, "D2 X2 D4 X4 D1 X1 ")) return 1;
    if (g_nAsked[1] != 2 || g_nAsked[2] != 1 || g_nAsked[3] != 2 || g_nAsked[4] != 1 || g_nAsked[5] != 0) return 2;
    if (dispatcher->m_names.GetCount() != 1 || dispatcher->m_names.GetFirst() != item[3] || dispatcher->m_items.GetCount() != 1 || item[3]->owner) return 3;
    if (g_nBuilt != 4 || g_nDead != 2 || g_mode[2] != 1 || g_mode[3] != 1) return 4;
    return 0;
}
''')
    O['00c1ee00']=T('00c1ee00','the action keeps the dispatcher and the item.','''static int Check()
{
    static void* raw[4]; raw[2] = raw[3] = raw; static char one, two;
    new (raw) CItemAction(reinterpret_cast<CItemDispatcher*>(&one), reinterpret_cast<CItem*>(&two));
    if (raw[0] != &one || raw[1] != &two || raw[2] != raw || raw[3] != raw) return 1;
    return 0;
}
''')
ROWT='''struct CGridTable : public CItemTable {      // rows of different lengths; entries are numbers
    unsigned long g[4][4], n[4], rows; char log[128]; long asked;
    virtual unsigned long GetType() { return 0; }  virtual long Insert(unsigned long, CTableEntry*) { return 0; }  virtual unsigned long GetColumnCount(unsigned long row) { return n[row]; }
    virtual unsigned long GetRowCount() { return rows; }  virtual CTableEntry* GetAt(unsigned long row, unsigned long column) { return reinterpret_cast<CTableEntry*>(g[row][column]); }
    virtual CTableEntry* GetByIndex(unsigned long) { return 0; }
    virtual void Remove(unsigned long row, unsigned long column) { char s[16]; std::sprintf(s, "%lu,%lu ", row, column); std::strcat(log, s); g[row][column] = 0; }
    virtual long Find(long key, unsigned long* pRow, unsigned long* pColumn)
    {
        asked = key;
        for (*pRow = 0; *pRow < rows; ++*pRow) for (*pColumn = 0; *pColumn < n[*pRow]; ++*pColumn) if ((long)g[*pRow][*pColumn] == key) return 1;
        return 0;
    }
};
static CGridTable g_table;
struct SItem : public CItem {
    virtual const unsigned long& GetKey() const { return g_table.rows; }  virtual const unsigned long& GetHash() const { return g_table.rows; }  virtual void Validate() { }  virtual unsigned long GetKeyType() { return 0; }
    virtual CItemTable* GetTable() { return &g_table; }  virtual void Attach(CItemDispatcher*) { }  virtual void Detach(CItemDispatcher*) { }
};
long CItemTable::GetMaxRowCount() { return 0; }  long CItemTable::GetMaxColumnCount() { return 0; }  void CItemTable::Validate() { }  long CItemTable::Find(long, unsigned long*, unsigned long*) { return 0; }
const CString& CItem::GetName() { return *reinterpret_cast<const CString*>(this); }
static void Fill() { g_table.rows = 3; g_table.n[0] = 2; g_table.n[1] = 0; g_table.n[2] = 3; g_table.g[0][0] = 7; g_table.g[0][1] = 8; g_table.g[2][0] = 9; g_table.g[2][1] = 7; g_table.g[2][2] = 7; g_table.log[0] = 0; }
'''
def item():
    O['00c1ec70']=T('00c1ec70','ReleaseBank takes every entry of the bank out of the table and answers how many there were.',ROWT+'''static int Check()
{
    static SItem item; Fill();
    if (item.ReleaseBank(reinterpret_cast<CStreamSoundBank*>(7)) != 3) return 1;
    if (std::strcmp(g_table.log, "0,0 2,1 2,2 ") || g_table.asked != 7) return 2;
    if (item.ReleaseBank(reinterpret_cast<CStreamSoundBank*>(7)) != 0 || std::strlen(g_table.log) != 12) return 3;
    if (item.ReleaseBank(reinterpret_cast<CStreamSoundBank*>(9)) != 1 || g_table.g[0][1] != 8) return 4;
    return 0;
}
''')
    O['00c1ecf0']=T('00c1ecf0','Contains looks at every column of every row of the table.',ROWT+'''static int Check()
{
    static SItem item; Fill(); g_table.g[2][2] = 5; g_table.g[1][0] = 6;
    if (item.Contains(reinterpret_cast<CTableEntry*>(8)) != 1 || item.Contains(reinterpret_cast<CTableEntry*>(5)) != 1 || item.Contains(reinterpret_cast<CTableEntry*>(9)) != 1) return 1;
    if (item.Contains(reinterpret_cast<CTableEntry*>(6)) != 0 || item.Contains(reinterpret_cast<CTableEntry*>(4)) != 0) return 2;
    g_table.rows = 0; if (item.Contains(reinterpret_cast<CTableEntry*>(7)) != 0) return 3;
    if (g_table.log[0]) return 4;
    return 0;
}
''')
    for a,x,l in(('00c10150','A','CItemList'),('00c10190','B','CItemKeyList')):
        O[a]=T(a,'the visitor collects an item only when it gave entries up and its table is empty then.',BOX+fw(a)+ITEM+'''static long g_nGives = 0; static CItem* g_pAsked = 0; static CStreamSoundBank* g_pBank = 0;
long CItem::ReleaseBank(CStreamSoundBank* bank) { g_pAsked = this; g_pBank = bank; return g_nGives; }
static int Check()
{
    static %s list(1); static CTestItem item(1, 1, 1, true); CStreamSoundBank* bank = reinterpret_cast<CStreamSoundBank*>(&item);
    CCollectFreeMatches%s visitor(&list, bank);
    item.table.rows = 0; visitor.CCollectFreeMatches%s::Visit(&item);
    if (list.GetCount() != 0 || g_pAsked != &item || g_pBank != bank) return 1;
    g_nGives = 2; item.table.rows = 1; visitor.CCollectFreeMatches%s::Visit(&item);
    if (list.GetCount() != 0) return 2;
    item.table.rows = 0; visitor.CCollectFreeMatches%s::Visit(&item);
    if (list.GetCount() != 1 || list.GetFirst() != &item || g_log[0]) return 3;
    return 0;
}
'''%(l,x,x,x,x))
    O['00c10720']=T('00c10720','the visitor puts every item on its list.',BOX+fw('00c10720')+ITEM+'''static int Check()
{
    static CItemList list(1); static CTestItem one(1, 1, 1, true), two(2, 2, 2, true); CCollectAllItems visitor(&list);
    visitor.CCollectAllItems::Visit(&one); visitor.CCollectAllItems::Visit(&two);
    if (list.GetCount() != 2 || list.GetFirst() != &one || list.GetLast() != &two || g_comparator != &list) return 1;
    return 0;
}
''')
    for a,x,l in(('00c10730','A','CItemList'),('00c10760','B','CItemKeyList')):
        O[a]=T(a,'the visitor\'s destructor leaves another class table behind and touches nothing else.',FREE+'''void CCollectFreeMatches%s::Visit(CItem*) { }
static int Check()
{
    static void* room[4]; static char list[4], bank[4]; room[3] = room; new (room) CCollectFreeMatches%s(reinterpret_cast<%s*>(list), reinterpret_cast<CStreamSoundBank*>(bank)); void* own = room[0];
    if (own == 0 || room[1] != list || room[2] != bank) return 1;
    reinterpret_cast<CCollectFreeMatches%s*>(room)->CCollectFreeMatches%s::~CCollectFreeMatches%s();
    if (room[0] == own || room[0] == 0 || room[1] != list || room[2] != bank || room[3] != room || g_nFreed) return 2;
    return 0;
}
'''%(x,x,l,x,x,x))
def base():
    for a,d in(('00c098b0',0),('00c09e00',1)):
        gen=''.join(l+'\n' for l in fw(a).split('\n') if 'PKCTRList<T>::' in l)
        O[a]=T(a,'PKCTRList<CItem>: '+('through slot 4: the destructor runs, and the object is freed only when it is deleted.' if d else 'the destructor leaves another class table behind and touches nothing else.'),IFACE+gen+('template <class T> PKCTRList<T>::~PKCTRList() { }\n' if d else '')+FREE+'''struct SList : public PKCTRList<CItem> {      // gives the pure slots a body
    explicit SList(PKCContainer_00c17b70* impl) : PKCTRList<CItem>(impl) { }
    virtual int IsEqual(const void*, const void*) const { return 0; }  virtual int IsLess(const void*, const void*) const { return 0; }  virtual int IsKeyEqual(const void*, const void*) const { return 0; }  virtual int IsKeyLess(const void*, const void*) const { return 0; }
};
struct __declspec(novtable) SBare : public PKCTRList<CItem> { SBare() : PKCTRList<CItem>(0) { }  virtual int IsEqual(const void*, const void*) const { return 0; }  virtual int IsLess(const void*, const void*) const { return 0; }  virtual int IsKeyEqual(const void*, const void*) const { return 0; }  virtual int IsKeyLess(const void*, const void*) const { return 0; } };      // keeps the table its base stored
static int Check()
{
    static void* raw[3]; raw[2] = raw; new (raw) SList(reinterpret_cast<PKCContainer_00c17b70*>(raw)); void* own = raw[0];
'''+('''    CTypedListBase* list = new (raw) SBare; if (raw[0] == own || g_nFreed) return 1;        // the table of PKCTRList<CItem> itself now
    own = raw[0]; list->~CTypedListBase();
    if (raw[0] == own || raw[2] != raw || g_nFreed) return 2;
    static void* other[2]; list = new (other) SBare; delete list;
    if (g_nFreed != 1 || g_freed != other) return 3;
    return 0;
}
''' if d else '''    reinterpret_cast<PKCTRList<CItem>*>(raw)->PKCTRList<CItem>::~PKCTRList();
    if (raw[0] == own || raw[0] == 0 || raw[1] != raw || raw[2] != raw || g_nFreed) return 1;
    return 0;
}
'''))
def keys():
    for a in '00c1f690 00c1f6a0 00c1f770 00c1f780 00c1f830 00c1f840 00c1f8f0 00c1f900 00c1f9b0 00c1f9c0 00c1fa70 00c1fa80 00c1fb50 00c1fb60 00c1fc30 00c1fc40'.split():
        m=re.search(r'^// Leaf: \?(\w+)@(\w+)@@UBEABKXZ',open(s_(a)).read(),re.M); n,c=m[1],m[2]
        O[a]=T(a,'%s::%s answers its field at +4 itself, not a copy, and writes nothing.'%(c,n),'''static int Check()
{
    static unsigned long m[8]; for (int i = 0; i < 8; ++i) m[i] = 0x1111 * (i + 1);
    const %s* item = reinterpret_cast<const %s*>(m); const unsigned long& answer = item->%s::%s();
    if (&answer != &m[1] || answer != 0x2222) return 1;
    for (int j = 0; j < 8; ++j) if (m[j] != (unsigned long)0x1111 * (j + 1)) return 2;
    return 0;
}
'''%(c,c,c,n))
def main():
    for C,w,L in((H,'h','00c09d20 00c09d50 00c09d70 00c09d90 00c09c90 00c09d00'),(K,'k','00c0a010 00c0a040 00c0a060 00c0a080 00c09f80 00c09ff0')):
        L=L.split()
        for a,n in zip(L,('IsEqual','IsLess','IsKeyEqual','IsKeyLess')): O[a]=cmp(a,C,n,w)
        O[L[4]]=transfer(L[4],C); O[L[5]]=bykey(L[5],C)
    for cls,C,L in(('CItemList',H,'00c0a610 00c09b70 00c09dc0 00c098c0 00c0a4f0'),('CItemKeyList',K,'00c0a5c0 00c09f30 00c0a450 00c09b60 00c0a4b0')):
        for a,k in zip(L.split(),('ctor','dtor','del','mdtor','mdel')): O[a]=unit(a,cls,C,k)
    disp(); item(); base(); keys()
    for a,t in O.items(): open(t_(a),'w',newline='').write(t)
    # a funclet row runs its parent's test
    for f,p in FUN.items():
        t=O[p].replace('// Behaviour test for 0x%s:'%p.upper(),'// Behaviour test for the unwind funclet 0x%s, through its parent 0x%s:'%(f.upper(),p.upper())).replace('printf("%s FAIL'%p,'printf("%s FAIL'%f).replace('printf("%s\\n")'%pat(p),'printf("%s\\n")'%pat(f)); open(t_(f),'w',newline='').write(t)
    for a in('00c102b0','00c107a0','00c107d0','00c10770','00c10790','00c107c0','00c107e0','00c10800','01211343','0121134b','00c09bc0','00c09bd0','00c09be0','00c09c00','00c09c20','00c0a0f0','00c0a140','00c0a120','00c09de0'):
        t=open(t_(a)).read(); n=t.replace('CListItem','CItem').replace('reinterpret_cast<CItem*>(item)','item'); open(t_(a),'w',newline='').write(n)
FUN={}
for l in '01210c80 00c09b70|01210ca0 00c09f30|01210d60 00c0a5c0|01210d80 00c0a610|01210dc0 00c0a6d0|01210dc8 00c0a6d0|01210dd0 00c0a6d0|0121135d 00c10320|01211365 00c10320|01211370 00c10320|01211378 00c10320|0121138a 00c10400|01211392 00c10400|0121139a 00c10400|012113a2 00c10400|012113b4 00c104f0|012113bc 00c104f0|012113c4 00c104f0|012113cc 00c104f0|012113d4 00c104f0|012113dc 00c104f0|012113e4 00c104f0|012113ec 00c104f0'.split('|'): f,p=l.split(); FUN[f]=p
if __name__=='__main__': main(); print(len(O),'tests')
