// CCreatureAction_SummonerSummonInto::FinishAction() -- base FinishAction, then when the summoner has a mode manager and the target is present and alive, add a new summoning mode (owner, target)
// Leaf: ?FinishAction@CCreatureAction_SummonerSummonInto@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008CB060, 186 bytes (+ int3 padding), plain `ret` (virtual); vftable 0x01282E34 slot 4.
// Callees: CCombatActionBase::FinishAction 0x00859A20 (?FinishAction@CCombatActionBase@@MAEXXZ), CBaseIntelligentPointer::GetPItem 0x00A01B50,
//   CVectorMap::LowerBound 0x0040F020 (the inline GetTC of interface 0x31 = CTCCreatureModeManager), operator new 0x00BFEA1A (0x90 bytes),
//   NCreatureMode::CModeSummonerSummon ctor 0x008CC0B0 (vtable 0x01282BA0), CCountedPointer<CModeBase>(CModeBase*) 0x00718A00 (out of line,
//   built in the argument area), CTCCreatureModeManager::AddMode(CCountedPointer<CModeBase>) 0x0073ACC0.
// Port (agent BEH41, uSI): the row-local CCombatActionBase / CBaseIntelligentPointer / class models replaced by the shared
//   engine/CCreatureAction_SummonerSummonInto.h (agent BEH40 uSS) on the landed ctor 0x008CBCF0's prelude text verbatim (so this object's
//   ??_7 / ??_G pick-any copies equal the other three rows'): PCreature (CIntelligentPointer<CThingCreatureBase> +0x08) and PTarget
//   (CIntelligentPointer<CThing> +0xA8) are the header's, the base call binds the protected PDB ?FinishAction@CCombatActionBase@@MAEXXZ.
// Mode class: no engine header models NCreatureMode::CModeSummonerSummon, so it is declared here in its namespace over the shared
//   CTCCreatureModeManager::CModeBase (the landed 0x008C48A0 ScorpionTailPlunge form), padded to the retail allocation 0x90. Its ctor is
//   spelt as its landed self (0x008CC0B0 ??0CModeSummonerSummon@NCreatureMode@@QAE@PAVCThing@@0@Z, pointers), not the PDB references
//   (Ego_r 0x00903890 + FableWin 0x029F0A90 ??0CModeSummonerSummon@NCreatureMode@@QAE@AAVCThing@@0@Z): emitting the PDB spelling ahead of
//   the 0x008CC0B0 port would give that address a second spelling (NAME_FIXES lead). The global-namespace stand-in
//   ??0CModeSummonerSummon@@QAE@PAVCThing@@0@Z this row emitted is replaced (TABLE_CHANGES).
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_ADDMODEPOINTER
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_MAZE_DEFENSIVE_MELEE_PASS27
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_COPYCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_FRAMEUPDATE
#define FABLE_RETAIL_CCOMBATACTIONBASE_INITIALISE
#define FABLE_RETAIL_CCOMBATACTIONBASE_FINISHACTION
#define FABLE_RETAIL_CCOMBATACTIONBASE_ONANIMATIONLOADED
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_OWN_VIRTUALS
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_TARGETCTOR
#define FABLE_RETAIL_CCREATUREACTION_SUMMONERSUMMONINTO
#define FABLE_RETAIL_CCREATUREACTION_SUMMONERSUMMONINTO_OVERRIDES
#include "fable_string.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CSoundPair.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CCreatureAction_SummonerSummonInto.h"
#include "engine/CThing.h"
#include "engine/CTCCreatureModeManager.h"

namespace NCreatureMode {
class CModeSummonerSummon : public CTCCreatureModeManager::CModeBase {
public:
    CModeSummonerSummon(CThing* owner, CThing* target);         // 0x008CC0B0 (landed self spelling)
    virtual unsigned long GetType() const;
    unsigned char _pad[0x90 - 0x1c];
};
}

void CCreatureAction_SummonerSummonInto::FinishAction()
{
    CCombatActionBase::FinishAction();
    CTCCreatureModeManager* modeManager;
    if (PCreature.Get()->GetTC(TCI_ENTITY_MODE_MANAGER, &modeManager) && PTarget.Get() && !PTarget.Get()->IsDead())
        modeManager->AddMode(CCountedPointer<CTCCreatureModeManager::CModeBase>(new NCreatureMode::CModeSummonerSummon(PCreature.Get(), PTarget.Get())));
}
