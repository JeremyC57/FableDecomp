// MicroThread::MicroThreadInfo::MarkAsDead() -- sets Dead (+0x04)
// Leaf: ?MarkAsDead@MicroThreadInfo@MicroThread@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009D8630, 5 bytes: mov byte ptr [ecx+4],1 ; ret. Slot 0 of the retail vftables 0x0129B928 (MicroThreadInfo) and
//   0x0129B938 (MicroThreadDetails).
// Identity (agent DEF67, run mtdb): Ego_r.pdb (0x00B2B960, 5 bytes) and FableWin.pdb (0x02F6C990) ?MarkAsDead@MicroThreadInfo@MicroThread@@UAEXXZ (Ego_r: between ??_EMicroThreadInfo 0x00B2B930 and
//   CreateMicroThread 0x00B2BAE0, as retail's 0x009D85F0 / 0x009D8630 / 0x009D8710) plus the two retail vftable slots. Was the generated stand-in
//   ?vfunc_0@CClass_009d8630@@UAEXXZ.
// TU: the virtual's COMDAT is emitted by the unit that emits the vftables, CreateMicroThread 0x009D8710, included below with no code of its own
//   (the BEH66 uJB 0x008E3700 form). One retail compiland (Ego_d lib_microthread.obj).
#include "../src/compiled/00/9d/MicroThread_CreateMicroThread_009d8710.cpp"
