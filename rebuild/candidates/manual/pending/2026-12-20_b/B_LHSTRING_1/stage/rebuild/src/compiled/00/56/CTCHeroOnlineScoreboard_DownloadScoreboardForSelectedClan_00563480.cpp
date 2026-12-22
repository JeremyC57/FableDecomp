// CTCHeroOnlineScoreboard::DownloadScoreboardForSelectedClan() -- when idle, sends DOWNLOAD_SCOREBOARD for the signed-in user, session and selected clan; then steps the transaction and, on success, decrypts the reply and fills the downloaded scoreboard, one list of (score, player) per activity
// Flags: /Gr
// Leaf: ?DownloadScoreboardForSelectedClan@CTCHeroOnlineScoreboard@@AAE?AW4ENetworkSuccess@1@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00563480, 1178 bytes. ENetworkSuccess: success 1000, failure 1001, pending 1002.
// B_LHSTRING_1 (2026-12-22): Ego_r.pdb and FableWin.pdb have this function in the object of LogOnToRegistrationServer (0x00560D00). Its body is in that file; the row is that file. Bytes unchanged.
#include "../src/compiled/00/56/CTCHeroOnlineScoreboard_LogOnToRegistrationServer_00560d00.cpp"
