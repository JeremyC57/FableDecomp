// MicroThread::MicroThreadInfo::`scalar deleting destructor'(unsigned int flags) -- stores the class vptr (the inline empty destructor), then
//   operator delete when bit 0 of flags is set; returns this
// Leaf: ??_GMicroThreadInfo@MicroThread@@MAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009D85F0, 31 bytes, thiscall, `ret 4`; slot 2 of the retail vftable 0x0129B928 (RTTI .?AVMicroThreadInfo@MicroThread@@).
// Identity (agent DEF67, run mtdb): Ego_r.pdb S_GPROC32 (0x00B2B930, 31 bytes, lib_microthread.obj), FableWin.pdb (0x02F6D5B0) and Ego_d carry ??_GMicroThreadInfo@MicroThread@@MAEPAXI@Z; the Ego_r public is the vector
//   form ??_EMicroThreadInfo@MicroThread@@MAEPAXI@Z (0x00B2B930). ??_G is VC7.1's scalar deleting destructor (GOTCHAS NF424). The destructor is
//   protected (M). Was ??_GMicroThreadInfo@@UAEPAXI@Z (a global-namespace public stand-in class with a MakeOne helper).
// TU: emitted as a pick-any COMDAT beside the vftable by CreateMicroThread 0x009D8710 (the base constructor's dead vptr store), included below with
//   no code of its own (the BEH66 uJB 0x008E3700 form). One retail compiland (Ego_d lib_microthread.obj).
#include "../src/compiled/00/9d/MicroThread_CreateMicroThread_009d8710.cpp"
