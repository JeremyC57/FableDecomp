// CVsyncCallbackTimer::GetInfo() -- snapshot the vsync timer: CPU frame count and time stamps from the timer globals, GPU time stamps and frame count from the current GPU record (read under its interlocked busy counter), returned by value
// Leaf: ?GetInfo@CVsyncCallbackTimer@@QAE?AUCVsyncCallbackTimerInfo@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009F7050, length 138 bytes (+ int3 padding), `ret 4` (hidden result pointer).
// PDB: ?GetInfo@CVsyncCallbackTimer@@QAE?AUCVsyncCallbackTimerInfo@@XZ (Ego_r.pdb name set + reloc_bindings.tsv; NOT const --
//   the earlier attempt's `const` mangled QBE). CVsyncCallbackTimerInfo is a struct (U) in the mangling.
// Callees: InterlockedIncrement (IAT 0x0143FD34) / InterlockedDecrement (IAT 0x0143FD38) on the record's busy word;
//   CVsyncCallbackTimerInfo::CVsyncCallbackTimerInfo @ 0x009F7020 (landed; optimised out-of-line inline ctor).
// Data (C32X k1 respell, 2026-12-12): the five private statics of CVsyncCallbackTimer, named in both PDBs (S_PUB32 + LF_STMEMBER):
//   GPUBlocks 0x013CB4B0 (volatile CGPUInfoBlock[2], 0x18 bytes each: GPUTimeStamp +0, GPUPrevTimeStamp +8, GPUFrameCount +0x10,
//   Locked +0x14) indexed by LatestBlockIndex 0x013CB4F4; CPUTimeStamp 0x013CB4E0, CPUPrevTimeStamp 0x013CB4E8, CPUFrameCount
//   0x013CB4F0. They replace the descriptive g_Vsync* globals (one address, one name: the same statics 0x009F70E0 and the Codex
//   row 0x009F73C0 OnPostSwapScreens use). Locals: Ego_d names the block pointer `block` and the result `info`.
// Layout: CVsyncCallbackTimer (Ego_r.pdb names): Device +0, FreeQueoryObjects +4, PendingQueories +8 (4-byte STLport lists),
//   PendingFrame +0xc, FinishedFrame +0x10; `this` is homed but unused. Class and record from engine/CVsyncCallbackTimer.h (RP1).
// Shape: the vsync TU is unoptimised (`#pragma optimize("", off)`, like its landed siblings 0x009F73A0 / 0x009F7250): every
//   value goes through memory and the 48-byte result is copied out with `rep movsd`. The /Od frame (info at ebp-0x30, record
//   pointer at ebp-0x34, `this` ebp-0x38, `sub esp,38h`) needs BOTH locals at function scope (an inner `{ }` around `info`
//   moves the pointer to ebp-4 and pads the frame to 0x3C) AND a local name whose symbol-table order puts it below `info`:
//   VC7.1 /Od lays out locals by NAME (hash order), not declaration order -- `pRecord`, `r`, `gpu` give retail's frame,
//   `record`, `rec`, `timeRecord` give the 0x3C frame. Ego_d's own spelling `block` gives retail's frame (checked against HEAD's object).
extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(long volatile* addend);   // IAT 0x0143FD34
extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(long volatile* addend);   // IAT 0x0143FD38

#define FABLE_RETAIL_CVSYNCCALLBACKTIMER_GETINFO
#define FABLE_RETAIL_CVSYNCCALLBACKTIMER_STATICS
#include "engine/CVsyncCallbackTimer.h"            // CVsyncCallbackTimerInfo (48 bytes, Ego_r.pdb; ctor 0x009F7020), GetInfo, the statics

#pragma optimize("", off)
CVsyncCallbackTimerInfo CVsyncCallbackTimer::GetInfo()
{
    volatile CGPUInfoBlock* block = &GPUBlocks[LatestBlockIndex];
    InterlockedIncrement(&block->Locked);
    CVsyncCallbackTimerInfo info;
    info.CPUFrameCount = CPUFrameCount;
    info.GPUFrameCount = block->GPUFrameCount;
    info.CPUTimeStamp = CPUTimeStamp;
    info.CPUPrevTimeStamp = CPUPrevTimeStamp;
    info.GPUTimeStamp = block->GPUTimeStamp;
    info.GPUPrevTimeStamp = block->GPUPrevTimeStamp;
    InterlockedDecrement(&block->Locked);
    return info;
}
#pragma optimize("", on)
