// std::vector<CTextureManagerPoolInfo>::vector(unsigned int n) -- STLport 4.6 sized constructor: allocates n elements of 20 bytes and fills them with a
//   default-constructed pool info (pixel format -1)
// Leaf: ??0?$vector@VCTextureManagerPoolInfo@@V?$allocator@VCTextureManagerPoolInfo@@@std@@@std@@QAE@I@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B3E920, 94 bytes, thiscall, `ret 4`.
// Identity: FableWin.pdb. Called only by CArray<CTextureManagerPoolInfo>::CArray(unsigned int) 0x00B3EA40.
// Calls: malloc 0x00BFEA0E, std::__uninitialized_fill_n 0x00B3E390.
// TU: a pick-any COMDAT of every object that instantiates it. The file of _M_insert_overflow 0x00B3EA70 instantiates
//   it from engine/CTextureManager.h and the shared STLport header, so that file is included with no code of its own.
#include "../src/compiled/00/b3/STLvector_Minsertoverflow_00b3ea70.cpp"
