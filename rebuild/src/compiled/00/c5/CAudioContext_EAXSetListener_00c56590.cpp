// CSalOpenAL::EAX3SetGlobal(unsigned int property, void* value, unsigned int size) -- EAXSet on the EAX 3.0 listener property set ?SAL_EAX30_ListenerProperties@@3U_GUID@@B 0x012BEE90 with no source, through the header inlines EAXSetGlobal and EAXSet (expanded here)
// Leaf: ?EAX3SetGlobal@CSalOpenAL@@QAEHIPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C56590, 64 bytes, thiscall, ret 0Ch. No retail call site and no absolute reference (raw scan):
//   this is the out-of-line copy of an SDK header inline that the callers expand.
// Name: one-source, GameCODA SDK 2.10 CODAApi.lib Release SalOpenAL.obj ?EAX3SetGlobal@CSalOpenAL@@QAEHIPAXI@Z (an SDK header inline emitted there as a COMDAT):
//   the same instruction sequence as retail over the row length (64 bytes both, 20 / 20 instructions, 0 structural differences,
//   3 layout-only differences: the entry-point slots sit 4 bytes higher in retail). No other SDK member has this shape: it pushes the property-set address 0x012BEE90 and "EAXSet" 0x012B8B80, slot +0xF0.
//   No PDB set names it. Was the stand-in ?EAXSetListener@CAudioContext@@QAEJKPAXK@Z on a row-local platform model (NFB31 run eaxb).
// Callees: ?ALGetProcAddress@CSalOpenAL@@QAEPAXPAE@Z 0x00C4D740 (was the stand-in ?GetProcAddress@CAudioContext@@QAEPAXPBD@Z here), then
//   the resolved entry point (cdecl, five arguments).
// Unit (GEN5, 2026-12-22, kit GEN_SDK_5): 0x00C568F0 needs the body inline, so its object emits this function too, pick-any; the row is that unit.
#include "../src/compiled/00/c5/CAudioContext_InitialiseListener_00c568f0.cpp"
