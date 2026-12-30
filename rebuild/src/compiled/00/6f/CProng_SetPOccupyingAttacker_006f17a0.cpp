// CProng::SetPOccupyingAttacker(CThingCreatureBase& attacker) -- make the attacker the prong's occupier (released first, then set)
// Leaf: ?SetPOccupyingAttacker@CProng@CDefendingCombatantInfo@@QAEXAAVCThingCreatureBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006F17A0, length 127 bytes.
// Form: an inline member, combat_manager.hpp line 59 (line records of FableWin.pdb).
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer() @ 0x00A01B10, GetPItem @ 0x00A01B50, SetPItem @ 0x00A01B90,
// ~CBaseIntelligentPointer @ 0x00A01C10 (temporary vtable 0x0123E7D8 = CIntelligentPointer<CThingCreatureBase>).
// Layout: Ego_r.pdb CProng: POccupier +0x14.
// Shape: two assignments, a null item and then the attacker.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_PRONG
#define FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_PRONG_SETTERS
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#define FABLE_SIZE_DELETING_DTOR_ITEM CThingCreatureBase
#include "engine/CIntelligentPointer_SizeDeletingDtor.h"   // the deleting destructor 0x004D6915 is size-mode code
#include "engine/CDefendingCombatantInfo.h"

inline void CDefendingCombatantInfo::CProng::SetPOccupyingAttacker(CThingCreatureBase& attacker)
{
    POccupier = 0;
    POccupier = &attacker;
}

namespace {
// Fidelity: scaffolding, not retail: takes the address of the inline member so that this object holds its copy (pick-any). Internal to this file, never called.
void (CDefendingCombatantInfo::CProng::* ReferenceSetPOccupyingAttacker())(CThingCreatureBase&)
{
    return &CDefendingCombatantInfo::CProng::SetPOccupyingAttacker;
}
}
