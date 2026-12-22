// CSalOpenAL::Suspend() -- alcSuspendContext on the platform's context: resolve the entry point on first use from the OpenAL module export table, call it, and record that the context is suspended
// Leaf: ?Suspend@CSalOpenAL@@AAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C4D790, 50 bytes, thiscall, plain ret. One retail call site: 0x00C4DC40 (its second use; the first is expanded in line).
// Name: slot-position / shape (SDK 2.10 fork; body differs). GameCODA SDK 2.10 CODAApi.lib Release SalOpenAL.obj defines the private
//   ?Suspend@CSalOpenAL@@AAEXXZ: 43 bytes against retail's 50, 16 of retail's 17 instructions, 1 structural difference (retail also
//   stores `true` into the suspended flag +0x1B0, a member the SDK class does not have). It resolves the same string,
//   "alcSuspendContext" 0x012B8790, into the same slot, +0x1C (SDK m_pSuspendContext). The virtual ProcessStart 0x00C55FE0 is this body
//   expanded in line. No PDB set names it. Was the stand-in ?Suspend@CAudioContext@@QAEXXZ on a row-local platform model (NFB33 run buf).
// Callees: kernel32 GetProcAddress (IAT 0x0143FE44) on the module handle +4 (never through alGetProcAddress: an alc entry point); then the
//   resolved entry point (cdecl) with the context +0x100.
// Unit (GEN5, 2026-12-22, kit GEN_SDK_5): 0x00C4D9B0 needs the body inline, so its object emits this function too, pick-any; the row is that unit.
#include "../src/compiled/00/c4/CAudioBuffer_Destroy_00c4d9b0.cpp"
