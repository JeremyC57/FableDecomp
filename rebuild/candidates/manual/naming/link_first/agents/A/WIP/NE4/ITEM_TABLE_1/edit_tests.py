"""edit_tests.py : behaviour tests of the ITEM_TABLE_1 rows; each includes the row's source, so that the row's own code runs (worktree root, after edit.py)"""
import re,glob
ps=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); C='CItem','CItemTable'
def cat(a):
    b=ps[ps.index("Address = '%s'"%a):]; b=b[:b.index('    }')]; g=lambda k:re.search(r"\b%s = '([^']*)'"%k,b)[1]; return g('TestSource'),g('PassPattern')
SI={ # stand-ins for the functions of other rows: symbol key -> text
'GetName':'const CString& CItem::GetName() { return *reinterpret_cast<const CString*>(g_rootName); }',
'MaxR':'long CItemTable::GetMaxRowCount() { return -71; }','MaxC':'long CItemTable::GetMaxColumnCount() { return -72; }',
'TVal':'void CItemTable::Validate() { }','TFind':'long CItemTable::Find(long, unsigned long*, unsigned long*) { return 0; }',
'SCtor':'CSingleItemTable::CSingleItemTable() : m_pEntry(0) { }',
'SType':'unsigned long CSingleItemTable::GetType() { return 81; }','SIns':'long CSingleItemTable::Insert(unsigned long, CTableEntry*) { return 82; }','SCol':'unsigned long CSingleItemTable::GetColumnCount(unsigned long) { return 83; }',
'SRow':'unsigned long CSingleItemTable::GetRowCount() { return 84; }','SAt':'CTableEntry* CSingleItemTable::GetAt(unsigned long, unsigned long) { return 0; }','SIdx':'CTableEntry* CSingleItemTable::GetByIndex(unsigned long) { return 0; }','SRem':'void CSingleItemTable::Remove(unsigned long, unsigned long) { }'}
def item(c): return ['const void* %s::GetKey() const { return 0; }'%c,'void* %s::GetKey() { return 0; }'%c,'void %s::Validate() { }'%c,'unsigned long %s::GetKeyType() { return 0; }'%c,'CItemTable* %s::GetTable() { return 0; }'%c,'void %s::Attach(CItemDispatcher*) { }'%c,'void %s::Detach(CItemDispatcher*) { }'%c]
ROOT=['GetName']; TAB=['MaxR','MaxC','TVal','TFind']; SING=['SType','SIns','SCol','SRow','SAt','SIdx','SRem']
def si(*k): return '// Stand-ins for the functions of other rows.\n'+('static long g_rootName[1];\n' if 'GetName' in k else '')+'\n'.join(SI[x] for x in k)+'\n'
SN='''struct SNamed : CItem {                                 // an item with every slot, to have an object that is no CItem alone
    virtual void* GetKey() { return 0; } virtual const void* GetKey() const { return 0; } virtual const CString& GetName() { return *reinterpret_cast<const CString*>(this); }
    virtual void Validate() { } virtual unsigned long GetKeyType() { return 0; } virtual CItemTable* GetTable() { return 0; }
    virtual void Attach(CItemDispatcher*) { } virtual void Detach(CItemDispatcher*) { }
};
'''
ST='''struct STable : CItemTable {                            // a table with every slot, to have an object that is no CItemTable alone
    virtual unsigned long GetType() { return 0; } virtual long GetMaxRowCount() { return 7; } virtual long Insert(unsigned long, CTableEntry*) { return 0; }
    virtual unsigned long GetColumnCount(unsigned long) { return 0; } virtual unsigned long GetRowCount() { return 0; } virtual CTableEntry* GetAt(unsigned long, unsigned long) { return 0; }
    virtual CTableEntry* GetByIndex(unsigned long) { return 0; } virtual void Remove(unsigned long, unsigned long) { }
};
'''
CALL='''struct SCall { };
static long g_atFree;
static void* CallSlot(void** table, int slot, void* object, unsigned int flags)    // the deleting destructor through its slot, as the compiler calls it
{
    union { void* address; void* (SCall::*method)(unsigned int); } u; u.address = table[slot];
    return (reinterpret_cast<SCall*>(object)->*u.method)(flags);
}
static int g_freed; static void* g_block;
void operator delete(void* block) { ++g_freed; g_block = block; g_atFree = *static_cast<long*>(block); }
'''
def test(a,what,support,body,inc=''):
    src=glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0][len('rebuild/'):]; ts,pp=cat(a)
    open('rebuild/tests/'+ts,'w').write('// %s\n#include "../%s"\n%s#include <cstdio>\n#include <new>\n%s#define CHECK(x) if (!(x)) { std::printf("%s FAIL: %%s\\n", #x); return 1; }\nint main()\n{\n%s    std::printf("%s\\n");\n    return 0;\n}\n'%(what,src,inc,support,a,body,pp))
