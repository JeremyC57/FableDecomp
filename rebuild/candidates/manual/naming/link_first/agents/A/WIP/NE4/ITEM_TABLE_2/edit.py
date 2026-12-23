"""edit.py : the ITEM_TABLE_2 edits (worktree root, tree with ITEM_TABLE_1): libpk/CItem.h and libpk/CPtrArray.h opt-ins, 45 rows, 6 comment lines of unwind funclet rows"""
import glob,re
def edit(p,L):
    t=open(p).read()
    for a,b in L: assert t.count(a)==1,(p,t.count(a),a[:80]); t=t.replace(a,b)
    open(p,'w').write(t)
edit('rebuild/include/libpk/CPtrArray.h',[('    void Remove(T);\n','''#ifdef FABLE_RETAIL_CPTRARRAY_REMOVE               // the destructors 0x00C34B80, 0x00C34E60 and 0x00C42AD0 expand it; the other callers call it
    void Remove(T entry) {
        for (unsigned long i=Find(entry); i<m_count-1; ++i) m_data[i] = m_data[i+1];
        --m_count;
    }
#else
    void Remove(T);
#endif
''')])
SL='''    virtual unsigned long GetType();                                             // slot 0: 0x%s
    virtual long Insert(unsigned long row, CTableEntry* entry);                  // slot 3: 0x%s
    virtual unsigned long GetColumnCount(unsigned long row);                     // slot 4: 0x%s
    virtual unsigned long GetRowCount();                                         // slot 5: 0x%s
    virtual CTableEntry* GetAt(unsigned long row, unsigned long column);         // slot 6: 0x%s
    virtual CTableEntry* GetByIndex(unsigned long index);                        // slot 7: 0x%s
    virtual void Remove(unsigned long row, unsigned long column);                // slot 8: 0x%s
'''
def cls(c,tb,what,ct,slots,gd,dt,mem): return '''class %s : public CItemTable {%s// vtable 0x%s, 0x10 bytes: %s
public:
    %s();%s// 0x%s
#ifdef FABLE_RETAIL_CITEM_EMIT_VFTABLE
    %s(CItemEmitVftable*) { }%s// scaffolding, not retail
#endif
%s    virtual ~%s();%s// slot 11: 0x%s calls 0x%s
    %s
};

'''%(c,' '*(52-len('class %s : public CItemTable {'%c)),tb,what,c,' '*(77-4-len(c+'();')),ct,c,' '*(77-4-len(c+'(CItemEmitVftable*) { }')),SL%slots,c,' '*(77-4-len('virtual ~%s();'%c)),gd,dt,mem)
edit('rebuild/include/libpk/CItem.h',[
('class CItemTable {                                  // vtable 0x012B3444, 12 slots\n','class CItemTable {                                  // vtable 0x012B3444, 12 slots\n'),
('    virtual ~CItemTable() { }                                                    // slot 11: 0x00C1EDE0; the destructor alone 0x00C1EDB0\n','    virtual ~CItemTable() { }                                                    // slot 11: 0x00C1EDE0; the destructor alone 0x00C1EDB0\n    CItemTable& CopyFrom(CItemTable& source);                                    // 0x00C34870, not virtual\n'),
('    CTableEntry* m_pEntry;                                                       // +0x04\n};\n','''    CTableEntry* m_pEntry;                                                       // +0x04
};

#ifdef FABLE_RETAIL_CITEM_TABLE_CLASSES             // kit NE3_ITEM_TABLE_2: the other three table classes and the row they hold
#ifndef FABLE_RETAIL_CPTRARRAY_CTOR
#define FABLE_RETAIL_CPTRARRAY_CTOR
#endif
#ifndef FABLE_RETAIL_CPTRARRAY_DTOR
#define FABLE_RETAIL_CPTRARRAY_DTOR
#endif
#include "libpk/CPtrArray.h"
struct CBlendEntry;                                 // the entry arrays call Grow 0x00C1E640 and Remove 0x00C1E900, which stand under this element type

class CTableRow {                                   // no class table, 12 bytes: the entries of one row, drawn in random order
public:
    CTableRow();                                    // 0x00C42A60
    CTableEntry* PickNext();                        // 0x00C42A70
    CTableEntry* GetAt(unsigned long index);        // 0x00C42AB0
    unsigned long GetCount();                       // 0x00C42AC0
    ~CTableRow();                                   // 0x00C42AD0; its deleting helper 0x00C34CD0
    void Add(CTableEntry* entry);                   // 0x00C42B50
    void RemoveAt(unsigned long index);             // 0x00C42B80
    CPtrArray<CBlendEntry*> m_entries;              // +0x00
};

'''+cls('CSingleRowTable','012B4FBC','one row with any number of entries','00C34AA0',('00C34AF0','00C34A10','00C34A40','00C34A50','00C34A70','00C34A80','00C34A90'),'00C34B00','00C349C0','CTableRow m_row;                                                             // +0x04')
+cls('CEntryList','012B4FEC','any number of rows with one entry each','00C34B30',('00C34CA0','00C34C40','00C34B20','00C34B50','00C34B60','00C34B70','00C34C80'),'00C34CB0','00C34B80','CPtrArray<CBlendEntry*> m_entries;                                           // +0x04')
+cls('CRowTable','012B501C','any number of rows with any number of entries','00C34DD0',('00C35040','00C34F30','00C34DF0','00C34E10','00C34E20','00C34E40','00C34FF0'),'00C350D0','00C34E60','CPtrArray<CTableRow*> m_rows;                                                // +0x04').rstrip('\n')+'\n#endif\n')])
B='#define FABLE_RETAIL_CITEM_TABLES\n'; O=B+'#define FABLE_RETAIL_CITEM_TABLE_CLASSES\n'; V=O+'#define FABLE_RETAIL_CITEM_EMIT_VFTABLE\n'; X='#define FABLE_RETAIL_CPTRARRAY_REMOVE\n'+O; I='#include "libpk/CItem.h"\n'
R={}
def row(ad,head,leaf,notes,defs,body,eh=0,inc=I): R[ad]='// %s\n// Leaf: %s\n%s// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, %s\n// Names: descriptive (libpk has no PDB and no RTTI).\n%s%s\n%s'%(head,leaf,'// Flags: /EHsc\n' if eh else '',ad.upper(),notes,defs,inc,body)
E='reinterpret_cast<CTableEntry*>(%s)'
# the table interface
row('00c34870','CItemTable::CopyFrom(CItemTable& source) -- inserts every entry of the source at the same row and returns this table','?CopyFrom@CItemTable@@QAEAAV1@AAV1@@Z','114 bytes, `ret 4`. Caller: the clone path at 0x00C1F2FD.',B,'''CItemTable& CItemTable::CopyFrom(CItemTable& source)
{
    for (unsigned long row = 0; row < source.GetRowCount(); ++row)
        for (unsigned long column = 0; column < source.GetColumnCount(row); ++column)
            Insert(row, source.GetAt(row, column));
    return *this;
}
''')
row('00c348f0','CItemTable::Validate() -- walks every entry; the check itself is compiled out of the release build','?Validate@CItemTable@@UAEXXZ','61 bytes. Slot 9 of table 0x012B3444, inherited by the four table classes.',B,'''void CItemTable::Validate()
{
    for (unsigned long row = 0; row < GetRowCount(); ++row)
        for (unsigned long column = 0; column < GetColumnCount(row); ++column) {
        }
}
''')
row('00c34930','CItemTable::Find(long key, unsigned long* pRow, unsigned long* pColumn) -- the first entry whose target carries the key: 1 and its position, or 0','?Find@CItemTable@@UAEJJPAK0@Z','124 bytes, `ret 0xc`. Slot 10 of table 0x012B3444, inherited by the four table classes.\n// Shape: the out-words are the loop counters.',B,'''struct CTableTarget {
    unsigned char _pad00[4];
    long          m_key;                            // +0x04
};
struct CTableEntry {
    unsigned char _pad00[4];
    CTableTarget* m_pTarget;                        // +0x04
};

long CItemTable::Find(long key, unsigned long* pRow, unsigned long* pColumn)
{
    for (*pRow = 0; *pRow < GetRowCount(); ++*pRow)
        for (*pColumn = 0; *pColumn < GetColumnCount(*pRow); ++*pColumn)
            if (GetAt(*pRow, *pColumn)->m_pTarget->m_key == key)
                return 1;
    return 0;
}
''')
# the row
row('00c42a60','CTableRow::CTableRow() -- an empty row','??0CTableRow@@QAE@XZ','13 bytes. Callers: the constructor of CSingleRowTable 0x00C34AA0 and CRowTable::Insert 0x00C34F30.',O,'CTableRow::CTableRow()\n{\n}\n')
row('00c42a70','CTableRow::PickNext() -- a random entry other than the last pick: it changes places with the first one, which is the last pick','?PickNext@CTableRow@@QAEPAUCTableEntry@@XZ','49 bytes. Callers: slot 7 of CSingleRowTable 0x00C34A80 and of CRowTable 0x00C34E40.\n// Callee: the random index below n, 0x00C42A20.',O,'''unsigned long __fastcall RandomBelow_00c42a70(unsigned long n);   // 0x00C42A20

CTableEntry* CTableRow::PickNext()
{
    if (m_entries.m_count > 1) {
        unsigned long index = RandomBelow_00c42a70(m_entries.m_count - 1) + 1;
        CBlendEntry* picked = m_entries.m_data[index];
        m_entries.m_data[index] = m_entries.m_data[0];
        m_entries.m_data[0] = picked;
    }
    return reinterpret_cast<CTableEntry*>(m_entries.m_data[0]);
}
''')
row('00c42ab0','CTableRow::GetAt(unsigned long index) -- the entry at the index','?GetAt@CTableRow@@QAEPAUCTableEntry@@K@Z','12 bytes, `ret 4`. Callers: 0x00C34A70 and 0x00C34E20.',O,'CTableEntry* CTableRow::GetAt(unsigned long index)\n{\n    return reinterpret_cast<CTableEntry*>(m_entries.m_data[index]);\n}\n')
row('00c42ac0','CTableRow::GetCount() -- the number of entries','?GetCount@CTableRow@@QAEKXZ','4 bytes. Callers: 0x00C34A40, 0x00C34A50, 0x00C34DF0 and 0x00C34FF0.',O,'unsigned long CTableRow::GetCount()\n{\n    return m_entries.m_count;\n}\n')
LOOP='    for (unsigned long count = m_entries.m_count; count != 0; count = m_entries.m_count)\n        m_entries.Remove(m_entries.m_data[count - 1]);\n'
row('00c42ad0','CTableRow::~CTableRow() -- removes the entries from the last one on, then frees the array','??1CTableRow@@QAE@XZ','122 bytes. Callers: 0x00C349C0, 0x00C34E60, 0x00C34FF0 and the deleting helper 0x00C34CD0.\n// Shape: Remove is expanded in the loop, then the destructor of the array.',X,'CTableRow::~CTableRow()\n{\n'+LOOP+'}\n')
row('00c42b50','CTableRow::Add(CTableEntry* entry) -- appends an entry','?Add@CTableRow@@QAEXPAUCTableEntry@@@Z','39 bytes, `ret 4`. Callers: 0x00C34A10 and 0x00C34F30 (twice).\n// Callee: CPtrArray<CBlendEntry*>::Grow 0x00C1E640.',O,'void CTableRow::Add(CTableEntry* entry)\n{\n    m_entries.Add(reinterpret_cast<CBlendEntry*>(entry));\n}\n')
row('00c42b80','CTableRow::RemoveAt(unsigned long index) -- removes the entry at the index, by value','?RemoveAt@CTableRow@@QAEXK@Z','18 bytes. Callers: 0x00C34A90 and 0x00C34FF0.\n// Callee: a tail jump to CPtrArray<CBlendEntry*>::Remove 0x00C1E900.',O,'void CTableRow::RemoveAt(unsigned long index)\n{\n    m_entries.Remove(m_entries.m_data[index]);\n}\n')
row('00c34cd0','CTableRow::`scalar deleting destructor\'(unsigned int flags) -- the destructor, then free the row when bit 0 is set','??_GCTableRow@@QAEPAXI@Z','30 bytes, `ret 4`. No reference in retail: the compiler writes it beside each `delete` of a row (0x00C34E60 and 0x00C34FF0 expand it).',O,'namespace {\n// Fidelity: scaffolding, not retail: deletes a row, so that the unit emits the helper. Never called.\nvoid DeleteRow(CTableRow* row)\n{\n    delete row;\n}\n}\n')
# the array of rows
A='CPtrArray<CTableRow*>'
row('00c34d00',A+'::~CPtrArray() -- free the pointer block','??1?$CPtrArray@PAVCTableRow@@@@QAE@XZ','26 bytes. Used by the unwind funclet 0x01214388 of ~CRowTable.',O,'template CPtrArray<CTableRow*>::~CPtrArray();\n')
row('00c34d40',A+'::Grow(unsigned long extra) -- a block with extra more slots, the old pointers copied over','?Grow@?$CPtrArray@PAVCTableRow@@@@QAEXK@Z','90 bytes, `ret 4`. Callers: 0x00C34F30 and 0x00C35050.\n// Shape: the same body as the other two Grow instances; the whole old block is copied, not only the used part.',O,'''#include <string.h>
void* __cdecl operator new[](unsigned int size);

template <class T>
void CPtrArray<T>::Grow(unsigned long extra)
{
    T* data = new T[m_capacity + extra];
    if (m_capacity) {
        memcpy(data, m_data, m_capacity * sizeof(T));
        delete[] m_data;
    }
    m_data = data;
    m_capacity += extra;
}
template void CPtrArray<CTableRow*>::Grow(unsigned long);
''')
row('00c35050',A+'::Add(CTableRow* entry) -- grow by one slot when full, store at the count, bump the count','?Add@?$CPtrArray@PAVCTableRow@@@@QAEXPAVCTableRow@@@Z','39 bytes, `ret 4`. No caller: CRowTable::Insert 0x00C34F30 expands it.\n// Callee: Grow 0x00C34D40.',O,'template void CPtrArray<CTableRow*>::Add(CTableRow*);\n')
row('00c35080',A+'::Remove(CTableRow* entry) -- finds the last slot holding the row, shifts the later ones down and drops the count','?Remove@?$CPtrArray@PAVCTableRow@@@@QAEXPAVCTableRow@@@Z','75 bytes, `ret 4`. Caller: CRowTable::Remove 0x00C34FF0; ~CRowTable 0x00C34E60 expands it.\n// An absent row still lowers the count, as in retail.',X,'template void CPtrArray<CTableRow*>::Remove(CTableRow*);\n')
# the three table classes
TB={'CSingleRowTable':'0x012B4FBC','CEntryList':'0x012B4FEC','CRowTable':'0x012B501C'}
def slot(ad,c,n,s,head,leaf,ret,sig,body,note='',eh=0): row(ad,'%s::%s'%(c,head),'?%s@%s@@UAE%s'%(leaf[0],c,leaf[1]),'%s. Slot %d of table %s.%s'%(n,s,TB[c],note),O,'%s %s::%s\n{\n%s}\n'%(ret,c,sig,body),eh)
U='unsigned long'; P='CTableEntry*'
for ad,c,v,w in (('00c34af0','CSingleRowTable','0x20100','one row, many columns'),('00c34ca0','CEntryList','0x10200','many rows, one column'),('00c35040','CRowTable','0x20200','many rows, many columns')):
    slot(ad,c,'6 bytes',0,'GetType() -- the type code of the table: %s'%w,('GetType','KXZ'),U,'GetType()','    return %s;\n'%v)
