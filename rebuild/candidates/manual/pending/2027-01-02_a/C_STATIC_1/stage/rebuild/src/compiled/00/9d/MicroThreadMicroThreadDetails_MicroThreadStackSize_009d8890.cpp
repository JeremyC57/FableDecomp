// MicroThread::MicroThreadDetails::MicroThreadStackSize() const -- bytes of saved stack this micro thread holds (0 while it runs)
// Leaf: ?MicroThreadStackSize@MicroThreadDetails@MicroThread@@UBEIXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009D8890, 18 bytes, plain `ret` (__fastcall, no arguments).
// Name: vtable 0x0129B938 slot 1; FableWin.pdb lists ?MicroThreadStackSize@MicroThreadDetails@MicroThread@@UBEIXZ.
// The vtable: slot 0 MarkAsDead (inherited from MicroThreadInfo, 0x009D8630 `mov byte [ecx+4],1`), slot 1 this,
// slot 2 the scalar deleting dtor 0x009D88B0. Ego_r.pdb: MicroThreadInfo { vptr; bool Dead +4 },
// MicroThreadDetails : MicroThreadInfo { vector<unsigned char> Stack +8 } (retail STLport vector, 12 bytes).
// Globals: the active micro thread 0x013CA894 = PActiveScript (GetActiveMicroThread 0x009D8620 returns it; the switch code at
// 0x009D8818 stores it). The active thread's stack is the live one, so it holds no saved copy (`xor eax,eax`);
// otherwise Stack.size() = _M_finish - _M_start (+0x0c minus +0x08).
// PActiveScript (R56-4, agent BEH62): Ego_d.pdb S_LDATA32 PActiveScript in lib_microthread.obj, type MicroThread::MicroThreadDetails*
//   (one PDB, used as proven; the Anniversary PDB has the same record). LDATA32 = a TU-static of retail's lib_microthread TU, which
//   also holds this function, so the row declares it `static` as retail did; VC7.1 names a static datum `_PActiveScript` (C form),
//   the one spelling every binder of 0x013CA894 uses (0x009D87F0 needs the static for its store to sink; this row's load is unchanged).
// Pick-any: ?resize@?$vector@EV?$allocator@E@std@@@std@@QAEXI@Z -- unreferenced (only its own .debug$F), comdat_cmp IDENTICAL to the landed emitter 0x009D87F0's copy (EXTRA_RULES 2026-12-18 pick-any debt)
// Option S thin row: lib_microthread.obj holds this function and 0x009D87F0, which sets the file static PActiveScript; the unit 0x009D87F0 defines all three.
#include "../src/compiled/00/9d/MicroThread_SwitchToMicroThread_009d87f0.cpp"
