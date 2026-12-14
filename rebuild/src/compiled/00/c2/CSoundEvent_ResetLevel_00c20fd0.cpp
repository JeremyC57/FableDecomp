// Leaf: ?EventStop@CSoundEvent@@UAEXPAUCSoundEventManager@@@Z
// Name (naming follow-on g02, 2026-12-14; was ResetLevel: LHA::CEngine::EventStop (+88, Ego_r.pdb and FableWin.pdb) calls this slot. The PDB stem `Stop` is taken by the
//   landed non-virtual Stop(CSoundEventManager*) 0x00C21620, so the slot carries the engine method's own name.
// Flags: /O2 /Oy /W3
// Descriptive: libpk has no PDB record; the name and its basis are in rebuild/oracles/descriptive_names.tsv.
// Retail: Fable.exe 0x00C20FD0, 5 bytes: vftable 0x012B3674 slot 1, `jmp` to StopPlayback 0x00C20DF0 (a member of this unit).
// Option S member of 00c213c0. Build and link only one production object.
#include "../src/compiled/00/c2/CSoundEvent_UpdateTrackedParameters_00c213c0.cpp"
