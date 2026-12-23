"""edit.py : (tree root) the header block and the 51 rows; `edit.py tests` writes their tests"""
import glob,os,re,sys
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__))); from spec import C,R
K='NE3_ITEM_SLOTS_1'; H='rebuild/include/libpk/CItem.h'
def row(a): g=glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a); assert len(g)==1,(a,g); return g[0]
def tp(a): g=glob.glob('rebuild/tests/*/*/*_%s_test.cpp'%a); assert len(g)==1,(a,g); return g[0]
D={c[0]:c for c in C}; at={(c,s):a for a,(c,s) in R.items()}; ad=lambda c,s:'0x'+at[(c,s)].upper()
KEYT={1:('long','m_key','the long key'),2:('unsigned long','m_hash','the name hash')}
def member(c): return KEYT[1] if D[c][4]==1 else KEYT[2]
WHAT={'CSingleRowTable':'one row with any number of entries','CEntryList':'rows with one entry each','CRowTable':'rows with any number of entries'}
SIG={0:('const void*','GetKey','',' const','?GetKey@%s@@UBEPBXXZ'),1:('void*','GetKey','','','?GetKey@%s@@UAEPAXXZ'),2:('const CString&','GetName','','','?GetName@%s@@UAEABVCString@@XZ'),3:('void','Validate','','','?Validate@%s@@UAEXXZ'),
4:('unsigned long','GetKeyType','','','?GetKeyType@%s@@UAEKXZ'),5:('CItemTable*','GetTable','','','?GetTable@%s@@UAEPAVCItemTable@@XZ'),6:('void','Attach','CItemDispatcher* dispatcher','','?Attach@%s@@UAEXPAUCItemDispatcher@@@Z'),7:('void','Detach','CItemDispatcher* dispatcher','','?Detach@%s@@UAEXPAUCItemDispatcher@@@Z')}
LEN={0:4,1:4,2:4,3:12,4:6,5:4}
def leaf(c,s): return SIG[s][4]%c
def header():
    t=open(H).read()
    def r(a,b):
        nonlocal t
        assert t.count(a)==1,(a[:70],t.count(a)); t=t.replace(a,b)
    r('#define FABLE_LIBPK_CITEM_H\n','''#define FABLE_LIBPK_CITEM_H
#ifdef FABLE_RETAIL_CITEM_ITEM_CLASSES              // kit NE3_ITEM_SLOTS_1: the nine item classes over the other three tables; needs the tables and CString
#ifndef FABLE_RETAIL_CITEM_TABLES
#define FABLE_RETAIL_CITEM_TABLES
#endif
#ifndef FABLE_RETAIL_CITEM_TABLE_CLASSES
#define FABLE_RETAIL_CITEM_TABLE_CLASSES
#endif
#ifndef FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_BUILDERS
#endif
#include "engine/CString.h"
#endif
''')
    for a,b in (('CVtable_012b34bc','CVtable_012b3504'),('CPointerBase_00c1fcc0','CPointerBase_00c1fe00'),('CIntelligentPointer_00c1fcc0','CIntelligentPointer_00c1fe00')):
        i=t.index('struct %s : public'%a); j=t.index('struct %s : public'%b); j=t.index('};\n',j)+3
        t=t[:i]+'#ifndef FABLE_RETAIL_CITEM_ITEM_CLASSES             // the spellings of before kit NE3_ITEM_SLOTS_1: no row uses them; they go when the constructors move here\n'+t[i:j]+'#endif\n'+t[j:]
    n='''
#ifdef FABLE_RETAIL_CITEM_ITEM_CLASSES
// The nine item classes over the other three tables. Descriptive: the kind of key (long id, name hash, name) and the table class of the item. A named item
// derives from the hashed one with the same table, so it keeps slots 0, 1, 5, 6 and 7. Slot 8, the deleting destructor, is not named here yet.
'''
    for c,tb,b,m,k,old in C:
        q=lambda s:ad(c,s)
        n+='struct %s : public %s {%s// vtable 0x%08X, %s bytes; key kind %d\n'%(c,b,' '*max(1,52-len('struct %s : public %s {'%(c,b))),tb,'0x18' if k<3 else '0x1c',k)
        for s in ((1,0,3,4,5,6,7) if k<3 else (2,3,4)):
            T,N,A,Q,_=SIG[s]; l='    virtual %s %s(%s)%s;'%(T,N,A,Q); n+=l+' '*max(1,60-len(l))+'// slot %d: %s\n'%(s,q(s))
        if k<3:
            ty,nm,_=member(c); l='    %s %s;'%(ty,nm); n+=l+' '*(60-len(l))+'// +0x04\n'; l='    %s m_table;'%m; n+=l+' '*(60-len(l))+'// +0x08: %s\n'%WHAT[m]
        else: l='    CString m_name;'; n+=l+' '*(60-len(l))+'// +0x18\n'
        n+='};\n\n'
    i=t.rindex('#endif\n#endif'); t=t[:i].rstrip('\n')+'\n'+n+'#endif\n'+t[i:]; open(H,'w').write(t)
