// CTCHeroOnlineScoreboard::DownloadLogosForThisClansMembers() -- when idle, sends DOWNLOAD_MEMBER_LOGOS (user, session and the cached member logo list); then steps the transaction and, on success, decrypts the reply (busy unless it starts "SID:OK") and writes each (clan id, logo id, size, data) quadruple to SaveDir\MemberData\<id>\logo.<id>.jpg before dropping the connection
// Leaf: ?DownloadLogosForThisClansMembers@CTCHeroOnlineScoreboard@@AAE?AW4ENetworkSuccess@1@XZ
// Flags: /Gr
// Retail: Fable.exe @ 0x005621B0, 1088 bytes, `ret`. Ego_r.pdb `?DownloadLogosForThisClansMembers@CTCHeroOnlineScoreboard@@AAE?AW4ENetworkSuccess@1@XZ`.
// Byte-twin of DownloadMyClansLogos 0x00561980 except the cached-logo getter (GetCachedMemberLogosAsString 0x0055EA80) and the
// command literal; same source shape.
// Callees: as the landed DownloadMemberListForSelectedClan 0x00561DC0, plus GetCachedMemberLogosAsString 0x0055EA80, GetSaveDir
// 0x0041A5B0, operator+(const CWideString&, const wchar16*) 0x0099BF30, CWideString() 0x0099AED0, CWideString::Sprintf 0x0099BA70
// (cdecl varargs), CWideString::operator+= 0x0099B8D0 / 0x0099B940, CDiskFileWin32(path, access, flags) 0x0099AD80, Write
// 0x0099AA90 and the inline ~CDiskFileWin32 (vtable 0x0122D06C, Close 0x0099A920, ~CBaseClassNonCopyable 0x0099A300).
// Layout: as the landed UploadPlayerScores 0x00561450 (PHttp +0x0c, SessionID +0x34, TaskState +0x54).
// B_LHSTRING_1 (2026-12-22): Ego_r.pdb and FableWin.pdb have this function in the object of LogOnToRegistrationServer (0x00560D00). Its body is in that file; the row is that file. Bytes unchanged.
#include "../src/compiled/00/56/CTCHeroOnlineScoreboard_LogOnToRegistrationServer_00560d00.cpp"
