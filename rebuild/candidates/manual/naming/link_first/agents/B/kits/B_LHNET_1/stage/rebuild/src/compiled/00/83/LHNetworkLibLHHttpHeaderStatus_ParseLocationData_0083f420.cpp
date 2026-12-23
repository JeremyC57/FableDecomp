// LHNetworkLib::LHHttpHeaderStatus::ParseLocationData() -- split the redirect Location ("http://host:port/uri") into hsHost, hsPort (default 80) and hsURI
// Leaf: ?ParseLocationData@LHHttpHeaderStatus@LHNetworkLib@@QAEXXZ
// Flags: /GS
// Retail: Fable.exe (TLC, VC7.1) @ 0x0083F420, 403 bytes, thiscall, plain `ret`.
// Identity: Ego_r.pdb ?ParseLocationData@LHHttpHeaderStatus@LHNetworkLib@@QAEXXZ (the debug build's 0x0084E5C0, ahead of
//   GetLocationHost / GetLocationURI / GetLocationPort); its callers are those three getters (0x0083F5C0, 0x0083F600,
//   0x0083F640, landed) and 0x008412E2. The catalog's "LHHttp2_ParseURL" is descriptive.
// Callees: malloc 0x00BFEA0E, memmove 0x00BFEAE6 (the "http://" temporary), LHNetworkLib::StartsWith 0x0083EE10
//   (__fastcall, landed), free 0x00BFEA14, basic_string<char>::find(const char*, size_type) const 0x00841790 (landed),
//   basic_string<char>::substr(size_type, size_type) const 0x00569330 (landed), basic_string<char>::_M_assign_dispatch(
//   char*, char*, const __false_type&) 0x00569140 (landed), atoi 0x00BFED28.
// Strings: "" 0x0122D70E, "http://" 0x01273120, ":" 0x0124C528, "/" 0x0124C52C.
// Layout: retail LHHttpHeaderStatus with 12-byte STLport strings (as the landed Reset 0x0083FB60): hsServerCode +0,
//   hsDocumentHeader +4, hsLocation +0x1c, hsDocumentSize +0x28, hsHost +0x2c, hsURI +0x38, hsPort +0x44.
// Shape: the two `== ""` guards (STLport operator==(string, const char*): size test, then the memcmp intrinsic as
//   `repe cmpsb`); `if (StartsWith(hsLocation, "http://"))` builds the literal's string temporary inline (malloc(8),
//   memmove 7, terminator) and frees it after the call (the bool parked on the frame); find/substr/_M_assign_dispatch are
//   out of line, operator= / assign inline (self-assignment test; the empty tag homed on the dead bool byte). The
//   arithmetic is Lionhead's: the host length is `colon ? colon : slash` and the port text is substr(colon + 1, slash).
//   The bodies of StartsWith, toLowerCase and the called string members are in the file: retail's esi-held temporary block.
// B_LHNET_1 (2026-12-23): Ego_r.pdb and FableWin.pdb have this function in LHHttp.obj, the object of toLowerCase (0x0083EBD0). Its body is in that file; the row is that file. Bytes unchanged.
#include "../src/compiled/00/83/LHNetworkLib_toLowerCase_0083ebd0.cpp"
