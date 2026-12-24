// LHNetworkLib::LHHttp2::Open() -- open the HTTP connection socket: 1 without a host name; otherwise create the socket and open it from ANY:0 to the proxy (when one is set) or the host, 0 on success, 3 on failure
// Leaf: ?Open@LHHttp2@LHNetworkLib@@QAE?AW4LH_RETURN@2@XZ
// NF556 (2026-11-30): the Leaf line completed to the full spelling the object already defines (Ego_r ?Open@LHHttp2@LHNetworkLib@@QAE?AW4LH_RETURN@2@XZ,
//   tabled here from 0x0083FB20); it was cut after `QAE`, so the tracker read a truncated self. No code change.
// Retail: Fable.exe (TLC, VC7.1) @ 0x0083F9B0, 360 bytes (+ int3 padding), thiscall `ret`.
// Identity: Ego_r.pdb ?Open@LHHttp2@LHNetworkLib@@QAE?AW4LH_RETURN@2@XZ (the no-argument overload; the debug build's
//   0x0084E0B0). The catalog's "LHHttp_InitializeConnection" is descriptive.
// Callees: operator new 0x00BFEA1A (0x9C bytes), LSocket::LSocket 0x008F8A80, LAddress::LAddress() 0x00841E90 (landed),
//   operator!=(const string&, const char*) 0x00566EA0 (cdecl, out of line), LAddress::LAddress(const string&, unsigned
//   short) 0x00841EE0 (landed), LAddress::operator= 0x00841F60 (landed), malloc 0x00BFEA0E / memmove 0x00BFEAE6 (the
//   inline string("ANY")), free 0x00BFEA14, LSocket::Open(LAddress&, LAddress&, LSOCKET_PROTOCOL) 0x008F9820.
// Data: "" 0x0122D70E, "ANY" 0x01273128.
// Layout: retail LHHttp2 (the landed ~LHHttp2 0x008410D0 model): Host +0, Hostname +4, Port +0x10, ProxyHost +0x874,
//   ProxyPort +0x880 (unsigned long, passed as unsigned short); LAddress 0x1C bytes (12-byte STLport string first).
// Shape: `Hostname == ""` is the inline STLport size test + zero-length memcmp; the proxy/host choice assigns a temporary
//   LAddress (one shared constructor/operator=/free tail for both arms); the local address is built from the inline
//   string("ANY") temporary (malloc(4), memmove 3, terminator), whose block pointer stays in esi for its free because
//   the TU knows LAddress(const string&, unsigned short) only reads the name and STLport's _M_throw_length_error has a
//   body here (an opaque callee taking either address forces the pointer back through memory).
// C_LHNET_2 (2026-12-23): on the shared engine/LHHttp2.h and engine/LSocket.h; the body is in the file of LAddress(name, port) 0x00841EE0 (same object in both PDBs); the row is that file. Bytes unchanged.
#include "../src/compiled/00/84/LHNetworkLibLAddress_LAddress_00841ee0.cpp"
