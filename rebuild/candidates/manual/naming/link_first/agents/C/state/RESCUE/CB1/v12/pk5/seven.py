import os,re
P=os.environ['L']+'/v12/pk5/'
C={'00c20090':'CHashedTableItem','00c200b0':'CNamedRowItem','00c20130':'CNamedListItem','00c201b0':'CNamedTableItem','00c202d0':'CNamedItem','00c1ff00':'CKeyedRowItem','00c1ff70':'CKeyedListItem','00c1ffe0':'CKeyedTableItem','00c20050':'CHashedRowItem','00c20070':'CHashedListItem'}
T={'CKeyedRowItem':0x12b34bc,'CKeyedListItem':0x12b34e0,'CKeyedTableItem':0x12b3504,'CHashedRowItem':0x12b3528,'CHashedListItem':0x12b354c,'CHashedTableItem':0x12b3570,'CNamedRowItem':0x12b3594,'CNamedListItem':0x12b35b8,'CNamedTableItem':0x12b35dc,'CNamedItem':0x12b3600}
for a,c in C.items():
    old='?ScalarDeletingDestructor_'+a+'@T@@QAEPAXI@Z' if a!='00c202d0' else '?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z'
    s='''// @C@ deleting destructor (slot 8 of 0x@T@)
// Leaf: ??_G@C@@@UAEPAXI@Z
// Name: compiler-generated; the class is that of libpk/CItem.h.
// Naming (kit C_PKTABLES_5): the self was @O@.
// Retail: Fable.exe (TLC, VC7.1) @ 0x@A@.
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#define FABLE_RETAIL_CNAMEDITEM_CTOR
#define FABLE_RETAIL_CITEM_ITEM_CLASSES
#define FABLE_RETAIL_CITEM_ITEM_DTORS          // the destructors are called out of line
#define FABLE_RETAIL_CITEM_EMIT_VFTABLE
#include "libpk/CItem.h"

namespace {   // Fidelity: scaffolding, not retail
@C@* Emit@C@()
{
    return new @C@(static_cast<CItemEmitVftable*>(0));
}
}
'''.replace('@C@',c).replace('@T@','%08X'%T[c]).replace('@O@',old).replace('@A@',a.upper())
    open(P+'src/%s.cpp'%a,'w').write(s)
for a,x,b in (('00c202a0','GetKeyType() -- slot 4 of 0x012B3600: 3, the item is kept by name','?GetKeyType@CNamedItem@@UAEKXZ'),('00c202b0','GetName() -- slot 2 of 0x012B3600: the kept name','?GetName@CNamedItem@@UAEABVCString@@XZ')):
    old='?GetIntMember_00c202a0@T@@QAEHXZ' if a[-2]=='a' else '?GetMemberAddress_00c202b0@T@@QAEPAUSub@@XZ'
    body='unsigned long CNamedItem::GetKeyType()\n{\n    return 3;\n}\n' if a[-2]=='a' else 'const CString& CNamedItem::GetName()\n{\n    return m_name;\n}\n'
    open(P+'src/%s.cpp'%a,'w').write('// CNamedItem::%s\n// Leaf: %s\n// Name: descriptive; class and functions are those of libpk/CItem.h.\n// Naming (kit C_PKTABLES_5): the self was %s.\n// Retail: Fable.exe (TLC, VC7.1) @ 0x%s.\n#define FABLE_RETAIL_CNAMEDITEM_CTOR\n#define FABLE_RETAIL_CITEM_ITEM_CLASSES\n#define FABLE_RETAIL_CITEM_TABLES\n#include "libpk/CItem.h"\n\n'%(x,b,old,a.upper())+body)
l=open(P+'all.lst').read().split(); open(P+'all.lst','w').write('\n'.join(sorted(set(l)|{'00c20090','00c200b0','00c20130','00c201b0','00c202a0','00c202b0','00c202d0'}))+'\n')
