// __thiscall std::set<class CBankFileAsyncData *, struct std::less<class CBankFileAsyncData *>, class std::allocator<class CBankFileAsyncData *>>::~set<class CBankFileAsyncData *, struct std::less<class CBankFileAsyncData *>, class std::allocator<class CBankFileAsyncData *>>(void)
// Leaf: ??1?$set@PAVCBankFileAsyncData@@U?$less@PAVCBankFileAsyncData@@@std@@V?$allocator@PAVCBankFileAsyncData@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009D7E50
// Name: calls the landed _M_erase of this tree at 009d7430.
//   STLport members are in no PDB name set: descriptive, basis one-source:callee-tree 0x009D7430 + pair order. Was ??1CRetailTree_erase009d7430@@QAE@XZ.
// The body is stlport/fable_map.h's; _M_erase stays declared only, 0x009D7430 has its own row.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_POSTINC
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY
#include "stlport/fable_map.h"
class CBankFileAsyncData;

void DestroyOne(std::set<CBankFileAsyncData*, std::less<CBankFileAsyncData* >, std::allocator<CBankFileAsyncData* > >* container) { container->std::set<CBankFileAsyncData*, std::less<CBankFileAsyncData* >, std::allocator<CBankFileAsyncData* > >::~set(); }   // emits the implicit destructor as its own COMDAT
