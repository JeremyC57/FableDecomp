N='SCRATCH/lanes/CB3/nc6/'
t=open(N+'hdr.py').read()
t=t.replace("    @ACC@\n","    class CThingSearchTools& GetThingSearchTools() const { return CMainGameComponent::Get()->GetWorld().GetThingSearchTools(); }\n").replace("Fable.exe expands: both in Ego_r.pdb, FableWin.pdb and Ego_d.pdb. No layout change.","Fable.exe expands (private): both in Ego_r.pdb, FableWin.pdb and Ego_d.pdb. Needs engine/CMainGameComponent.h and engine/CWorld.h before. No layout change.")
t+="""# the text of C_WSCRIPT_1 (swarm/hdr/C_WSCRIPT_1/CAbilityDef.h.diff), letter for letter: whichever kit lands second drops the hunk
go('CAbilityDef.h',[('''    EHeroAbility Ability;                                     // +0x28
};
FABLE_STATIC_ASSERT(sizeof(CAbilityDef) == 0x2c);
''','''#ifdef FABLE_RETAIL_CABILITYDEF_STATGETTYPENAME
    // Opt-in (row 0x00584B86, the key of CDefClassBase::GetSubDef<CAbilityDef>): FableWin.pdb and Ego_d.pdb ?StatGetTypeName@CAbilityDef@@SI?AVCCharString@@XZ
    // (public static), inline in retail: FableWin.pdb has it on line 13 of ability_def.hpp.
    static CCharString FABLE_FASTCALL StatGetTypeName() { return CCharString("CAbilityDef", -1); }
#endif
    EHeroAbility Ability;                                     // +0x28
};
FABLE_STATIC_ASSERT_AT(18, sizeof(CAbilityDef) == 0x2c);
''')])
"""
open(N+'hdr.py','w').write(t)
D=lambda s:''.join('#define FABLE_RETAIL_%s\n'%x for x in s.split())
def rd(r):return open(N+'k/%s.cpp'%r).read()
def wr(r,t):open(N+'t/%s.cpp'%r,'w').write(t.rstrip()+'\n')
# 00863ca0
t=rd('00863ca0');i=t.index('class CThingFilter_HasPhysicsMesh {');j=t.index('void CThingBodyReorienter::Fill')
wr('00863ca0',t[:i].rstrip().replace('#define FABLE_RETAIL_CTHINGSEARCHTOOLS\n','#define FABLE_RETAIL_CTHINGSEARCHTOOLS\n'+D('CTHINGBODYREORIENTER_FILL'),1)+'\n#include "engine/CThingFilter_HasPhysicsMesh.h"\n#include "engine/CThingBodyReorienter.h"\n\n'+t[j:])
# 0080cc40
t=rd('0080cc40');i=t.index('class CTCDExplosion {');j=t.index('void CTCDExplosion::Set')
wr('0080cc40',t[:i].replace('#define FABLE_RETAIL_CTHING\n',D('CCHARSTRING DEF_CLASS_BASE CTCBASE CTCDRIVERBASE DYNAMIC_EXPLOSION_PASS29 CTCDEXPLOSION_SETSPECIFICTHINGS CTHING'),1)+'#include "engine/CTCDExplosion.h"\n\n'+t[j:])
# 005f1b10
t=rd('005f1b10');i=t.index('// CAbilityDef has no shared');j=t.index('CCharString FABLE_FASTCALL GFIntToCharString')
wr('005f1b10',t[:i].replace('#define FABLE_RETAIL_CTCINVENTORYABILITIES_PCMAGIC\n','#define FABLE_RETAIL_CTCINVENTORYABILITIES_PCMAGIC\n'+D('CABILITYDEF_STATGETTYPENAME'),1)+'#include "engine/CAbilityDef.h"\n'+t[j:])
# 005a8c66
t=rd('005a8c66');i=t.index('// The controlled creature is only');j=t.index('CWideString FABLE_FASTCALL GFIntToWideString')
wr('005a8c66',t[:i].replace('#define FABLE_RETAIL_CCHARSTRING\n','#define FABLE_RETAIL_CCHARSTRING\n'+D('CTHINGPHYSICAL CTHINGGAMEOBJECT CTHINGCREATUREBASE CTHINGPLAYERCREATURE'),1)+'#include "engine/CThingPlayerCreature.h"\n\n'+t[j:])
# 005f4b30
t=rd('005f4b30');i=t.index('class CThingCreatureBase { public:');j=t.index('void CTCInventoryAbilities::GetPrior')
wr('005f4b30',t[:i].replace('#pragma optimize("s", on)\n','').replace('#include "engine/CTCInventoryAbilities.h"\n','#include "engine/CTCInventoryAbilities.h"\n#include "engine/CThingCreatureBase.h"\n#ifdef _MSC_VER\n#pragma optimize("s", on)\n#endif\n').replace('#define FABLE_RETAIL_CTCINVENTORYBASE\n',D('CTHINGPHYSICAL CTHINGGAMEOBJECT CTHINGCREATUREBASE CTHINGCREATUREBASE_ISCHILD CTCINVENTORYBASE'),1)+'\n'+t[j:])
# 005e9820
t=rd('005e9820');i=t.index('#include "engine/CPersistContext_TransferableVectorGenericType.h"');j=t.index('template<class T> void CPersistContext_TransferableVector<T>::Resize')
wr('005e9820',t[:i].replace('// No shared header for the CPersistContext_TransferableVector<T> template: minimal local definition on its base\n// CPersistContext_TransferableVectorGenericType','// The class template of engine/CPersistContext_TransferableVector.h on its base\n// CPersistContext_TransferableVectorGenericType')+'#include "engine/CPersistContext_TransferableVector.h"\n'+t[j:])
# 005bf00b
t=rd('005bf00b');i=t.index('#define FABLE_RETAIL_CCOUNTED');h=t[:i];j=t.index('inline long ClampToZero')
wr('005bf00b',h+D('CCHARSTRING CWIDESTRING DEF_CLASS_BASE CTCBASE CTCINVENTORYBASE_CONFISCATED NINVENTORY_CITEM_REMOVEITEM CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY')+'#include "fable_string.h"\n#include "engine/NInventory_CTCInventoryBase.h"\n#ifdef _MSC_VER\n#pragma optimize("s", on)\n#endif\n\n'+t[j:])
