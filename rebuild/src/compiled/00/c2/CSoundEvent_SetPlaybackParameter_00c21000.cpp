// Leaf: ?SetUserPitch@CSoundEvent@@UAEXPAUCSoundEventManager@@M@Z
// Name (naming follow-on g02, 2026-12-14; was SetPlaybackParameter: LHA::CEngine::EventSetPitch (+104, Ego_r.pdb and FableWin.pdb) calls this slot and the body
//   forwards to SetUserPitch(float); the overload pair mirrors SetUserGain of slot 2.
// Flags: /O2 /Oy /W3
// Descriptive: libpk has no PDB record; the name and its basis are in rebuild/oracles/descriptive_names.tsv.
// Retail: Fable.exe 0x00C21000, 13 bytes: vftable 0x012B3674 slot 3, pushes its float and calls SetUserPitch(float) 0x00C20C50; the manager is ignored.
// Option S member of 00c213c0. Build and link only one production object.
#include "../src/compiled/00/c2/CSoundEvent_UpdateTrackedParameters_00c213c0.cpp"
