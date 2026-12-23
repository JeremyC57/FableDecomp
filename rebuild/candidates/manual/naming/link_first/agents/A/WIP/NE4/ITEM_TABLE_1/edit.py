"""edit.py : the ITEM_TABLE_1 edits on a clean tree: libpk/CItem.h opt-in and the 29 rows (run in the worktree root)"""
import glob,re
H='rebuild/include/libpk/CItem.h'; t=open(H).read()
def rep(a,b):
    global t
    assert t.count(a)==1,(t.count(a),a[:80]); t=t.replace(a,b)
rep('class CItemTable {                                  // the table interface (vtable 0x012B3444)\n','''#ifdef FABLE_RETAIL_CITEM_TABLES
// Link-first opt-in (kit NE3_ITEM_TABLE_1): the whole interface of the item tables with retail's pure slots, and the one-entry table. Descriptive (libpk has no
// PDB or RTTI). Without the macro this header reads as before.
class CString;
struct CTableEntry;
#ifdef FABLE_RETAIL_CITEM_EMIT_VFTABLE
struct CItemEmitVftable;                            // scaffolding, not retail: the type of the constructors that only make a unit emit a class table
#endif
class CItemTable {                                  // vtable 0x012B3444, 12 slots
public:
    virtual unsigned long GetType() = 0;                                         // slot 0
    virtual long GetMaxRowCount();                                               // slot 1: 0x00C1EDC0 (best guess, see the row)
    virtual long GetMaxColumnCount();                                            // slot 2: 0x00C1EDD0 (best guess, see the row)
    virtual long Insert(unsigned long row, CTableEntry* entry) = 0;              // slot 3
    virtual unsigned long GetColumnCount(unsigned long row) = 0;                 // slot 4
    virtual unsigned long GetRowCount() = 0;                                     // slot 5
    virtual CTableEntry* GetAt(unsigned long row, unsigned long column) = 0;     // slot 6
    virtual CTableEntry* GetByIndex(unsigned long index) = 0;                    // slot 7
    virtual void Remove(unsigned long row, unsigned long column) = 0;            // slot 8
    virtual void Validate();                                                     // slot 9: 0x00C348F0
    virtual long Find(long key, unsigned long* pRow, unsigned long* pColumn);    // slot 10: 0x00C34930
    virtual ~CItemTable() { }                                                    // slot 11: 0x00C1EDE0; the destructor alone 0x00C1EDB0
};

class CSingleItemTable : public CItemTable {        // vtable 0x012B504C, 8 bytes: a table with room for one entry
public:
    CSingleItemTable();                                                          // 0x00C35170
#ifdef FABLE_RETAIL_CITEM_EMIT_VFTABLE
    CSingleItemTable(CItemEmitVftable*) { }                                      // scaffolding, not retail
#endif
    virtual unsigned long GetType();                                             // slot 0: 0x00C35180
    virtual long Insert(unsigned long row, CTableEntry* entry);                  // slot 3: 0x00C350F0
    virtual unsigned long GetColumnCount(unsigned long row);                     // slot 4: 0x00C35120
    virtual unsigned long GetRowCount();                                         // slot 5: 0x00C35130
    virtual CTableEntry* GetAt(unsigned long row, unsigned long column);         // slot 6: 0x00C35140
    virtual CTableEntry* GetByIndex(unsigned long index);                        // slot 7: 0x00C35150
    virtual void Remove(unsigned long row, unsigned long column);                // slot 8: 0x00C35160
                                                                                 // slot 11: 0x00C35190; no declared destructor, the compiler writes 0x00C1F540
    CTableEntry* m_pEntry;                                                       // +0x04
};
#else
class CItemTable {                                  // the table interface (vtable 0x012B3444)
''')
rep('''    virtual void Validate();                        // slot 9 (+0x24): 0x00C348F0
};
''','''    virtual void Validate();                        // slot 9 (+0x24): 0x00C348F0
};
#endif
''')
rep('struct CItem {                                      // the item root (empty inline destructor; its vtable store is dead)\n','''#ifdef FABLE_RETAIL_CITEM_TABLES
struct CItem {                                      // vtable 0x012B3420, 9 slots; every slot but 2 and 8 is pure in retail
    virtual void* GetKey() = 0;                     // slots 0 and 1: each class answers the address of its key (+4) twice; read as the usual pair of
    virtual const void* GetKey() const = 0;         //   overloads (best guess); VC7.1 puts the one declared last first
    virtual const CString& GetName();               // slot 2: 0x00C1EC60, the empty string; the named items answer the string they keep at +0x10
    virtual void Validate() = 0;                    // slot 3
    virtual unsigned long GetKeyType() = 0;         // slot 4
    virtual CItemTable* GetTable() = 0;             // slot 5
    virtual void Attach(CItemDispatcher* dispatcher) = 0;   // slot 6
    virtual void Detach(CItemDispatcher* dispatcher) = 0;   // slot 7
    virtual ~CItem() { }                            // slot 8: 0x00C1ED90; the destructor alone 0x00C1ED80
};
#else
struct CItem {                                      // the item root (empty inline destructor; its vtable store is dead)
''')
rep('''    virtual ~CItem() { }                            // slot 8
};
''','''    virtual ~CItem() { }                            // slot 8
};
#endif
''')
def cls(name,vt,ctor,keyarg,key,s,dtor,gdel):
    L=[('struct %s : public CItem {'%name,'vtable %s, 0x10 bytes'%vt),('    %s(%s);'%(name,keyarg),ctor),('#ifdef FABLE_RETAIL_CITEM_EMIT_VFTABLE',''),('    %s(CItemEmitVftable*) { }'%name,'scaffolding, not retail'),('#endif',''),
     ('    virtual void* GetKey();','slot 1: '+s[1]),('    virtual const void* GetKey() const;','slot 0: '+s[0]),('    virtual void Validate();','slot 3'),('    virtual unsigned long GetKeyType();','slot 4: '+s[3]),('    virtual CItemTable* GetTable();','slot 5: '+s[2]),
     ('    virtual void Attach(CItemDispatcher* dispatcher);','slot 6'),('    virtual void Detach(CItemDispatcher* dispatcher);','slot 7'),('','slot 8: %s; no declared destructor, the compiler writes %s'%(gdel,dtor)),('    '+key,'+0x04'),('    CSingleItemTable m_table;','+0x08'),('};','')]
    return '#ifdef FABLE_RETAIL_CITEM_TABLES\n'+''.join((a.ljust(52)+'// '+b if b else a)+'\n' for a,b in L)+'#else\n'
