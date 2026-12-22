// CSalOpenAL::GetALCString(int param) -- alcGetString on the open device: resolve the entry point from the OpenAL module export table on first use, then forward the device and the parameter
// Leaf: ?GetALCString@CSalOpenAL@@AAEPAEH@Z
// Flags: /GS
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C55A60, 50 bytes, thiscall, ret 4. No retail call site and no absolute reference (raw scan):
//   this is an out-of-line copy with no caller left (inferred: the SDK Create path calls the member; retail expands it in line there).
// Name: one-source, GameCODA SDK 2.10 CODAApi.lib Release SalOpenAL.obj ?GetALCString@CSalOpenAL@@AAEPAEH@Z (private member, emitted there as a COMDAT):
//   the same instruction sequence as retail over the row length (50 bytes both, 18 / 18 instructions, 0 structural differences,
//   1 layout-only difference, the displacement of the device handle: +0xFC in retail). It is the only SDK member of its shape; the row
//   pushes "alcGetString" 0x012B8BDC and caches into +0x28. No PDB set names it. Was the stand-in ?GetDeviceString@CAudioContext@@QAEPBDJ@Z
//   on a row-local platform model (NFB31 run alc2).
// Callees: kernel32 GetProcAddress (IAT 0x0143FE44) on the OpenAL module handle +4 (the alc entry points never go through
//   alGetProcAddress), then the resolved entry point (cdecl) with the device handle +0xFC.
// Unit (GEN5, 2026-12-22, kit GEN_SDK_5): 0x00C55DA0 needs the body inline, so its object emits this function too, pick-any; the row is that unit.
#include "../src/compiled/00/c5/CAudioContext_GetPreferredDeviceName_00c55da0.cpp"
