// CAIStateGroup_HoverHornetQueenTakeDamage::Update() -- advance the boss phase when ready; on a range attack hit within 90 frames of the last one, count it, and on the third register the target with the combat manager, mark the queen ready to attack and perform the dragon roar; terminate
// Leaf: ?Update@CAIStateGroup_HoverHornetQueenTakeDamage@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0095B280, length 352 bytes (+ int3 padding); virtual slot 12 of the class vftable.
// Port (agent BEH36 uHQ, 2026-12-07): the row-local CAIStateGroupBase / CThing / CCombatManager / CTCBoss / CWorld / CAIBrain / action models and the
// made-up CAIStateGroupHoverHornetQueenTakeDamageMethods class replaced by the shared headers (the landed 0x0095A3B0 OnReplace configuration of
// CAIStateGroup_HoverHornetQueenTakeDamage.h `_VIRTUAL_MODEL`, the 0x0093E5E0 AI preamble, the 0x00858CC0 / 0x0087E710 action preamble). Self
// ?Update@CAIStateGroup_HoverHornetQueenTakeDamage@@UAEXXZ (Ego_r + FableWin; was the stand-in ...Methods@@QAEXXZ). Callees, all PDB spellings:
// GetTC<CTCBoss> inline (TCI_BOSS 173: bit 13 of +0x34, LowerBound 0x0040F020; the miss path keeps the unwritten local, as retail),
// CTCBoss::IsReadyForPhaseChange 0x007AEE90 / IncrementBossPhase 0x007AED20, CAIStateGroupBase::GetWorld 0x008FCFC0, CWorld::GetFrame 0x0049D870
// (static: the world is evaluated and dropped), CThingCreatureBase::GetCombatManager 0x00661ED0 / IsInMeleeAsAttacker 0x00662410,
// ?RegisterCombatant@CCombatManager@@QAEXAAVCThingCreatureBase@@0_N@Z 0x006EDC50 (was the made-up PAVCThing form), CWorld's inline combat
// manager (+0x4C) ::SetAttackerAsReadyToAttack 0x006EA450, ??0CCreatureAction_WaspQueenLashOutAttack@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z
// 0x0095CAC0 (was the made-up DragonRoar; new add-only opt-in `_CTOR`), the protected
// ?AIAction_CombatPerformActionAndWait@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@ABVCCombatActionBase@@_N@Z 0x0097DA40, ~CCombatActionBase 0x0062E900,
// CAIStateGroupBase::Terminate 0x008FCF40. The state group's target is the EnemyCreatureBase PTargetThing (+0x14).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD
#define FABLE_RETAIL_CAISTATEGROUPBASE_COMBATPERFORMACTION
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE_VSLOTS
#define FABLE_RETAIL_CAISTATEGROUP_HOVERMOVEMENTBASE_MOVETOPOSANDFACEPOS
#define FABLE_RETAIL_CAISTATEGROUP_HOVERHORNETQUEENTAKEDAMAGE_VIRTUAL_MODEL
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_COMBATMANAGER
#define FABLE_RETAIL_CCOMBATMANAGER
#define FABLE_RETAIL_CCOMBATMANAGER_SETATTACKERREADY
#define FABLE_RETAIL_CTCBOSS_EFFECTS
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCREATUREACTION_WASPQUEENLASHOUTATTACK_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_WASPQUEENLASHOUTATTACK_CTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_KRAKEN_ROAR
#include "fable_string.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CWorld.h"
#include "engine/CCombatManager.h"
#include "engine/CTCBoss.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CSoundPair.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CCreatureAction_WaspQueenLashOutAttack.h"
#include "engine/CAIStateGroup_HoverHornetQueenTakeDamage.h"

void CAIStateGroup_HoverHornetQueenTakeDamage::Update()
{
    CTCBoss* ptc_boss;
    GetCreature().GetTC(TCI_BOSS, &ptc_boss);
    if (ptc_boss->IsReadyForPhaseChange())
        ptc_boss->IncrementBossPhase();
    if (bIsRangeAttack) {
        long frames_since_last_hit = GetWorld().GetFrame() - FrameOfLastHit;
        FrameOfLastHit = GetWorld().GetFrame();
        if (frames_since_last_hit < 90) {
            if (++RangeAttackCount >= 3) {
                CCombatManager& combat_manager = GetCreature().GetCombatManager();
                if (!GetCreature().IsInMeleeAsAttacker()) {
                    CThingAICreature& creature = GetCreature();
                    combat_manager.RegisterCombatant(creature, *PTargetThing, true);
                }
                if (GetCreature().IsInMeleeAsAttacker()) {
                    CThingAICreature& creature = GetCreature();
                    GetWorld().GetCombatManager().SetAttackerAsReadyToAttack(creature, true);
                }
                CThingAICreature& creature = GetCreature();
                AIAction_CombatPerformActionAndWait(CCreatureAction_WaspQueenLashOutAttack(creature, *PTargetThing), false);
                Terminate();
                return;
            }
        } else {
            RangeAttackCount = 1;
        }
    }
    Terminate();
}
