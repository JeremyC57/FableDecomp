// LHNetworkLib::LSocket::ConvertSockaddr2LAddress(const sockaddr_in&, LAddress&) -- LAddress from a sockaddr: dotted name, raw IP and host-order port
// Leaf: ?ConvertSockaddr2LAddress@LSocket@LHNetworkLib@@CI_NABUsockaddr_in@@AAULAddress@2@@Z
// Flags: /O2 /Oy /W3 /GS
// Retail 0x008F8BB0, 0x47 bytes, static __fastcall (sockaddr in ecx, address in edx), plain `ret`, always true. PDB name
// set: `?ConvertSockaddr2LAddress@LSocket@LHNetworkLib@@CI_NABUsockaddr_in@@AAULAddress@2@@Z`; the manifest name agrees.
// Callees: inet_ntoa (WSOCK32 #11, IAT 0x01440528), basic_string::assign(const char*, const char*) @ 0x005693B0
// (landed; STLport operator=(const char*) inlined with the intrinsic strlen), ntohs (WSOCK32 #15, IAT 0x01440538).
// Layout: retail LAddress (0x1C bytes): ServerName +0x00, ServerIP +0x0C, ServerPort +0x10.
// Shape: STLport `operator=(const _CharT* __s) { return assign(__s, __s + _Traits::length(__s)); }` -- the length is the
// inline `mov dl,[ecx] ; inc ecx ; test dl,dl` scan; in_addr is passed by value (one dword push).
// Unit (Option S, C_LHNET_2): Ego_r.pdb and FableWin.pdb have this function in LHSocket.obj with Receive(vector<char>&) 0x008F99A0. Its body is in the file of that row; the row is that file. Bytes unchanged.
#include "../src/compiled/00/8f/LHNetworkLibLSocket_Receive_008f99a0.cpp"
