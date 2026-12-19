// CTCActionUseBase::SnapsToActionPoint() const -- whether a creature using this object snaps to its action point (PActionUseDef->SnapToActionPoint)
// Leaf: ?SnapsToActionPoint@CTCActionUseBase@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007EABE0, 7 bytes (`mov eax,[ecx+0Ch] ; mov al,[eax+2Ch] ; ret`).
// Name (CX1 link-first, 2026-12-19): Ego_r.pdb 0x007E4B50 + FableWin.pdb 0x02540030 ?SnapsToActionPoint@CTCActionUseBase@@QBE_NXZ; the
//   body returns CActionUseDef::SnapToActionPoint (+0x2C, engine/CActionUseDef.h) through PActionUseDef (+0x0C). Its caller 0x0069FCE0
//   uses the result to align a creature to the interaction dummy.
//   Now the member on the shared engine/CTCActionUseBase.h (FABLE_RETAIL_CTCACTIONUSEBASE_SNAPSTOACTIONPOINT, declaration only).
//   Was a free __fastcall stand-in over a made-up shot-definition view (a propagated label), a spelling another row also defined.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CACTIONUSEDEF_VIRTUAL_MODEL
#define FABLE_RETAIL_CTCACTIONUSEBASE_SNAPSTOACTIONPOINT
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CActionUseDef.h"
#include "engine/CTCActionUseBase.h"

bool CTCActionUseBase::SnapsToActionPoint() const
{
    return PActionUseDef->SnapToActionPoint;
}
