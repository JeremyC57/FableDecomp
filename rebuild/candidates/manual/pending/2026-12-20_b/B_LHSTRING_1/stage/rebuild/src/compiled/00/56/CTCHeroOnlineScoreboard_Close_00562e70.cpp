// CTCHeroOnlineScoreboard::Close() -- drops the HTTP connection (PHttp.reset(): the old LHHttp2 destroyed and freed), clears the downloaded scoreboard data, then zeroes ScoreboardState and the scoreboard/connecting component pointers
// Leaf: ?Close@CTCHeroOnlineScoreboard@@QAEXXZ
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00562E70, length 56 bytes (`ret`).
// Callees: LHNetworkLib::LHHttp2::~LHHttp2() @ 0x008410D0 (manifest label
//          "CNetworkConnection_Cleanup"), operator delete @ 0x00BFE9BC,
//          CTCHeroOnlineScoreboard::ClearScoreboard() @ 0x00562E10.
// Identity: the manifest label "CParticleEffect::~CParticleEffect" is propagated; this is a plain
// member (no vtable store, `ret`), called on the scoreboard component fetched from a thing's
// component map (0x00584B39, 0x00587900), right after ClearScoreboard 0x00562E10 in the
// CTCHeroOnlineScoreboard block.
// Layout: PDB CTCHeroOnlineScoreboard with the retail 12-byte maps/vectors and 4-byte lists (the
// fields used by ClearScoreboard and 0x00563410 pin it): PHttp (scoped_ptr<LHHttp2>) +0x0c,
// ScoreboardState +0x50, TaskState +0x54, PScoreboardScreen +0x58, PClanMenuEntry +0x5c,
// PConnectingMessage +0x60, PConnectingMessage1 +0x64 (PDB +0x70.. -- 0x20 lower).
// Name: Ego_r.pdb 0x005DA530 / FableWin.pdb 0x022E9040 ?Close@CTCHeroOnlineScoreboard@@QAEXXZ; Ego_r order ClearScoreboard -> Close = retail 0x00562E10 -> 0x00562E70.
// B_LHSTRING_1 (2026-12-22): Ego_r.pdb and FableWin.pdb have this function in the object of LogOnToRegistrationServer (0x00560D00). Its body is in that file; the row is that file. Bytes unchanged.
#include "../src/compiled/00/56/CTCHeroOnlineScoreboard_LogOnToRegistrationServer_00560d00.cpp"
