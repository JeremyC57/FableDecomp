// CCardPositionsDef::~CCardPositionsDef() -- frees the positions (vector<C2DVector> Offset, +0x3C) and runs the base destructor
// Leaf: ??1CCardPositionsDef@@UAE@XZ
// Flags: /O2 /Oy /W3 /d2inlS16
// Retail: Fable.exe (TLC, VC7.1) @ 0x004F9CFC, 25 bytes, thiscall. Called at 0x004F9CD0 and, in _M_fill_insert, at 0x004F9F3B.
// Name: Ego_r.pdb and FableWin.pdb. Both mark the destructor as made by the compiler, so it stores no class table and is a pick-any copy.
// Callees: free 0x00BFEA14, ~CParentDefClassBase 0x00430300 (tail jump).
// Unit: the row is the object of its caller, vector<CCardPositionsDef>::_M_fill_insert 0x004F9DF8.
#include "../src/compiled/00/4f/stdvectorCCardPositionsDef_Mfillinsert_004f9df8.cpp"
