// LHNetworkLib::LHHttpHeaders::GetHeader(const std::string& name) -- the value of the first received header line that starts (case-insensitively) with name: the text after the first ':' with leading spaces skipped, the whole line when it has no ':' past column 0, or "" when no line matches
// Leaf: ?GetHeader@LHHttpHeaders@LHNetworkLib@@QAE?AV?$basic_string@DV?$char_traits@D@std@@V?$allocator@D@2@@std@@ABV34@@Z
// Flags: /GS
// Retail: Fable.exe (TLC, VC7.1) @ 0x0083F650, 443 bytes (the catalog row stops at 442: the int3 after the trailing noreturn
//   `call abort` at 0x0083F80A belongs to the function), thiscall (hidden result pointer, then name), `ret 8`.
// Identity: Ego_r.pdb ?GetHeader@LHHttpHeaders@LHNetworkLib@@QAE?AV?$basic_string@DV?$char_traits@D@std@@V?$allocator@D@2@@std@@ABV34@@Z
//   (the debug build's 0x0084E820); called by LHHttp2::GetHeader 0x00840B60 (landed). The catalog's "ProcessTextWithRegex" is descriptive.
// Callees: malloc 0x00BFEA0E / memmove 0x00BFEAE6 / free 0x00BFEA14 (the inline string copies and destructor),
//   LHNetworkLib::StartsWith 0x0083EE10 (landed, same file), search<const char*, const char*,
//   _Eq_traits> 0x00567120 (find(":")), __find_if<const char*, _Not_within_traits> 0x00841900 (find_first_not_of(" "), landed),
//   basic_string::substr 0x00569330 (landed), _M_range_initialize<char*> 0x00567D00 (`return line`'s copy), puts 0x00BFEAF2 +
//   abort 0x00BFEAEC (STLport's length error with exceptions off, inline after the loop copy).
// Data: ":" 0x0124C528, " " 0x01258C1C, "basic_string" 0x0124C5B0.
// Layout / headers: engine/LHHttp2.h (LHHttpHeaders {vector<string> HdrDocumentHeader +0, string HeaderString +0xc}) and stlport/fable_string_bodies.h.
// Shape: `it = begin(); if (it != end()) { for (; it != end(); ++it) { string line = *it; if (StartsWith(line, name)) { int colon =
//   line.find(":"); if (colon > 0) return line.substr(line.find_first_not_of(" ", colon + 1)); return line; } } } return "";`. The test in
//   front of the loop is what makes VC7.1 weigh the call sites as retail does: the loop's copy is the inline range initialise, `return line`
//   and substr are called, `return ""` is folded (malloc(1), terminator). No compiler flag is needed. With a plain for loop the row needed
//   /d2inlS11, which spoiled the row's copies of toLowerCase, StartsWith, substr and the range initialise. line's block pointer stays in esi
//   across StartsWith and substr because their bodies are in the TU and never store the string's address.
// B_LHNET_1 (2026-12-23): Ego_r.pdb and FableWin.pdb have this function in LHHttp.obj, the object of toLowerCase (0x0083EBD0). Its body is in that file; the row is that file. Bytes unchanged.
#include "../src/compiled/00/83/LHNetworkLib_toLowerCase_0083ebd0.cpp"
