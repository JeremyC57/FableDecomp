#!/usr/bin/env python3
"""edit.py : (tree root, after NE3_CONTAINERS_1) the source edits of NE3_ITEM_LISTS_1"""
import glob,os,re,subprocess,sys
H=os.path.dirname(os.path.abspath(__file__))
def row(a): g=glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a); assert len(g)==1,(a,g); return g[0]
def inc(a): return '#include "../%s"\n'%row(a)[len('rebuild/'):]
def rd(a): return open(row(a),newline='').read().replace('\r\n','\n')
def wr(a,t): open(row(a),'w',newline='').write(t)
def one(t,x,y,n=1): assert t.count(x)==n,(t.count(x),x[:90]); return t.replace(x,y)
K='kit NE3_ITEM_LISTS_1, 2026-12-23'
KT='PKCTRKeyedList<CItem, unsigned long, &CItem::GetKey>'; HT='PKCTRKeyedList<CItem, unsigned long, &CItem::GetHash>'
KM='?$PKCTRKeyedList@UCItem@@K$1??_9@$BA@AE@@'; HM='?$PKCTRKeyedList@UCItem@@K$1??_9@$B3AE@@'
CI='#include "libpk/CItemList.h"\n\n'
def head(a,line,leaf,size,ident,was,flags='',extra=''):
    return '// %s\n// Leaf: %s\n%s// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, %d bytes.\n// Identity: descriptive, libpk has no PDB or RTTI. %s\n// Naming (%s): %s\n%s'%(line,leaf,flags and '// Flags: %s\n'%flags,a.upper(),size,ident,K,was,extra)
TP='template <class T, class V, const V& (T::*Getter)() const>\n'
CMP={'IsEqual':(0,'(const void* a, const void* b) const','''    V x = (static_cast<const T*>(a)->*Getter)();
    V y = (static_cast<const T*>(b)->*Getter)();
    return x == y;
''','whether two items have the same %s'),
'IsLess':(1,'(const void* a, const void* b) const','''    V x = (static_cast<const T*>(a)->*Getter)();
    V y = (static_cast<const T*>(b)->*Getter)();
    return x < y;
''','whether the first item\'s %s is below the second\'s (unsigned)'),
'IsKeyEqual':(2,'(const void* key, const void* item) const','    return *static_cast<const V*>(key) == (static_cast<const T*>(item)->*Getter)();\n','whether the item has the %s given as the key'),
'IsKeyLess':(3,'(const void* key, const void* item) const','    return *static_cast<const V*>(key) < (static_cast<const T*>(item)->*Getter)();\n','whether the key is below the item\'s %s (unsigned)')}
SZ={'IsEqual':43,'IsLess':27,'IsKeyEqual':28,'IsKeyLess':25}
LISTS=[(HT,HM,'hash','0x012B1B78 (CItemList)','0x012B1D98','1',dict(IsEqual='00c09d20',IsLess='00c09d50',IsKeyEqual='00c09d70',IsKeyLess='00c09d90',TransferAllFrom='00c09c90',FindByKey='00c09d00')),
       (KT,KM,'key','0x012B1C40 (CItemKeyList)','0x012B1D50','0',dict(IsEqual='00c0a010',IsLess='00c0a040',IsKeyEqual='00c0a060',IsKeyLess='00c0a080',TransferAllFrom='00c09f80',FindByKey='00c09ff0'))]
def size(a):
    m=re.search(r'^%s\t(\d+)'%a,ORA,re.M); return int(m[1])
