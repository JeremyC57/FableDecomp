// PKCDefaultFileManager::ReleaseFile(unsigned long key) -- under the lock: unknown file false; one reference less, on the last one the file leaves the map, its handle is closed and its record freed; a count of zero traces line 145 and breaks
// Leaf: ?ReleaseFile@PKCDefaultFileManager@@QAE_NK@Z
// Flags: /EHsc /Ob1
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1A870, 321 bytes.
// Name: class proven by the traces ".\PKCDefaultFileManager.cpp"; method name descriptive (libpk has no PDB and no RTTI). Called by CDefaultAudioFile::Close 0x00C32FA0.
// Option S thin row: the function stands in the unit of PKCDefaultFileManager.cpp, in the row 0x00C1AC40 included below; no code of its own.
#include "../src/compiled/00/c1/PKCDefaultFileManager_PKCDefaultFileManager_00c1ac40.cpp"
