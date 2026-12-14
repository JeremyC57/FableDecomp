// NUISystem::CUIState::NUISystem::CUIState(const CUIStateDef& def) -- copy a UI state from its def: position, zoom, the float colour scaled to bytes, update time, change type/flag and the linear-change flag
// Retail-asm: 0x0052F46A `fstp [esp+14h] ; fld [esp+14h] ; fistp dword ptr [esp]` (x4) -- the engine's inline-assembly ROUND helper: each scaled channel is homed in the dead `def` argument slot and reloaded for a bare dword fistp; VC7.1 C++ `(long)x` calls __ftol2 and /QIfist emits `fistp qword` without the reload.
// Helper (2026-11-03 asm twins): the retail inline-asm block is the shared engine/GFFloatToLongNear.h (two-path: the byte-matching asm, and a FABLE_PORTABLE C++ twin); this row carries no asm of its own.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0052F440, length 183 bytes (`ret 4`; 192 with padding). Constant: 0x01230014 = 255.0f.
// Layout: Ego_r.pdb NUISystem::CUIState (StateChangeFlag +0, StateChangeType +4, Position +8, Zoom +0x10, Colour +0x18, UpdateTime
// +0x1c, LinearChange +0x20); CUIStateDef retail = PDB - 4 (- 8 after its 12-byte vector): StateChangeFlag +0x40,
// StateChangeType +0x44, Position +0x48, Zoom +0x50, Colour (CRGBFloatColour) +0x58, UpdateTime +0x68, LinearChange +0x78.
// Shape: body assignments in retail store order; the colour is built B,G,R,A from the four rounded channels.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   the engine's inline-assembly float-to-long helper, expanded in place (the by-value parameter is homed in a dead slot)
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/006224c0/respell/0052f440 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Flags: /O2 /Oy /W3
// Leaf: ??0CUIState@NUISystem@@QAE@ABVCUIStateDef@1@@Z
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_PDCB_TYPED_MEMBERS
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CRGBCOLOUR_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_CRGBCOLOUR_ORIGINAL_COPY_FORCEINLINE_PASS26
#include "engine/NUISystem_CUIState.h"
#include "stlport/fable_containers.h"
#include "engine/CDefString.h"
#include "engine/CVectorMap.h"
#include "engine/NUISystem_CUIStateDef.h"
#include "engine/GFFloatToLongNear.h"
namespace NUISystem {
CUIState::CUIState(const CUIStateDef& def)
{
    Position = def.Position;
    Zoom = def.Zoom;
    long r = GFFloatToLongNear(def.Colour.R * 255.0f);
    long g = GFFloatToLongNear(def.Colour.G * 255.0f);
    long b = GFFloatToLongNear(def.Colour.B * 255.0f);
    long a = GFFloatToLongNear(def.Colour.A * 255.0f);
    Colour = CRGBColour((unsigned char)r, (unsigned char)g, (unsigned char)b, (unsigned char)a);
    UpdateTime = def.UpdateTime;
    StateChangeType = def.StateChangeType;
    StateChangeFlag = def.StateChangeFlag;
    LinearChange = def.LinearChange;
}
}