def lists():
    for C,M,what,t1,t2,gs,A in LISTS:
        for n,(s,arg,body,say) in CMP.items():
            a=A[n]; leaf='?%s@%sUBEHPBX0@Z'%(n,M)
            wr(a,head(a,'%s::%s -- %s'%(C,n,say%what),leaf,LEN[a],'Slot %d of the tables %s and %s, the keyed list between it and PKCTRList<CItem>. Class and slot map: libpk/PKCTRKeyedList.h; the item is CItem (libpk/CItem.h).'%(s,t1,t2),
              'the item type was CListItem and the parameters were the item\'s and the key\'s own; the container calls these slots with untyped words, so they take the header\'s const void*.',
              extra='// Shape: the getter is the item\'s virtual slot %s, reached through the compiler\'s vcall thunk.\n'%gs)
              +CI+TP+'int PKCTRKeyedList<T, V, Getter>::%s%s\n{\n%s}\n\ntemplate int %s::%s%s;\n'%(n,arg,body,C,n,arg))
        a=A['TransferAllFrom']
        wr(a,head(a,C+'::TransferAllFrom -- reserves room for both counts, then takes every item out of the source and adds it here','?TransferAllFrom@%sUAEXPAV?$PKCTRList@UCItem@@@@@Z'%M,LEN[a],
          'Slot 16 of the tables %s and %s, the keyed list between it and PKCTRList<CItem>. The body is that of 0x00C2DEB0, the same slot of the keyed list over CSegment.'%(t1,t2),
          'the class was CItemCollectionOwner_%s, a model of this row alone.'%a)+CI+TP+'''void PKCTRKeyedList<T, V, Getter>::TransferAllFrom(PKCTRList<T>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (T* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}

template void %s::TransferAllFrom(PKCTRList<CItem>* source);
'''%C)
        a=A['FindByKey']
        wr(a,head(a,C+'::FindByKey -- asks the container (+4, its slot 8) for the item with this '+what,'?FindByKey@%sUAEPAUCItem@@ABK@Z'%M,LEN[a],
          'Slot 17 of the tables %s and %s, the keyed list between it and PKCTRList<CItem>. The body is that of 0x00C2DF20, the same slot of the keyed list over CSegment.'%(t1,t2),
          'the self was ?ForwardToMemberVirtual_%s@T@@QAEXH@Z, a generated link-only stand-in.'%a)+CI+TP+'''T* PKCTRKeyedList<T, V, Getter>::FindByKey(const V& key)
{
    return static_cast<T*>(m_pImpl->FindByKey(this, &key));
}

template CItem* %s::FindByKey(const unsigned long& key);
'''%C)
def thin(a,p,line,leaf,ident,was): wr(a,head(a,line,leaf,LEN[a],ident,was,'/EHsc','// Option S thin row: the unit of 0x%s emits this function.\n'%p.upper())+inc(p))
def units():
    for cls,p,C,M,what,t1,t2,d,g,md,mg,oc,od,og in(
      ('CItemList','00c0a610',HT,HM,'hash','0x012B1B78','0x012B1D98','00c09b70','00c09dc0','00c098c0','00c0a4f0','the class, its base and its container were models of this row.','the self was ??1CItemList@@QAE@XZ, a destructor that is not virtual, on a model of this row.','the self was ?VecDel@T@@QAEPAXI@Z, a shared stand-in.'),
      ('CItemKeyList','00c0a5c0',KT,KM,'key','0x012B1C40','0x012B1D50','00c09f30','00c0a450','00c09b60','00c0a4b0','the class was CVtable_012b1c40, on a model of this row, and the argument a pointer.','the self was ??1CVtable_012b1c40@@QAE@XZ, a destructor that is not virtual, on a model of this row.','the self was a deleting destructor of CLandscapeBackgroundPatch, a class of the landscape engine.')):
        wr(p,head(p,'%s::%s(long mode) -- the list by the item\'s %s over a container of its own: hands the base the address of the container at +8, then builds it with the mode'%(cls,cls,what),'??0%s@@QAE@J@Z'%cls,LEN[p],
          'Stores the table %s. The class is in libpk/CItem.h; the dispatcher\'s constructor 0x00C0A6D0 has the same code inline.'%t1,oc,'/EHsc',
          '// The unit also emits the destructor 0x%s, the deleting destructor 0x%s and, of the keyed list below it (table %s), the destructor 0x%s and the deleting destructor 0x%s: they are Option S thin rows of it.\n'%(d.upper(),g.upper(),t2,md.upper(),mg.upper()))
          +CI+'''namespace {
// Fidelity: scaffolding, not retail: makes this object emit the class's table and its inline functions out of line. File-local; never called.
void Emit%s()
{
    %s list(1);
}
}
'''%(cls,cls))
        thin(d,p,'%s::~%s() -- destroys the container at +8; the store of the root table 0x012B1AB0 is what is left of the base destructors'%(cls,cls),'??1%s@@UAE@XZ'%cls,'Called by the deleting destructor 0x%s in slot 4 of the table %s and by the unwind funclets of the functions that build the list.'%(g.upper(),t1),od)
        thin(g,p,"%s::`scalar deleting destructor'(unsigned int) -- runs the destructor 0x%s and frees the object when bit 0 of the flags is set"%(cls,d.upper()),'??_G%s@@UAEPAXI@Z'%cls,'Slot 4 of the table %s.'%t1,og)
        thin(md,p,C+'::~PKCTRKeyedList() -- nothing to release: the store of the root table 0x012B1AB0 is all that is left','??1%sUAE@XZ'%M,'Called by the deleting destructor 0x%s in slot 4 of the table %s and by the unwind funclets of the functions that build the list.'%(mg.upper(),t2),'the self was ??1T@@QAE@XZ, a shared stand-in.')
        thin(mg,p,C+"::`scalar deleting destructor'(unsigned int) -- runs the destructor 0x%s and frees the object when bit 0 of the flags is set"%md.upper(),'??_G%sUAEPAXI@Z'%M,'Slot 4 of the table %s, the only slot in which it differs from the table %s.'%(t2,t1),'the self was ?ScalarDeletingDestructor_%s@T@@QAEPAXI@Z, a generated link-only stand-in.'%mg)
