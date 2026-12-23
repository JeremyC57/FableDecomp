// LHNetworkLib::LHHttp2::SendRawData(char* data, unsigned long size, unsigned long* bytesSent, bool) -- sends a raw block over the connection socket: 3 when there is no socket, else copy the block into a byte vector, send it with default (unused) addresses, report the socket's last sent count, 0
// Leaf: ?SendRawData@LHHttp2@LHNetworkLib@@QAE?AW4LH_RETURN@2@PADKPAK_N@Z
// Flags: /GS
// Retail: Fable.exe (TLC, VC7.1) @ 0x0083F8B0, 199 bytes, __fastcall, `ret 10h`, LH_RETURN in eax; the bool is unused.
// Identity: Ego_r.pdb ?SendRawData@LHHttp2@LHNetworkLib@@QAE?AW4LH_RETURN@2@PADKPAK_N@Z. Parameter names are descriptive.
//   The manifest label "LHHttp2_SendDataPacket" is descriptive.
// Callees: STLport vector<char>::_M_fill_insert(pos, n, const char&) 0x004110D0 (landed; the inline resize's insert),
//   LAddress::LAddress() 0x00841E90 (landed default constructor, twice), LSocket::Send(vector<char>&, const LAddress&,
//   const LAddress&) 0x008F8F50 (Ego_r ?Send@LSocket@LHNetworkLib@@QAE_NAAV?$vector@D...@ABULAddress@2@1@Z, bool result
//   ignored), free 0x00BFEA14 (the two address names, the buffer).
// Layout: LHHttp2 Host +0 (landed ResetRequest 0x0083F980); LSocket NrLastDataSent +0x90 (the Ego_r LSocket order with
//   TLC's 0x1C-byte LAddress and 12-byte vectors: RemoteAddress 0, LocalAddress 0x1C, Socket 0x38, .., SendOutputQueue
//   0x64, InternalPacketBuffer 0x70, .., NrTotalDataSent 0x88, NrTotalDataReceived 0x8C, NrLastDataSent 0x90).
// Shape: `if (!Host) return 3; vector<char> buffer; buffer.resize(size); memcpy(&buffer[0], data, size);
//   Host->Send(buffer, LAddress(), LAddress()); *bytesSent = Host->NrLastDataSent; return 0;` -- STLport resize inline on
//   the empty vector (the size test folds away), memcpy as the intrinsic `rep movsd / rep movsb`, the address temporaries
//   built right to left and freed before the count is read. resize(n) passes `_Tp()` to a `const _Tp&` resize, so the
//   zero char is a temporary homed at byte 3 of its slot (`lea eax,[esp+13h]`); a by-value `_Tp __x` parameter sits at
//   byte 0 (`[esp+10h]`).
// B_LHNET_1 (2026-12-23): Ego_r.pdb and FableWin.pdb have this function in LHHttp.obj, the object of toLowerCase (0x0083EBD0). Its body is in that file; the row is that file. Bytes unchanged.
#include "../src/compiled/00/83/LHNetworkLib_toLowerCase_0083ebd0.cpp"
