// LHNetworkLib::LSocket::ResolveHost(LAddress&, unsigned long&) -- known IP: hand it out; host "ANY": INADDR_ANY; else resolve the name and cache it in the address
// Leaf: ?ResolveHost@LSocket@LHNetworkLib@@SI_NAAULAddress@2@AAK@Z
// Flags: /O2 /Oy /W3 /GS
// Retail 0x008F86F0, 0xA2 bytes, static __fastcall (address in ecx, ip in edx), plain `ret`, bool. Manifest label
// "Socket_InitWithDefault" (_global) is descriptive. PDB name set: `?ResolveHost@LSocket@LHNetworkLib@@SI_NAAULAddress@2@AAK@Z`.
// Callers: LSocket::ConvertLAddress2Sockaddr 0x008F8830 (ip = sockaddr_in::sin_addr).
// Callees: malloc @ 0x00BFEA0E, memmove @ 0x00BFEAE6, free @ 0x00BFEA14 (the STLport string temporary "ANY",
// literal 0x01273128), LSocket::ResolveHost(const string&) @ 0x008F86A0.
// Layout: retail LAddress (0x1C bytes, Ego_r names): ServerName +0x00 (12-byte STLport string), ServerIP +0x0C,
// ServerPort +0x10, TransportProtocol +0x14, TransportFlags +0x18.
// Shape: `address.ServerName == string("ANY")` builds a real temporary (STLport 4.x string(const char*) inlined:
// malloc(n + 1), __copy_trivial's memmove, terminator) and compares size then `memcmp == 0` (intrinsic `repe cmpsb`);
// the bool rides in a frame byte across the temporary's null-tested free. The constructor is `__forceinline` (VC7.1
// keeps it out of line otherwise). The address's IP is a named local (`serverIP`): retail stores eax at the shared
// `ip = ...` tail from both paths (the member form re-reads [ebx+0Ch]). The failure test reads the caller's `ip`,
// not the resolved value -- retail compares `[edi]` before any store (an original-source quirk, reproduced).
// Unit (Option S, C_LHNET_2): Ego_r.pdb and FableWin.pdb have this function in LHSocket.obj with Receive(vector<char>&) 0x008F99A0. Its body is in the file of that row; the row is that file. Bytes unchanged.
#include "../src/compiled/00/8f/LHNetworkLibLSocket_Receive_008f99a0.cpp"
