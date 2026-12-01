// CTCTrapBase::ManualReset() -- reset the trap by script, but only while it is active
// Leaf: ?ManualReset@CTCTrapBase@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00787C0C, 12 bytes (unaligned start: size-optimised trap TU):
//   cmp byte ptr [ecx+58h],0 ; je +5 ; jmp CTCTrapBase::Reset ; ret
// Identity: Ego_r.pdb / FableWin.pdb ?ManualReset@CTCTrapBase@@QAEXXZ (public); the trap's manual controls sit together here --
//   ManualDeactivate 0x00787BFE (`Active = false; Reset();`), ManualActivate 0x00787C07 (`Active = true`) and this one.
// Callee: CTCTrapBase::Reset() @ 0x00787BF1 (Ego_r.pdb ?Reset@CTCTrapBase@@IAEXXZ, protected; tail jump).
// Layout: the shared engine/CTCTrapBase.h (Active +0x58, sizeof 0x60 asserted).
// wfn2 WN2A (2026-12-01): moved off the free __fastcall stand-in CTCTrapBase_ManualReset / extern "C" Cleanup (a made-up name for
//   0x00787BF1) onto engine/CTCTrapBase.h (T3 nf309 0x00787BF1): self ?CTCTrapBase_ManualReset@@YIXPAVCTCTrapBase@@PAX@Z ->
//   ?ManualReset@CTCTrapBase@@QAEXXZ, callee @Cleanup@8 -> ?Reset@CTCTrapBase@@IAEXXZ.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCTRAPBASE
#include "engine/ETCInterfaceType.h"
#include "engine/CTCTrapBase.h"
#pragma optimize("s", on)

void CTCTrapBase::ManualReset()
{
    if (Active)
        Reset();
}