for a,x in (('struct CKeyedItem : public CItem {            // vtable 0x012B3498 (key 1)\n',cls('CKeyedItem','0x012B3498','0x00C1F720','long key','long m_key;',['0x00C1F770','0x00C1F780','0x00C1F790','0x00C1F7A0'],'0x00C1FEF0','0x00C1FED0')),
            ('struct CHashedItem : public CItem {           // vtable 0x012B3474 (key 2)\n',cls('CHashedItem','0x012B3474','0x00C1F640','unsigned long hash','unsigned long m_hash;',['0x00C1F690','0x00C1F6A0','0x00C1F6B0','0x00C1F6C0'],'0x00C1FEA0','0x00C1FEB0'))):
    assert t.count(a)==1; i=t.index(a); j=t.index('\n};\n',i)+4; t=t[:i]+x+t[i:j]+'#endif\n'+t[j:]
rep('struct CNamedItem : public CHashedItem {                      // vtable 0x012B3600\n','''struct CNamedItem : public CHashedItem {                      // vtable 0x012B3600
#ifdef FABLE_RETAIL_CITEM_TABLES
    virtual const CString& GetName();               // slot 2: 0x00C202B0
    virtual unsigned long GetKeyType();             // slot 4: 0x00C202A0
                                                    // slot 8: 0x00C202D0; no declared destructor, the compiler writes 0x00C202F0
#endif
''')
open(H,'w').write(t)
O='#define FABLE_RETAIL_CITEM_TABLES\n'; FL='// Flags: /EHsc\n'; GEN='compiler-generated: the class declares no destructor (owner, 2026-12-23, for this address)'; V='#define FABLE_RETAIL_CITEM_EMIT_VFTABLE\n'; I='#include "libpk/CItem.h"\n'
D='// Name: descriptive (libpk has no PDB or RTTI; not in the name lists of Ego_r, FableWin and Ego_d).\n'
def destroy(c): return '\n#pragma inline_depth(0)\nnamespace {\n// Fidelity: scaffolding, not retail: calls the class\'s destructor, so that this file emits it as a pick-any copy, as every other unit does.\nvoid Destroy%s(%s* object)\n{\n    object->%s::~%s();\n}\n}\n#pragma inline_depth()\n'%(c,c,c,c)
def implicit(c): return destroy(c).replace('#pragma inline_depth(0)\n','').replace('\n#pragma inline_depth()\n','\n')   # a compiler-generated destructor: the call alone emits it, and the destructors of its base and members are expanded
def emit(c): return '\nnamespace {\n// Fidelity: scaffolding, not retail: constructs an object through the header\'s scaffolding constructor, so that the unit emits the class table and with it the\n// deleting destructor. Never called.\n%s* Emit%s()\n{\n    return new %s(static_cast<CItemEmitVftable*>(0));\n}\n}\n'%(c,c,c)
R={}
def row(ad,head,leaf,notes,defs,body): R[ad]='// %s\n// Leaf: %s\n// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, %s\n%s%s%s%s'%(head,leaf,ad.upper(),notes,D,defs,I,body)
row('00c1ec60','CItem::GetName() -- the name of an item without one: the empty string','?GetName@CItem@@UAEABVCString@@XZ','6 bytes. Slot 2 of the item tables 0x012B3420 to 0x012B3570.\n// The named items (tables 0x012B3594 to 0x012B3600) answer the string they keep at +0x10 there. g_EmptyCString 0x0143BB3C is built by the initializer 0x01224B60.',O,'\nextern CString g_EmptyCString;\n\nconst CString& CItem::GetName()\n{\n    return g_EmptyCString;\n}\n')
for a,c,w,x in (('00c1ed80','CItem','the item root','item'),('00c1edb0','CItemTable','the table interface','table')):
    row(a,'%s::~%s() -- the empty destructor of %s'%(c,c,w),'??1%s@@UAE@XZ'%c,'7 bytes. Only unwind funclets of the %s classes jump to it; the %s destructors expand it.\n// Shape: the body is the inline one of libpk/CItem.h. Home: rule 3, shape (b): a pick-any COMDAT.'%(x,x),O,destroy(c))
