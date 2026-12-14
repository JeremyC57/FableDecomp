// Leaf: ?QueryPlaying@CSoundEvent@@UAE_NPAUCSoundEventManager@@@Z
// Name (naming follow-on g02, 2026-12-14; was QueryAudible: LHA::CEngine::EventGetState (+116) calls this slot first and returns E_STATE_INVALID when it is false.
//   It forwards to IsPlaying 0x00C20C10 (was IsAudible; it tests the playback position, not a gain).
// Flags: /O2 /Oy /W3
// Descriptive: libpk has no PDB record; the name and its basis are in rebuild/oracles/descriptive_names.tsv.
// Retail: Fable.exe 0x00C20FE0, 5 bytes: vftable 0x012B3674 slot 11, `jmp` to IsPlaying 0x00C20C10 (a window row outside the unit).
// Option S member of 00c213c0. Build and link only one production object.
#include "../src/compiled/00/c2/CSoundEvent_UpdateTrackedParameters_00c213c0.cpp"