slot('00c34a10','CSingleRowTable','34 bytes, `ret 8`',3,'Insert(unsigned long row, CTableEntry* entry) -- only row 0 exists (-2 otherwise); the entry is appended to it','Insert JKPAUCTableEntry@@@Z'.split(),'long','Insert(unsigned long row, CTableEntry* entry)','    if (row > 0)\n        return -2;\n    m_row.Add(entry);\n    return 0;\n')
slot('00c34a40','CSingleRowTable','11 bytes, `ret 4`',4,'GetColumnCount(unsigned long row) -- the number of entries; the row is not read',('GetColumnCount','KK@Z'),U,'GetColumnCount(unsigned long)','    return m_row.GetCount();\n')
slot('00c34a50','CSingleRowTable','17 bytes',5,'GetRowCount() -- 1 with any entry, else 0',('GetRowCount','KXZ'),U,'GetRowCount()','    return m_row.GetCount() > 0;\n')
slot('00c34a70','CSingleRowTable','16 bytes, `ret 8`',6,'GetAt(unsigned long row, unsigned long column) -- the entry of the column; the row is not read',('GetAt','PAUCTableEntry@@KK@Z'),P,'GetAt(unsigned long, unsigned long column)','    return m_row.GetAt(column);\n')
slot('00c34a80','CSingleRowTable','11 bytes, `ret 4`',7,'GetByIndex(unsigned long index) -- the next random entry; the index is not read',('GetByIndex','PAUCTableEntry@@K@Z'),P,'GetByIndex(unsigned long)','    return m_row.PickNext();\n')
slot('00c34a90','CSingleRowTable','16 bytes, `ret 8`',8,'Remove(unsigned long row, unsigned long column) -- removes the entry of the column; the row is not read',('Remove','XKK@Z'),'void','Remove(unsigned long, unsigned long column)','    m_row.RemoveAt(column);\n')
slot('00c34c40','CEntryList','59 bytes, `ret 8`',3,'Insert(unsigned long row, CTableEntry* entry) -- an existing row refuses (-1), else the entry is appended (0)','Insert JKPAUCTableEntry@@@Z'.split(),'long','Insert(unsigned long row, CTableEntry* entry)','    if (row < m_entries.m_count)\n        return -1;\n    m_entries.Add(reinterpret_cast<CBlendEntry*>(entry));\n    return 0;\n','\n// Callee: CPtrArray<CBlendEntry*>::Grow 0x00C1E640.')
slot('00c34b20','CEntryList','8 bytes, `ret 4`',4,'GetColumnCount(unsigned long row) -- 1: each row has one entry',('GetColumnCount','KK@Z'),U,'GetColumnCount(unsigned long)','    return 1;\n')
slot('00c34b50','CEntryList','4 bytes',5,'GetRowCount() -- the number of entries',('GetRowCount','KXZ'),U,'GetRowCount()','    return m_entries.m_count;\n')
slot('00c34b60','CEntryList','13 bytes, `ret 8`',6,'GetAt(unsigned long row, unsigned long column) -- the entry of the row; the column is not read',('GetAt','PAUCTableEntry@@KK@Z'),P,'GetAt(unsigned long row, unsigned long)','    return reinterpret_cast<CTableEntry*>(m_entries.m_data[row]);\n')
slot('00c34b70','CEntryList','13 bytes, `ret 4`',7,'GetByIndex(unsigned long index) -- the entry of the row',('GetByIndex','PAUCTableEntry@@K@Z'),P,'GetByIndex(unsigned long index)','    return reinterpret_cast<CTableEntry*>(m_entries.m_data[index]);\n')
slot('00c34c80','CEntryList','22 bytes, `ret 8`',8,'Remove(unsigned long row, unsigned long column) -- removes the entry of the row, by value; the column is not read',('Remove','XKK@Z'),'void','Remove(unsigned long row, unsigned long)','    m_entries.Remove(m_entries.m_data[row]);\n','\n// Callee: CPtrArray<CBlendEntry*>::Remove 0x00C1E900.')
slot('00c34f30','CRowTable','180 bytes, `ret 8`',3,'Insert(unsigned long row, CTableEntry* entry) -- appends to an existing row, or appends a new row that holds the entry; 0','Insert JKPAUCTableEntry@@@Z'.split(),'long','Insert(unsigned long row, CTableEntry* entry)','''    unsigned long count = m_rows.m_count;
    if (row < count) {
        m_rows.m_data[row]->Add(entry);
        return 0;
    }
    CTableRow* added = new CTableRow;
    added->Add(entry);
    m_rows.Add(added);
    return 0;
''','\n// Shape: the row count goes through a local; CPtrArray::Add is expanded for the new row.',1)
slot('00c34df0','CRowTable','18 bytes, `ret 4`',4,'GetColumnCount(unsigned long row) -- the number of entries of the row',('GetColumnCount','KK@Z'),U,'GetColumnCount(unsigned long row)','    return m_rows.m_data[row]->GetCount();\n')
slot('00c34e10','CRowTable','4 bytes',5,'GetRowCount() -- the number of rows',('GetRowCount','KXZ'),U,'GetRowCount()','    return m_rows.m_count;\n')
slot('00c34e20','CRowTable','23 bytes, `ret 8`',6,'GetAt(unsigned long row, unsigned long column) -- the entry of the row and column',('GetAt','PAUCTableEntry@@KK@Z'),P,'GetAt(unsigned long row, unsigned long column)','    CTableRow* entries = m_rows.m_data[row];\n    return entries->GetAt(column);\n','\n// Shape: the row goes through a local, so that it is loaded before the column.')
slot('00c34e40','CRowTable','18 bytes, `ret 4`',7,'GetByIndex(unsigned long index) -- the next random entry of the row',('GetByIndex','PAUCTableEntry@@K@Z'),P,'GetByIndex(unsigned long index)','    return m_rows.m_data[index]->PickNext();\n')
slot('00c34ff0','CRowTable','71 bytes, `ret 8`',8,'Remove(unsigned long row, unsigned long column) -- removes the entry; a row left empty is removed and deleted',('Remove','XKK@Z'),'void','Remove(unsigned long row, unsigned long column)','    CTableRow* entries = m_rows.m_data[row];\n    entries->RemoveAt(column);\n    if (entries->GetCount() == 0) {\n        m_rows.Remove(entries);\n        delete entries;\n    }\n')
row('00c34aa0','CSingleRowTable::CSingleRowTable() -- an empty table','??0CSingleRowTable@@QAE@XZ','69 bytes. Stores class table 0x012B4FBC and builds the row at +4.\n// Callers: 0x00C1F7E0, 0x00C1FA20 and 0x00C1FCC0, whose member at +8 it is.',O,'CSingleRowTable::CSingleRowTable()\n{\n}\n',1)
row('00c34b30','CEntryList::CEntryList() -- an empty table','??0CEntryList@@QAE@XZ','20 bytes. Stores class table 0x012B4FEC and clears the array.\n// Callers: 0x00C1F8A0, 0x00C1FB00 and 0x00C1FD60, whose member at +8 it is.',O,'CEntryList::CEntryList()\n{\n}\n')
row('00c34dd0','CRowTable::CRowTable() -- an empty table','??0CRowTable@@QAE@XZ','20 bytes. Stores class table 0x012B501C and clears the array.\n// Callers: 0x00C1F960, 0x00C1FBE0 and 0x00C1FE00, whose member at +8 it is.',O,'CRowTable::CRowTable()\n{\n}\n')
row('00c349c0','CSingleRowTable::~CSingleRowTable() -- destroys the row','??1CSingleRowTable@@UAE@XZ','73 bytes. Called by the deleting destructor 0x00C34B00 (slot 11 of table 0x012B4FBC) and by the owners at 0x00C1F550, 0x00C1FF20 and 0x00C200D0.\n// Shape: written out: the own class table is stored first.',O,'CSingleRowTable::~CSingleRowTable()\n{\n}\n',1)
row('00c34b80','CEntryList::~CEntryList() -- removes the entries from the last one on, then frees the array','??1CEntryList@@UAE@XZ','177 bytes. Called by the deleting destructor 0x00C34CB0 (slot 11 of table 0x012B4FEC) and by the owners at 0x00C1F5A0, 0x00C1FF90 and 0x00C20150.\n// Shape: the count is read again for each pass and is the loop variable; Remove is expanded.',X,'CEntryList::~CEntryList()\n{\n'+LOOP+'}\n',1)
row('00c34e60','CRowTable::~CRowTable() -- removes and deletes the rows from the last one on, then frees the array','??1CRowTable@@UAE@XZ','203 bytes. Called by the deleting destructor 0x00C350D0 (slot 11 of table 0x012B501C) and by the owners at 0x00C1F5F0, 0x00C20000 and 0x00C201D0.\n// Shape: as ~CEntryList 0x00C34B80, with the delete of the row.',X,'''CRowTable::~CRowTable()
{
    for (unsigned long count = m_rows.m_count; count != 0; count = m_rows.m_count) {
        CTableRow* row = m_rows.m_data[count - 1];
        m_rows.Remove(row);
        delete row;
    }
}
''',1)
for ad,c,d in (('00c34b00','CSingleRowTable','00C349C0'),('00c34cb0','CEntryList','00C34B80'),('00c350d0','CRowTable','00C34E60')):
    row(ad,'%s::`scalar deleting destructor\'(unsigned int flags) -- the destructor, then free the table when bit 0 is set'%c,'??_G%s@@UAEPAXI@Z'%c,'30 bytes, `ret 4`. Slot 11 of table %s; calls 0x%s.'%(TB[c],d),V,'namespace {\n// Fidelity: scaffolding, not retail: constructs an object through the header\'s scaffolding constructor, so that the unit emits the class table and with it the\n// deleting destructor. Never called.\n%s* Emit%s()\n{\n    return new %s(static_cast<CItemEmitVftable*>(0));\n}\n}\n'%(c,c,c))
ps=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); FLAG={}
for a,x in sorted(R.items()):
    f=glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a); assert len(f)==1,(a,f)
    b=ps[ps.index("Address = '%s'"%a):]; b=b[:b.index('    }')]; m=re.search(r"CompilerFlags = '([^']*)'",b); FLAG[a]=(m[1] if m else '-','/EHsc' in x)
    open(f[0],'w').write(x)
import os; open(os.environ['KEEP']+'/ITEM_TABLE_2/rows.txt','w').write('\n'.join(sorted(R))+'\n')
print(len(R),'rows; flags that differ:',{a:v for a,v in FLAG.items() if ('/EHsc' in v[0])!=v[1]})
for a,o,n in (('01214330','CVtable_012b4fbc::CVtable012b4fbc_CVtable012b4fbc_00c349c0','CSingleRowTable::~CSingleRowTable'),('01214342','CProfile::CProfile_CProfile_00c34aa0','CSingleRowTable::CSingleRowTable')):
    edit(glob.glob('rebuild/src/compiled/01/21/*_%s.cpp'%a)[0],[(o,n)])