row('00c1f540','CSingleItemTable::~CSingleItemTable() -- the empty destructor of the one-entry table','??1CSingleItemTable@@UAE@XZ','7 bytes. Called by the deleting destructor 0x00C35190.\n// Shape: '+GEN+'; only ~CItemTable is left, which stores 0x012B3444. The item destructors expand it for their member.\n'+FL.rstrip()+'\n// Home: a pick-any COMDAT.',O,implicit('CSingleItemTable'))
for ad,n,s in (('00c1edc0','GetMaxRowCount','1'),('00c1edd0','GetMaxColumnCount','2')):
    row(ad,'CItemTable::%s() -- returns -1'%n,'?%s@CItemTable@@UAEJXZ'%n,'4 bytes. Slot %s of all item tables.\n// The name is a guess from the neighbouring slots GetRowCount and GetColumnCount: the body returns -1, no override and no caller was found.'%s,O,'\nlong CItemTable::%s()\n{\n    return -1;\n}\n'%n)
for c,k,ad,gd,tb,s,kt,kn in (('CHashedItem','hash-keyed','00c1fea0','00c1feb0','0x012B3474',['00c1f690','00c1f6a0','00c1f6b0','00c1f6c0'],2,'a name hash'),('CKeyedItem','id-keyed','00c1fef0','00c1fed0','0x012B3498',['00c1f770','00c1f780','00c1f790','00c1f7a0'],1,'a long id')):
    m='m_hash' if kt==2 else 'm_key'
    row(ad,'%s::~%s() -- the empty destructor of the %s item: its table member, then the item root'%(c,c,k),'??1%s@@UAE@XZ'%c,'14 bytes. Called by the deleting destructor 0x%s (slot 8 of table %s).\n// Shape: %s; the member at +8 leaves the table 0x012B3444 of CItemTable, ~CItem leaves 0x012B3420.\n// Flags: /EHsc\n// Home: a pick-any COMDAT.%s'%(gd.upper(),tb,GEN,' ~CNamedItem 0x00C202F0 expands it.' if kt==2 else ''),O,implicit(c))
    row(gd,'%s::`scalar deleting destructor\'(unsigned int flags) -- the destructor, then free the object when bit 0 is set'%c,'??_G%s@@UAEPAXI@Z'%c,'30 bytes. Slot 8 of table %s.\n// Shape: both are written by the compiler; under /EHsc it calls 0x%s, without it the destructor is expanded.\n// Flags: /EHsc'%(tb,ad.upper()),O+V,emit(c))
    row(s[0],'%s::GetKey() const -- the address of the key'%c,'?GetKey@%s@@UBEPBXXZ'%c,'4 bytes. Slot 0 of table %s.\n// Slots 0 and 1 have the same body; read as the const and the plain overload (best guess).'%tb,O,'\nconst void* %s::GetKey() const\n{\n    return &%s;\n}\n'%(c,m))
    row(s[1],'%s::GetKey() -- the address of the key'%c,'?GetKey@%s@@UAEPAXXZ'%c,'4 bytes. Slot 1 of table %s.\n// Slots 0 and 1 have the same body; read as the const and the plain overload (best guess).'%tb,O,'\nvoid* %s::GetKey()\n{\n    return &%s;\n}\n'%(c,m))
    row(s[2],'%s::GetTable() -- the table of the item'%c,'?GetTable@%s@@UAEPAVCItemTable@@XZ'%c,'4 bytes. Slot 5 of table %s.'%tb,O,'\nCItemTable* %s::GetTable()\n{\n    return &m_table;\n}\n'%c)
    row(s[3],'%s::GetKeyType() -- the kind of key: %d, %s'%(c,kt,kn),'?GetKeyType@%s@@UAEKXZ'%c,'6 bytes. Slot 4 of table %s.'%tb,O,'\nunsigned long %s::GetKeyType()\n{\n    return %d;\n}\n'%(c,kt))
