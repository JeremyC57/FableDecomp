// LHNetworkLib::LHHttpHeaders::~LHHttpHeaders() -- Reset(), then the members in reverse order: HeaderString's block freed, then the
//   out-of-line ~vector<string> of HdrDocumentHeader by tail call
// Leaf: ??1LHHttpHeaders@LHNetworkLib@@QAE@XZ
// Flags: /Gr
// Naming wave 30 (family lhn): Ego_r.pdb (0x005E03E0) / FableWin.pdb (0x022DE110) ??1LHHttpHeaders@LHNetworkLib@@QAE@XZ; was the descriptive
//   CBlockVectorOwner_00569c30 (??1CBlockVectorOwner_00569c30@@QAE@XZ over CBlockVector / CRawBuffer stand-ins).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00569C30, 32 bytes.
// Callees: ?Reset@LHHttpHeaders@LHNetworkLib@@QAEXXZ 0x0083FBC0 (the landed row), free 0x00BFEA14 (explicit null test, `add esp,4`:
//   a speed TU), std::vector<std::basic_string<char> >::~vector 0x00569940 reached by tail jump with ecx = this.
// Layout: retail LHHttpHeaders (Ego_r.pdb names, 12-byte STLport containers): HdrDocumentHeader +0, HeaderString +0xc (as 0x0083FBC0).
// Shape: no vtable store = a non-polymorphic class; the user destructor body is the one Reset() call, then the members are destroyed in
//   reverse declaration order (the string dtor inline, the vector's out of line).
// B_LHSTRING_1 (2026-12-22): the destructor is inline in the shared engine/LHHttp2.h; the scoreboard unit, whose ResetAndOpenHTTPAndPrepareRequest (0x0055F710) destroys an LHHttpHeaders, emits its pick-any copy. The row is that file. Bytes unchanged.
#include "../src/compiled/00/56/CTCHeroOnlineScoreboard_LogOnToRegistrationServer_00560d00.cpp"
