// CTCHeroOnlineScoreboard::DownloadMemberListForSelectedClan() -- when idle, sends DOWNLOAD_MEMBER_LIST for the signed-in user, session and SelectedClan; then steps the transaction and, on success, decrypts the reply (busy unless it starts "SID:OK") and appends one CClanMember per (name, id, description) line triple to ClanMembers before dropping the connection
// Leaf: ?DownloadMemberListForSelectedClan@CTCHeroOnlineScoreboard@@AAE?AW4ENetworkSuccess@1@XZ
// Flags: /Gr
// Retail: Fable.exe @ 0x00561DC0, 1008 bytes, `ret`. Ego_r.pdb `?DownloadMemberListForSelectedClan@CTCHeroOnlineScoreboard@@AAE?AW4ENetworkSuccess@1@XZ`
// (the manifest label DownloadLogosForThisClansMembers is propagated; the request literal is DOWNLOAD_MEMBER_LIST and
// GlobalUpdate 0x00564570 runs it as state 6, right after ChooseAClan).
// Callees: CTBaseSingleton<CUserProfileManager>::Get 0x0040D2A0, CWideString(const CWideString&) 0x0099B720 / () 0x0099AED0 /
// ~ 0x0099B510 / operator= 0x0099B7D0, ConvertToCharString 0x0099B2C0, CCharString(const char*, long) 0x0099EBF0 / ()
// 0x0099E4B0 / ~ 0x0099EAE0, ToWideString 0x0099E480, operator+ 0x0099F570 / 0x0099F600 (__fastcall), the std::string range
// init 0x005672D0 (malloc-backed; freed through the CRT free thunk 0x00BFEA14), ResetAndOpenHTTPAndPrepareRequest 0x0055F710,
// UpdateTransaction 0x0055FB80, GetDecryptedDocument 0x00560BB0, operator!=(const std::string&, const char*) 0x00566EA0 (the
// landed std::operator!= row: true on a mismatch), ~vector<std::string> 0x00569940,
// ReplaceDoubleApostrophes 0x0055ECB0 (__fastcall, std::string by value), GFCharStringToInt 0x0099E7F0,
// list<CClanMember>::push_back 0x00567FC0, LHHttp2::~LHHttp2 0x008410D0, operator delete 0x00BFE9BC.
// Layout: as the landed UploadPlayerScores 0x00561450 (PHttp +0x0c, TaskState +0x54), SessionID +0x34, SelectedClan +0x3c, ClanMembers +0x40.
// CClanMember (Ego_r.pdb, 0x0c): Name, MemberID, Description.
// Shape: the request is one chain GetHeader() + CCharString(command) + GetSignedInUserName() + "\r\n" + SessionID +
// "\r\n" + SelectedClan.ConvertToCharString() + "\r\n" (the two inline by-value getters are hoisted before the pushes);
// the reply lines are consumed with `lines[i++]` three times per member, the id through an implicit const char* ->
// CCharString conversion.
// C_LHNET_2 (2026-12-23): Ego_r.pdb and FableWin.pdb have this function in the object of LogOnToRegistrationServer (0x00560D00). Its body is in that file; the row is that file. Bytes unchanged.
#include "../src/compiled/00/56/CTCHeroOnlineScoreboard_LogOnToRegistrationServer_00560d00.cpp"
