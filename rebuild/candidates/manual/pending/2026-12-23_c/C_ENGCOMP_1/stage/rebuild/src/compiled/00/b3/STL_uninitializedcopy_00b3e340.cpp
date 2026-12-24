// std::__uninitialized_copy(CTextureManagerPoolInfo* first, CTextureManagerPoolInfo* last, CTextureManagerPoolInfo* result, const __false_type&) -- copy-constructs
//   [first, last) into raw storage and returns the end of the copy (STLport 4.6)
// Leaf: ??$__uninitialized_copy@PAVCTextureManagerPoolInfo@@PAV1@@std@@YIPAVCTextureManagerPoolInfo@@PAV1@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B3E340, 68 bytes, `__fastcall`, `ret 8`.
// Identity: called only by std::vector<CTextureManagerPoolInfo>::_M_insert_overflow 0x00B3EA70 (the parts before and after the new element). The element is
//   CTextureManagerPoolInfo (20 bytes, Ego_r.pdb). STLport's compiler-made name: the tag type is std::__false_type, as in every other landed instance.
// TU: a pick-any COMDAT of every object that instantiates it. The file of _M_insert_overflow 0x00B3EA70 instantiates
//   it from engine/CTextureManager.h and the shared STLport header, so that file is included with no code of its own.
#include "../src/compiled/00/b3/STLvector_Minsertoverflow_00b3ea70.cpp"
