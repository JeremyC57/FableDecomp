// CLipSyncFrameData::~CLipSyncFrameData() -- the compiler's own destructor of the class: destroys the phonemes and frees their block
// Leaf: ??1CLipSyncFrameData@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006E54D0, 49 bytes, thiscall.
// Name: the only caller, vector<CLipSyncFrameData>::_M_fill_insert 0x00A4B020, destroys its local CLipSyncFrameData with it (call at 0x00A4B11C). 0x006E53D0
//   and 0x006E5430 have the same bytes; our compiled units write ~vector<CLipSyncPhoneme>, ~CArray<CLipSyncPhoneme> and this one in that order.
// Callees: CCharString::~CCharString 0x0099EAE0 (Symbol of each phoneme), free 0x00BFEA14.
// TU: VC7.1 writes the implicit destructor as a pick-any function where it is used; that file is included with no code of its own.
// Flags: /O2 /Oy /W3 /Gr
#include "../src/compiled/00/a4/stdvectorCLipSyncFrameData_Mfillinsert_00a4b020.cpp"
