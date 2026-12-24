// LHNetworkLib::LSocket::CreateSocket(const LAddress&, LSOCKET_PROTOCOL) -- TCP/UDP socket bound to the address's IP and port; INVALID_SOCKET on any failure
// Leaf: ?CreateSocket@LSocket@LHNetworkLib@@CIIABULAddress@2@W4LSOCKET_PROTOCOL@2@@Z
// Flags: /O2 /Oy /W3 /GS
// Retail 0x008F87A0, 0x8A bytes, static __fastcall (address in ecx, protocol in edx), plain `ret`, SOCKET. PDB name set:
// `?CreateSocket@LSocket@LHNetworkLib@@CIIABULAddress@2@W4LSOCKET_PROTOCOL@2@@Z`; the manifest name agrees.
// Callees: socket (WSOCK32 #23, IAT 0x01440540), LSocket::ResolveHost(LAddress&, unsigned long&) @ 0x008F86F0, htons
// (WSOCK32 #9), bind (WSOCK32 #2, IAT 0x01440548), __security_check_cookie @ 0x00BFE9F9 (cookie 0x0139C8A8).
// Shape: built with /GS (the sockaddr_in local holds a char array): cookie copy at entry, check on both exits. The
// protocol switch (1 = TCP -> SOCK_STREAM, 2 = UDP -> SOCK_DGRAM) is `dec eax ; je` / `dec eax ; jne`, and VC
// tail-merges the two socket() calls after their differing `push` pairs. The bind failure does not close the socket.
// The sockaddr's port and family are stored after htons (the family store scheduled last); sin_zero stays as is.
// Unit (Option S, C_LHNET_2): Ego_r.pdb and FableWin.pdb have this function in LHSocket.obj with Receive(vector<char>&) 0x008F99A0. Its body is in the file of that row; the row is that file. Bytes unchanged.
#include "../src/compiled/00/8f/LHNetworkLibLSocket_Receive_008f99a0.cpp"
