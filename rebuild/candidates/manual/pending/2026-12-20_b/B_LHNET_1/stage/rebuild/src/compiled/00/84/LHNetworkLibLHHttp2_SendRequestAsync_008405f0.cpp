// LHNetworkLib::LHHttp2::SendRequestAsync() -- push the next block (at most 1 KiB) of the prepared request down the socket: -104 with no request, 2 (and a reset for the response) once everything is sent, -100 when the send fails, -102 when nothing went out for longer than the time-out, else 1
// Leaf: ?SendRequestAsync@LHHttp2@LHNetworkLib@@QAE?AW4LH_HTTP_STATUS@2@XZ
// Flags: /GS
// Retail: Fable.exe (TLC, VC7.1) @ 0x008405F0, 322 bytes (+ int3 padding), thiscall `ret`.
// Identity: Ego_r.pdb ?SendRequestAsync@LHHttp2@LHNetworkLib@@QAE?AW4LH_HTTP_STATUS@2@XZ; callers 0x0055FBA8 (the online
//   scoreboard code) and LHHttp2::HandleResponse-side 0x00841202 (0x008411D0). The catalog's "LHHttp2_SendRequest" is
//   descriptive.
// Callees: basic_string<char>::assign(const char*, const char*) 0x005693B0, vector<basic_string<char> >::erase 0x00841FC0,
//   LHHttp2::SendRawData 0x0083F8B0 (landed), LHHttp2::ResetRequest 0x0083F980 (landed; inline at its first use, called
//   at the other two), time 0x00BFED22.
// Layout: retail LHHttp2 (the landed ResetRequest 0x0083F980 / ~LHHttp2 0x008410D0 models): PreparedRequest +0x14,
//   RequestBytesSent +0x20, RequestLength +0x24, ReceivedHeaders +0x40, TimeOutValue +0x58, ActionStartTime +0x5c,
//   ActionStarted +0x60, CurrentAction +0x62, CurrentHeaderPart +0x70 (2048), CurrentHeaderPos +0x870,
//   DocumentEstimatedLength +0x894, DocumentLength +0x898.
// Shape: `PreparedRequest == ""` is STLport's size test then the zero-length memcmp (`repe cmpsb`); the finished branch
//   expands ResetRequest and ReceivedHeaders.Reset() (HeaderString = "", the vector's clear through erase); the failed
//   send also clears CurrentHeaderPart (memset intrinsic, `rep stosd`); the idle test is `time(0) > start + time-out`
//   and an active send restamps ActionStartTime through time(&ActionStartTime). SendRawData's and ResetRequest's bodies are in the TU, as in
//   retail (rows 0x0083F8B0 and 0x0083F980 include this file); VC7.1 calls SendRawData by itself: knowing it only writes through bytesSent keeps the count in esi across time() (an opaque callee
//   forces reloads); bytesSent is declared after the 1 KiB clamp (its zero store lands after the pushes), and the
//   block start is &PreparedRequest[sent] (STLport operator[]; `c_str() + sent` swaps the add's registers).
// NF123 (2026-11-20, q4193): the local std::vector / basic_string / CRetailString / CRetailStringVector / LAddress / LSocket /
//   LHHttpHeaders / LHHttp2 models replaced by the shared engine/LHHttp2.h (retail branch) and engine/LSocket.h, with the NF123
//   opt-in LHHTTP2_SENDREQUEST. Respelled
//   bindings: erase 0x00841FC0, assign 0x005693B0 (were the CRetailString* stand-ins).
// B_LHNET_1 (2026-12-23): Ego_r.pdb and FableWin.pdb have this function in LHHttp.obj, the object of toLowerCase (0x0083EBD0). Its body is in that file; the row is that file. Bytes unchanged.
#include "../src/compiled/00/83/LHNetworkLib_toLowerCase_0083ebd0.cpp"
