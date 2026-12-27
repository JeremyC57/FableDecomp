import glob
S='/tmp/claude-0/s/912842151751/scratchpad'; G=S+'/wt_cb2_g/rebuild/'; R=S+'/lanes/CB2/r/C_HDRDECL_4/'
def rep(t,a,b,n=1): assert t.count(a)>=1,(a,t.count(a)); return t.replace(a,b,1)
t=open(G+'include/engine/CCreatureAction_PlayerInteractionViewQuests.h').read()
t=rep(t,'''#include "engine/CCreatureActionBase.h"
class CCreatureActionBase;
''','''#include "engine/CCreatureActionBase.h"
#ifdef FABLE_RETAIL_CCREATUREACTION_PLAYERINTERACTIONVIEWQUESTS_CTOR
#include "engine/CIntelligentPointer.h"
class CThing;
#endif
class CCreatureActionBase;
''')
t=rep(t,'''public:
    unsigned char PTarget[0x8];                              // +0xa8 CIntelligentPointer<CThing>
};
#pragma pack(pop)
FABLE_STATIC_ASSERT(sizeof(CCreatureAction_PlayerInteractionViewQuests) == 0xb0);
''','''#ifdef FABLE_RETAIL_CCREATUREACTION_PLAYERINTERACTIONVIEWQUESTS_CTOR
    // Opt-in (row 0x007EB490; needs FABLE_RETAIL_CINTELLIGENTPOINTER): Ego_r.pdb + FableWin.pdb
    // ??0CCreatureAction_PlayerInteractionViewQuests@@QAE@AAVCThingCreatureBase@@PAVCThing@@@Z, and PTarget with its real type. Declaration
    // only, no layout change. The destructor is compiler generated (both PDBs) and stays undeclared.
    CCreatureAction_PlayerInteractionViewQuests(CThingCreatureBase& owner, CThing* target);              // 0x007EB490
    CIntelligentPointer<CThing> PTarget;                     // +0xa8
};
#else
public:
    unsigned char PTarget[0x8];                              // +0xa8 CIntelligentPointer<CThing>
};
#endif
#pragma pack(pop)
FABLE_STATIC_ASSERT(sizeof(CCreatureAction_PlayerInteractionViewQuests) == 0xb0);
''')
# the two asserts keep the line numbers of HEAD (rows that opt into VIRTUAL_MODEL stay token-equal)
t=rep(t,'FABLE_STATIC_ASSERT(sizeof(CCreatureAction_PlayerInteractionViewQuests)','FABLE_STATIC_ASSERT_AT(30, sizeof(CCreatureAction_PlayerInteractionViewQuests)')
t=rep(t,'FABLE_STATIC_ASSERT(offsetof(CCreatureAction_PlayerInteractionViewQuests, PTarget)','FABLE_STATIC_ASSERT_AT(31, offsetof(CCreatureAction_PlayerInteractionViewQuests, PTarget)')
open(R+'inc/engine/CCreatureAction_PlayerInteractionViewQuests.h','w').write(t)
s=open(glob.glob(G+'src/compiled/00/7e/*_007eb490.cpp')[0]).read(); h=s[:s.index('#define FABLE_RETAIL_CCLASS')]
b=open(glob.glob(G+'src/compiled/00/69/*_0069ef80.cpp')[0]).read(); i=b.index('#include "fable_compiler.h"'); j=b.index('\nCCreatureAction_SheatheItemToInventory::CCreatureAction')
inc=b[i:j].replace('#define FABLE_RETAIL_CCREATUREACTION_SHEATHEITEMTOINVENTORY_IMPLICIT_DTOR\n','#define FABLE_RETAIL_BASE_OBJECT\n#define FABLE_RETAIL_CCREATUREACTION_PLAYERINTERACTIONVIEWQUESTS_VIRTUAL_MODEL\n#define FABLE_RETAIL_CCREATUREACTION_PLAYERINTERACTIONVIEWQUESTS_CTOR\n').replace('CCreatureAction_SheatheItemToInventory.h','CCreatureAction_PlayerInteractionViewQuests.h').replace('#define FABLE_RETAIL_CANIMATIONENTRY_TRANSITION_CTOR\n','').replace('#include "engine/CAnimationEntry.h"\n','')
open(R+'e/007eb490.cpp','w').write(h+inc+'''CCreatureAction_PlayerInteractionViewQuests::CCreatureAction_PlayerInteractionViewQuests(CThingCreatureBase& owner, CThing* target)
    : CCreatureActionBase(owner, -1.0f, 0.0f, GetRandomAnimFromName(owner, ""), CSoundPair(), 0, 0)
    , PTarget(target)
{
}
''')
