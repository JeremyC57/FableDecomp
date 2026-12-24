// std::__uninitialized_fill_n(CTextureManagerPoolInfo* first, unsigned int n, const CTextureManagerPoolInfo& x, const __false_type&) -- copy-constructs n elements from
//   x into raw storage and returns the end (STLport 4.6)
// Leaf: ??$__uninitialized_fill_n@PAVCTextureManagerPoolInfo@@IV1@@std@@YIPAVCTextureManagerPoolInfo@@PAV1@IABV1@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B3E390, 64 bytes, `__fastcall`, `ret 8`.
// Identity: called by std::vector<CTextureManagerPoolInfo>::vector(unsigned int) 0x00B3E920 and ::_M_insert_overflow 0x00B3EA70. STLport's compiler-made name: the
//   tag type is std::__false_type, as in every other landed instance.
// TU: a pick-any COMDAT of every object that instantiates it. The file of _M_insert_overflow 0x00B3EA70 instantiates
//   it from engine/CTextureManager.h and the shared STLport header, so that file is included with no code of its own.
#include "../src/compiled/00/b3/STLvector_Minsertoverflow_00b3ea70.cpp"
