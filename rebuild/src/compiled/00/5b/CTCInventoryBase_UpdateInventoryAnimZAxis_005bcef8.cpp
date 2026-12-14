// CTCInventoryBase::UpdateInventoryAnimZAxis() -- eases InventoryAnimZRotationAngleGain toward the right stick's Y while the stick is deflected past 0.01, else zeroes it
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BCEF8, length 84 bytes. Frame-pointer size TU: optimize("s", on).
// The catalog label "UpdateInventoryAnimXAxis" is propagated from the byte-twin 0x005BCEA4; this body writes +0x11C
// (InventoryAnimZRotationAngleGain) from the stick's Y, so it is the Z-axis sibling (PDB: EnableAnimXAxis / EnableAnimZAxis).
// Callees: CTCInventoryBase::GetRightStickPosition(C2DVector*) @ 0x005BC5C6.
// Constants: 0.01f @ 0x01230A5C, 0.1f @ 0x0122EE58; the else arm's 0.0f is a literal `fldz`.
// Retail CTCInventoryBase: no engine header; PDB layout minus 4 bytes per preceding std::vector (see 0x005BCEA4).
// Shape: x*x is multiplied first here, i.e. the source sum is `y*y + x*x` (VC7.1 evaluates the right operand first).
// NF419 (2026-11-25): no `#pragma optimize("y", off)`: the leaf is byte- and relocation-identical without it (size mode keeps
//   its frame); it only framed end-of-TU template and compiler-generated copies (each copy checked in the T3 nf416 audit).
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   Naming (NF438 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3):
//   0x005BC5C6 ?GetRightStickPosition@CTCInventoryBase@NInventory@@QAEXAAVC2DVector@@@Z (was ?GetRightStickPosition@NInventory::CTCInventoryBase@@QAEXPAVC2DVector@@@Z)
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/005bcef8 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?UpdateInventoryAnimZAxis@CTCInventoryBase@NInventory@@QAEXXZ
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
void NInventory::CTCInventoryBase::UpdateInventoryAnimZAxis()
{
    C2DVector stick;
    GetRightStickPosition(stick);
    if (sqrtf(stick.Y * stick.Y + stick.X * stick.X) > 0.01f)
        InventoryAnimZRotationAngleGain += (stick.Y - InventoryAnimZRotationAngleGain) * 0.1f;
    else
        InventoryAnimZRotationAngleGain = 0.0f;
}
