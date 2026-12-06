// CParentDefClassBase::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: the implicit
//   ~CParentDefClassBase expanded inline (SubDefInfoMap's vector storage +0x29 `free`d when set, then the inline ~CDefPointeeBase: its vptr
//   0x01230BA0 and ~CResource 0x009FC550), then operator delete when bit 0 of flags is set; returns this
// Leaf: ??_GCParentDefClassBase@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004303F0, 52 bytes, thiscall, `ret 4`; slot 0 of vftable ??_7CParentDefClassBase@@6B@.
// Name (agent DEF10, 2026-12-06, run pdcbG; T3 route4-identity 0x004303F0): FableWin.pdb ??_GCParentDefClassBase@@UAEPAXI@Z (0x01936E00; one
//   PDB set: proven) and the retail RTTI vftable placement (ghidra_out/labels_rtti_port_dtors.tsv). Was
//   ?CMemoryBlock_Destructor@CMemoryBlockOverlay@@QAEPAU1@E@Z over a row-local packed `CMemoryBlockOverlay` (a propagated label) whose two
//   stand-ins gave second names to ~CResource 0x009FC550 (?BaseDestructor@CMemoryBlockOverlay@@QAEXXZ) and to the CDefPointeeBase vftable
//   0x01230BA0 (?PTR__vector_deleting_destructor__01230ba0@@3PAXA); both table lines are this row's only witnesses and go (TABLE_CHANGES).
// Model: Option S thin row (the 0x006A0950 / 0x00B2AB10 pattern): the landed owner 0x00430370 (??0CParentDefClassBase@@QAE@XZ, shared
//   engine/CParentDefClassBase.h with FABLE_RETAIL_CPARENTDEFCLASSBASE: the implicit destructor, typed members) stores the vptr, so its TU
//   emits ??_7CParentDefClassBase@@6B@ and this slot-0 ??_G as a pick-any COMDAT, already in retail's 52-byte form (the owner's own copy and
//   this row's are one COMDAT; the owner is unchanged).
#include "../src/compiled/00/43/CParentDefClassBase_CParentDefClassBase_00430370.cpp"
