// CVectorMap<EAnimComponent, CIVCountedPointer<CAnimComponentBase>, ...>::~CVectorMap() -- destroy the pairs, then free the storage
// Leaf: ??1?$CVectorMap@W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@V?$CKeyPairCompareLess@W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@@@@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005E3040, 37 bytes; its only caller is the deleting destructor of CAnimComponentMap, 0x005E35F0.
// Name: Ego_d.pdb and FableWin.pdb. The compiler expands the destructors of CArray and std::vector in it; the row bore the vector's name, whose bytes are the same.
// Body: written by the compiler with the deleting destructor of CAnimComponentMap; the row is thin on that file.
#include "../src/compiled/00/5e/unattributed_ScalarDeletingDestructorCIVCountedPointeeBaseDer_005e35f0.cpp"
