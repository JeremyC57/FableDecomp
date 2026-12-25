exec(open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/r/oth3.py').read().split("put('009e43b0'")[0])
p=K+'hdr/CAIBrain.h'; h=open('rebuild/include/engine/CAIBrain.h').read()
def r(a,b):
    global h; assert h.count(a)==1,(h.count(a),a); h=h.replace(a,b)
i=h.index('    CDefPointeeBase*    PBrainDef_Object;'); j=h.index('\n',h.index('    unsigned char       UpdateZones[0xc];'))+1; old=h[i:j]
r(old,'#ifdef FABLE_RETAIL_CAIBRAIN_LIFETIME   // opt-in (rows 0x0088C160, 0x0088BBE0): the two members with their types\n    CDefPointer<const CBrainDef> PBrainDef;                  // +0x90\n    std::vector<CBrainUpdateZone> UpdateZones;               // +0x94\n#else\n'+old+'#endif\n')
r('    CMainGameComponent* Component;                           // +0x14\n','    CMainGameComponent* Component;                           // +0x14\n#ifdef FABLE_RETAIL_CAIBRAIN_LIFETIME\n    void OnKill();                                                       // 0x0088B6F0\n#endif\n')
L=h.split('\n')
for n,l in enumerate(L):
    if 'offsetof(CAIBrain, PBrainDef_Object)' in l: L[n]='#ifndef FABLE_RETAIL_CAIBRAIN_LIFETIME\n'+l+'\n#endif'
h='\n'.join(L); open(p,'w').write(h)
H='''#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CBRAINOUTPUT_ONLY
#define FABLE_RETAIL_CBRAINOUTPUT_ACTION_CALLED_PASS24
#define FABLE_RETAIL_FLIGHT_PASS29
#define FABLE_RETAIL_MAZE_DEFENSIVE_MELEE_PASS27
#define FABLE_RETAIL_CAIBRAIN_SUSPENDABLE_BASE
#define FABLE_RETAIL_CAIBRAIN_INITGROUPS_PASS26
#define FABLE_RETAIL_CAIBRAIN_STATEGROUPINFO
#define FABLE_RETAIL_CAIBRAIN_CREATURE_REFERENCE
#define FABLE_RETAIL_CAIBRAIN_CTOR_PASS23
#define FABLE_RETAIL_CAIBRAIN_LIFETIME
%s#include "fable_string.h"
#include "engine/campfire_types.h"
#include "engine/CBrainUpdateZone.h"
#include "engine/CAIBrain.h"
%s
'''
put('0088c160','??0CAIBrain@@QAE@ABVCMainGameComponent@@AAVCWorld@@AAVCThingManager@@AAVCPlayerManager@@AAVCThingAICreature@@V?$CDefPointer@$$CBVCBrainDef@@@@@Z',H%('#define FABLE_RETAIL_CVECTORMAP_CTOR\n#define FABLE_RETAIL_STLP_VECTOR_ASSIGN\n','template <> std::vector<CBrainUpdateZone>& std::vector<CBrainUpdateZone>::operator=(const std::vector<CBrainUpdateZone>& other);   // 0x00462CB0\n')+'''CAIBrain::CAIBrain(const CMainGameComponent& component, CWorld& world, CThingManager& thing_manager, CPlayerManager& player_manager,
                   CThingAICreature& creature, CDefPointer<const CBrainDef> pbrain_def)
    : CSuspendableProcessMicrothread(false, 32000, 0.1f)
    , Component((CMainGameComponent*)&component)
    , Creature(creature)
    , ThingManager(&thing_manager)
    , PlayerManager(&player_manager)
    , World(&world)
    , PBrainDef(pbrain_def)
    , OnKillCalled(false)
{
    InitStateGroups(PBrainDef);
    UpdateZones = pbrain_def->UpdateZones;
    PActiveStateGroup = 0;
    PLastStateGroup = 0;
    PPendingStateGroup = 0;
    PCurrentUpdateZone = 0;
    OutputValid = false;
    UpdatingStateGroup = false;
    InitialisedCreaturePosition = true;
}
''')
put('0088bbe0','??1CAIBrain@@UAE@XZ',H%('#define FABLE_RETAIL_CAISTATEGROUPBASE\n','#include "engine/CAIStateGroupBase.h"\n')+'''CAIBrain::~CAIBrain()
{
    if (!OnKillCalled)
        OnKill();
    while (!StateGroupList.empty()) {
        delete StateGroupList.back().second;
        StateGroupList.pop_back();
    }
}
''')
open(K+'src/0088cf00.cpp','w').write('''// CAIBrain's deleting destructor: slot 0 of the class table 0x012780C4.
// Leaf: ??_GCAIBrain@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0088CF00, length 30 bytes (+ int3 padding).
// Evidence: Ego_r.pdb 0x008307B0 (??_G), FableWin.pdb 0x02803120 (??_E); it calls ~CAIBrain 0x0088BBE0.
// Thin row: the function stands in the unit of 0x0088BBE0, which writes the class table; no code of its own here.
#include "../src/compiled/00/88/CAIBrain_CAIBrain_0088bbe0.cpp"
''')
