// CCreatureAction_ScorpionTailPlunge::FinishAction() -- when the target's flag bit 3 (+0x6c) is set, put the scorpion king into a new CModeScorpionKingTailPlunge aimed at the action's target through the owner's mode manager; then the base FinishAction
// Leaf: ?FinishAction@CCreatureAction_ScorpionTailPlunge@@UAEXXZ
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008C48A0, length 239 bytes (+ int3 padding), plain `ret` (virtual).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50, CVectorMap::LowerBound @ 0x0040F020 (inlined GetInterface 0x31 =
// CTCCreatureModeManager), operator new @ 0x00BFEA1A (0xbc bytes), NCreatureMode::CModeScorpionKingTailPlunge::CModeScorpionKingTailPlunge(CThing&)
// @ 0x008D81F0 (vtable ctor labelled by its vtable store), CCountedPointer<NCreatureMode::CModeScorpionKingTailPlunge>::CCountedPointer(T*)
// @ 0x008C58F0 (out of line, per-type deleter 0x008C57E0), NCreatureMode::CModeScorpionKingTailPlunge::SetTarget(CThingCreatureBase&) @ 0x008D7430,
// CTCCreatureModeManager::AddMode(CCountedPointer<CModeBase>) @ 0x0073ACC0, operator delete @ 0x00BFE9BC (the count block),
// CCombatActionBase::FinishAction @ 0x00859A20.
// Shape: the twin of 0x008C4990 testing the TARGET's flag; the target is fetched again (ebx), then the UNCHECKED out-parameter GetInterface (the absent path reads the never
// written out pointer from the lookup key's frame word, which the counted-pointer local reuses afterwards); the counted
// pointer is converted into a CCountedPointer<CModeBase> built in the argument area (inline converting copy, add-ref) and
// released inline afterwards (block {refs, __fastcall destroy, object}, freed with operator delete). `this` is spilled to the
// frame across the block (register pressure).
// Layout: the owner (CIntelligentPointer<CThingCreatureBase>) at +8, the target at +0xa8 (retail CCreatureActionBase is 0xa8).
// Naming (NF147, 2026-11-20; q6408): the shared engine/CCountedPointer.h (VISIBLE_CALLED_CTOR) and engine/CTCCreatureModeManager.h
//   (ADDMODEPOINTER, nested CModeBase); 0x0073ACC0 binds the Ego_r.pdb
//   ?AddMode@CTCCreatureModeManager@@QAE_NV?$CCountedPointer@VCModeBase@CTCCreatureModeManager@@@@@Z.
// Naming (wfr3 C18, 2026-12-02): the row-local CCombatActionBase view replaced by engine/CCombatActionBase.h (FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
//   + FINISHACTION, FABLE_RETAIL_CCREATUREACTIONBASE_PCREATURE: PCreature CIntelligentPointer<CThingCreatureBase> +0x08, PTarget
//   CIntelligentPointer<CThing> +0xa8), as the landed twin 0x008C4990 CCreatureAction_ScorpionPrepareTailPlunge::FinishAction. The
//   header-less mode class keeps its row-local declaration (base CModeBase, pad to the 0xbc allocation) under its PDB name
//   NCreatureMode::CModeScorpionKingTailPlunge (Ego_r.pdb creature_modes.obj; Ego_d): the constructor
//   ??0CModeScorpionKingTailPlunge@NCreatureMode@@QAE@AAVCThing@@@Z, ?SetTarget@CModeScorpionKingTailPlunge@NCreatureMode@@QAEXAAVCThingCreatureBase@@@Z
//   and the counted pointer's ??0?$CCountedPointer@VCModeScorpionKingTailPlunge@NCreatureMode@@@@QAE@PAVCModeScorpionKingTailPlunge@NCreatureMode@@@Z.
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
#define FABLE_RETAIL_CCOMBATACTIONBASE_FINISHACTION
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CCombatActionBase.h"

namespace NCreatureMode {
class CModeScorpionKingTailPlunge : public CTCCreatureModeManager::CModeBase {
public:
    CModeScorpionKingTailPlunge(CThing& thing);                 // 0x008D81F0
    void SetTarget(CThingCreatureBase& target);                 // 0x008D7430
    virtual unsigned long GetType() const;
    unsigned char _pad[0xbc - 0x1c];
};
}

class CCreatureAction_ScorpionTailPlunge : public CCombatActionBase {
public:
    virtual void FinishAction();
};

void CCreatureAction_ScorpionTailPlunge::FinishAction()
{
    if (PTarget.Get()->GetTypeFlags() & 8) {
        CThingCreatureBase* target = static_cast<CThingCreatureBase*>(PTarget.Get());
        CTCCreatureModeManager* modeManager;
        PCreature.Get()->GetTC(TCI_ENTITY_MODE_MANAGER, &modeManager);
        CCountedPointer<NCreatureMode::CModeScorpionKingTailPlunge> mode(new NCreatureMode::CModeScorpionKingTailPlunge(*PCreature.Get()));
        mode->SetTarget(*target);
        modeManager->AddMode(mode);
    }
    CCombatActionBase::FinishAction();
}