def dispatcher():
    a='00c0a6d0'; wr(a,head(a,'CItemDispatcher::CItemDispatcher() -- builds the two item lists','??0CItemDispatcher@@QAE@XZ',LEN[a],
      'Stores the tables 0x012B1C40 (at +0) and 0x012B1B78 (at +0x10) and no table of its own: the lists are members. The class is the one CItem::Attach and Detach take, and its destructor 0x00C10320 hands them its own address.',
      'the class was CCombatAbilityStrafeDef_00c0a6d0 here, and CSteeringList, CNavButton_00c0edf0 and others in the callers.','/EHsc')+CI+'CItemDispatcher::CItemDispatcher()\n    : m_items(1)\n    , m_names(1)\n{\n}\n')
    a='00c10320'; wr(a,head(a,'CItemDispatcher::~CItemDispatcher() -- detaches and deletes every item of the second list, then of the first, then the two lists','??1CItemDispatcher@@QAE@XZ',LEN[a],
      'Restores the tables 0x012B1B78 (+0x10) and 0x012B1C40 (+0) in the member destructors and stores no table at entry: the class has none. It hands its own address to slot 7 of the item, Detach(CItemDispatcher*), and then calls the deleting destructor in slot 8: `delete item`.',
      'the class was CNavButton_00c10320, a novtable class derived from the first list, and four more names in the callers.','/EHsc')+CI+'''CItemDispatcher::~CItemDispatcher()
{
    CItem* item;
    for (item = m_names.GetFirst(); item; item = m_names.GetFirst()) {
        item->Detach(this);
        delete item;
    }
    for (item = m_items.GetFirst(); item; item = m_items.GetFirst()) {
        item->Detach(this);
        delete item;
    }
}
''')
    IC='#define FABLE_RETAIL_PKCTRLIST_INLINE_CALLS      // the calls on the local list are inline in retail\n#include "libpk/CItemList.h"\n#include "engine/CItemVisitor.h"\n\n'
    a='00c10400'; wr(a,head(a,'CItemDispatcher::RunAllItems() -- collects the items of the second list into a local list, then takes them out one by one and runs an action on each','?RunAllItems@CItemDispatcher@@QAEXXZ',LEN[a],
      'The dispatcher\'s list at +0x10 (table 0x012B1B78), a local list of the same class and the visitor of table 0x012B2624 over 0x012B260C. The manifest\'s "Combat_InitializeStrafeDef" is propagated. No code reference.',
      'the item, the list, its container, the dispatcher and the action were models of this row; the item was CListItem.','/EHsc','// Shape: the action whose address is taken inside the loop gives the `and esp,-8` frame.\n')+IC+'''void CItemDispatcher::RunAllItems()
{
    CItemList list(1);
    CCollectAllItems visitor(&list);
    m_names.ForEach(&visitor);
    CItem* item = list.GetFirst();
    while (item) {
        list.Remove(item);
        CItemAction action(this, item);
        action.Run();
        item = list.GetFirst();
    }
}
''')
    a='00c104f0'; L='''        list.GetCount();
        CItem* item = list.GetFirst();
        while (item) {
            list.Remove(item);
            item->Detach(this);
            delete item;
            item = list.GetFirst();
        }
'''
    wr(a,head(a,'CItemDispatcher::ReleaseBank(CStreamSoundBank* bank) -- takes the bank\'s entries out of the items and deletes the items this leaves empty','?ReleaseBank@CItemDispatcher@@QAEXPAVCStreamSoundBank@@@Z',LEN[a],
      'Its only caller 0x00C08940 hands the same pointer to CSoundEventManager::ReleaseBank 0x00C12140. The two visitors (tables 0x012B2614 and 0x012B261C) call CItem::ReleaseBank 0x00C1EC70 and collect the items whose table is empty then; slot 7 of an item is Detach(CItemDispatcher*), slot 8 the deleting destructor.',
      'the self was ?Handle@CMemberHandler_00c08940@@QAEXPAUCEvent_00c08940@@@Z; the item, the lists, the visitors and the handler were models of this row.','/EHsc',
      '// Shape: both passes walk the list at +0x10; the second collects into a list by key. The results of the two GetCount calls are not used.\n')+IC+'''void CItemDispatcher::ReleaseBank(CStreamSoundBank* bank)
{
    {
        CItemList list(1);
        CCollectFreeMatchesA visitor(&list, bank);
        m_names.ForEach(&visitor);
'''+L+'''    }
    {
        CItemKeyList list(1);
        CCollectFreeMatchesB visitor(&list, bank);
        m_names.ForEach(&visitor);
'''+L+'    }\n}\n')
    a='00c1ee00'; wr(a,head(a,'CItemAction::CItemAction(CItemDispatcher* dispatcher, CItem* item) -- keeps the two pointers','??0CItemAction@@QAE@PAUCItemDispatcher@@PAUCItem@@@Z',LEN[a],
      'Its only caller, CItemDispatcher::RunAllItems 0x00C10400, builds the object with itself and the item and calls CItemAction::Run 0x00C1F480 on it.','the self was ?StoreMembersReturnThis_00c1ee00@T@@QAEPAU1@HH@Z, a generated link-only stand-in.')+CI+'''CItemAction::CItemAction(CItemDispatcher* dispatcher, CItem* item)
    : m_pDispatcher(dispatcher)
    , m_pItem(item)
{
}
''')
def item():
    a='00c1ec70'; wr(a,head(a,'CItem::ReleaseBank(CStreamSoundBank* bank) -- takes the bank\'s entries out of the item\'s table and answers how many there were','?ReleaseBank@CItem@@QAEJPAVCStreamSoundBank@@@Z',LEN[a],
      'Slot 5 of the item (GetTable) is fetched for every call; slots 10 and 8 of the table are Find and Remove (libpk/CItem.h). The callers are the visitors 0x00C10150 and 0x00C10190 of CItemDispatcher::ReleaseBank 0x00C104F0, which hand on its bank.',
      'the self was ?MatchesKey@CListItem@@QAEJJ@Z; the item was CListItem and its table CClaimSource.')+CI+'''long CItem::ReleaseBank(CStreamSoundBank* bank)
{
    long count = 0;
    unsigned long row, column;
    while (GetTable()->Find((long)bank, &row, &column)) {
        GetTable()->Remove(row, column);
        ++count;
    }
    return count;
}
''')
    a='00c1ecf0'; wr(a,head(a,'CItem::Contains(CTableEntry* entry) -- 1 when the item\'s table holds the entry, else 0','?Contains@CItem@@QAEJPAUCTableEntry@@@Z',LEN[a],
      'Slot 5 of the item (GetTable) is fetched for every call; slots 5, 4 and 6 of the table are GetRowCount, GetColumnCount and GetAt (libpk/CItem.h). No code reference.',
      'the self was ?ContainsValue@CListItem@@QAEJJ@Z; the item was CListItem and its table CClaimSource.')+CI+'''long CItem::Contains(CTableEntry* entry)
{
    for (unsigned long row = 0; row < GetTable()->GetRowCount(); ++row)
        for (unsigned long column = 0; column < GetTable()->GetColumnCount(row); ++column)
            if (entry == GetTable()->GetAt(row, column))
                return 1;
    return 0;
}
''')
    for x,a,l in(('A','00c10150','0x012B2614'),('B','00c10190','0x012B261C')):
        wr(a,head(a,'CCollectFreeMatches%s::Visit(CItem* item) -- takes the bank\'s entries out of the item and, when that leaves its table empty, puts the item on the list to delete'%x,'?Visit@CCollectFreeMatches%s@@UAEXPAUCItem@@@Z'%x,LEN[a],
          'Slot 0 of the table %s; CItemDispatcher::ReleaseBank 0x00C104F0 builds the visitor on its stack.'%l,'the item type was CListItem.')+'#include "libpk/CItemList.h"\n#include "engine/CItemVisitor.h"\n\n'+'''void CCollectFreeMatches%s::Visit(CItem* item)
{
    if (item->ReleaseBank(m_pBank)) {
        if (item->GetTable()->GetRowCount() == 0)
            m_pList->Add(item);
    }
}
'''%x)
    a='00c10720'; t=rd(a).replace('CListItem','CItem'); i=t.index('struct CItem;\n'); j=t.index('#include "engine/CItemVisitor.h"'); t=t[:i]+'// Naming (%s): the item type was CListItem.\n#include "libpk/CItemList.h"\n'%K+t[j:]; wr(a,t)
    for a in('00c10790','00c107c0'):
        t=rd(a); t=one(t,'// Shape: the visitor base takes the item as CListItem*, the landed spelling; the items of these lists are CItem.\n','// Naming (%s): the item type was CListItem, a second model of CItem.\n'%K); t=one(t,'reinterpret_cast<CItem*>(item)->Validate();','item->Validate();').replace('Visit(CListItem* item)','Visit(CItem* item)').replace('@@UAEXPAUCListItem@@@Z','@@UAEXPAUCItem@@@Z'); assert t.count('CListItem')==1,a; wr(a,t)
    a='00c102b0'; t=rd(a); t=one(t,'#define FABLE_RETAIL_CITEMDISPATCHER_VALIDATEALLITEMS\n#include "libpk/CItem.h"\n','#include "libpk/CItemList.h"       // CItemDispatcher and its two lists\n'); t=one(t,'\n    ForEach(&keyed);','\n    m_items.ForEach(&keyed);'); wr(a,t)
    for a in('00c10730','00c10760','00c10820','00c10840'):
        t=rd(a); n=t.replace('CMemberHandler_00c08940::Handle 0x00C104F0','CItemDispatcher::ReleaseBank 0x00C104F0').replace('calls the implicit destructor','calls the destructor')
        n=re.sub(r'// Destructor: implicit, as in the unit of 0x00C104F0[^\n]*\n','// Destructor: written out in the class (%s; implicit before, with the same bytes). 0x00C104F0 builds the visitor and emits the same pick-any copy.\n'%K,n); assert n!=t,a; wr(a,n)
