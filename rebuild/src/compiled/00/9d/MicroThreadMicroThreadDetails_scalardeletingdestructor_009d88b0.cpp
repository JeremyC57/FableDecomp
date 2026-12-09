// MicroThread::MicroThreadDetails::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor:
//   ~MicroThreadDetails 0x009D88D0, then operator delete when bit 0 of flags is set; returns this
// Leaf: ??_GMicroThreadDetails@MicroThread@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009D88B0, 30 bytes, thiscall, `ret 4`; vftable 0x0129B938 slot 2 (RTTI .?AVMicroThreadDetails@MicroThread@@).
// Identity (agent DEF67, run mtd): slot 2 of the class's retail vftable (slot 0 MarkAsDead 0x009D8630, slot 1 MicroThreadStackSize 0x009D8890);
//   FableWin.pdb ??_GMicroThreadDetails@MicroThread@@UAEPAXI@Z (0x02F6D620, between MicroThreadStackSize 0x02F6D5F0 and ??1 0x02F6D660, as retail's
//   0x009D8890 / 0x009D88B0 / 0x009D88D0); Ego_r.pdb lists the vector form ??_E (0x00B2BC10). ??_G is VC7.1's scalar deleting destructor (no vector form
//   in retail, GOTCHAS NF424). Was ?MicroThreadDetails_scalar_deleting_destructor@@YIPAXPAUMicroThreadDetails@@HI@Z (a made-up free __fastcall stand-in).
// TU: VC7.1 emits ??_GMicroThreadDetails@MicroThread@@UAEPAXI@Z as a pick-any COMDAT beside the vtable, only in a TU whose code stores the vptr:
//   CreateMicroThread 0x009D8710 (`new MicroThreadDetails`), included below with no code of its own (the BEH66 uJB 0x008E3700 form). One retail
//   compiland (Ego_d lib_microthread.obj).
#include "../src/compiled/00/9d/MicroThread_CreateMicroThread_009d8710.cpp"
