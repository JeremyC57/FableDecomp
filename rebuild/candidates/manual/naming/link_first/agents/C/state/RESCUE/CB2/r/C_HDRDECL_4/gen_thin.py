import re
S='/tmp/claude-0/s/912842151751/scratchpad'; R=S+'/lanes/CB2/r/C_HDRDECL_4/'
W=lambda a,x: open(R+'e/%s.cpp'%a,'w').write(x); rd=lambda a: open(R+'e/%s.cpp'%a).read()
W('005299a0','''// CThingBuilding::`scalar deleting destructor'(unsigned int flags) -- ~CThingBuilding, which is ~CThingGameObject only, then CThing's operator
//   delete for flag bit 0
// Leaf: ??_GCThingBuilding@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005299A0, 28 bytes; slot 0 of the class table 0x0124509C.
// Callees: CThingGameObject::~CThingGameObject() 0x00838A00, CThing::operator delete(void*) 0x004C73B0
// Unit: the compiler makes this function with the class table, in the file of CThingBuilding::Alloc 0x0052AC10, which is included below (no
//   code of its own).
#include "../src/compiled/00/52/CThingBuilding_Alloc_0052ac10.cpp"
''')
W('007eb540','''// CCreatureAction_PlayerInteractionViewQuests::`scalar deleting destructor'(unsigned int flags) -- the destructor (PTarget, then the base
//   class), then operator delete for flag bit 0
// Leaf: ??_GCCreatureAction_PlayerInteractionViewQuests@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007EB540; slot 0 of the class table 0x01270E7C.
// Callees: CBaseIntelligentPointer::~CBaseIntelligentPointer() 0x00A01C10, CCreatureActionBase::~CCreatureActionBase() 0x00693EF0,
//   operator delete(void*) 0x00BFE9BC
// Name: FableWin.pdb. Both PDBs mark the destructor as compiler generated.
// Unit: the compiler makes this function with the class table, in the file of the constructor 0x007EB490, which is included below (no code
//   of its own).
#include "../src/compiled/00/7e/%s"
''' % __import__('glob').glob(S+'/wt_cb2_g/rebuild/src/compiled/00/7e/*_007eb490.cpp')[0].split('/')[-1])
x=rd('0082d1d0') if 0 else open(R+'e/0082d1d0.cpp').read(); x=x[x.index('#define'):]
W('0082d1d0','''// CThingBuilding::DrawGetThingDisplayInformation(CThingDrawInformation* info) const -- the building's display bar: the colour of the owning
//   player's definition, or opaque black without a valid player; the bar shows the health fraction, limited to 0..1; the result is false
// Leaf: ?DrawGetThingDisplayInformation@CThingBuilding@@UBE_NPAVCThingDrawInformation@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0082D1D0, 187 bytes (+5 int3). `ret 4`, bool in al. CThingBuilding class table 0x0124509C slot 34 (+0x88).
// Name: Ego_r.pdb and FableWin.pdb. The creature twin is 0x00830CB0 (which also tests PlayerNumber and uses 0.7).
// Callees: CThing::PeekPlayerManager() 0x004C79F0, CPlayerManager::GetPlayer(long) const 0x00449910, CInitBaseClass::IsValid() 0x0099A330,
//   CThingPhysical::GetHealthPercentage() 0x006A4E40; the player definition's Release through its class table, slot 1.
// Layout: CThing PlayerNumber +0x90; CPlayer PlayerDef +0x21C; CPlayerDef Colour +0x40.
'''+x)
x=rd('005eefb7'); 
if '// Leaf:' not in x: x=x.replace('#pragma optimize("y", off)','// Leaf: ?AddAbilityToCorrectList@CTCInventoryAbilities@@ABEXW4EHeroAbility@@AAV?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@1@Z\n#pragma optimize("y", off)',1)
x=x.replace('(EHeroAbility, vector<CCharString>*, vector<CCharString>*) --','(EHeroAbility, vector<CCharString>&, vector<CCharString>&) const --')
i=x.index('// Layout: engine/CTC'); j=x.index('// Shape:'); x=x[:i]+'''// Layout: Abilities (vector<pair<long level, CDefPointer<const CHeroAbilityDef> > >, 8-byte entries) is at +0x160.
'''+x[j:]
W('005eefb7',x)
import shutil,os,glob
for a in ('0052ac10','007eb490'):
    f=glob.glob(S+'/wt_cb2_g/rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]; d=R+'ov/src/compiled/'+'/'.join(f.split('/')[-3:-1]); os.makedirs(d,exist_ok=True); shutil.copy(R+'e/%s.cpp'%a,d+'/'+f.split('/')[-1])
os.makedirs(R+'ov/x',exist_ok=True)
