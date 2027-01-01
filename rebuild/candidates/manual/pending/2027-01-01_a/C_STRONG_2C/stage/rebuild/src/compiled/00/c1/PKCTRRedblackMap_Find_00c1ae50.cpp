// PKCTRRedblackMap<unsigned long, SOpenFile*>::Find(const unsigned long* key, SOpenFile** value) -- finds the value of a key (unsigned order), remembers the node and returns 0; an unknown key returns 3 and changes nothing
// Leaf: ?Find@?$PKCTRRedblackMap@KPAUSOpenFile@@@@QAEJPBKPAPAUSOpenFile@@@Z
// Flags: /EHsc /Ob1
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1AE50, 67 bytes.
// Name: descriptive. Called by GetFileSize, QueueRead (twice), CloseFile and ReleaseFile.
// Option S thin row: the function stands in the unit of PKCDefaultFileManager.cpp, in the row 0x00C1AC40 included below; no code of its own.
#include "../src/compiled/00/c1/PKCDefaultFileManager_PKCDefaultFileManager_00c1ac40.cpp"
