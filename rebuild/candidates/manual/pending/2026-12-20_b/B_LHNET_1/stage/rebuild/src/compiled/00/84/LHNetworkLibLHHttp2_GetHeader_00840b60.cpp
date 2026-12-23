// LHNetworkLib::LHHttp2::GetHeader(LHHttpHeaderStatus& status) -- copy the received header lines into the status and parse it: ServerCode (the number after the first space), Location: (copied when present), Content-Length (or -1) and Transfer-Encoding (chunked switches the document encoding); returns 1000 whether or not any header was received
// Leaf: ?GetHeader@LHHttp2@LHNetworkLib@@QAE?AW4LH_HTTP_STATUS@2@AAULHHttpHeaderStatus@2@@Z
// Flags: /GS
// Retail: Fable.exe (TLC, VC7.1) @ 0x00840B60, 1000 bytes (+ int3 padding), thiscall, `ret 4`, returns 1000.
// Identity: Ego_r.pdb LHNetworkLib::LHHttp2::GetHeader(LHHttpHeaderStatus&) (the HelperGetDocument 0x008411D0 callee).
// Callees: LHHttpHeaders::GetHeader(const string&) 0x0083F650 (landed), LHNetworkLib::StartsWith 0x0083EE10
//   (landed), STLport search<const char*, const char*, _Eq_traits> 0x00567120 (find(" ")),
//   _M_range_initialize<char*> 0x00567D00 (the element copy and the substr), _M_assign_dispatch<char*> 0x00569140
//   (hsLocation = location), vector<string>::_M_insert_overflow 0x00569E30, atoi 0x00BFED28, atol 0x00BFED2E,
//   malloc / memmove / free / puts / abort.
// Data: "ServerCode" 0x01273194, " " 0x01258C1C, "Location:" 0x012731D4, "Content-Length" 0x012731C4,
//   "Transfer-Encoding" 0x012731B0, "chunked" 0x012731A8, "" 0x0122D70E, "basic_string" 0x0124C5B0.
// Layout: retail LHHttp2 (Ego_r.pdb names, STLport 12-byte strings): ReceivedHeaders +0x40 (LHHttpHeaders {vector<string>
//   HdrDocumentHeader, string HeaderString}), DocumentEncoding +0x890; LHHttpHeaderStatus hsServerCode +0,
//   hsDocumentHeader +4, hsLocation +0x1c, hsDocumentSize +0x28.
// Shape: `if (!ReceivedHeaders.HdrDocumentHeader.empty())` then the push_back loop (STLport push_back inline: placement
//   null test, zeroed _String_base, the char* range initialise out of line, else _M_insert_overflow); the server code is
//   a named int (`int code = atoi(serverCode.substr(serverCode.find(" ") + 1).c_str()); status.hsServerCode = code;`), so
//   the substr temporary is freed before the store; each literal argument is the inline const char* range initialise.
//   The TU holds the bodies of LHHttpHeaders::GetHeader (with StartsWith/toLowerCase) and of the STLport members called
//   out of line (this file and stlport/fable_string_bodies.h); they never keep a string's address, so
//   the literal temporaries lose their dead zero stores, their block pointer stays in esi across the call, and every
//   iterator/__false_type tag is homed in the `status` argument slot.
// B_LHNET_1 (2026-12-23): Ego_r.pdb and FableWin.pdb have this function in LHHttp.obj, the object of toLowerCase (0x0083EBD0). Its body is in that file; the row is that file. Bytes unchanged.
#include "../src/compiled/00/83/LHNetworkLib_toLowerCase_0083ebd0.cpp"
