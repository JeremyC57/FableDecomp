// CSalOpenAL::DistanceModel(int model) -- alDistanceModel: select the distance attenuation model: resolve and cache the OpenAL entry point on first use (through alGetProcAddress when the platform runs on the router, else GetProcAddress on the OpenAL module), then forward the argument
// Leaf: ?DistanceModel@CSalOpenAL@@QAEXH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C56150, 69 bytes, thiscall, ret 4. No retail call site and no absolute reference (raw scan):
//   this is the out-of-line copy of an SDK header inline that the callers expand.
// Name: one-source, GameCODA SDK 2.10 CODAApi.lib Release SalOpenAL.obj ?DistanceModel@CSalOpenAL@@QAEXH@Z (an SDK header inline emitted there as a
//   COMDAT): the same instruction sequence as retail over the row length (69 bytes both, 21 / 21 instructions, 0 structural
//   differences, 1 layout-only difference: m_bRouter +0x100 v +0x104). The SDK members GetString / SourceRewind are the same shape; what tells this row from them is the string it pushes, "alDistanceModel" 0x012B8C6C, and the slot it caches into, +0xD4.
//   No PDB set names it. Was the stand-in ?DistanceModel@CAudioContext@@QAEXJ@Z on a row-local platform model (NFB31 run lst3).
// Callees: ?ALGetProcAddress@CSalOpenAL@@QAEPAXPAE@Z 0x00C4D740 (was the stand-in ?GetProcAddress@CAudioContext@@QAEPAXPBD@Z here) and
//   kernel32 GetProcAddress (IAT 0x0143FE44), both through the header's private inline GetALProcAddress.
// Unit (GEN5, 2026-12-22, kit GEN_SDK_5): 0x00C568F0 needs the body inline, so its object emits this function too, pick-any; the row is that unit.
#include "../src/compiled/00/c5/CAudioContext_InitialiseListener_00c568f0.cpp"
