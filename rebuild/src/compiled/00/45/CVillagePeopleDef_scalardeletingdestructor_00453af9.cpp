// CVillagePeopleDef::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: the out-of-line
//   ~CVillagePeopleDef 0x00453B15, then operator delete when bit 0 of flags is set; returns this
// Leaf: ??_GCVillagePeopleDef@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00453AF9, 28 bytes, thiscall, `ret 4`; vftable 0x01232C4C slot 0 (RTTI .?AVCVillagePeopleDef@@).
// Name (wfh5 F-WN3A-1; draft wfn3 F-B1-4): Ego_r.pdb + FableWin.pdb ??_G; Ego_d carved ??_E, the vftable slot spelling. Was a stand-in calling a stand-in destructor spelling; now the
//   member VC7.1 emits for the shared header class (engine/CVillagePeopleDef.h under FABLE_RETAIL_CVILLAGEPEOPLEDEF_VIRTUAL_DECLS), calling ??1CVillagePeopleDef@@UAE@XZ (the self of 0x00453B15).
// TU: VC7.1 emits ??_GCVillagePeopleDef@@UAEPAXI@Z as a pick-any COMDAT beside the vtable, only in a TU whose code stores the vptr.
//   0x004525B3 ??0CVillagePeopleDef@@QAE@XZ stores vftable 0x01232C4C, so this function is produced by that translation unit,
//   included below with no code of its own (the nf251 0x00B2AB10 / Option S thin-row pattern, NF422 ctor-owned units).
#include "../src/compiled/00/45/CVillagePeopleDef_CVillagePeopleDef_004525b3.cpp"
