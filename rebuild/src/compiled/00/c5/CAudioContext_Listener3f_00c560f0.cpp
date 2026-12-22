// CSalOpenAL::Listener3f(int param, float value1, float value2, float value3) -- alListener3f: set a three-float property of the listener: resolve and cache the OpenAL entry point on first use (through alGetProcAddress when the platform runs on the router, else GetProcAddress on the OpenAL module), then forward the four arguments
// Leaf: ?Listener3f@CSalOpenAL@@QAEXHMMM@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C560F0, 84 bytes, thiscall, ret 10h. No retail call site and no absolute reference (raw scan):
//   this is the out-of-line copy of an SDK header inline that the callers expand.
// Name: one-source, GameCODA SDK 2.10 CODAApi.lib Release SalOpenAL.obj ?Listener3f@CSalOpenAL@@QAEXHMMM@Z (an SDK header inline emitted there as a
//   COMDAT): the same instruction sequence as retail over the row length (84 bytes both, 27 / 27 instructions, 0 structural
//   differences, 1 layout-only difference: m_bRouter +0x100 v +0x104). No other SDK member has this shape; the row pushes "alListener3f" 0x012B8C5C and caches into +0x98.
//   No PDB set names it. Was the stand-in ?Listener3f@CAudioContext@@QAEXJMMM@Z on a row-local platform model (NFB31 run lst3).
// Callees: ?ALGetProcAddress@CSalOpenAL@@QAEPAXPAE@Z 0x00C4D740 (was the stand-in ?GetProcAddress@CAudioContext@@QAEPAXPBD@Z here) and
//   kernel32 GetProcAddress (IAT 0x0143FE44), both through the header's private inline GetALProcAddress.
// Unit (GEN5, 2026-12-22, kit GEN_SDK_5): 0x00C568F0 needs the body inline, so its object emits this function too, pick-any; the row is that unit.
#include "../src/compiled/00/c5/CAudioContext_InitialiseListener_00c568f0.cpp"
