// PKCDefaultFileManager::ReleaseFileObject(CAudioFile* file) -- a file object is destroyed through its own table; no object: line 91 is traced and the program breaks
// Leaf: ?ReleaseFileObject@PKCDefaultFileManager@@QAEXPAVCAudioFile@@@Z
// Flags: /EHsc /Ob1
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C19FA0, 199 bytes.
// Name: class proven by the traces ".\PKCDefaultFileManager.cpp"; method name descriptive (libpk has no PDB and no RTTI). Called by CDefaultAudioFile::Close 0x00C32FA0.
// Option S thin row: the function stands in the unit of PKCDefaultFileManager.cpp, in the row 0x00C1AC40 included below; no code of its own.
#include "../src/compiled/00/c1/PKCDefaultFileManager_PKCDefaultFileManager_00c1ac40.cpp"
