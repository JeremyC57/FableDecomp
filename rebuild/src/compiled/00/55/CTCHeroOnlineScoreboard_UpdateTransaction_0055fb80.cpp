// CTCHeroOnlineScoreboard::UpdateTransaction() -- step the HTTP transaction state machine (send request, read and check the response headers, receive the document) and report success, still-busy or failure
// Flags: /Gr
// Leaf: ?UpdateTransaction@CTCHeroOnlineScoreboard@@AAE?AW4ENetworkSuccess@1@XZ
//
// Retail 0x0055FB80, 272 bytes incl. the 20-byte jump table (plain `ret`). Ego_r.pdb
// `?UpdateTransaction@CTCHeroOnlineScoreboard@@AAE?AW4ENetworkSuccess@1@XZ`.
// Callees: the HTTP response record's ctor @ 0x00569C50 / dtor @ 0x00569D30 (labels "Transaction_InitializeVectors" /
// "~CPatchTesselationEdgeStrip" are propagated), LHNetworkLib::LHHttp2::SendRequest @ 0x008405F0, ::ReceiveResponseHeaders
// @ 0x00840740, ::ParseResponseLine @ 0x00840B60, ::ReceiveDocumentAsync @ 0x0083EFE0.
// Layout: Ego_r.pdb CTCHeroOnlineScoreboard with retail 12-byte maps/vectors and 4-byte lists: PHttp +0x0c (scoped_ptr),
// TaskState +0x54 (ETaskState 100..104); the response record (0x48 bytes) starts with the HTTP status code.
// Shape: a dense switch over 100..104 (case 100 explicitly returns the default's "busy" value so the table starts at 100;
// 101 takes the default); cases 102 and 103 each hold a block-scoped response record and fall through into the next state
// after advancing TaskState (the send-request success written first, `if (status == 2) ... else`, so it falls through inline);
// results 1000 success, 1001 busy/retry, 1002 failure.
// B_SCOREBOARD_1 (2026-12-22): Ego_r.pdb and FableWin.pdb have this function in the object of LogOnToRegistrationServer (0x00560D00), whose landed text holds the same body; the function is private there. the row is that file. Bytes unchanged.
#include "../src/compiled/00/56/CTCHeroOnlineScoreboard_LogOnToRegistrationServer_00560d00.cpp"
