// LHNetworkLib::LHHttp2::ResetRequest() -- empties the prepared request string and clears the sent/request byte counts and the document lengths
// Leaf: ?ResetRequest@LHHttp2@LHNetworkLib@@QAEXXZ
// Flags: /GS
// Retail: Fable.exe (TLC, VC7.1) @ 0x0083F980, 43 bytes (+ int3 padding). Ego_r.pdb ?ResetRequest@LHHttp2@LHNetworkLib@@QAEXXZ.
// Callee: STLport basic_string<char>::assign(const char* first, const char* last) @ 0x005693B0 (manifest "Vector_Insert" is
// propagated; the landed CNamedRecord 0x00841E90 -- the LAddress constructor -- calls it the same way), with the empty literal
// @ 0x0122D70E pushed as both bounds (strlen("") folded to 0).
// Layout: retail LHHttp2 offsets (engine/LHHttp2.h is the PDB layout and does not fit retail; see GetDocumentSize 0x0083EA70):
// PreparedRequest +0x14, RequestBytesSent +0x20, RequestLength +0x24, DocumentEstimatedLength +0x894, DocumentLength +0x898.
// Shape: operator=(const char*) inline over the out-of-line range assign, then four zeros from one register.
// B_LHNET_1 (2026-12-23): Ego_r.pdb and FableWin.pdb have this function in LHHttp.obj, the object of toLowerCase (0x0083EBD0). Its body is in that file; the row is that file. Bytes unchanged.
#include "../src/compiled/00/83/LHNetworkLib_toLowerCase_0083ebd0.cpp"
