// std::list<CStringParserCommentBoundaries>::_M_insert_dispatch(iterator pos, const_iterator first, const_iterator last, const __false_type&) -- STLport range insert: copy every element of [first, last) into a new node linked in before pos
// Leaf: ??$_M_insert_dispatch@U?$_List_iterator@VCStringParserCommentBoundaries@@U?$_Const_traits@VCStringParserCommentBoundaries@@@std@@@std@@@?$list@VCStringParserCommentBoundaries@@V?$allocator@VCStringParserCommentBoundaries@@@std@@@std@@QAEXU?$_List_iterator@VCStringParserCommentBoundaries@@U?$_Nonconst_traits@VCStringParserCommentBoundaries@@@std@@@1@U?$_List_iterator@VCStringParserCommentBoundaries@@U?$_Const_traits@VCStringParserCommentBoundaries@@@std@@@1@1ABU__false_type@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004638C8, 57 bytes, `ret 10h` (the three iterators by value plus the tag reference);
//         size TU without a frame pointer.
// Identity: the only caller is the range insert 0x004638A1 (landed as CRetailList004638a1_Insert: it passes the `stosb`
//   tag), itself called from the list copy constructor 0x00463871 inside the CStringParser copy constructor 0x0046381B
//   (vtable 0x0122D874), which copies member +0x14 = PDB CStringParser::Comments, a list<CStringParserCommentBoundaries>
//   (element = {char* PStart; char* PEnd}). The catalog label CEngineSceneGrid_InsertBoundingBoxNode is behavioural.
// Form: as row 0x00471C40 (the same template function), the types as in row 0x00463901, shared headers.
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_SERIALISE
#define FABLE_RETAIL_COPINIONTRANSIENTOFFSET_BINARY
#define FABLE_RETAIL_COPINIONTRANSIENTOFFSET_COPY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_BUY_FROM_SELLER_LIST_INSERT_PASS30
#define FABLE_RETAIL_STLP_LIST_CREATE_NODE_NOINLINE
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
class CStringParserCommentBoundaries { public: char* PStart; char* PEnd; };   // Ego_r.pdb, 8 bytes
#pragma optimize("s", on)
template void std::list<CStringParserCommentBoundaries, std::allocator<CStringParserCommentBoundaries> >::_M_insert_dispatch<std::_List_iterator<CStringParserCommentBoundaries, std::_Const_traits<CStringParserCommentBoundaries> > >(std::_List_iterator<CStringParserCommentBoundaries, std::_Nonconst_traits<CStringParserCommentBoundaries> >, std::_List_iterator<CStringParserCommentBoundaries, std::_Const_traits<CStringParserCommentBoundaries> >, std::_List_iterator<CStringParserCommentBoundaries, std::_Const_traits<CStringParserCommentBoundaries> >, std::__false_type const &);
