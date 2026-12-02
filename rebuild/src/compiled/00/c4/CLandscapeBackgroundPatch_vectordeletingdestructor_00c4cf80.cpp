// CCodaObject::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: the out-of-line
//   ~CCodaObject 0x00C4CF40, then CCodaObjectBase::operator delete (CodaFree 0x00C3C370) when bit 0 of flags is set; returns this
// Leaf: ??_GCCodaObject@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C4CF80, 30 bytes, thiscall, `ret 4`; the one slot of the CCodaObject vftable 0x012B8778.
// Name (wfn4 F-N2-4; was the free stand-in ?VecDel@T@@QAEPAXI@Z, catalog CLandscapeBackgroundPatch::`vector deleting destructor'):
//   ??_GCCodaObject@@UAEPAXI@Z, the scalar deleting destructor VC7.1 emits for the GameCODA SDK class (engine/CCodaObject.h; no PDB:
//   one-source, DESCRIPTIVE line with ??1CCodaObject@@UAE@XZ).
// TU: VC7.1 emits it as a pick-any COMDAT beside the vftable in the TU that stores the vptr: 0x00C4CF40 ??1CCodaObject@@UAE@XZ (its
//   first store is 0x012B8778), so this function is produced by that translation unit, included below with no code of its own (the
//   Option S thin-row form of 0x00453BA8).
#include "../src/compiled/00/c4/CVtable012B8778_CVtable012B8778_00c4cf40.cpp"