KEYS='00c1f690 00c1f6a0 00c1f770 00c1f780 00c1f830 00c1f840 00c1f8f0 00c1f900 00c1f9b0 00c1f9c0 00c1fa70 00c1fa80 00c1fb50 00c1fb60 00c1fc30 00c1fc40'.split()
def keys():
    for a in KEYS:
        t=rd(a); m=re.search(r'^// Leaf: \?GetKey@(\w+)@@U([AB])E(PAX|PBX)XZ$',t,re.M); c=m[1]; n='GetKey' if m[2]=='B' else 'GetHash'; f=re.search(r'return &(\w+);',t)[1]
        t=t.replace(m[0],'// Leaf: ?%s@%s@@UBEABKXZ'%(n,c))
        i=t.index('\n'); t='// %s::%s() const -- the item\'s %s, its field at +4'%(c,n,'key' if n=='GetKey' else 'hash for the list by hash')+t[i:]
        o=re.search(r'// Slots 0 and 1 have the same body; read as [^\n]*\n',t)[0]; t=one(t,o,'// Slots 0 and 1 have the same body. The dispatcher\'s two lists take one each as their getter (tables 0x012B1C40 and 0x012B1B78), so they are two functions, GetKey and GetHash (libpk/CItem.h).\n// Naming (%s): the self was %s, read as one of two overloads of GetKey.\n'%(K,m[0][len('// Leaf: '):]))
        i=re.search(r'^(const )?void\* \w+::GetKey\(\)',t,re.M).start(); lng='long m_key' in HDR[c] ; r='reinterpret_cast<const unsigned long&>(%s)'%f if lng else f
        t=t[:i]+'const unsigned long& %s::%s() const\n{\n    return %s;\n}\n'%(c,n,r); wr(a,t)
