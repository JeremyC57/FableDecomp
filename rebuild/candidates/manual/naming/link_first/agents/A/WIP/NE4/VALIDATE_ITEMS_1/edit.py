import glob
def row(a): g=glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a); assert len(g)==1,(a,g); return g[0]
def edit(p,*L):
    t=open(p).read()
    for a,b in L: assert t.count(a)==1,(p,a[:60],t.count(a)); t=t.replace(a,b)
    open(p,'w').write(t)
H='rebuild/include/engine/CItemVisitor.h'
edit(H,('// CItemVisitor and the three visitors built on it (GEN5, 2026-12-22, kit GEN_HAND_2).\n','// CItemVisitor and the five visitors built on it (GEN5, 2026-12-22, kit GEN_HAND_2; the two that validate: kit NE3_VALIDATE_ITEMS_1).\n'),
('//   vtable 0x012B2624  CCollectAllItems       slot 0 0x00C10720; built by 0x00C10400\n','''//   vtable 0x012B2624  CCollectAllItems       slot 0 0x00C10720; built by 0x00C10400
//   vtable 0x012B262C  CValidateKeyedItems    slot 0 0x00C10790; built by 0x00C102B0
//   vtable 0x012B2634  CValidateHashedItems   slot 0 0x00C107C0; built by 0x00C102B0
'''),
("// Destructors: the base's is inline and empty, the visitors' are implicit. Their out-of-line copies 0x00C10730, 0x00C10760 and 0x00C10770 store only the\n// base vtable, and the two functions above emit the same pick-any copies.\n",
"""// Destructors: the base's is inline and empty; those of CCollectFreeMatchesA and B are implicit, the other three are written out. The out-of-line
// copies 0x00C10730, 0x00C10760, 0x00C10770, 0x00C107A0 and 0x00C107D0 store only the base vtable, and the functions above emit the same pick-any copies.
"""),
('    virtual void Visit(CListItem* item);        // slot 0: 0x00C10720\n','''    virtual void Visit(CListItem* item);        // slot 0: 0x00C10720
    virtual ~CCollectAllItems() { }             // slot 1: 0x00C10860; the destructor alone 0x00C10770
'''),
('#endif // FABLE_ENGINE_CITEMVISITOR_H','''
#ifdef FABLE_RETAIL_CITEMVISITOR_VALIDATE       // opt-in (kit NE3_VALIDATE_ITEMS_1): 0x00C102B0 and the rows of its two visitors
struct CValidateKeyedItems : public CItemVisitor {    // vtable 0x012B262C, no members
    CValidateKeyedItems() { }
    virtual void Visit(CListItem* item);        // slot 0: 0x00C10790
    virtual ~CValidateKeyedItems() { }          // slot 1: 0x00C107E0; the destructor alone 0x00C107A0
};

struct CValidateHashedItems : public CItemVisitor {   // vtable 0x012B2634, no members
    CValidateHashedItems() { }
    virtual void Visit(CListItem* item);        // slot 0: 0x00C107C0
    virtual ~CValidateHashedItems() { }         // slot 1: 0x00C10800; the destructor alone 0x00C107D0
};
#endif
#endif // FABLE_ENGINE_CITEMVISITOR_H'''))
edit(row('00c10770'),('// Destructor: implicit, as in the unit of 0x00C10400, which builds the visitor and emits this same pick-any copy (gate step 6b: a strong home would clash with it).\n',
 '// Destructor: written out in the class (kit NE3_VALIDATE_ITEMS_1; implicit before, with the same bytes). 0x00C10400 builds the visitor and emits the same pick-any copy.\n'),
 ('makes this object emit the implicit destructor out of line','makes this object emit the inline destructor out of line'))
