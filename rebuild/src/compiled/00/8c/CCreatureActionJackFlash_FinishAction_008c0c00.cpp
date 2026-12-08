// CCreatureAction_JackFlash::FinishAction() -- for a flagged target, push a new CModeJackOfBladesFlash (aimed at the target) on the creature's mode manager and suspend a player creature's AI; then the base FinishAction
// Leaf: ?FinishAction@CCreatureAction_JackFlash@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008C0C00, 270 bytes (272 with padding), virtual FinishAction (slot 4 of vftable 0x01297744).
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50 (PTarget +0xa8, PCreature +0x08), CVectorMap::LowerBound 0x0040F020
//   (inlined unchecked lookup of 0x31 = CTCCreatureModeManager), operator new 0x00BFEA1A (0x98 bytes),
//   NCreatureMode::CModeJackOfBladesFlash::CModeJackOfBladesFlash(CThing&) 0x008D7E60, CCountedPointer<NCreatureMode::CModeJackOfBladesFlash>::
//   CCountedPointer(T*) 0x008C3260 (out of line), NCreatureMode::CModeJackOfBladesFlash::SetTarget(CThingCreatureBase&) 0x008D7320,
//   CTCCreatureModeManager::AddMode(CCountedPointer<CModeBase>) 0x0073ACC0, CThingAICreature::SuspendAI(bool, void*) 0x00833A10,
//   operator delete 0x00BFE9BC, CCombatActionBase::FinishAction 0x00859A20.
// Shape: the target flag is read without a null test; the target is a named local; the mode manager comes from the
//   unchecked out-parameter lookup; the counted pointer is a named local (ctor out of line) copied by value into AddMode
//   (inline copy: object, count, addref) and released inline at the block end (count block destroy + delete);
//   `this` is spilled to the frame because edi is reused for &PCreature; the player creature is a named local so it is
//   fetched before SuspendAI's argument pushes.
// Respell (agent BEH65, run uJF): the binder of the JackOfBladesFlash class unit. Was a row-local header-less mode class (global
//   CModeJackOfBladesFlash on CModeBase, binding ??0CModeJackOfBladesFlash@@QAE@PAVCThing@@@Z, ?SetTarget@CModeJackOfBladesFlash@@QAEXPAVCThing@@@Z
//   and ??0?$CCountedPointer@UCModeJackOfBladesFlash@@@@QAE@PAUCModeJackOfBladesFlash@@@Z) and row-local CCombatActionBase / CCreatureAction_JackFlash /
//   CThingAICreature models; now the shared headers, the landed CCreatureAction_ScorpionPrepareTailPlunge::FinishAction 0x008C4990 form:
//   engine/NCreatureMode_CModeJackOfBladesFlash.h (opt-in FABLE_RETAIL_CMODEJACKOFBLADESFLASH_UNIT: the PDB ctor (CThing&) and
//   SetTarget(CThingCreatureBase&)), engine/CCreatureAction_JackFlash.h (VIRTUAL_MODEL: FinishAction is slot 4) on engine/CCombatActionBase.h (MELEE:
//   PTarget +0xa8) / engine/CCreatureActionBase.h (PCREATURE +0x08), engine/CThingAICreature.h (DRAINED: ?SuspendAI@CThingAICreature@@QAEX_NPAX@Z),
//   engine/CCountedPointer.h (VISIBLE_CALLED_CTOR: the called ctor 0x008C3260) and engine/CTCCreatureModeManager.h (ADDMODEPOINTER).
#include "fable_compiler.h"
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CCOUNTEDPOINTER_VISIBLE_CALLED_CTOR
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_PCREATURE
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_ADDMODEPOINTER
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CCREATUREACTION_JACKFLASH_VIRTUAL_MODEL
#define FABLE_RETAIL_CCOMBATACTIONBASE_FINISHACTION
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_DRAINED
#define FABLE_RETAIL_CMODEJACKOFBLADESFLASH_UNIT
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CAnimFilterOfGroup.h"
#include "engine/NCreatureMode_CModeJackOfBladesFlash.h"
#include "engine/CCreatureAction_JackFlash.h"

void CCreatureAction_JackFlash::FinishAction()
{
    if (PTarget.Get()->GetTypeFlags() & 8) {
        CThingCreatureBase* target = static_cast<CThingCreatureBase*>(PTarget.Get());
        CTCCreatureModeManager* modes;
        PCreature.Get()->GetTC(TCI_ENTITY_MODE_MANAGER, &modes);
        CCountedPointer<NCreatureMode::CModeJackOfBladesFlash> mode(new NCreatureMode::CModeJackOfBladesFlash(*PCreature.Get()));
        mode->SetTarget(*target);
        modes->AddMode(mode);
        if (PCreature.Get()->GetType() == 1) {
            CThingCreatureBase* creature = PCreature.Get();
            static_cast<CThingAICreature*>(creature)->SuspendAI(true, 0);
        }
    }
    CCombatActionBase::FinishAction();
}
