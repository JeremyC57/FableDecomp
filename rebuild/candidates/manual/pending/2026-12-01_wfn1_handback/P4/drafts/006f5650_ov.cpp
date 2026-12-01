// CCreatureAction_ScreamerBackOff::CCreatureAction_ScreamerBackOff() -- base CCreatureAction_StrafeBackward() then this class's vtable
// Leaf: ??0CCreatureAction_ScreamerBackOff@@QAE@XZ
// WN1D probe (wfn1 P4, 2026-12-01; overlay ov/5650): the row built from the shared headers (r460c / r456b pattern): the VIRTUAL_MODEL
//   branches of engine/CCreatureAction_ScreamerBackOff.h and engine/CCreatureAction_StrafeBackward.h with nested opt-ins declaring the out-of-line default
//   constructors (FableWin.pdb ??0CCreatureAction_ScreamerBackOff@@QAE@XZ; Ego_r + FableWin ??0CCreatureAction_StrafeBackward@@QAE@XZ 0x008BFD40).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_CCREATUREACTION_STRAFEBACKWARD_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_STRAFEBACKWARD_CTOR
#define FABLE_RETAIL_CCREATUREACTION_SCREAMERBACKOFF_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_SCREAMERBACKOFF_CTOR
#include "engine/CCreatureAction_ScreamerBackOff.h"

CCreatureAction_ScreamerBackOff::CCreatureAction_ScreamerBackOff()
    : CCreatureAction_StrafeBackward()
{
}
