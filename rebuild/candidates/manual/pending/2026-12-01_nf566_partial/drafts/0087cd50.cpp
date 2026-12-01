// CCreatureAction_InterruptableMidAttackAutoTurn::PerformAction() -- if the animation entry's combat component marks a melee flourish and the target is alive, put the target's mode manager into mode 0x1F
// Leaf: ?PerformAction@CCreatureAction_InterruptableMidAttackAutoTurn@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0087CD50, length 145 bytes (+ int3 padding). Vftable slot 3 of 0x012778CC.
// Callees: ??$GetComponent@VCAnimComponentCombatMisc@@@CAnimationEntry@@QBEXPAPBVCAnimComponentCombatMisc@@@Z 0x00738A00,
//   CBaseIntelligentPointer::GetPItem 0x00A01B50 (PTarget +0xa8), CVectorMap::LowerBound 0x0040F020 (inlined GetTC for type 0x31),
//   CTCCreatureModeManager::AddMode(unsigned long) 0x0073AE10 (tail-duplicated into both GetTC arms).
// NF566 (2026-12-01; NF554-1 slot-named row, bin hdr_new_slot): onto engine/CCreatureAction_InterruptableMidAttackAutoTurn.h
//   (VIRTUAL_MODEL, slot 3 public virtual) over the KRAKEN_ROAR CCombatActionBase (PTarget +0xa8, the PASS30 GetPAnimationEntry) and
//   engine/CAnimComponentCombatMisc.h (MeleeFlourish +0x08). Ego_r.pdb 0x00840240 / FableWin.pdb
//   ?PerformAction@CCreatureAction_InterruptableMidAttackAutoTurn@@UAEXXZ. Slot reading (NF563-2): Ego_r vftable 0x01087414 slot 3 is the
//   same name; retail slots 2 (0x00692DB0 EditUpdate) and 4 (0x0087C770 FinishAction) are agree_pdb. Second check (NF542-2): Ego_r's twin
//   calls GetComponent<CAnimComponentCombatMisc>, LowerBound and AddMode (twice) at the same points. Was the row-local
//   ?PerformAction@CCreatureAction_InterruptableMidAttackAutoTurn@@QAEXXZ.
#define FABLE_RETAIL_CCREATUREACTION_INTERRUPTABLEMIDATTACKAUTOTURN_VIRTUAL_MODEL
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_INTERRUPTABLE_AUTOTURN_PASS30
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CTHING_IS_THING_ALIVE_PASS30
#define FABLE_RETAIL_ANIMCOMPONENT
#define FABLE_RETAIL_CANIMATIONENTRY_GETCOMPONENT
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
class CTCBase;
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CAnimationEntry.h"
#include "engine/CAnimComponentCombatMisc.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CCreatureAction_InterruptableMidAttackAutoTurn.h"

void CCreatureAction_InterruptableMidAttackAutoTurn::PerformAction()
{
    bool melee_flourish;
    {
        const CAnimComponentCombatMisc* combat_misc;
        GetPAnimationEntry()->GetComponent(&combat_misc);
        melee_flourish = combat_misc->IsMeleeFlourish();
    }
    if (melee_flourish && IS_THING_ALIVE(PTarget)) {
        CTCCreatureModeManager* mode_manager;
        PTarget->GetTC(TCI_ENTITY_MODE_MANAGER, &mode_manager);
        mode_manager->AddMode(0x1F);
    }
}
