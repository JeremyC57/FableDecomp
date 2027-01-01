// PKCTRRedblackMap<unsigned long, SOpenFile*>::Remove(const unsigned long* key) -- takes the node with the key out (through the remembered node if that has the key), repairs the tree, frees the node and forgets the remembered one, 0; an unknown key 3 and nothing changes
// Leaf: ?Remove@?$PKCTRRedblackMap@KPAUSOpenFile@@@@QAEJPBK@Z
// Flags: /EHsc /Ob1
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1B7D0, 213 bytes.
// Name: descriptive. Called by CloseFile and ReleaseFile.
// Option S thin row: the function stands in the unit of PKCDefaultFileManager.cpp, in the row 0x00C1AC40 included below; no code of its own.
#include "../src/compiled/00/c1/PKCDefaultFileManager_PKCDefaultFileManager_00c1ac40.cpp"