for a,c,sl,tb in (('00c1ed90','CItem','8','0x012B3420'),('00c1ede0','CItemTable','11','0x012B3444')):
    row(a,'%s::`scalar deleting destructor\'(unsigned int flags) -- the destructor, then free the object when bit 0 is set'%c,'??_G%s@@UAEPAXI@Z'%c,'31 bytes. Slot %s of table %s.\n// Shape: the compiler writes it with the class table; the empty inline destructor is expanded.'%(sl,tb),O,destroy(c))
row('00c35190','CSingleItemTable::`scalar deleting destructor\'(unsigned int flags) -- the destructor, then free the object when bit 0 is set','??_GCSingleItemTable@@UAEPAXI@Z','30 bytes. Slot 11 of table 0x012B504C.\n// Shape: both are written by the compiler; under /EHsc it calls 0x00C1F540, without it the destructor is expanded.\n// Flags: /EHsc',O+V,emit('CSingleItemTable'))
row('00c35170','CSingleItemTable::CSingleItemTable() -- an empty table','??0CSingleItemTable@@QAE@XZ','16 bytes. Stores class table 0x012B504C and clears the entry at +4.\n// Callers: the item constructors 0x00C1F640, 0x00C1F720 and 0x00C20230 build their member at +8 with it.\n// Flags: /EHsc',O,'\nCSingleItemTable::CSingleItemTable()\n    : m_pEntry(0)\n{\n}\n')
T=lambda ad,head,leaf,note,ret,sig,body: row(ad,'CSingleItemTable::'+head,leaf,note+' of table 0x012B504C.',O,'\n%s CSingleItemTable::%s\n{\n%s}\n'%(ret,sig,body))
T('00c35180','GetType() -- the type code of the one-entry table','?GetType@CSingleItemTable@@UAEKXZ','6 bytes. Slot 0','unsigned long','GetType()','    return 0x10100;\n')
T('00c350f0','Insert(unsigned long row, CTableEntry* entry) -- only row 0 exists (-2 otherwise), an occupied table refuses (-1), else the entry is stored (0)','?Insert@CSingleItemTable@@UAEJKPAUCTableEntry@@@Z','41 bytes, `ret 8`. Slot 3','long','Insert(unsigned long row, CTableEntry* entry)','    if (row > 0)\n        return -2;\n    if (m_pEntry)\n        return -1;\n    m_pEntry = entry;\n    return 0;\n')
T('00c35120','GetColumnCount(unsigned long row) -- 1 when the entry is set, else 0; the row is not read','?GetColumnCount@CSingleItemTable@@UAEKK@Z','13 bytes, `ret 4`. Slot 4','unsigned long','GetColumnCount(unsigned long)','    return m_pEntry != 0;\n')
T('00c35130','GetRowCount() -- 1 when the entry is set, else 0','?GetRowCount@CSingleItemTable@@UAEKXZ','11 bytes. Slot 5','unsigned long','GetRowCount()','    return m_pEntry != 0;\n')
T('00c35140','GetAt(unsigned long row, unsigned long column) -- the entry; row and column are not read','?GetAt@CSingleItemTable@@UAEPAUCTableEntry@@KK@Z','6 bytes, `ret 8`. Slot 6','CTableEntry*','GetAt(unsigned long, unsigned long)','    return m_pEntry;\n')
T('00c35150','GetByIndex(unsigned long index) -- the entry; the index is not read','?GetByIndex@CSingleItemTable@@UAEPAUCTableEntry@@K@Z','6 bytes, `ret 4`. Slot 7','CTableEntry*','GetByIndex(unsigned long)','    return m_pEntry;\n')
T('00c35160','Remove(unsigned long row, unsigned long column) -- clears the entry; row and column are not read','?Remove@CSingleItemTable@@UAEXKK@Z','10 bytes, `ret 8`. Slot 8','void','Remove(unsigned long, unsigned long)','    m_pEntry = 0;\n')
row('00c202f0','CNamedItem::~CNamedItem() -- destroys the name, then the hash-keyed item','??1CNamedItem@@UAE@XZ','74 bytes. Called by the deleting destructor 0x00C202D0 (slot 8 of table 0x012B3600).\n// Shape: '+GEN+'. A written-out body would store the class table 0x012B3600 first; retail does not.\n//   ~CHashedItem 0x00C1FEA0 is expanded; the unwind funclet 0x012129F0 calls it.\n// Flags: /EHsc\n// Home: a pick-any COMDAT.\n// Callee: CString::~CString 0x00C0BA40.','#define FABLE_RETAIL_CSTRING_BUILDERS\n#define FABLE_RETAIL_CNAMEDITEM_CTOR\n'+O,implicit('CNamedItem'))
f='rebuild/src/compiled/01/21/global_Unwind012129f0_012129f0.cpp'; x=open(f).read(); a='CVtable_012b3420_Derived_00c202f0::~CVtable_012b3420_Derived_00c202f0'; assert x.count(a)==1; open(f,'w').write(x.replace(a,'CNamedItem::~CNamedItem'))
for a,x in R.items():
    f=glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a); assert len(f)==1; open(f[0],'w').write(x)
print(len(R),'rows')
# catalog flags
EH=['00c1f540','00c1fea0','00c1fef0','00c1feb0','00c1fed0','00c35170','00c35190']; p='rebuild/build_candidates.ps1'; b=open(p,'rb').read(); C=[]
for a in EH:
    i=b.index(b"Address = '%s'"%a.encode()); j=b.index(b'    }',i); e=b[i:j]; m=re.search(rb"CompilerFlags = '([^']*)'",e); C.append((a,m[1].decode() if m else '-'))
    if m: e2=e.replace(m[0],b"CompilerFlags = '/O2 /Oy /W3 /EHsc'")
    else: k=e.index(b'        PassPattern'); nl=b'\r\n' if b'\r\n' in e else b'\n'; e2=e[:k]+b"        CompilerFlags = '/O2 /Oy /W3 /EHsc'"+nl+e[k:]
    b=b[:i]+e2+b[j:]
open(p,'wb').write(b); import os; open(os.environ['KEEP']+'/ITEM_TABLE_1/CATALOG_EDITS.tsv','w').write('address\tfield\told\tnew\n'+''.join('%s\tCompilerFlags\t%s\t/O2 /Oy /W3 /EHsc\n'%x for x in C)); print(C)
