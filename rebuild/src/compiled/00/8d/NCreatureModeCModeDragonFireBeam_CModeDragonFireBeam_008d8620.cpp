// NCreatureMode::CModeDragonFireBeam::CModeDragonFireBeam(CThing&) -- CModeDragonHover(thing), Timer 0, empty beam-effect pointer, then the hover filter re-assigned to "FIRE_BEAM"
// Leaf: ??0CModeDragonFireBeam@NCreatureMode@@QAE@AAVCThing@@@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) @ 0x008D8620, 191 bytes (`ret 4`). Vtable 0x01285900 (NCreatureMode::CModeDragonFireBeam).
// Callees: NCreatureMode::CModeDragonHover::CModeDragonHover(CThing&) 0x00741B60 (landed);
// CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10; CCharString(const char*, long) 0x0099EBF0,
// CCharString() 0x0099E4B0, operator= 0x0099EFB0, ~CCharString 0x0099EAE0; CRC 0x004014A0.
// Layout (PDB CModeDragonFireBeam 0x94): CModeDragonHover 0x80 (Filter +0x68: CAnimFilterOfGroup), Timer +0x80,
// PBeamWeaponEffect +0x84 (CIntelligentPointer<CThing>, vtable 0x01238C6C), LastExplodeFrame +0x8c, BeamActive +0x90.
// Shape: Timer is an init-list member (stored before the pointer's base ctor); the body assigns a whole
// CAnimFilterOfGroup temporary to the inherited Filter: the temporary is built in the frame (derived vptr
// 0x01267568 only -- the CAnimFilter base store is dead), copied by the implicit memberwise operator=
// (CCharString operator= + the CRC word, no vptr copy), then destroyed: the implicit CAnimFilterOfGroup
// dtor runs ~Group and the inline user ~CAnimFilter() stores the base vtable 0x0122FFCC; the literal's
// implicit CCharString conversion temporary dies last.
// Class (account C, 2026-12-24): the shared engine/NCreatureMode_CModeDragonFireBeam.h in place of the local copies; the class table 0x01285900 has retail's 12 slots.
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
#include "engine/NCreatureMode_CModeDragonFireBeam.h"
namespace NCreatureMode {
CModeDragonFireBeam::CModeDragonFireBeam(CThing& thing)
    : CModeDragonHover(thing), Timer(0)
{
    Filter = CAnimFilterOfGroup("FIRE_BEAM");   // literal @ 0x012858F0
}
}
