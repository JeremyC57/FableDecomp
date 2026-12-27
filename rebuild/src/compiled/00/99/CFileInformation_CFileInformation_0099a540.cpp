// CFileInformation::CFileInformation() -- default-constructs the three CDateAndTime members (creation, last access, last write)
// Leaf: ??0CFileInformation@@QAE@XZ
// Name: FableWin.pdb and Ego_d.pdb; Ego_r.pdb does not have it.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0099A540, 28 bytes (+4 int3 padding).
// Callee: 0x009E9AB0 CDateAndTime::CDateAndTime() (zeroes its seven fields).
//
// The manifest label (a CPersistContextReadSection constructor) is propagated and wrong: the body constructs three 0x1C-byte members at
// +0x00, +0x1C, +0x38, which is the PDB layout of CFileInformation (CreationTime, LastAccessTime, LastWriteTime, then bool ReadOnly at
// +0x54; 88 bytes). ReadOnly has no initialiser (no store).
// The constructor is compiler-made: the type records of Ego_r.pdb and FableWin.pdb mark it so. VC7.1 writes such a function as a pick-any
// COMDAT into every object that uses it. engine/CFileInformation.h has its empty body written out. Retail's copy stands before CDiskFileWin32::GetFileInformation (0x0099A5A0), its first user in that file, and that
// row's object holds the 28 bytes. Option S thin row: no code of its own.
#include "../src/compiled/00/99/CDiskFileWin32_GetFileInformation_0099a5a0.cpp"
