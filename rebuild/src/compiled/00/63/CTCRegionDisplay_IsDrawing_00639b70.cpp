// CTCRegionDisplay::IsDrawing() const -- TRUE while the region name is visible: alpha above zero and a non-empty current area name
// Leaf: ?IsDrawing@CTCRegionDisplay@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00639B70, length 33 bytes.
// Callees: CWideString::operator!=(const wchar_t*) const @ 0x0099B150 (on CurrentAreaName, `add ecx,0Ch`), with the pooled
// empty wide literal L"" @ 0x0122D70C.
// Name (LF4 link-first, 2026-12-19): Ego_r.pdb 0x00597370 + FableWin.pdb 0x01F70400 ?IsDrawing@CTCRegionDisplay@@QBE_NXZ (bool), the spelling
//   the retail caller NPlayerGui::CDrawMiniMap::Draw 0x00648820 binds at 0x00639B70; was the same member with a made-up `long` result.
// Form: the in-class body of engine/CTCRegionDisplay.h (FABLE_RETAIL_REGION_DRAW_PASS29 branch, as the landed caller GlobalDraw 0x00639E40
//   includes it), emitted here as a pick-any COMDAT by the address-taking scaffolding helper (EXTRA_RULES "A caller copy identical to a
//   NODUPLICATES home", the r16 / 0x008C3510 form). 0x00639E40 emits the same copy (comdat_cmp IDENTICAL: bytes, L"" and operator!= relocations).
#define FABLE_RETAIL_REGION_DRAW_PASS29
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCREGIONDISPLAY
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCRegionDisplay.h"
namespace {   // Fidelity: scaffolding, not retail (emits the inline member's pick-any COMDAT, as its callers' copies; never called; r16's form)
typedef bool (CTCRegionDisplay::*IsDrawingPtr)() const;
IsDrawingPtr AddressOfIsDrawing() { return &CTCRegionDisplay::IsDrawing; }
}
