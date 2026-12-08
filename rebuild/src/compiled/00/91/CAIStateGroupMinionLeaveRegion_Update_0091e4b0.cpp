// CAIStateGroup_MinionLeaveRegion::Update() -- leave through the exit point, suspend in limbo while idling, then relocate to a random region entrance
// Leaf: ?Update@CAIStateGroup_MinionLeaveRegion@@MAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0091E4B0, 273 bytes, slot 12 of vftable 0x0128A380 (RTTI .?AVCAIStateGroup_MinionLeaveRegion@@).
// Callees: AIAction_MoveToPos 0x0097EC00, CThing::SetInLimbo 0x004C8CF0, the brain's slot-2 virtual, AIAction_DoNothing 0x0097E200, GetWorld 0x008FCFC0,
//   GetAllRegionNodes 0x0091E660, GetPWorldSeed 0x008FCFD0, GFROR13 0x00497890, CThing::GetPos 0x004C73D0, the physics component's slot 31, Terminate 0x008FCF40.
// Identity: Ego_r.pdb 0x00941DE0 + FableWin.pdb 0x02C149D0 ?Update@CAIStateGroup_MinionLeaveRegion@@MAEXXZ (protected virtual, slot 12).
// Respell (agent BEH65, run uMR): was the made-up ?Update@CAIStateGroup_MinionLeaveRegion_Adapter@@QAEXXZ on a row-local non-polymorphic CAIStateGroupBase
//   + the flat header layout (multiple inheritance) and row-local CThing / physics-body stand-ins; now the class header's
//   FABLE_RETAIL_CAISTATEGROUP_MINIONLEAVEREGION_VIRTUAL_MODEL over the polymorphic retail CAIStateGroupBase (MEMBERS, MEALACTIONS, GOTOBED_WORLD), the
//   BEH59 slot-row port recipe (a row-local view derived from the real class for the getters, no symbol), engine/CThing.h, engine/CTCPhysicsBase.h and
//   engine/CThingAICreature.h. Byte-EQ 273 with no forceinline (BEH59's draft kept a one-register DIFF).
// Name fix: the last call is the physics component's slot 31 = CTCPhysicsBase::ResetPosition (CTCPhysicsStandard vftable 0x01265F84: slot 30 SetPosition
//   0x006B0C10, slot 31 ResetPosition 0x006B01D0; `call [reg+7Ch]`); HEAD's stand-in called it SetPosition. Virtual call: no relocation.
// Port (agent BEH67, run uLR): the region-node search is the real template call World.GetThingSearchTools().GetAllThings<const CThing>
//   (CThingFilter_IsRegionNode(false), nodes) on a std::vector<const CThing*>, through engine/CThingSearchTools.h's ALLTHINGSBODY + _EGOD
//   body, with the filter in this TU's anonymous namespace as both PDBs spell it (Ego_r 0x00941F10 / FableWin 0x02C14DA0
//   ??$GetAllThings@$$CBVCThing@@V?$vector@PBVCThing@@...@VCThingFilter_IsRegionNode@?A0x70b12cb6@@@CThingSearchTools@@QBEX...;
//   ??0 / ??R CThingFilter_IsRegionNode@?A0x70b12cb6@@ FableWin 0x02C14D80 / 0x02C14F00). This TU emits that instance (retail 0x0091E660,
//   the thin row on this one). The filter body (an Exit flag picking TCI_REGION_EXIT or TCI_REGION_ENTRANCE) is the shape retail's
//   147-byte instance takes (FableWin type record 0x5FC76: public ctor and operator(), private bool Exit at +0; the body is descriptive). The vector frees its storage at scope end
//   (`test ebx,ebx ; je ; push ebx ; call free` at 0x0091E5AC). The ExitPoint debt is paid: the header's
//   FABLE_RETAIL_CAISTATEGROUP_MINIONLEAVEREGION_EXITPOINT spells the Ego_r C3DVector member (was a cast of the three floats).
// Kept from HEAD (same relocation spellings): the brain-slot view and GFROR13.
#include "fable_compiler.h"
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEALACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD
#define FABLE_RETAIL_CAISTATEGROUP_MINIONLEAVEREGION_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_MINIONLEAVEREGION_EXITPOINT
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY_EGOD
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
class CWorld;
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/CAIStateGroup_MinionLeaveRegion.h"
#include "engine/CAIBrain.h"
#include "engine/CWorld.h"
#include "engine/CThingSearchTools.h"
struct CBrainVirtual { virtual void v0(); virtual void v1(); virtual bool SuspendSuspendableProcess(); };
long __fastcall GFROR13(unsigned long);
namespace {
class CThingFilter_IsRegionNode {
public:
    CThingFilter_IsRegionNode(bool exit) : Exit(exit) {}
    bool operator()(const CThing& thing) const
    {
        if (Exit) {
            if (thing.HasTC(TCI_REGION_EXIT))
                return true;
        }
        else if (thing.HasTC(TCI_REGION_ENTRANCE))
            return true;
        return false;
    }
private:
    bool Exit;
};
}
struct CMinionLeaveRegionView : CAIStateGroup_MinionLeaveRegion {
 CAIBrain* Brain() { return PBrain; }
};
void CAIStateGroup_MinionLeaveRegion::Update() {
 CMinionLeaveRegionView* v=(CMinionLeaveRegionView*)this;
 bool reached;
 if(AIAction_MoveToPos(ACTION_REPEAT_UNTIL_FINISHED,ExitPoint,reached,AI_MOVEMENT_WALKING,true,true,0,true,0.0f)!=2) { Terminate(); return; }
 v->Brain()->Creature->SetInLimbo(true);
 ((CBrainVirtual*)v->Brain())->SuspendSuspendableProcess();
 while(AIAction_DoNothing()==4) {}
 v->Brain()->Creature->SetInLimbo(false);
 std::vector<const CThing*> nodes;
 GetWorld().GetThingSearchTools().GetAllThings<const CThing>(CThingFilter_IsRegionNode(false),nodes);
 unsigned long count=nodes.size();
 unsigned long* seed=GetPWorldSeed();
 *seed=*seed*0x24a1+0x24df;
 *seed=GFROR13(*seed);
 unsigned long index=count?*seed%count:0;
 const CThing* chosen=nodes[index];
 v->Brain()->Creature->GetPhysicsTC()->ResetPosition(chosen->GetPos());
 Terminate();
}