def tokens():
    for a in '00c098b0 00c09bc0 00c09bd0 00c09be0 00c09c00 00c09c20 00c09c40 00c09c50 00c09c60 00c09c70 00c09c80 00c09de0 00c09e00 00c0a0a0 00c0a0f0 00c0a120 00c0a140'.split():
        t=rd(a); t=t.replace('PAUCListItem@@@Z) 0x','PAUCItem@@@Z) 0x'); n=t.replace('CListItem','CItem').replace('0x012B1C40,','0x012B1C40 (CItemKeyList),').replace('CListItem','CItem'); assert n!=t,a
        n=n.replace('constructor 00c0a6d0','CItemDispatcher\'s constructor 00c0a6d0'); i=n.index('\n#'); n=n[:i]+'\n// Naming (%s): the item type was CListItem, a second model of CItem (libpk/CItem.h).'%K+n[i:]; wr(a,n)
    a='01210cc0'; wr(a,rd(a).replace('UCListItem@@','UCItem@@'))
def callers():
    a='00c08940'; t=re.sub(r'CMemberHandler\w*::\w+','CItemDispatcher::ReleaseBank',rd(a)); i=t.index('struct CMemberHandler_00c08940 {'); j=t.index('};\n',i)+3; t=t[:i]+t[j:]
    t=one(t,'    CMemberHandler_00c08940 m_handler;     // +0x3c','    CItemDispatcher m_items;               // +0x3c\n    unsigned char _pad5c[8];'); t=one(t,'    m_handler.Handle(event);','    m_items.ReleaseBank((CStreamSoundBank*)event);     // 0x00C104F0')
    t=one(t,'#include "libpk/CSoundEventManager.h"\n','#include "libpk/CSoundEventManager.h"\n#include "libpk/CItemList.h"      // CItemDispatcher, the member at +0x3c (%s; was CMemberHandler_00c08940)\n'%K); assert 'CMemberHandler' not in t.replace('was CMemberHandler',''); wr(a,t)
    a='00c094a0'; t=rd(a); i=t.index('struct CSteeringList {'); j=t.index('};\n',i)+3; t=t[:i]+'#include "libpk/CItemList.h"      // CItemDispatcher, the member at +0x3c (%s; was CSteeringList)\n'%K+t[j:]; t=one(t,'    CSteeringList       List;           // +0x3c','    CItemDispatcher     List;           // +0x3c'); wr(a,t)
    a='00c09380'; t=rd(a); L=t.split('\n'); k=[i for i,l in enumerate(L) if l.startswith('struct CPart3c_00c09380 {')]; assert len(k)==1; L[k[0]]='#include "libpk/CItemList.h"      // CItemDispatcher, the member at +0x3c, destructor 0x00C10320 (%s; was CPart3c_00c09380)'%K; t='\n'.join(L).replace('CPart3c_00c09380 ','CItemDispatcher ',1) if False else '\n'.join(L)
    i=t.index('was CPart3c_00c09380)')+21; t=t[:i]+t[i:].replace('CPart3c_00c09380','CItemDispatcher'); wr(a,t)
    for a in('00c0ece0','00c0edf0'):
        t=rd(a); s='CNavButton_'+a; i=t.index('struct %s {'%s); j=t.index('};\n',i)+3; t=t[:i]+t[j:]; t=t.replace(s+' m_button;          // +0xc','CItemDispatcher m_items;             // +0xc'); assert s not in t,a; t=t.replace('m_button()','m_items()').replace('call CNavButton::CNavButton','call 0x00C0A6D0')
        I='#include "libpk/CItemList.h"      // CItemDispatcher, the member at +0xc (%s; was %s)\n'%(K,s)
        k=t.index('struct CRootA_'); t=t[:k]+I+t[k:]; wr(a,t)
