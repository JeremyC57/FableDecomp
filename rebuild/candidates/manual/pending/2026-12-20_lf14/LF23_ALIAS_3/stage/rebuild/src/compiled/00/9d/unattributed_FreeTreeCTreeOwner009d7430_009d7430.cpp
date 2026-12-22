// private: void __thiscall std::_Rb_tree<class CBankFileAsyncData *, class CBankFileAsyncData *, struct std::_Identity<class CBankFileAsyncData *>, struct std::less<class CBankFileAsyncData *>, class st
// Leaf: ?_M_erase@?$_Rb_tree@PAVCBankFileAsyncData@@PAV1@U?$_Identity@PAVCBankFileAsyncData@@@std@@U?$less@PAVCBankFileAsyncData@@@3@V?$allocator@PAVCBankFileAsyncData@@@3@@std@@AAEXPAU?$_Rb_tree_node@PAVCBankFileAsyncData@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009D7430; RELOCATION_MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF23, LF23_ALIAS_3; best evidence, one source): the retail caller 0x009D7760 (*>>::erase) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?FreeTree_CTreeOwner_009d7430@CTreeOwner_009d7430@@QAEXPAUSNode@@@Z.
// Model: the caller 0x009D7760's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, tinst3; generated at 39c64f0375).
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_ERASE_BODY
#define FABLE_RETAIL_STLP_TREE_POSTINC
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY
#include "stlport/fable_map.h"
class CBankFileAsyncData;

template void std::_Rb_tree<CBankFileAsyncData *, CBankFileAsyncData *, std::_Identity<CBankFileAsyncData *>, std::less<CBankFileAsyncData *>, std::allocator<CBankFileAsyncData *> >::_M_erase(std::_Rb_tree_node<CBankFileAsyncData *> *);
