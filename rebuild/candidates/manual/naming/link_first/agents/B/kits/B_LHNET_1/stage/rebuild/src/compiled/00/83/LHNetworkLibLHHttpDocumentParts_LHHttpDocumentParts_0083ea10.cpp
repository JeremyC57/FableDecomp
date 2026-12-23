// LHNetworkLib::LHHttpDocumentParts::~LHHttpDocumentParts() -- frees the part's byte buffer (array delete) and clears its pointer and size
// Leaf: ??1LHHttpDocumentParts@LHNetworkLib@@QAE@XZ
// Flags: /GS
// Retail: Fable.exe (TLC, VC7.1) @ 0x0083EA10, 33 bytes. Ego_r.pdb names ??1LHHttpDocumentParts@LHNetworkLib@@QAE@XZ.
// Callee: operator delete[] @ 0x00BFEB1C (MSVCR71 ??_V import thunk; declared globally so `delete[]` binds it, not ??3).
// Layout: one received document chunk of LHHttp2::DocumentParts (vector<LHHttpDocumentParts*> at retail +0x884):
// Ego_r.pdb LHHttpDocumentParts (12 bytes): +0 char* Buffer (new char[n]), +4 BufferLength, +8 CurrBufPos (not touched).
// Shape: the null-tested `delete[]` plus the pointer clear inside the if, then the unconditional size clear.
// B_LHNET_1 (2026-12-23): Ego_r.pdb and FableWin.pdb have this function in LHHttp.obj, the object of toLowerCase (0x0083EBD0). Its body is in that file; the row is that file. Bytes unchanged.
#include "../src/compiled/00/83/LHNetworkLib_toLowerCase_0083ebd0.cpp"
