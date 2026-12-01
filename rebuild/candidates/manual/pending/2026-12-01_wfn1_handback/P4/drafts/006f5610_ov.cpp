// CCreatureAction_ScreamerAdvance::CCreatureAction_ScreamerAdvance() -- base CCreatureAction_StrafeForward() then this class's vtable
// Leaf: ??0CCreatureAction_ScreamerAdvance@@QAE@XZ
// WN1D probe (wfn1 P4, 2026-12-01; overlay ov/5610): the row built from the shared headers (r460c / r456b pattern): the VIRTUAL_MODEL
//   branches of engine/CCreatureAction_ScreamerAdvance.h and engine/CCreatureAction_StrafeForward.h with nested opt-ins declaring the out-of-line default
//   constructors (FableWin.pdb ??0CCreatureAction_ScreamerAdvance@@QAE@XZ; Ego_r + FableWin ??0CCreatureAction_StrafeForward@@QAE@XZ 0x008BFCE0).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_CCREATUREACTION_STRAFEFORWARD_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_STRAFEFORWARD_CTOR
#define FABLE_RETAIL_CCREATUREACTION_SCREAMERADVANCE_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_SCREAMERADVANCE_CTOR
#include "engine/CCreatureAction_ScreamerAdvance.h"

CCreatureAction_ScreamerAdvance::CCreatureAction_ScreamerAdvance()
    : CCreatureAction_StrafeForward()
{
}