def text(a):
    c,s=R[a]; _,tb,b,m,k,old=D[c]; T,N,A,Q,_=SIG[s]; ty,nm,kw=member(c) if k<3 else (None,None,None)
    L=LEN.get(s) or (15 if k==1 else 19); fn='%s::%s(%s)%s'%(c,N,A,Q); inh=[x[0] for x in C if x[2]==c]
    does={0:'the address of the key, '+str(kw),1:'the address of the key, '+str(kw),2:'the name the item keeps',3:"let the item's table check itself",4:'the kind of key: %d, %s'%(k,{1:'a long id',2:'a name hash',3:'a name'}[k]),5:'the table of the item',
     6:"add the item to the dispatcher's "+('own list of long ids' if k==1 else 'name-hash index'),7:"take the item out of the dispatcher's "+('own list of long ids' if k==1 else 'name-hash index')}[s]
    t='// %s -- %s\n// Leaf: %s\n// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, %d bytes. Slot %d of vtable 0x%08X'%(fn,does,leaf(c,s),a.upper(),L,s,tb)
    t+=(', which %s (0x%08X) inherits.\n'%(inh[0],D[inh[0]][1]) if k==2 and s in(0,1,5,6,7) else ', its only reference.\n')
    if s in(0,1): t+='// Slots 0 and 1 have the same body; read as the const and the plain overload (best guess, as in CHashedItem).\n'
    if s==3: t+='// Callees: GetTable (slot 5), then CItemTable::Validate 0x00C348F0 (slot 9 of the table), a tail call.\n'
    if s in(6,7): t+='// Callee: PKCTRList<CItem>::%s (slot %d) of %s, a tail call.\n'%((('Add',9) if s==6 else ('Remove',8))+('the dispatcher itself' if k==1 else 'the index at +0x10',))
    t+='// Name: descriptive (libpk has no PDB or RTTI; not in the name lists of Ego_r, FableWin and Ego_d).\n#define FABLE_RETAIL_CITEM_ITEM_CLASSES\n#include "libpk/CItem.h"\n\n'
    call='dispatcher->'+('' if k==1 else 'm_names.')
    body={0:'return &%s;'%nm,1:'return &%s;'%nm,2:'return m_name;',3:'GetTable()->Validate();',4:'return %d;'%k,5:'return &m_table;',6:call+'Add(this);',7:call+'Remove(this);'}[s]
    return t+'%s %s\n{\n    %s\n}\n'%(T,fn,body)
V=lambda n,skip:' '.join('virtual void S%d() { ++g_others; }'%i if i not in skip else skip[i] for i in range(n))
def test(a,pat):
    c,s=R[a]; k=D[c][4]; N=SIG[s][1]; inc='#include "../%s"      // the row\'s own code\n#include <cstdio>\n#define CHECK(x) if (!(x)) { std::printf("%s FAIL: %%s\\n", #x); return 1; }\n'%(row(a)[len('rebuild/'):],a)
    top='// Behaviour test for %s::%s (0x%s); runs the row\'s own code: '%(c,N,a.upper())
    if s in(0,1,2,5):
        i={0:1,1:1,2:6,5:2}[s]; e='&item->%s::%s()'%(c,N) if s==2 else 'item->%s::%s()'%(c,N)
        return top+'the address of what the item keeps at +0x%02X; nothing is written.\n'%(4*i)+inc+'''int main()
{
    static long m[8]; for (int i = 0; i < 8; ++i) m[i] = 0x1111 * (i + 1);
    %s%s* item = reinterpret_cast<%s*>(m);
    CHECK(static_cast<const void*>(%s) == &m[%d]);
    for (int i = 0; i < 8; ++i) CHECK(m[i] == 0x1111 * (i + 1));
    std::printf("%s\\n");
    return 0;
}
'''%('const ' if s==0 else '',c,c,e,i,pat)
    if s==4: return top+'the answer does not depend on the item.\n'+inc+'''int main()
{
    static long m[8]; CHECK(reinterpret_cast<%s*>(m)->%s::GetKeyType() == %d);
    for (int i = 0; i < 8; ++i) m[i] = -1;
    CHECK(reinterpret_cast<%s*>(m)->%s::GetKeyType() == %d);
    std::printf("%s\\n");
    return 0;
}
'''%(c,c,k,c,c,k,pat)
    if s==3: return top+'slot 5 of the item is asked for the table, slot 9 of that table is called once, and no other slot.\n'+inc+'''static int g_others, g_asked, g_validated; static void* g_item; static void* g_table;
struct STable { %s };
struct SItem { STable* table; %s };
int main()
{
    STable table; SItem item; item.table = &table;
    reinterpret_cast<%s*>(&item)->%s::Validate();
    CHECK(g_asked == 1 && g_item == &item && g_validated == 1 && g_table == &table && g_others == 0);
    std::printf("%s\\n");
    return 0;
}
'''%(V(12,{9:'virtual void S9() { ++g_validated; g_table = this; }'}),V(9,{5:'virtual STable* S5() { ++g_asked; g_item = this; return table; }'}),c,c,pat)
    sl,wd=(9,'added to') if s==6 else (8,'taken out of'); li=0 if k==1 else 1
    return top+"the item is %s the dispatcher's %s and nothing else is called.\n"%(wd,'own list' if k==1 else 'index at +0x10')+inc+'''static int g_others, g_calls; static void* g_list; static void* g_item;
struct SList { %s long rest[3]; };
int main()
{
    static SList lists[2]; static long item[8]; CHECK(sizeof(SList) == 0x10);
    reinterpret_cast<%s*>(item)->%s::%s(reinterpret_cast<CItemDispatcher*>(lists));
    CHECK(g_calls == 1 && g_list == &lists[%d] && g_item == item && g_others == 0);
    std::printf("%s\\n");
    return 0;
}
'''%(V(16,{sl:'virtual void S%d(void* item) { ++g_calls; g_list = this; g_item = item; }'%sl}),c,c,N,li,pat)
if __name__=='__main__':
    if sys.argv[1:]==['tests']:
        ps=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); pat={}
        for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}",ps,re.S):
            kv=dict(re.findall(r"(\w+) = '([^']*)'",blk)); pat[kv.get('Address','').lower()]=kv.get('PassPattern')
        for a in R: open(tp(a),'w').write(test(a,pat[a]))
    else:
        header()
        for a in R: open(row(a),'w').write(text(a))