def outside():   # rows that answer the two slots of CItem themselves: the names and types of the new slots
    a='00c200d0'; wr(a,one(rd(a),'virtual void* GetKey(); virtual const void* GetKey() const;','virtual const unsigned long& GetKey() const; virtual const unsigned long& GetHash() const;'))
    R=' { return *reinterpret_cast<const unsigned long*>(this); }'
    for a in('00c202f0','00c1ed80','00c1fef0','00c1ed90','00c1fea0','00c1feb0','00c1fed0','012129f0'):
        p=glob.glob('rebuild/tests/*/*/*_%s_test.cpp'%a)[0]; t=open(p,newline='').read().replace('\r\n','\n')
        t=one(t,'virtual void* GetKey() { return 0; } virtual const void* GetKey() const { return 0; }','virtual const unsigned long& GetKey() const'+R+' virtual const unsigned long& GetHash() const'+R)
        t=re.sub(r'const void\* (C\w+)::GetKey\(\) const \{ return 0; \}',lambda m:'const unsigned long& %s::GetKey() const'%m[1]+R,t)
        t=re.sub(r'void\* (C\w+)::GetKey\(\) \{ return 0; \}',lambda m:'const unsigned long& %s::GetHash() const'%m[1]+R,t); assert 'GetKey() { return 0' not in t,a
        open(p,'w',newline='').write(t)
if __name__=='__main__':
    subprocess.run([sys.executable,H+'/headers.py','.'],check=True)
    LEN={l.split('\t')[0]:int(l.split('\t')[1]) for l in open(H+'/len.tsv')}
    h=open('rebuild/include/libpk/CItem.h').read().replace('\r\n','\n'); HDR={m[1]:m[0] for m in re.finditer(r'struct (\w+) : public C\w+ \{.*?\n\};',h,re.S) if 'GetHash() const' in m[0]}
    lists(); units(); dispatcher(); item(); keys(); tokens(); callers(); outside()
    if os.path.exists(H+'/tests.py'): subprocess.run([sys.executable,H+'/tests.py'],check=True)
