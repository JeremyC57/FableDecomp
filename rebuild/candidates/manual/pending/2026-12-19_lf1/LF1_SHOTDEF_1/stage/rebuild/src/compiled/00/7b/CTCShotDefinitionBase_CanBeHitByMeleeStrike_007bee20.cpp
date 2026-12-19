// NThingShot::CTCShotDefinitionBase::IsBlockable -- LF1 link-first respell (group 1)
// Leaf: ?IsBlockable@CTCShotDefinitionBase@NThingShot@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007BEE20
// Name (LF1 link-first, 2026-12-19): Ego_r.pdb 0x007BDD00 + FableWin.pdb 0x026FBA40 ?IsBlockable@CTCShotDefinitionBase@NThingShot@@QBE_NXZ (PShotDef +0x38 -> CThingShotDef::IsBlockable +0x91; Ego_r CThingShotDef IsBlockable +0x95 with the 16-byte vector).
//   Was the stand-in `CanBeHitByMeleeStrike` (made-up CTCShotDefinitionBase view).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_MOVEMENT
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_ISBLOCKABLE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/NThingShot_CTCShotDefinitionBase.h"
#include "engine/CThingShotDef.h"

bool NThingShot::CTCShotDefinitionBase::IsBlockable() const
{
    return PShotDef->IsBlockable;
}
