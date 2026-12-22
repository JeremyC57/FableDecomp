// CSalOpenAL::IsALCExtensionPresent(const char* name) -- alcIsExtensionPresent on the open device: resolve the entry point from the OpenAL module export table on first use (false when the module has none), then test the result against 1
// Leaf: ?IsALCExtensionPresent@CSalOpenAL@@AAE_NPBD@Z
// Flags: /GS
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C55A10, 67 bytes, thiscall, ret 4. No retail call site and no absolute reference (raw scan):
//   this is an out-of-line copy with no caller left (inferred: the SDK Create path calls the member; retail expands it in line there).
// Name: one-source, GameCODA SDK 2.10 CODAApi.lib Release SalOpenAL.obj ?IsALCExtensionPresent@CSalOpenAL@@AAE_NPBD@Z (private member, emitted there as a COMDAT):
//   the same instruction sequence as retail over the row length (67 bytes both, 27 / 27 instructions, 0 structural differences,
//   1 layout-only difference, the displacement of the device handle: +0xFC in retail). It is the only SDK member of its shape; the row
//   pushes "alcIsExtensionPresent" 0x012B8BC4 and caches into +0x24. No PDB set names it. Was the stand-in ?IsDeviceExtensionPresent@CAudioContext@@QAE_NPBD@Z
//   on a row-local platform model (NFB31 run alc2).
// Callees: kernel32 GetProcAddress (IAT 0x0143FE44) on the OpenAL module handle +4 (the alc entry points never go through
//   alGetProcAddress), then the resolved entry point (cdecl) with the device handle +0xFC.
// Unit (GEN5, 2026-12-22, kit GEN_SDK_5): 0x00C55DA0 needs the body inline, so its object emits this function too, pick-any; the row is that unit.
#include "../src/compiled/00/c5/CAudioContext_GetPreferredDeviceName_00c55da0.cpp"
