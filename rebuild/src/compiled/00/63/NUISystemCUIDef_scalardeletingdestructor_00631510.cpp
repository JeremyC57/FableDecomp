// NUISystem::CUIDef::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: ~CUIDef 0x006301A0 called
//   out of line, then operator delete when bit 0 of flags is set; returns this
// Leaf: ??_GCUIDef@NUISystem@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00631510, 30 bytes, thiscall, `ret 4`; slot 0 of ??_7CUIDef@NUISystem@@6B@.
// Name (agent DEF13, 2026-12-06, PRIORITY def13): Ego_d.pdb ??_GCUIDef@NUISystem@@UAEPAXI@Z (egod_carved_names; one PDB set: proven; Ego_r.pdb and
//   FableWin.pdb name the slot's ??_ECUIDef@NUISystem@@UAEPAXI@Z, VC7.1's weak alias of ??_G). Was the made-up global
//   ?ScalarDeletingDestructor@CUIDef@@QAEPAXI@Z over a row-local stand-in struct.
// Model: Option S thin row (the 0x004303F0 pattern) of the landed NUISystem::CUIDef::CUIDef 0x0062FE60 (engine/NUISystem_CUIDef.h,
//   FABLE_RETAIL_CUIDEF: ~CUIDef user-declared virtual, out of line at 0x006301A0): its vptr store makes the TU emit ??_7CUIDef@NUISystem@@6B@
//   and this slot-0 ??_G as a pick-any COMDAT in retail's form (byte compare 0 diffs; the owner is unchanged).
#include "../src/compiled/00/62/NUISystemCUIDef_CUIDef_0062fe60.cpp"
