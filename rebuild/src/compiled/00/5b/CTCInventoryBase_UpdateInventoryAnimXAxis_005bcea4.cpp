// CTCInventoryBase::UpdateInventoryAnimXAxis() -- eases InventoryAnimXRotationAngleGain toward the right stick's X while the stick is deflected past 0.01, else zeroes it
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BCEA4, length 84 bytes. Frame-pointer size TU: optimize("s", on).
// Callees: CTCInventoryBase::GetRightStickPosition(C2DVector*) @ 0x005BC5C6 (out-pointer to the 8-byte frame local).
// Constants: 0.01f @ 0x01230A5C (dead-zone), 0.1f @ 0x0122EE58 (easing factor); the else arm's 0.0f is a literal `fldz`.
// Retail CTCInventoryBase has no generated engine header; the PDB layout (Ego_r.pdb) shifted down by 4 bytes per
// std::vector before the member (5 vectors: Components, Categories, MenuDisplayListItem, MenuDisplayListCategory,
// ConfiscatedItems) puts InventoryAnimXRotationAngleGain at +0x114 and InventoryAnimZRotationAngleGain at +0x11C.
// Shape: the stick length is computed for the compare only (`fld st(0) ; fcomp ; fstp st(0)`); y*y is multiplied
// first, which VC7.1 does for the source `x*x + y*y` (the right operand of `+` is evaluated first).
// `gain += (x - gain) * 0.1f` forms `lea eax,[esi+114h]` because the member is addressed three times.
// NF419 (2026-11-25): no `#pragma optimize("y", off)`: the leaf is byte- and relocation-identical without it (size mode keeps
//   its frame); it only framed end-of-TU template and compiler-generated copies (each copy checked in the T3 nf416 audit).
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   Naming (NF438 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3):
//   0x005BC5C6 ?GetRightStickPosition@CTCInventoryBase@NInventory@@QAEXAAVC2DVector@@@Z (was ?GetRightStickPosition@NInventory::CTCInventoryBase@@QAEXPAVC2DVector@@@Z)
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/005bcea4 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?UpdateInventoryAnimXAxis@CTCInventoryBase@NInventory@@QAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_C2DVECTOR
#include "engine/C2DVector.h"
#include "engine/CDefPointer.h"
#include "engine/NInventory_CTCInventoryBase.h"
#include <math.h>

#pragma optimize("s", on)
void NInventory::CTCInventoryBase::UpdateInventoryAnimXAxis()
{
    C2DVector stick;
    GetRightStickPosition(stick);
    if (sqrtf(stick.X * stick.X + stick.Y * stick.Y) > 0.01f)
        InventoryAnimXRotationAngleGain += (stick.X - InventoryAnimXRotationAngleGain) * 0.1f;
    else
        InventoryAnimXRotationAngleGain = 0.0f;
}
