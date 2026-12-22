// CTCHeroOnlineScoreboard::DownloadListOfMyClans() -- when idle, sends DOWNLOAD_CLAN_LIST for the signed-in user and session; then steps the transaction and, on success, decrypts the reply (busy unless it starts "SID:OK") and appends one CClanInfo per (name, id, description) line triple to MyClans before dropping the connection
// Leaf: ?DownloadListOfMyClans@CTCHeroOnlineScoreboard@@AAE?AW4ENetworkSuccess@1@XZ
// Flags: /Gr
// Retail: Fable.exe @ 0x005615C0, 960 bytes, `ret`. Ego_r.pdb `?DownloadListOfMyClans@CTCHeroOnlineScoreboard@@AAE?AW4ENetworkSuccess@1@XZ`.
// Callees: CTBaseSingleton<CUserProfileManager>::Get 0x0040D2A0, CWideString(const CWideString&) 0x0099B720 / () 0x0099AED0 /
// ~ 0x0099B510 / operator= 0x0099B7D0, ConvertToCharString 0x0099B2C0, CCharString(const char*, long) 0x0099EBF0 / ()
// 0x0099E4B0 / ~ 0x0099EAE0, ToWideString 0x0099E480, operator+ 0x0099F570 / 0x0099F600 (__fastcall), the std::string range
// init 0x005672D0 (malloc-backed; freed through the CRT free thunk 0x00BFEA14), ResetAndOpenHTTPAndPrepareRequest 0x0055F710,
// UpdateTransaction 0x0055FB80, GetDecryptedDocument 0x00560BB0, operator!=(const std::string&, const char*) 0x00566EA0 (the
// landed std::operator!= row: true on a mismatch), ~vector<std::string> 0x00569940,
// ReplaceDoubleApostrophes 0x0055ECB0 (__fastcall, std::string by value), GFCharStringToInt 0x0099E7F0,
// list<CClanInfo>::insert 0x00567790, LHHttp2::~LHHttp2 0x008410D0, operator delete 0x00BFE9BC.
// Layout: as the landed UploadPlayerScores 0x00561450 (PHttp +0x0c, TaskState +0x54), SessionID +0x34, MyClans +0x38.
// CClanInfo (Ego_r.pdb, 0x14): Name, ClanID, Description, HomePageURL, NumMembers.
// B_LHSTRING_1 (2026-12-22): Ego_r.pdb and FableWin.pdb have this function in the object of LogOnToRegistrationServer (0x00560D00). Its body is in that file; the row is that file. Bytes unchanged.
#include "../src/compiled/00/56/CTCHeroOnlineScoreboard_LogOnToRegistrationServer_00560d00.cpp"
