"""edit_tests.py : behaviour tests of the ITEM_TABLE_2 rows and of the 6 unwind rows; each includes the row's source, so that the row's own code runs (worktree root, after edit.py)"""
import re,glob
ps=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read()
def cat(a):
    b=ps[ps.index("Address = '%s'"%a):]; b=b[:b.index('    }')]; g=lambda k:re.search(r"\b%s = '([^']*)'"%k,b)[1]; return g('TestSource'),g('PassPattern')
def test(a,what,support,body,pre=''):
    src=glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0][len('rebuild/'):]; ts,pp=cat(a)
    open('rebuild/tests/'+ts,'w').write('// %s\n#include "../%s"\n#include <cstdio>\n#include <new>\n%s#define CHECK(x) if (!(x)) { std::printf("%s FAIL: %%s\\n", #x); return 1; }\nint main()\n{\n%s    std::printf("%s\\n");\n    return 0;\n}\n'%(what,src,support,a,body,pp))
LOG='''// Stand-ins for the functions of other rows: each notes who was called with what.
struct SNote { int id; const void* self; long a; long b; };
static SNote g_note[32]; static int g_notes;
static long Note(int id, const void* self, long a, long b) { if (g_notes < 32) { SNote n = { id, self, a, b }; g_note[g_notes] = n; } ++g_notes; return 0; }
static bool Was(int i, int id, const void* self, long a, long b) { return i < g_notes && g_note[i].id == id && g_note[i].self == self && g_note[i].a == a && g_note[i].b == b; }
'''
RW={'ctor':'CTableRow::CTableRow() { Note(1, this, 0, 0); }','pick':'CTableEntry* CTableRow::PickNext() { Note(2, this, 0, 0); return reinterpret_cast<CTableEntry*>(0x770); }','at':'CTableEntry* CTableRow::GetAt(unsigned long index) { Note(3, this, index, 0); return reinterpret_cast<CTableEntry*>(0x880); }',
'count':'static unsigned long g_count;\nunsigned long CTableRow::GetCount() { Note(4, this, 0, 0); return g_count; }','dtor':'CTableRow::~CTableRow() { Note(5, this, reinterpret_cast<const long*>(this)[-1], 0); }','add':'void CTableRow::Add(CTableEntry* entry) { Note(6, this, reinterpret_cast<long>(entry), 0); }',
'rem':'void CTableRow::RemoveAt(unsigned long index) { Note(7, this, index, 0); }'}
def row(*k): return ''.join(RW[x]+'\n' for x in k)
GROW='template <class T> void CPtrArray<T>::Grow(unsigned long extra) { Note(10, this, extra, 0); m_capacity += extra; }\n'
REM='template <class T> void CPtrArray<T>::Remove(T entry) { Note(11, this, reinterpret_cast<long>(entry), 0); --m_count; }\n'
DELA='void __cdecl operator delete[](void* block) { Note(20, block, 0, 0); }\n'; DEL='void operator delete(void* block) { Note(21, block, 0, 0); }\n'
BASE='long CItemTable::GetMaxRowCount() { return -71; }\nlong CItemTable::GetMaxColumnCount() { return -72; }\n'; VAL='void CItemTable::Validate() { }\n'; FIND='long CItemTable::Find(long, unsigned long*, unsigned long*) { return 0; }\n'
def slots(c): return '''unsigned long %s::GetType() { return 0x51; }
long %s::Insert(unsigned long, CTableEntry*) { return 0; }
unsigned long %s::GetColumnCount(unsigned long) { return 0; }
unsigned long %s::GetRowCount() { return 0; }
CTableEntry* %s::GetAt(unsigned long, unsigned long) { return 0; }
CTableEntry* %s::GetByIndex(unsigned long) { return 0; }
void %s::Remove(unsigned long, unsigned long) { }
'''%((c,)*7)
ST='''static const unsigned long g_columns[3] = { 2, 0, 1 };
struct STable : CItemTable {                            // three rows with 2, 0 and 1 entries
    long m_rowCalls, m_columnCalls, m_atCalls;
    STable() : m_rowCalls(0), m_columnCalls(0), m_atCalls(0) { }
    virtual unsigned long GetType() { return 0; }
    virtual long Insert(unsigned long row, CTableEntry* entry) { Note(30, this, row, reinterpret_cast<long>(entry)); return 0; }
    virtual unsigned long GetColumnCount(unsigned long row) { ++m_columnCalls; return g_columns[row]; }
    virtual unsigned long GetRowCount() { ++m_rowCalls; return 3; }
    virtual CTableEntry* GetAt(unsigned long row, unsigned long column) { ++m_atCalls; return Entry(row, column); }
    virtual CTableEntry* GetByIndex(unsigned long) { return 0; }
    virtual void Remove(unsigned long, unsigned long) { Note(31, this, 0, 0); }
    static CTableEntry* Entry(unsigned long row, unsigned long column);
};
'''
PLAIN='CTableEntry* STable::Entry(unsigned long row, unsigned long column) { return reinterpret_cast<CTableEntry*>(0x100 + row * 16 + column); }\n'
ROOT='    long root[4]; CItemTable* base = new (root) STable; base->CItemTable::~CItemTable();\n'
# the table interface
test('00c34870','CopyFrom inserts every entry of the source at its row, in order, and returns the target.',LOG+BASE+VAL+FIND+ST+PLAIN,'''    STable source, target;
    CHECK(&target.CopyFrom(source) == &target && g_notes == 3);
    CHECK(Was(0, 30, &target, 0, 0x100) && Was(1, 30, &target, 0, 0x101) && Was(2, 30, &target, 2, 0x120));
    CHECK(target.m_rowCalls == 0 && target.m_atCalls == 0 && source.m_atCalls == 3);
''')
test('00c348f0','Validate asks for the counts of every row and touches no entry.',LOG+BASE+FIND+ST+PLAIN,'''    STable table; table.CItemTable::Validate();
    CHECK(table.m_rowCalls == 4 && table.m_columnCalls == 6 && table.m_atCalls == 0 && g_notes == 0);
''')
test('00c34930','Find answers 1 with the position of the first entry whose target carries the key, else 0.',LOG+BASE+VAL+ST+'''static CTableTarget g_target[3]; static CTableEntry g_entry[3];
CTableEntry* STable::Entry(unsigned long row, unsigned long column) { return &g_entry[row == 0 ? column : 2]; }
''','''    STable table; unsigned long row = 9, column = 9; int i;
    for (i = 0; i < 3; ++i) { g_target[i].m_key = i == 0 ? 11 : 22; g_entry[i].m_pTarget = &g_target[i]; }
    CHECK(table.CItemTable::Find(22, &row, &column) == 1 && row == 0 && column == 1);
    CHECK(table.CItemTable::Find(11, &row, &column) == 1 && row == 0 && column == 0);
    g_target[1].m_key = 33;
    CHECK(table.CItemTable::Find(22, &row, &column) == 1 && row == 2 && column == 0);
    CHECK(table.CItemTable::Find(44, &row, &column) == 0 && row == 3 && column == 1);
''')
# the row
RM='    long data[4] = { 0x10, 0x20, 0x30, 0x40 }; long m[4] = { reinterpret_cast<long>(data), 6, 4, 0x4444 }; CTableRow* row = reinterpret_cast<CTableRow*>(m);\n'
test('00c42a60','The constructor clears the three words of the row and nothing behind them.','','    long m[4] = { 1, 2, 3, 0x4444 }; CTableRow* row = new (m) CTableRow;\n    CHECK(static_cast<void*>(row) == m && m[0] == 0 && m[1] == 0 && m[2] == 0 && m[3] == 0x4444);\n    m[0] = 0;\n')
test('00c42a70','PickNext exchanges a random later entry with the first one and answers it; one entry needs no random number.',LOG+'static unsigned long g_random;\nunsigned long __fastcall RandomBelow_00c42a70(unsigned long n) { Note(40, 0, n, 0); return g_random; }\n',RM+'''    g_random = 1; CHECK(row->PickNext() == reinterpret_cast<CTableEntry*>(0x30) && Was(0, 40, 0, 3, 0) && g_notes == 1);
    CHECK(data[0] == 0x30 && data[1] == 0x20 && data[2] == 0x10 && data[3] == 0x40);
    g_random = 2; CHECK(row->PickNext() == reinterpret_cast<CTableEntry*>(0x40) && data[0] == 0x40 && data[3] == 0x30);
    m[2] = 2; g_random = 0; CHECK(row->PickNext() == reinterpret_cast<CTableEntry*>(0x20) && Was(2, 40, 0, 1, 0));
    m[2] = 1; CHECK(row->PickNext() == reinterpret_cast<CTableEntry*>(0x20) && g_notes == 3 && data[0] == 0x20 && data[1] == 0x40);
    CHECK(m[1] == 6 && m[2] == 1 && m[3] == 0x4444);
''')
test('00c42ab0','GetAt answers the pointer at the index.','',RM+'    CHECK(row->GetAt(0) == reinterpret_cast<CTableEntry*>(0x10) && row->GetAt(3) == reinterpret_cast<CTableEntry*>(0x40));\n')
test('00c42ac0','GetCount answers the third word, the number of entries, not the capacity.','',RM+'    CHECK(row->GetCount() == 4); m[2] = 0; CHECK(row->GetCount() == 0);\n')
test('00c42ad0','The destructor counts down to 0 and frees the array once; without an array nothing is freed.',LOG+DELA,RM+'''    row->CTableRow::~CTableRow();
    CHECK(m[2] == 0 && m[0] == 0 && m[1] == 6 && m[3] == 0x4444 && g_notes == 1 && Was(0, 20, data, 0, 0));
    m[0] = 0; m[2] = 0; row->CTableRow::~CTableRow(); CHECK(g_notes == 1);
    long same[3] = { 0x50, 0x50, 0x60 }; m[0] = reinterpret_cast<long>(same); m[2] = 3; row->CTableRow::~CTableRow(); CHECK(m[2] == 0 && g_notes == 2 && same[0] == 0x50);
''')
test('00c42b50','Add stores at the count and grows by one only when the array is full.',LOG+GROW,RM+'''    m[2] = 2; row->Add(reinterpret_cast<CTableEntry*>(0x99)); CHECK(data[2] == 0x99 && m[2] == 3 && g_notes == 0 && data[1] == 0x20 && data[3] == 0x40);
    m[1] = 3; row->Add(reinterpret_cast<CTableEntry*>(0x77)); CHECK(data[3] == 0x77 && m[2] == 4 && m[1] == 4 && g_notes == 1 && Was(0, 10, m, 1, 0));
''')
test('00c42b80','RemoveAt hands the entry at the index to the Remove of the array.',LOG+REM,RM+'    row->RemoveAt(2); CHECK(g_notes == 1 && Was(0, 11, m, 0x30, 0) && m[2] == 3);\n    row->RemoveAt(0); CHECK(g_notes == 2 && Was(1, 11, m, 0x10, 0));\n')
test('00c34cd0','The deleting helper of a row: the destructor, then the memory; a null row is left alone.',LOG+row('dtor')+DEL,'    long m[4] = { 0x1111, 0, 0, 0 }; CTableRow* row = reinterpret_cast<CTableRow*>(m + 1);\n    DeleteRow(row); CHECK(g_notes == 2 && Was(0, 5, row, 0x1111, 0) && Was(1, 21, row, 0, 0));\n    DeleteRow(0); CHECK(g_notes == 2);\n')
# the array of rows
AM='    long data[4] = { 0x10, 0x20, 0x30, 0x40 }; long m[4] = { reinterpret_cast<long>(data), 4, 4, 0x4444 }; CPtrArray<CTableRow*>* rows = reinterpret_cast<CPtrArray<CTableRow*>*>(m);\n'
test('00c34d00','The destructor frees the block once and clears the pointer; without a block nothing is freed.',LOG+DELA,AM+'    rows->~CPtrArray(); CHECK(m[0] == 0 && m[1] == 4 && m[2] == 4 && g_notes == 1 && Was(0, 20, data, 0, 0));\n    rows->~CPtrArray(); CHECK(g_notes == 1);\n')
test('00c34d40','Grow copies the whole old block into a larger one and frees the old one; the count stays.',LOG+DELA+'static long g_block[8];\nvoid* __cdecl operator new[](unsigned int size) { Note(22, 0, size, 0); return g_block; }\n',AM+'''    m[2] = 2; g_block[4] = 0x5555; rows->Grow(3);
    CHECK(m[0] == reinterpret_cast<long>(g_block) && m[1] == 7 && m[2] == 2 && m[3] == 0x4444);
    CHECK(g_block[0] == 0x10 && g_block[1] == 0x20 && g_block[2] == 0x30 && g_block[3] == 0x40 && g_block[4] == 0x5555);
    CHECK(g_notes == 2 && Was(0, 22, 0, 28, 0) && Was(1, 20, data, 0, 0));
    m[0] = m[1] = m[2] = 0; rows->Grow(1); CHECK(m[1] == 1 && g_notes == 3 && Was(2, 22, 0, 4, 0));
''')
test('00c35050','Add stores at the count and grows by one only when the array is full.',LOG+GROW,AM+'''    m[2] = 2; rows->Add(reinterpret_cast<CTableRow*>(0x99)); CHECK(data[2] == 0x99 && m[2] == 3 && g_notes == 0);
    m[1] = 3; rows->Add(reinterpret_cast<CTableRow*>(0x77)); CHECK(data[3] == 0x77 && m[2] == 4 && m[1] == 4 && g_notes == 1 && Was(0, 10, m, 1, 0));
''')
test('00c35080','Remove takes the last slot with the value out and closes the gap; an absent value still lowers the count.','',AM+'''    data[0] = 0x30; rows->Remove(reinterpret_cast<CTableRow*>(0x30));
    CHECK(m[2] == 3 && data[0] == 0x30 && data[1] == 0x20 && data[2] == 0x40 && m[1] == 4);
    rows->Remove(reinterpret_cast<CTableRow*>(0x40)); CHECK(m[2] == 2 && data[1] == 0x20);
    data[0] = 0x10; data[1] = 0x20; data[2] = 0x30; data[3] = 0x40; m[2] = 4; rows->Remove(reinterpret_cast<CTableRow*>(0x10)); CHECK(m[2] == 3 && data[0] == 0x20 && data[1] == 0x30 && data[2] == 0x40);
    m[2] = 1; rows->Remove(reinterpret_cast<CTableRow*>(0x20)); CHECK(m[2] == 0);
''')
# the table classes
def TM(c): return '    long data[4] = { 0x10, 0x20, 0x30, 0x40 }; long m[5] = { 0x1111, reinterpret_cast<long>(data), 5, 4, 0x5555 }; %s* table = reinterpret_cast<%s*>(m);\n'%(c,c)
KEEP='    CHECK(m[0] == 0x1111 && m[1] == reinterpret_cast<long>(data) && m[2] == 5 && m[3] == 4 && m[4] == 0x5555);\n'
R,L,G='CSingleRowTable','CEntryList','CRowTable'
for a,c,v in (('00c34af0',R,'0x20100'),('00c34ca0',L,'0x10200'),('00c35040',G,'0x20200')): test(a,'%s::GetType answers %s.'%(c,v),'',TM(c)+'    CHECK(table->%s::GetType() == %s);\n'%(c,v)+KEEP)
test('00c34a10','Only row 0 exists: -2 past it, else the entry goes to the row at +4 and the answer is 0.',LOG+row('add'),TM(R)+'''    CTableEntry* entry = reinterpret_cast<CTableEntry*>(0x99);
    CHECK(table->CSingleRowTable::Insert(1, entry) == -2 && table->CSingleRowTable::Insert(0xffffffff, entry) == -2 && g_notes == 0);
    CHECK(table->CSingleRowTable::Insert(0, entry) == 0 && g_notes == 1 && Was(0, 6, m + 1, 0x99, 0));
'''+KEEP)
test('00c34a40','GetColumnCount asks the row at +4 for its count.',LOG+row('count'),TM(R)+'    g_count = 7; CHECK(table->CSingleRowTable::GetColumnCount(3) == 7 && g_notes == 1 && Was(0, 4, m + 1, 0, 0));\n'+KEEP)
test('00c34a50','GetRowCount answers 1 with any entry, else 0.',LOG+row('count'),TM(R)+'    g_count = 0; CHECK(table->CSingleRowTable::GetRowCount() == 0); g_count = 1; CHECK(table->CSingleRowTable::GetRowCount() == 1); g_count = 0x80000000; CHECK(table->CSingleRowTable::GetRowCount() == 1);\n    CHECK(g_notes == 3 && Was(2, 4, m + 1, 0, 0));\n'+KEEP)
test('00c34a70','GetAt asks the row at +4 for the column; the row number is not read.',LOG+row('at'),TM(R)+'    CHECK(table->CSingleRowTable::GetAt(9, 2) == reinterpret_cast<CTableEntry*>(0x880) && g_notes == 1 && Was(0, 3, m + 1, 2, 0));\n'+KEEP)
test('00c34a80','GetByIndex answers the next pick of the row at +4.',LOG+row('pick'),TM(R)+'    CHECK(table->CSingleRowTable::GetByIndex(9) == reinterpret_cast<CTableEntry*>(0x770) && g_notes == 1 && Was(0, 2, m + 1, 0, 0));\n'+KEEP)
test('00c34a90','Remove hands the column to the row at +4; the row number is not read.',LOG+row('rem'),TM(R)+'    table->CSingleRowTable::Remove(9, 2); CHECK(g_notes == 1 && Was(0, 7, m + 1, 2, 0));\n'+KEEP)
test('00c34c40','An existing row refuses with -1; past the end the entry is appended, whatever the row number.',LOG+GROW,TM(L)+'''    CTableEntry* entry = reinterpret_cast<CTableEntry*>(0x99); m[3] = 2;
    CHECK(table->CEntryList::Insert(0, entry) == -1 && table->CEntryList::Insert(1, entry) == -1 && m[3] == 2 && data[2] == 0x30);
    CHECK(table->CEntryList::Insert(2, entry) == 0 && m[3] == 3 && data[2] == 0x99 && g_notes == 0);
    m[2] = 3; CHECK(table->CEntryList::Insert(50, entry) == 0 && m[3] == 4 && data[3] == 0x99 && m[2] == 4 && g_notes == 1 && Was(0, 10, m + 1, 1, 0));
''')
test('00c34b20','GetColumnCount answers 1 for every row.','',TM(L)+'    CHECK(table->CEntryList::GetColumnCount(0) == 1 && table->CEntryList::GetColumnCount(77) == 1);\n'+KEEP)
test('00c34b50','GetRowCount answers the number of entries, not the capacity.','',TM(L)+'    CHECK(table->CEntryList::GetRowCount() == 4);\n'+KEEP)
test('00c34b60','GetAt answers the entry of the row; the column is not read.','',TM(L)+'    CHECK(table->CEntryList::GetAt(2, 77) == reinterpret_cast<CTableEntry*>(0x30) && table->CEntryList::GetAt(0, 1) == reinterpret_cast<CTableEntry*>(0x10));\n'+KEEP)
test('00c34b70','GetByIndex answers the entry of the row.','',TM(L)+'    CHECK(table->CEntryList::GetByIndex(3) == reinterpret_cast<CTableEntry*>(0x40) && table->CEntryList::GetByIndex(0) == reinterpret_cast<CTableEntry*>(0x10));\n'+KEEP)
test('00c34c80','Remove hands the entry of the row to the Remove of the array; the column is not read.',LOG+REM,TM(L)+'    table->CEntryList::Remove(2, 77); CHECK(g_notes == 1 && Was(0, 11, m + 1, 0x30, 0) && m[3] == 3);\n')
test('00c34df0','GetColumnCount asks the chosen row for its count.',LOG+row('count'),TM(G)+'    g_count = 7; CHECK(table->CRowTable::GetColumnCount(2) == 7 && g_notes == 1 && Was(0, 4, reinterpret_cast<void*>(0x30), 0, 0));\n'+KEEP)
test('00c34e10','GetRowCount answers the number of rows, not the capacity.','',TM(G)+'    CHECK(table->CRowTable::GetRowCount() == 4);\n'+KEEP)
test('00c34e20','GetAt asks the chosen row for the column.',LOG+row('at'),TM(G)+'    CHECK(table->CRowTable::GetAt(2, 5) == reinterpret_cast<CTableEntry*>(0x880) && g_notes == 1 && Was(0, 3, reinterpret_cast<void*>(0x30), 5, 0));\n'+KEEP)
test('00c34e40','GetByIndex answers the next pick of the chosen row.',LOG+row('pick'),TM(G)+'    CHECK(table->CRowTable::GetByIndex(1) == reinterpret_cast<CTableEntry*>(0x770) && g_notes == 1 && Was(0, 2, reinterpret_cast<void*>(0x20), 0, 0));\n'+KEEP)
INS=(LOG+row('ctor','dtor','add')+GROW,TM(G)+'''    CTableEntry* entry = reinterpret_cast<CTableEntry*>(0x99); m[3] = 2;
    CHECK(table->CRowTable::Insert(1, entry) == 0 && g_notes == 1 && Was(0, 6, reinterpret_cast<void*>(0x20), 0x99, 0) && m[3] == 2);
    CHECK(table->CRowTable::Insert(2, entry) == 0 && m[3] == 3 && g_notes == 3 && data[3] == 0x40);
    CHECK(Was(1, 1, reinterpret_cast<void*>(data[2]), 0, 0) && Was(2, 6, reinterpret_cast<void*>(data[2]), 0x99, 0));
    m[2] = 3; CHECK(table->CRowTable::Insert(50, entry) == 0 && m[3] == 4 && m[2] == 4 && g_notes == 6 && Was(5, 10, m + 1, 1, 0) && Was(4, 6, reinterpret_cast<void*>(data[3]), 0x99, 0));
''')
test('00c34f30','An existing row takes the entry; past the end a new row with the entry is appended, whatever the row number.',*INS)
test('0121439d','The funclet frees the new row of CRowTable::Insert 0x00C34F30, whose source it includes: the same test on that unit.',*INS)
test('00c34ff0','Remove takes the column out of the row; a row left empty is removed from the table, destroyed and freed.',LOG+row('count','dtor','rem')+REM+DEL,'''    long pool[8] = { 0 }; long data[2] = { reinterpret_cast<long>(pool + 1), reinterpret_cast<long>(pool + 5) }; long m[4] = { 0x1111, reinterpret_cast<long>(data), 2, 2 };
    CRowTable* table = reinterpret_cast<CRowTable*>(m); void* row = pool + 5; pool[4] = 0x2222;
    g_count = 1; table->CRowTable::Remove(1, 3); CHECK(g_notes == 2 && Was(0, 7, row, 3, 0) && Was(1, 4, row, 0, 0) && m[3] == 2);
    g_notes = 0; g_count = 0; table->CRowTable::Remove(1, 0); CHECK(g_notes == 5 && Was(0, 7, row, 0, 0) && Was(2, 11, m + 1, reinterpret_cast<long>(row), 0));
    CHECK(Was(3, 5, row, 0x2222, 0) && Was(4, 21, row, 0, 0) && m[3] == 1);
''')
def ctor(c,extra,chk): return LOG+extra+BASE+VAL+FIND+slots(c)+'%s::~%s() { }\n'%(c,c),'''    long m[5] = { 0x1111, 0x2222, 0x3333, 0x4444, 0x5555 }; CItemTable* table = new (m) %s;
    CHECK(static_cast<void*>(table) == m && table->GetType() == 0x51 && table->GetMaxRowCount() == -71 && m[4] == 0x5555);
%s'''%(c,chk)
CT=ctor(R,row('ctor','dtor'),'    CHECK(g_notes == 1 && Was(0, 1, m + 1, 0, 0) && m[1] == 0 && m[2] == 0 && m[3] == 0);\n')
test('00c34aa0','The constructor sets the class table and builds the row at +4.',*CT); test('01214342','The funclet belongs to the constructor 0x00C34AA0, whose source it includes: the same test on that unit.',*CT)
for a,c in (('00c34b30',L),('00c34dd0',G)): test(a,'The constructor sets the class table and clears the array; nothing behind the 16 bytes changes.',*ctor(c,DELA,'    CHECK(m[1] == 0 && m[2] == 0 && m[3] == 0 && g_notes == 0);\n'))
D1=(LOG+row('dtor')+BASE+VAL+FIND+slots(R)+ST+PLAIN,ROOT+'''    long m[5] = { 0, 0, 0x3333, 0x4444, 0x5555 }; CSingleRowTable* table = reinterpret_cast<CSingleRowTable*>(m);
    table->CSingleRowTable::~CSingleRowTable();
    CHECK(g_notes == 1 && g_note[0].id == 5 && g_note[0].self == m + 1 && g_note[0].a != 0 && g_note[0].a != root[0]);
    CHECK(m[0] == root[0] && m[1] == 0 && m[2] == 0x3333 && m[3] == 0x4444 && m[4] == 0x5555);
''')
test('00c349c0','The destructor destroys the row at +4 while the object is still a CSingleRowTable, then leaves the root table.',*D1); test('01214330','The funclet belongs to the destructor 0x00C349C0, whose source it includes: the same test on that unit.',*D1)
D2=(LOG+DELA+BASE+VAL+FIND+slots(L)+ST+PLAIN,ROOT+TM(L)+'''    m[0] = 0; table->CEntryList::~CEntryList();
    CHECK(m[0] == root[0] && m[1] == 0 && m[2] == 5 && m[3] == 0 && m[4] == 0x5555 && g_notes == 1 && Was(0, 20, data, 0, 0) && data[0] == 0x10);
    m[0] = 0; m[1] = 0; table->CEntryList::~CEntryList(); CHECK(m[0] == root[0] && g_notes == 1);
''')
test('00c34b80','The destructor counts the entries down to 0, frees the array once and leaves the root table; the entries themselves stay.',*D2); test('01214360','The funclet belongs to the destructor 0x00C34B80, whose source it includes: the same test on that unit.',*D2)
D3=(LOG+row('dtor')+DELA+DEL+BASE+VAL+FIND+slots(G)+ST+PLAIN,ROOT+'''    long pool[8] = { 0 }; long data[3] = { reinterpret_cast<long>(pool + 1), 0, reinterpret_cast<long>(pool + 5) }; long m[5] = { 0, reinterpret_cast<long>(data), 5, 3, 0x5555 };
    CRowTable* table = reinterpret_cast<CRowTable*>(m); pool[0] = 0x2222; pool[4] = 0x3333;
    table->CRowTable::~CRowTable();
    CHECK(g_notes == 5 && Was(0, 5, pool + 5, 0x3333, 0) && Was(1, 21, pool + 5, 0, 0) && Was(2, 5, pool + 1, 0x2222, 0) && Was(3, 21, pool + 1, 0, 0) && Was(4, 20, data, 0, 0));
    CHECK(m[0] == root[0] && m[1] == 0 && m[2] == 5 && m[3] == 0 && m[4] == 0x5555);
''')
test('00c34e60','The destructor destroys and frees the rows from the last one on, skips a null row, frees the array and leaves the root table.',*D3)
for a in ('01214380','01214388'): test(a,'The funclet belongs to the destructor 0x00C34E60, whose source it includes: the same test on that unit.',*D3)
CALL='''struct SCall { };
static void* CallSlot(void** table, int slot, void* object, unsigned int flags)    // the deleting destructor through its slot, as the compiler calls it
{
    union { void* address; void* (SCall::*method)(unsigned int); } u; u.address = table[slot];
    return (reinterpret_cast<SCall*>(object)->*u.method)(flags);
}
'''
for a,c in (('00c34b00',R),('00c34cb0',L),('00c350d0',G)):
    test(a,'The deleting destructor of %s destroys, frees only when bit 0 of the flags is set, and returns the object.'%c,LOG+(row('ctor','dtor') if c==R else DELA)+DEL+BASE+VAL+FIND+slots(c)+'%s::~%s() { Note(50, this, 0, 0); }\n'%(c,c)+CALL,'''    long m[4]; int i; static const unsigned int flags[4] = { 0, 1, 2, 3 };
    for (i = 0; i < 4; ++i) {
        CItemTable* table = new (m) %s(static_cast<CItemEmitVftable*>(0)); void** slots = *reinterpret_cast<void***>(m); CHECK(table->GetType() == 0x51);
        g_notes = 0; CHECK(CallSlot(slots, 11, m, flags[i]) == m && Was(0, 50, m, 0, 0));
        CHECK(flags[i] & 1 ? (g_note[g_notes - 1].id == 21 && g_note[g_notes - 1].self == m) : g_note[g_notes - 1].id != 21);
    }
'''%c)