P=row('00c102b0'); INC='#include "../%s"\n'%P[len('rebuild/'):]
HD='''#define FABLE_RETAIL_CITEMVISITOR_VALIDATE
#include "engine/CItemVisitor.h"   // CItemVisitor and the visitors built on it (descriptive libpk model)
#include "libpk/CItem.h"
'''
open(P,'w').write('''// CItemDispatcher::ValidateAllItems() -- every item's table checks itself: one visitor goes over the dispatcher's own list, another over its name-hash index
// Leaf: ?ValidateAllItems@CItemDispatcher@@QAEXXZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C102B0, 98 bytes, thiscall, plain `ret`. No code or table in Fable.exe refers to it.
// Identity: descriptive, libpk has no PDB or RTTI. It stands between CItemDispatcher::Find 0x00C101D0 and CItemDispatcher::RunAllItems 0x00C10400 and has that
//   class's layout: a list at +0x00 and one at +0x10 (libpk/CItem.h). Both visitors (tables 0x012B262C and 0x012B2634) call slot 3 of each item, which is
//   Validate in the item classes: GetTable()->Validate(). Kit NE3_VALIDATE_ITEMS_1 respelt it from CClickable::OnRightUnclicked, a propagated label.
// Callees: PKCTRList::ForEach (slot 10, +0x28) of each list.
// Shape: the visitors have no members and live to the end, so the EH state goes from 0 to 1; the unwind funclets are 0x01211343 and 0x0121134B.
// TU: the unit also emits, pick-any, the visitors' destructors 0x00C107A0 and 0x00C107D0 and their scalar deleting destructors 0x00C107E0 and 0x00C10800;
//   those four rows are Option S thin rows of this one.
'''+HD+'''
void CItemDispatcher::ValidateAllItems()
{
    CValidateKeyedItems keyed;
    ForEach(&keyed);
    CValidateHashedItems hashed;
    m_names.ForEach(&hashed);
}
''')
edit('rebuild/include/libpk/CItem.h',('struct CItemDispatcher : public PKCTRList<CItem> { // the id-keyed item list (+0) ...\n','''struct CItemDispatcher : public PKCTRList<CItem> { // the id-keyed item list (+0) ...
#ifdef FABLE_RETAIL_CITEMDISPATCHER_VALIDATEALLITEMS
    // Opt-in (kit NE3_VALIDATE_ITEMS_1). Descriptive, as RunAllItems 0x00C10400. Declaration only.
    void ValidateAllItems();                        // 0x00C102B0
#endif
'''))
edit(P,('#include "libpk/CItem.h"\n','#define FABLE_RETAIL_CITEMDISPATCHER_VALIDATEALLITEMS\n#include "libpk/CItem.h"\n'))
for a,c,t,o in (('00c10790','CValidateKeyedItems','0x012B262C',"the dispatcher's own list (long-id items)"),('00c107c0','CValidateHashedItems','0x012B2634','the name-hash index at +0x10 (hashed and named items)')):
    open(row(a),'w').write('''// %s::Visit(CListItem* item) -- the item's table checks itself
// Leaf: ?Visit@%s@@UAEXPAUCListItem@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, 12 bytes, thiscall, `ret 4`; `this` is not used.
// Identity: slot 0 of vtable %s, its only reference; CItemDispatcher::ValidateAllItems 0x00C102B0 builds that visitor and passes it over
//   %s. Slot 3 (+0x0c) of an item is Validate (libpk/CItem.h). libpk has no PDB or RTTI: the names are
//   descriptive. Kit NE3_VALIDATE_ITEMS_1 respelt it from the free function CallSlot3_%s.
// Shape: the visitor base takes the item as CListItem*, the landed spelling; the items of these lists are CItem.
%s
void %s::Visit(CListItem* item)
{
    reinterpret_cast<CItem*>(item)->Validate();
}
'''%(c,c,a.upper(),t,o,a,HD,c))
for a,c,t,g in (('00c107a0','CValidateKeyedItems','0x012B262C','0x01211343'),('00c107d0','CValidateHashedItems','0x012B2634','0x0121134B')):
    open(row(a),'w').write('''// %s::~%s() -- empty virtual destructor: only the base vtable store is left
// Leaf: ??1%s@@UAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, 7 bytes, thiscall, plain `ret`.
// Identity: the visitor of table %s, which CItemDispatcher::ValidateAllItems 0x00C102B0 builds; its callers are the unwind funclet %s and the
//   scalar deleting destructor in slot 1. libpk has no PDB or RTTI; the class name is descriptive.
// Shape: written out in the class (engine/CItemVisitor.h). The store of its own table is dead before the base destructor's, so only 0x012B260C is stored.
// TU: Option S thin row of 0x00C102B0, which emits it pick-any. Included below with no code of its own. The self was the stand-in ??1T@@QAE@XZ.
'''%(c,c,c,a.upper(),t,g)+INC)
for a,c,t,d in (('00c107e0','CValidateKeyedItems','0x012B262C','0x00C107A0'),('00c10800','CValidateHashedItems','0x012B2634','0x00C107D0')):
    open(row(a),'w').write('''// %s::`scalar deleting destructor'(unsigned int flags) -- run the destructor, then free the object when bit 0 of flags is set; returns this
// Leaf: ??_G%s@@UAEPAXI@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, 30 bytes, thiscall, `ret 4`.
// Identity: slot 1 of vtable %s, its only reference. libpk has no PDB or RTTI; the class name is descriptive.
// Callees: the destructor %s, operator delete 0x00BFE9BC.
// TU: Option S thin row of 0x00C102B0, which emits it pick-any. Included below with no code of its own. The self was a function of a
//   CLandscapeBackgroundPatch stand-in.
'''%(c,c,a.upper(),t,d)+INC)
for a in ('01211343','0121134b'):
    p=row(a); t=open(p).read(); assert t.count('CClickable::CClickable_OnRightUnclicked_00c102b0 ')==1; open(p,'w').write(t.replace('CClickable::CClickable_OnRightUnclicked_00c102b0 ','CItemDispatcher::ValidateAllItems '))
