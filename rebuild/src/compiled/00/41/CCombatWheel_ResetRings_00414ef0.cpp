// CArray<CCharString>::~CArray<CCharString>() -- destroys the strings from first to last, then frees their block when there is one
// Leaf: ??1?$CArray@VCCharString@@@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00414EF0, length 49 bytes, plain `ret`. Its only caller is 0x00AB3556, in the scalar deleting destructor of C3DAnimationBuilder.
// Identity: Ego_r.pdb (00414E80) and FableWin.pdb (01912A20) have this name in command_line.obj; the elements are 4 bytes and each goes to ~CCharString.
// Callees: ~CCharString 0x0099EAE0, free 0x00BFEA14.
// Option S thin row: the landed constructor 0x00AB1660 holds the member AddedBonePrefixes and so emits this function as a pick-any COMDAT with retail's bytes.
#include "../src/compiled/00/ab/C3DAnimationBuilder_C3DAnimationBuilder_00ab1660.cpp"
