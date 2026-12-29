// CTCTrapBase::IsCurrentTrapToCauseKnockdown() const -- every trap knocks down: `mov al,1 ; ret`.
// Leaf: ?IsCurrentTrapToCauseKnockdown@CTCTrapBase@@QBE_NXZ
// NF37 (2026-11-16): moved off the free `fn_operator` stand-in onto the shared engine/CTCTrapBase.h (Ego_r.pdb 0x0078EF7D / FableWin.pdb
// 0x0266AF4F ?IsCurrentTrapToCauseKnockdown@CTCTrapBase@@QBE_NXZ; the PDB copy is the same 3-byte body inside the CTCTrapBase range).
// Size mode: 0x00787C18 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCTRAPBASE
#include "engine/ETCInterfaceType.h"
#include "engine/CTCTrapBase.h"

bool CTCTrapBase::IsCurrentTrapToCauseKnockdown() const
{
    return true;
}
