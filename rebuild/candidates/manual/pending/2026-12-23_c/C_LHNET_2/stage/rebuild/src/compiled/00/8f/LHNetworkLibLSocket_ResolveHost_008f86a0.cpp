// LHNetworkLib::LSocket::ResolveHost(const string&) -- dotted address through inet_addr, else the first address gethostbyname returns
// Leaf: ?ResolveHost@LSocket@LHNetworkLib@@SIKABV?$basic_string@DV?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z
// Flags: /O2 /Oy /W3 /GS
// Retail 0x008F86A0, 0x47 bytes, static __fastcall (host in ecx), plain `ret`, returns the IPv4 address
// (INADDR_NONE when unresolved). Manifest label "Socket_ResolveHostname" (_global) is descriptive. PDB name set:
// `?ResolveHost@LSocket@LHNetworkLib@@SIKABV?$basic_string@...@@@Z` (static, __fastcall, unsigned long, const string&);
// its only caller is the other overload ResolveHost(LAddress&, unsigned long&) 0x008F86F0.
// Callees: malloc @ 0x00BFEA0E / free @ 0x00BFEA14 (MSVCR71 thunks), inet_addr (WSOCK32 #10, IAT 0x0144054C),
// gethostbyname (WSOCK32 #52, IAT 0x01440550).
// Shape: a one-byte scratch block is malloc'ed and terminated before the lookup and freed WITHOUT a null test after
// it -- not an STLport string (its deallocate tests the pointer, as the "ANY" temporary in 0x008F86F0 does): plain
// malloc/free reproduce it. The host's c_str() is the string's _M_start, read once per call (`mov eax,[esi]`, then
// `mov esi,[esi]`). `*(u_long*)entry->h_addr_list[0]` is the classic h_addr read.
// Unit (Option S, C_LHNET_2): Ego_r.pdb and FableWin.pdb have this function in LHSocket.obj with Receive(vector<char>&) 0x008F99A0. Its body is in the file of that row; the row is that file. Bytes unchanged.
#include "../src/compiled/00/8f/LHNetworkLibLSocket_Receive_008f99a0.cpp"
