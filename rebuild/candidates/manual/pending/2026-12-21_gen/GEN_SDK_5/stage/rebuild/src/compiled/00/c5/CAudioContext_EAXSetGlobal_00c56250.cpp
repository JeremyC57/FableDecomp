// CSalOpenAL::EAXSetGlobal(const GUID* guid, unsigned int property, void* value, unsigned int size) -- EAXSet on a property set with no source (source 0), through the header inline EAXSet (expanded here)
// Leaf: ?EAXSetGlobal@CSalOpenAL@@QAEHPBU_GUID@@IPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C56250, 64 bytes, thiscall, ret 10h. No retail call site and no absolute reference (raw scan):
//   this is the out-of-line copy of an SDK header inline that the callers expand.
// Name: one-source, GameCODA SDK 2.10 CODAApi.lib Release SalOpenAL.obj ?EAXSetGlobal@CSalOpenAL@@QAEHPBU_GUID@@IPAXI@Z (an SDK header inline emitted there as a COMDAT):
//   the same instruction sequence as retail over the row length (64 bytes both, 21 / 21 instructions, 0 structural differences,
//   3 layout-only differences: the entry-point slots sit 4 bytes higher in retail). The SDK member EAXGetGlobal is the same shape; what tells this row from it is the string it pushes, "EAXSet" 0x012B8B80, and the slot it caches into, +0xF0.
//   No PDB set names it. Was the stand-in ?EAXSetGlobal@CAudioContext@@QAEJPBXKPAXK@Z on a row-local platform model (NFB31 run eaxb).
// Callees: ?ALGetProcAddress@CSalOpenAL@@QAEPAXPAE@Z 0x00C4D740 (was the stand-in ?GetProcAddress@CAudioContext@@QAEPAXPBD@Z here), then
//   the resolved entry point (cdecl, five arguments).
// Unit (GEN5, 2026-12-22, kit GEN_SDK_5): 0x00C568F0 needs the body inline, so its object emits this function too, pick-any; the row is that unit.
#include "../src/compiled/00/c5/CAudioContext_InitialiseListener_00c568f0.cpp"
