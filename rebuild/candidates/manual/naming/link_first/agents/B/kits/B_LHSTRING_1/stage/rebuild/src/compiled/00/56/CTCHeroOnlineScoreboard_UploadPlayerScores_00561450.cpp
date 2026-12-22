// CTCHeroOnlineScoreboard::UploadPlayerScores() -- when idle or beginning, opens the HTTP request carrying this hero's score string (busy if that is still pending); then steps the transaction and, on success, checks the decrypted reply starts with "SID:OK" (else drops the connection)
// Leaf: ?UploadPlayerScores@CTCHeroOnlineScoreboard@@AAE?AW4ENetworkSuccess@1@XZ
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00561450, 363 bytes (`ret`). Ego_r.pdb
// `?UploadPlayerScores@CTCHeroOnlineScoreboard@@AAE?AW4ENetworkSuccess@1@XZ`.
// Callees: CreateStringFromMyScores @ 0x0055F480 (name from the PDB method list; the by-value CCharString getter),
// the reply string's range init @ 0x005672D0 (malloc-backed 12-byte std::basic_string<char>), CCharString(const char*, long)
// @ 0x0099EBF0 / ~CCharString @ 0x0099EAE0, ResetAndOpenHTTPAndPrepareRequest(const std::string&, const CCharString&, bool)
// @ 0x0055F710, UpdateTransaction @ 0x0055FB80, GetDecryptedDocument(vector<std::string>&, const CCharString&) @ 0x00560BB0,
// operator!=(const std::string&, const char*) @ 0x00566EA0 (the landed std::operator!= row), ~vector<std::string> @ 0x00569940, LHHttp2::~LHHttp2 @
// 0x008410D0, operator delete @ 0x00BFE9BC; the string's inline dtor frees through the CRT free thunk @ 0x00BFEA14.
// Layout: PHttp (scoped_ptr<LHHttp2>) +0x0c, TaskState +0x54, as in the landed UpdateTransaction 0x0055FB80.
// B_LHSTRING_1 (2026-12-22): Ego_r.pdb and FableWin.pdb have this function in the object of LogOnToRegistrationServer (0x00560D00). Its body is in that file; the row is that file. Bytes unchanged.
#include "../src/compiled/00/56/CTCHeroOnlineScoreboard_LogOnToRegistrationServer_00560d00.cpp"
