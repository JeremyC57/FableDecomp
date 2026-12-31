import sys; sys.path.insert(0,'.')
from hd import new,hd; from ed import ed
S='w/06'
PS='''// Size mode: the address is no multiple of 16, so the file was compiled for size.
#pragma optimize("s", on)
'''
def thin(r,cls,what,ctor,ex=''):
    new(S,r,'''// %s::`scalar deleting destructor'(unsigned int flags) -- %s, then free the object when bit 0 is set
// Leaf: ??_G%s@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, `ret 4`. Slot 0 of the class table that the constructor 0x%s stores.
// Name: the compiler's own name for the function in slot 0 of the class table; %s::~%s is virtual in the PDB name sets.
// TU: VC7.1 emits the deleting destructor beside the class table, in a TU whose code stores it. The constructor stores it, so this function comes from
//   that translation unit, included below with no code of its own (an Option S thin row).
%s#include "../src/compiled/%s"
'''%(cls,what,cls,r.upper(),ctor[1].upper(),cls,cls,ex,ctor[0]))
thin('00455c1d','CEnvironmentDef','destroy the colour lookup texture name and the parent definition',('00/45/CEnvironmentDef_CEnvironmentDef_004558bf.cpp','004558bf'),PS)
thin('00456515','CFactionDef','destroy the definition (0x00456531)',('00/45/CFactionDef_CFactionDef_004564eb.cpp','004564eb'),PS)
thin('00456d43','COpinionDeedMaskDef','destroy the map of enabled deeds and the parent definition',('00/45/COpinionDeedMaskDef_COpinionDeedMaskDef_00456d25.cpp','00456d25'))
VD='#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE   // ~vector<CCharString> is called at 0x00414EA0\n'
thin('00456515','CFactionDef','destroy the definition (0x00456531)',('00/45/CFactionDef_CFactionDef_004564eb.cpp','004564eb'),PS+VD)
new(S,'00456531','''// CFactionDef::~CFactionDef() -- destroy AlliedFactions, then EnemyFactions, then the CParentDefClassBase part (the compiler's own destructor)
// Leaf: ??1CFactionDef@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00456531; its caller is the deleting destructor 0x00456515.
// Name: all three PDB name sets.
// TU: the class has no destructor of its own, so VC7.1 writes this one beside the deleting destructor, in the TU whose code stores the class table: the constructor's
//   translation unit, included below with no code of its own (an Option S thin row).
'''+PS+VD+'#include "../src/compiled/00/45/CFactionDef_CFactionDef_004564eb.cpp"\n')
# the size mode and the called ~vector belong to the constructor's file, so that every object that holds these functions holds Fable.exe's bytes
SZ='// Size mode: 0x%s is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).\n#pragma optimize("s", on)\n'
ed(S,'004558bf',('#define FABLE_RETAIL_DEF_CLASS_BASE\n',SZ%'004558BF'+'#define FABLE_RETAIL_DEF_CLASS_BASE\n'))
ed(S,'004564eb',('#define FABLE_RETAIL_DEF_CLASS_BASE\n',SZ%'004564EB'+VD+'#define FABLE_RETAIL_DEF_CLASS_BASE\n'))
for r in('00455c1d','00456515','00456531'): ed(S,r,(PS,''),base='stage')
for r in('00456515','00456531'): ed(S,r,(VD,''),base='stage')
hd(S,'engine/CVillagePeopleDef.h',('''    virtual unsigned long GetSizeofClass();
#endif
''','''    virtual unsigned long GetSizeofClass();
#endif
#ifdef FABLE_RETAIL_CVILLAGEPEOPLEDEF_ASSIGN_DECL
    // Opt-in (row 0x0045473A): ??4CVillagePeopleDef@@QAEAAV0@ABV0@@Z (all three PDBs), called out of line by Copy. Declaration only.
public:
    CVillagePeopleDef& operator=(const CVillagePeopleDef& other);        // 0x0045473F
#endif
'''),base='head')
new(S,'0045473a','''// CVillagePeopleDef::Copy(const CDefClassBase* other) -- copy every member of another CVillagePeopleDef: `*this = *(const CVillagePeopleDef*)other;`
// Leaf: ?Copy@CVillagePeopleDef@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0045473A, 5 bytes: a thiscall tail call, `jmp` to CVillagePeopleDef::operator= 0x0045473F.
// Name: Ego_r.pdb and FableWin.pdb. Slot 19 of the class table 0x01232C4C (at 0x01232C98).
#define FABLE_RETAIL_CREATE_VILLAGER_PASS27
#define FABLE_RETAIL_CVILLAGEPEOPLEDEF_VIRTUAL_DECLS
#define FABLE_RETAIL_CVILLAGEPEOPLEDEF_ASSIGN_DECL
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CVillagePeopleDef.h"

void CVillagePeopleDef::Copy(const CDefClassBase* other)
{
    *this = *(const CVillagePeopleDef*)other;
}
''')
