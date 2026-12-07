// CThingPhysical::PeekLastPos() const -- the thing's last position: its physics component's OldPosition
// Leaf: ?PeekLastPos@CThingPhysical@@QBEABVC3DVector@@XZ
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x006A4D10, 7 bytes: `mov eax,[ecx+60h] ; add eax,18h ; ret` (CThing::PhysicsTC +0x60,
//   CTCPhysicsBase::OldPosition +0x18).
// Identity (two sources): Ego_r.pdb 0x00683D50 / FableWin.pdb 0x01F20580 ?PeekLastPos@CThingPhysical@@QBEABVC3DVector@@XZ (Ego_r order
//   PeekPos 0x00683D40 / PeekLastPos = retail 0x006A4D00 / 0x006A4D10); the landed binders 0x006AD9D0 / 0x00834760 already call it so
//   (reloc_bindings). The twin of the landed PeekPos row 0x006A4D00 (agentNF5's form).
// Name fix (agent BEH32 2026-12-06): was the stand-in `C006a4d10::M` (?M@C006a4d10@@QAEJXZ, catalog CThing::GetLastPosition) over a
//   padded local struct; now the shared retail headers (CThingPhysical.h _PEEKLASTPOS, CTCPhysicsBase.h _LASTPOSITION).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGPHYSICAL_PEEKLASTPOS
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_LASTPOSITION
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingPhysical.h"
#include "engine/CTCPhysicsBase.h"
const C3DVector& CThingPhysical::PeekLastPos() const
{
    return GetPhysicsTC()->GetLastPosition();
}
