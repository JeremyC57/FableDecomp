// LHNetworkLib::LSocket::Receive(vector<char>& data, LAddress& from, const LAddress& local) -- reads waiting data: for a named UDP local address (re)creates the bound datagram socket unless NoListeningBinding, selects for 50 us and recvfrom()s into the buffer, records the sender and closes the socket again; otherwise selects the connected socket and recv()s into the buffer (sized by FIONREAD when empty), treating WSAEWOULDBLOCK / WSAEINPROGRESS as no data; updates the receive counters; false on an error or no data
// Grade: RELOCATION_MATCH -- retry wave 2 (sec4): a named `char* buffer = data._M_start;` before recv() gives retail's
//   push-buffer-then-load-socket order (eax reuse); the parked form passed the member inline and hoisted Socket into ecx.
// Leaf: ?Receive@LSocket@LHNetworkLib@@QAE_NAAV?$vector@DV?$allocator@D@std@@@std@@AAULAddress@2@ABU52@@Z
// Flags: /O2 /Oy /W3 /GS
// Retail: Fable.exe (TLC, VC7.1) @ 0x008F9320, 674 bytes (padded to 688), `ret 0xc`, /GS (cookie 0x0139C8A8,
//   __security_check_cookie 0x00BFE9F9). Ego_r.pdb
//   ?Receive@LSocket@LHNetworkLib@@QAE_NAAV?$vector@DV?$allocator@D@std@@@std@@AAULAddress@2@ABU52@@Z.
// Callees: LSocket::CreateSocket @ 0x008F87A0 (static __fastcall, landed), LSocket::SetNonBlocking @ 0x008F8870 (landed),
//   select (WSOCK32 #18), __WSAFDIsSet @ 0x00C003EC, recvfrom (WSOCK32 #17), recv (WSOCK32 #16), basic_string<char>(const
//   char*, const allocator&) @ 0x00568440 (the dropped "Winsock Error: " report), WSAGetLastError (WSOCK32 #111), _itoa
//   0x00BFED34, free 0x00BFEA14, vector<char>::resize(size_type, const char&) @ 0x004122D0, vector<char>::resize(size_type)
//   @ 0x00412880 (manifest "_Umove<EWeaponClass*>" is propagated: the body is `resize(n, char())`), LSocket::
//   ConvertSockaddr2LAddress @ 0x008F8BB0 (static __fastcall, landed), closesocket (WSOCK32 #3), LSocket::CheckReadSize
//   @ 0x008F8370 (landed).
// Layout: retail LSocket (0x9C bytes) as the landed LSocket rows: Socket +0x38, ConnectionMode +0x60, NoListeningBinding
//   +0x7c, NrTotalDataReceived +0x8c, NrLastDataReceived +0x94.
// Shape: the select + result test (the PDB private SelectStatus, inline) is the LSOCKET_SELECT_READ expansion in that file; STLport's one-argument resize(n) is
//   inlined (`resize(n, char())`) at the two result sites and called out of line for the empty-buffer sizing (VC7.1's
//   inline budget; modelled with the two-argument form written out); the WSAEWOULDBLOCK / WSAEINPROGRESS range test is
//   an `||`, so its report block is laid out cold after the epilogue.
// Name fix (agentNF54): ported onto the shared engine/LSocket.h (FABLE_RETAIL_LSOCKET_RECEIVE / _LADDRESS: LHNetworkLib::LSocket,
//   LAddress over the STLport std::string, std::vector<char>) with the body the landed one-argument Receive 0x008F99A0 already compiles
//   for this function in the same TU. The row's own symbol is now the PDB spelling
//   ?Receive@LSocket@LHNetworkLib@@QAE_NAAV?$vector@DV?$allocator@D@std@@@std@@AAULAddress@2@ABU52@@Z (Ego_r + FableWin), which the
//   landed callers 0x008F99A0 / 0x0090B160 already bind (was ?Receive@LSocket@@QAE_NAAUCCharVector@@AAULAddress@@ABU2@@Z), and the
//   empty-buffer sizing calls ?resize@?$vector@DV?$allocator@D@std@@@std@@QAEXI@Z 0x00412880 (Ego_r 0x0040E0E0 + FableWin 0x0188AE50,
//   FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL; was the local CCharVector::resize), the two-argument resize 0x004122D0 as
//   ?resize@?$vector@DV?$allocator@D@std@@@std@@QAEXIABD@Z (was CCharVector) and the error text the STLport basic_string(const char*,
//   const allocator&) 0x00568440 (was the local CNetErrorString).
// Unit (Option S, C_LHNET_2): Ego_r.pdb and FableWin.pdb have this function in LHSocket.obj with Receive(vector<char>&) 0x008F99A0. Its body is in the file of that row; the row is that file. Bytes unchanged.
#include "../src/compiled/00/8f/LHNetworkLibLSocket_Receive_008f99a0.cpp"
