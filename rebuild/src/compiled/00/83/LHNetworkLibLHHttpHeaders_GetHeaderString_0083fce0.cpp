// LHNetworkLib::LHHttpHeaders::GetHeaderString() -- rebuild and return the request header block: clear HeaderString, add the default "User-Agent: Lionhead Studios HTTP Library" line when no User-Agent header is present, then append every header line followed by CRLF
// Bounds: int3-after-noreturn row, landed against the N+1 span: int3-after-noreturn grader artefact only: the body ends in `call 0x565A30` (_M_throw_length_error) and VC7.1 emits the 0xCC after it as part of the function, which the chunk cutter stripped as padding; against the N+1 retail span (Fable.exe 0x0083FCE0..0x0083FF74 inclusive) this exact file grades RELOCATION_MATCH ($S/w22/agent480/qn1.py). Land it by hand against the N+1 row (GOTCHAS int3-after-noreturn).
// Leaf: ?GetHeaderString@LHHttpHeaders@LHNetworkLib@@QAE?AV?$basic_string@DV?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ
// Flags: /GS
// Retail: Fable.exe (TLC, VC7.1) @ 0x0083FCE0, 672 bytes, thiscall (hidden result pointer), `ret 4`.
// Identity: Ego_r.pdb ?GetHeaderString@LHHttpHeaders@LHNetworkLib@@QAE?AV?$basic_string@...@std@@XZ (the debug build's
//   0x0084EFE0). The catalog's "LHHttp_ParseResponseHeaders" is descriptive.
// Callees: basic_string::assign(const char*, const char*) 0x005693B0, LHHttpHeaders::GetHeader 0x0083F650 (landed),
//   _M_range_initialize<const char*> 0x005672D0 / <char*> 0x00567D00, vector<string>::_M_insert_overflow 0x00569E30,
//   operator+(const string&, const char*) 0x00841B70 (cdecl), basic_string::append(f, l, tag) 0x00567400,
//   _M_throw_length_error 0x00565A30, malloc / memmove / free / puts / abort.
// Data: "" 0x0122D70E, "User-Agent" 0x0127312C, "\r\n" 0x012397F8, g_DefaultUserAgentHeader 0x0138490C (char* to
//   "User-Agent: Lionhead Studios HTTP Library...").
// Layout: LHHttpHeaders {vector<string> HdrDocumentHeader +0, string HeaderString +0xc}.
// Shape: `HeaderString = ""` (assign("", "")), `if (GetHeader("User-Agent") == "") AddHeader(g_DefaultUserAgentHeader);`
//   (an inline AddHeader = push_back of the converted temporary: the const char* range initialise out of line, the
//   element copy through the char* one, the growth path out of line), then `string line = *it; HeaderString += line +
//   "\r\n";` per header (the loop copy fully inline with the puts/abort length error) and `return HeaderString;` (inline,
//   its length error the out-of-line 0x00565A30). The retail TU holds the bodies of GetHeader and of the STLport
//   members it calls out of line, so VC7.1 knows which locals they leave alone: GetHeader stands in the same file, the STLport bodies come from the shared headers. They drop the dead zero stores of the "User-Agent" temporary, keep the default
//   header's block in esi across push_back and home the iterator tags in the dead result-pointer slot. With only
//   declarations every one of those addresses escapes and the temporaries go back through memory.
// B_LHNET_1 (2026-12-23): Ego_r.pdb and FableWin.pdb have this function in LHHttp.obj, the object of toLowerCase (0x0083EBD0). Its body is in that file; the row is that file. Bytes unchanged.
#include "../src/compiled/00/83/LHNetworkLib_toLowerCase_0083ebd0.cpp"
