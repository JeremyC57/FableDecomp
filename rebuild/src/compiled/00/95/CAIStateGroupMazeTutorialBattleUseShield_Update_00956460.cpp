// CAIStateGroup_MazeTutorialBattleUseShield::Update() -- while the target lives and the group runs, raise the will shield (3s, 5s) and stamp FrameOfLastShield; then terminate
// Leaf: ?Update@CAIStateGroup_MazeTutorialBattleUseShield@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00956460, length 127 bytes, `ret`.
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (x2, the inline IS_THING_ALIVE on PTargetThing +0x14), CAIStateGroupBase::IsStopping
//   @ 0x008FD010, CCombatAction_WillShieldInto::CCombatAction_WillShieldInto(CThingCreatureBase&, float, float) @ 0x00956760,
//   CAIStateGroupBase::AIAction_PerformActionAndWait(const CCreatureActionBase&, bool) @ 0x0097DB70, CCombatActionBase::~CCombatActionBase
//   @ 0x0062E900, CAIStateGroupBase::GetWorld @ 0x008FCFC0, CWorld::GetFrame @ 0x0049D870 (static), CAIStateGroupBase::Terminate @ 0x008FCF40.
// NF561 (2026-11-30, NF554-1 slot-named row, slot 12 of vftable 0x0128C350): onto engine/CAIStateGroup_MazeTutorialBattleUseShield.h
//   (FABLE_RETAIL_CAISTATEGROUP_MAZETUTORIALBATTLEUSESHIELD_VIRTUAL_MODEL declares the public virtual Update, slot 12) over the MazeBase model
//   (FABLE_RETAIL_MAZE_TUTORIAL_PASS29: PTargetThing a CIntelligentPointer<CThing>), engine/CCombatAction_WillShieldInto.h and ThingAlive.h;
//   Ego_r.pdb / FableWin.pdb ?Update@CAIStateGroup_MazeTutorialBattleUseShield@@UAEXXZ. Second check (NF542-2): the Ego_r twin 0x0097B130 calls GetPItem x2, IsStopping, the WillShield construction, AIAction_PerformActionAndWait, ~CCombatActionBase, GetWorld, GetFrame, Terminate; FableWin 0x02BFDE80 the WillShieldInto ctor, AIAction_PerformActionAndWait, GetWorld, GetFrame, Terminate; slot 1 (ret 0x14) of vftable 0x0128C350 is agree_pdb.
//   Was the row-local public non-virtual ?Update@CAIStateGroup_MazeTutorialBattleUseShield@@QAEXXZ.
// Shape: `false` pushed before the out-of-line action constructor's arguments (the floats as immediates); the action's implicit destructor is
//   the base one; the static frame getter still calls the world accessor.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION
#define FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_CREATURE_REFERENCE
#define FABLE_RETAIL_MAZE_TUTORIAL_PASS29
#define FABLE_RETAIL_CAISTATEGROUP_MAZEBASE_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_MAZETUTORIALBATTLEUSESHIELD_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCOMBATACTION_WILLSHIELDINTO
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThingAICreature.h"
#include "engine/CWorld.h"
#include "engine/ThingAlive.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CCombatAction_WillShieldInto.h"
#include "engine/CAIStateGroup_MazeTutorialBattleUseShield.h"

void CAIStateGroup_MazeTutorialBattleUseShield::Update()
{
    if (IS_THING_ALIVE(PTargetThing) && !IsStopping()) {
        AIAction_PerformActionAndWait(CCombatAction_WillShieldInto(GetCreature(), 3.0f, 5.0f), false);
        FrameOfLastShield = GetWorld().GetFrame();
    }
    Terminate();
}
