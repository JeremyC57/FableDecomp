// MicroThread::MicroThreadReturn() -- where a micro thread's entry function returns to: mark the running thread dead, then sleep for ever
//   (SwitchToMicroThread 0x009D87F0 sees IsDead() and never switches back to it)
// Leaf: ?MicroThreadReturn@MicroThread@@YIXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009D8690, 23 bytes, __fastcall, no arguments, never returns (no `ret`: the body ends in
//   the loop's `jmp`). The `lea ebx,[ebx+0]` at 0x009D869A is VC7.1's /O2 alignment padding for the loop head 0x009D86A0, not code.
// Identity: Ego_r.pdb 0x00B2B9C0 + FableWin.pdb 0x02F6CA60 ?MicroThreadReturn@MicroThread@@YIXXZ, each after MicroThreadSleep and
//   MicroThreadSleep(int) (= retail 0x009D8650 / 0x009D8680); Ego_d.pdb lib_microthread.obj order DeleteMicroThread / MicroThreadSleep /
//   MicroThreadReturn / SwitchToMicroThread; reloc_bindings (CreateMicroThread 0x009D8710 pushes it as the entry's return address).
// Global 0x013CA894 = PActiveScript (R56-4): Ego_d.pdb S_LDATA32 PActiveScript in lib_microthread.obj, type
//   MicroThread::MicroThreadDetails* (one PDB, used as proven). A TU-static of retail's lib_microthread TU, which holds this function,
//   so the row declares it `static` as retail did; VC7.1 names a static datum `_PActiveScript`, the spelling the other binders
//   0x009D87F0 / 0x009D8890 use (run uMT).
// Classes (PDB): MicroThreadInfo = {vptr, bool Dead (+4)}, slot 0 ?MarkAsDead@MicroThreadInfo@MicroThread@@UAEXXZ (0x009D8630,
//   Ego_r + FableWin), slot 1 MicroThreadStackSize, slot 2 the protected virtual dtor (??1MicroThreadInfo@MicroThread@@MAE@XZ);
//   MicroThreadDetails : MicroThreadInfo adds the STLport vector<unsigned char> Stack (+8; 12 bytes in retail), modelled as 0x009D87F0 does.
// Callees: MarkAsDead through slot 0 (`call [eax]`), MicroThreadSleep() 0x009D8650 (the stack switch, engine/MicroThreadSleep.h).
// Pick-any: ?resize@?$vector@EV?$allocator@E@std@@@std@@QAEXI@Z -- unreferenced (only its own .debug$F), comdat_cmp IDENTICAL to the landed emitter 0x009D87F0's copy (EXTRA_RULES 2026-12-18 pick-any debt)
// Option S thin row: lib_microthread.obj holds this function and 0x009D87F0, which sets the file static PActiveScript; the unit 0x009D87F0 defines all three.
#include "../src/compiled/00/9d/MicroThread_SwitchToMicroThread_009d87f0.cpp"