M='    long m[4] = { 0x1111, 0x2222, 0x3333, 0x4444 };\n'; KEEP='    CHECK(m[0] == 0x1111 && m[1] == 0x2222 && m[2] == 0x3333 && m[3] == 0x4444);\n'
CS='#include "engine/CString.h"\n'
test('00c1ec60','CItem::GetName answers the shared empty string itself, not a copy, and leaves the item alone.','CString g_EmptyCString;\n',M+'    CHECK(&reinterpret_cast<CItem*>(m)->CItem::GetName() == &g_EmptyCString);\n'+KEEP,CS)
test('00c1ed80','~CItem puts the class table of the root back and touches nothing else.',si(*ROOT)+SN,'''    long m[3] = { 0, 0x2222, 0x3333 }; CItem* item = new (m) SNamed; long before = m[0];
    CHECK(&item->GetName() == reinterpret_cast<const CString*>(m));
    item->CItem::~CItem();
    CHECK(m[0] != before && &item->GetName() == reinterpret_cast<const CString*>(g_rootName));
    CHECK(m[1] == 0x2222 && m[2] == 0x3333);
''')
test('00c1edb0','~CItemTable puts the class table of the interface back and touches nothing else.',si(*TAB)+ST,'''    long m[3] = { 0, 0x2222, 0x3333 }; CItemTable* table = new (m) STable; long before = m[0];
    CHECK(table->GetMaxRowCount() == 7);
    table->CItemTable::~CItemTable();
    CHECK(m[0] != before && table->GetMaxRowCount() == -71 && table->GetMaxColumnCount() == -72);
    CHECK(m[1] == 0x2222 && m[2] == 0x3333);
''')
test('00c1f540','~CSingleItemTable leaves the class table of CItemTable in the object and does not clear the entry.',si('SCtor',*TAB+SING)+ST+'struct SSingle : CSingleItemTable { virtual long GetMaxRowCount() { return 9; } };\n','''    long r[1]; CItemTable* root = new (r) STable; root->CItemTable::~CItemTable();
    long m[3] = { 0, 0, 0x3333 }; CSingleItemTable* table = new (m) SSingle; m[1] = 0x2222; long before = m[0];
    CHECK(table->GetMaxRowCount() == 9);
    table->CSingleItemTable::~CSingleItemTable();
    CHECK(m[0] != before && m[0] == r[0] && table->GetMaxRowCount() == -71);
    CHECK(m[1] == 0x2222 && m[2] == 0x3333);
''')
for a,n in (('00c1edc0','GetMaxRowCount'),('00c1edd0','GetMaxColumnCount')): test(a,'CItemTable::%s returns -1 for any table and leaves it alone.'%n,'',M+'    CHECK(reinterpret_cast<CItemTable*>(m)->CItemTable::%s() == -1);\n'%n+KEEP)
for c,ad,gd,s,kt in (('CHashedItem','00c1fea0','00c1feb0',['00c1f690','00c1f6a0','00c1f6b0','00c1f6c0'],2),('CKeyedItem','00c1fef0','00c1fed0',['00c1f770','00c1f780','00c1f790','00c1f7a0'],1)):
    p='reinterpret_cast<%s*>(m)'%c
    test(s[0],'%s::GetKey() const answers the address of the key at +4.'%c,'',M+'    const %s* item = %s;\n    CHECK(item->%s::GetKey() == &m[1]);\n'%(c,p,c)+KEEP)
    test(s[1],'%s::GetKey() answers the address of the key at +4.'%c,'',M+'    CHECK(%s->%s::GetKey() == &m[1]);\n'%(p,c)+KEEP)
    test(s[2],'%s::GetTable answers the table member at +8.'%c,'',M+'    CHECK(reinterpret_cast<long*>(%s->%s::GetTable()) == &m[2]);\n'%(p,c)+KEEP)
    test(s[3],'%s::GetKeyType answers %d.'%(c,kt),'',M+'    CHECK(%s->%s::GetKeyType() == %d);\n'%(p,c,kt)+KEEP)
    own='// ... of the item class, whose table a /Od build refers to.\n'+'\n'.join(item(c))+'\n'
    test(ad,'~%s leaves the root tables of both parts behind; the key and the entry stay.'%c,si(*ROOT+TAB+SING)+own+SN+ST,'''    long i[1], t[1]; CItem* item = new (i) SNamed; item->CItem::~CItem(); CItemTable* table = new (t) STable; table->CItemTable::~CItemTable();
'''+M+'''    %s->%s::~%s();
    CHECK(m[0] == i[0] && m[2] == t[0] && i[0] != t[0]);
    CHECK(m[1] == 0x2222 && m[3] == 0x4444);
'''%(p,c,c))
    test(gd,'The deleting destructor of %s destroys, frees only when bit 0 of the flags is set, and returns the object.'%c,si(*ROOT+TAB+SING+['SCtor'])+own+SN+ST+CALL,'''    long n[1], t[1]; CItem* root = new (n) SNamed; root->CItem::~CItem(); CItemTable* none = new (t) STable; none->CItemTable::~CItemTable();
    long m[4]; void** table; int i;
    static const unsigned int flags[4] = { 0, 1, 2, 3 };
    for (i = 0; i < 4; ++i) {
        CItem* item = new (m) %s(static_cast<CItemEmitVftable*>(0)); CHECK(item == reinterpret_cast<CItem*>(m)); table = *reinterpret_cast<void***>(m);
        CHECK(m[0] != n[0] && m[2] != t[0]); m[1] = 0x2222; m[3] = 0x4444;
        g_freed = 0; g_block = 0; g_atFree = 0;
        CHECK(CallSlot(table, 8, m, flags[i]) == m && m[0] == n[0] && m[2] == t[0] && m[1] == 0x2222 && m[3] == 0x4444);
        CHECK(g_atFree == (flags[i] & 1 ? n[0] : 0));
        CHECK(g_freed == static_cast<int>(flags[i] & 1) && g_block == (flags[i] & 1 ? m : 0));
    }
'''%c)
for a,c,s,sup,o in (('00c1ed90','CItem',8,si(*ROOT)+SN,'SNamed'),('00c1ede0','CItemTable',11,si(*TAB)+ST,'STable')):
    test(a,'The deleting destructor of %s puts the root table back, frees only when bit 0 of the flags is set, and returns the object.'%c,sup+CALL,'''    long m[2] = { 0, 0x2222 }; int i; static const unsigned int flags[4] = { 0, 1, 2, 3 };
    %s* object = new (m) %s; object->%s::~%s(); void** root = *reinterpret_cast<void***>(m);
    for (i = 0; i < 4; ++i) {
        new (m) %s; CHECK(*reinterpret_cast<void***>(m) != root);
        g_freed = 0; g_block = 0;
        CHECK(CallSlot(root, %d, m, flags[i]) == m && *reinterpret_cast<void***>(m) == root && m[1] == 0x2222);
        CHECK(g_freed == static_cast<int>(flags[i] & 1) && g_block == (flags[i] & 1 ? m : 0));
    }
'''%(c,o,c,c,o,s))
NAMED=si(*TAB+SING)+'// ... of the item classes and the string.\n'+'\n'.join(item('CHashedItem'))+'\nstatic int g_strings; static void* g_seen;\nCString::~CString() { ++g_strings; g_seen = this; }\nstatic long g_rootName[1];\n'+SI['GetName']+'\n'+SN+ST
BODY='''    long i[1], t[1]; CItem* item = new (i) SNamed; item->CItem::~CItem(); CItemTable* table = new (t) STable; table->CItemTable::~CItemTable();
    long m[6] = { 0x1111, 0x2222, 0x3333, 0x4444, 0x5555, 0x6666 };
    CHECK(sizeof(CNamedItem) == 0x14);
    reinterpret_cast<CNamedItem*>(m)->CNamedItem::~CNamedItem();
    CHECK(g_strings == 1 && g_seen == &m[4]);
    CHECK(m[0] == i[0] && m[2] == t[0] && i[0] != t[0]);
    CHECK(m[1] == 0x2222 && m[3] == 0x4444 && m[4] == 0x5555 && m[5] == 0x6666);
'''
test('00c202f0','~CNamedItem destroys the name once and leaves the root tables of both parts behind; the key and the entry stay.',NAMED,BODY)
test('012129f0','The funclet belongs to ~CNamedItem 0x00C202F0, whose source it includes: the same test on that unit.',NAMED,BODY)
test('00c35190','The deleting destructor of CSingleItemTable destroys, frees only when bit 0 of the flags is set, and returns the object.',si('SCtor',*TAB+SING)+ST+CALL,'''    long t[1]; CItemTable* none = new (t) STable; none->CItemTable::~CItemTable();
    long m[2]; int i; static const unsigned int flags[4] = { 0, 1, 2, 3 };
    for (i = 0; i < 4; ++i) {
        new (m) CSingleItemTable(static_cast<CItemEmitVftable*>(0)); void** table = *reinterpret_cast<void***>(m);
        CHECK(m[0] != t[0]); m[1] = 0x2222; g_freed = 0; g_block = 0; g_atFree = 0;
        CHECK(CallSlot(table, 11, m, flags[i]) == m && m[0] == t[0] && m[1] == 0x2222);
        CHECK(g_atFree == (flags[i] & 1 ? t[0] : 0));
        CHECK(g_freed == static_cast<int>(flags[i] & 1) && g_block == (flags[i] & 1 ? m : 0));
    }
''')
test('00c35170','The constructor sets the class table and clears the entry; nothing behind the 8 bytes changes.',si(*TAB+SING),'''    long m[3] = { 0x1111, 0x2222, 0x3333 }; CItemTable* table = new (m) CSingleItemTable;
    CHECK(m[1] == 0 && m[2] == 0x3333);
    CHECK(table->GetType() == 81 && table->GetRowCount() == 84 && table->GetMaxRowCount() == -71);
''')
q='reinterpret_cast<CSingleItemTable*>(m)->CSingleItemTable::'
test('00c35180','CSingleItemTable::GetType answers 0x10100.','',M+'    CHECK(%sGetType() == 0x10100);\n'%q+KEEP)
test('00c350f0','CSingleItemTable::Insert: -2 past row 0, -1 when the table is occupied, else 0 and the entry is stored.','','''    long m[3] = { 0x1111, 0, 0x3333 }; CTableEntry* a = reinterpret_cast<CTableEntry*>(0x10); CTableEntry* b = reinterpret_cast<CTableEntry*>(0x20);
    CHECK(%sInsert(1, a) == -2 && m[1] == 0);
    CHECK(%sInsert(0xffffffff, a) == -2 && m[1] == 0);
    CHECK(%sInsert(0, a) == 0 && m[1] == 0x10);
    CHECK(%sInsert(0, b) == -1 && m[1] == 0x10);
    CHECK(%sInsert(1, b) == -2 && m[1] == 0x10);
    CHECK(m[0] == 0x1111 && m[2] == 0x3333);
'''%(q,q,q,q,q))
for a,n,g in (('00c35120','GetColumnCount','5'),('00c35130','GetRowCount','')): test(a,'CSingleItemTable::%s: 1 with an entry, else 0.'%n,'',M+'    CHECK(%s%s(%s) == 1);\n'%(q,n,g)+KEEP+'    m[1] = 0; CHECK(%s%s(%s) == 0 && m[1] == 0);\n'%(q,n,g.replace('5','0')))
for a,n,g in (('00c35140','GetAt','3, 5'),('00c35150','GetByIndex','6')): test(a,'CSingleItemTable::%s answers the entry whatever it is asked for.'%n,'',M+'    CHECK(%s%s(%s) == reinterpret_cast<CTableEntry*>(0x2222));\n'%(q,n,g)+KEEP+'    m[1] = 0; CHECK(%s%s(%s) == 0);\n'%(q,n,g))
test('00c35160','CSingleItemTable::Remove clears the entry whatever it is asked for, and nothing else.','',M+'    %sRemove(3, 5);\n    CHECK(m[0] == 0x1111 && m[1] == 0 && m[2] == 0x3333 && m[3] == 0x4444);\n'%q)
