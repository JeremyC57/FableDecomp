// CAIStateGroup_MinionReactToBurglary::IsRunnable() -- during the creature's sleep hours, runnable when the live
// Leaf: ?IsRunnable@CAIStateGroup_MinionReactToBurglary@@UAE_NXZ
// Plan phase 4 (2026-11-05), C3DVector wave (rows with a second value class, from their landed source): the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// player is visible to it and standing inside its home building; remember the player in PBurglar.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00957F20, length 210 bytes (+ int3 padding).
// Callees: CThingAICreature::GetSleepTimes @ 0x00833390 (two out longs), CAIStateGroupBase::GetWorld @ 0x008FCFC0
// (twice), CGameTimeManager::IsTimeBetween @ 0x006BB390 (world +0x1c), CBaseIntelligentPointer::GetPItem
// @ 0x00A01B50 on the creature's home-building pointer (+0x168), the world's player-manager getter @ 0x0049D9D0
// and its player getter @ 0x00487DD0 (manifest "_Cons_val<...>" labels are propagated and wrong),
// CanCreatureSeeCreature @ 0x008645E0, the thing position getter @ 0x004C73D0, CThingBuilding::IsPointInside
// @ 0x0082D000, CIntelligentPointer<const CThing>(const CThing*) @ 0x0056C860, its operator= @ 0x005ED300,
// ~CBaseIntelligentPointer @ 0x00A01C10.
// Shape: the home pointer read through an inline getter (`lea ecx,[eax+168h]`); the time test result and the home pointer are named locals computed before the combined test (bl / ebp);
// `PBurglar = CIntelligentPointer(player)` through a named out-of-line-constructed pointer + operator=; the clock is a named local (GetPWorld before the argument loads).
// No engine header for this class; PBurglar is +0x14.
// ---- shared AI state-group model (same shapes as the landed CAIStateGroup_* sources) ----
// Name fix (agentNF6 2026-11-10): NCreatureAI::IsAwareOfThing 0x008645E0 is ?IsAwareOfThing@NCreatureAI@@YI_NPBVCThingAICreature@@PBVCThing@@_N@Z (Ego_r.pdb / FableWin.pdb), was a free CanCreatureSeeCreature(const CThing*, const CThing*, bool).
// Name fix (agentNF54): the stand-ins CWorldClock, CIntelligentPointerOut, CIntelligentPointerThing and CBaseIntelligentPointerCtor are
//   gone. The clock is the shared engine/CGameTimeManager.h (FABLE_RETAIL_CGAMETIMEMANAGER_ISTIMEBETWEEN: Ego_r.pdb 0x006F6B80 + FableWin.pdb
//   0x024607E0 ?IsTimeBetween@CGameTimeManager@@QBE_NJJ@Z); PBurglar is the shared CIntelligentPointer<const CThing> (engine/
//   CIntelligentPointer.h, out-of-line ctor + operator=: Ego_r.pdb 0x005A6190 + FableWin.pdb 0x01F2AE40
//   ??0?$CIntelligentPointer@$$CBVCThing@@@@QAE@PBVCThing@@@Z; FableWin.pdb 0x02057E90 ??4?$CIntelligentPointer@$$CBVCThing@@@@QAEAAV0@ABV0@@Z,
//   whose landed row 0x005ED300 and its constructor's RTTI vtable .?AV?$CIntelligentPointer@$$CBVCThing@@@@ name the instance), and the
//   home pointer the shared CBaseIntelligentPointer (GetPItem 0x00A01B50, ~ 0x00A01C10).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_OUTOFLINE
#define FABLE_RETAIL_CGAMETIMEMANAGER
#define FABLE_RETAIL_CGAMETIMEMANAGER_ISTIMEBETWEEN
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CTHINGAICREATURE_SLEEPTIMES
#define FABLE_RETAIL_CTHINGAICREATURE_HOMEBUILDING
#define FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CThingBuilding.h"
#include "engine/CGameTimeManager.h"
#include "engine/CWorld.h"
#include "engine/CPlayer.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/NCreatureAI.h"
#include "engine/CAIStateGroup_MinionReactToBurglary.h"

inline CThingBuilding* CThingAICreature::GetHomeBuilding() const { return HomeBuilding.Get(); }

bool CAIStateGroup_MinionReactToBurglary::IsRunnable()
{
    long start;
    long end;
    GetCreature().GetSleepTimes(start, end);
    bool sleep_time = GetWorld().PeekGameTimeManager().IsTimeBetween(start, end);
    CThingBuilding* home = GetCreature().GetHomeBuilding();
    if (sleep_time && home != 0) {
        const CThing* player = GetWorld().PeekMyPlayer()->PeekPControlledCreature();
        if (player != 0 && !player->IsDead() && NCreatureAI::IsAwareOfThing(&GetCreature(), player, false) && home->IsPointInside(player->GetPos())) {
            CIntelligentPointer<const CThing> burglar(player);
            PBurglar = burglar;
            return true;
        }
    }
    return false;
}
