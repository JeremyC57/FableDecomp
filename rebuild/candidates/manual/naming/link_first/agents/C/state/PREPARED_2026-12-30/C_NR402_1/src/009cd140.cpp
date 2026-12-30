// CBankFile::FindIndexByPathname(const CCharString& pathname, long unused) const -- look an entry up by its full path: split off the file name + extension, get the candidate indices with that file name, and return the first whose stored pathname matches case-insensitively (0 when none)
// Leaf: ?FindIndexByPathname@CBankFile@@QBEKABVCCharString@@J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009CD140, length 268 bytes (`ret 8`).
// Callees: CCharString() @ 0x0099E4B0 (x2), SplitPath @ 0x009976D0 (__fastcall: path, drive 0, directory 0, &filename,
//          &extension), CCharString::operator+=(const CCharString&) @ 0x0099F0A0, CBankFile::FindIndicesByFilename(const
//          CCharString&, long, bool) @ 0x009CCEF0 (returns CArray<unsigned long> by value), _stricmp @ 0x00BFEBA8,
//          free @ 0x00BFEA14 (the vector's storage), ~CCharString @ 0x0099EAE0.
// Layout: engine/CBankFile.h (UpdateData +0x2c), engine/CBankFileEntryUpdateData.h (Filenames +0xc, a CSmallVector: its first word points to the strings).
// Shape: Ego_r.pdb `?FindIndexByPathname@CBankFile@@QBEKABVCCharString@@J@Z` (const, the unused second parameter is a long).
// The function stands in the file of FindIndicesByFilename 0x009CCEF0, which is included here and has all of the text.
#include "../src/compiled/00/9c/CBankFile_FindIndicesByFilename_009ccef0.cpp"
