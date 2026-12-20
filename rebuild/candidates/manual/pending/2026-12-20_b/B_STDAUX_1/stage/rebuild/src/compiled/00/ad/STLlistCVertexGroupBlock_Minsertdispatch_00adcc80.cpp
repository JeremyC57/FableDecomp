// std::list<CVertexGroupBlock>::_M_insert_dispatch(iterator pos, const_iterator first, const_iterator last, const __false_type&) -- insert copies of a run of blocks before pos in the optimiser's block list
// Leaf: ??$_M_insert_dispatch@U?$_List_iterator@VCVertexGroupBlock@@U?$_Const_traits@VCVertexGroupBlock@@@std@@@std@@@?$list@VCVertexGroupBlock@@V?$allocator@VCVertexGroupBlock@@@std@@@std@@QAEXU?$_List_iterator@VCVertexGroupBlock@@U?$_Nonconst_traits@VCVertexGroupBlock@@@std@@@1@U?$_List_iterator@VCVertexGroupBlock@@U?$_Const_traits@VCVertexGroupBlock@@@std@@@1@1ABU__false_type@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00ADCC80, 0xA8 bytes, thiscall (`this` unused), `ret 10h` (pos, first, last, the
// __false_type reference).
// Identity: 0x20-byte list nodes {next, prev, CVertexGroupBlock} whose element copy is CVertexGroupBlock's implicit copy
// constructor (vector<unsigned long> copy inline, tree copy 0x00A96E40): Ego_r.pdb list<CVertexGroupBlock> (the
// CVertexGroupBlockOptimiser::Blocks list); called by list::operator= 0x00ADD020 for the tail.
// Port (B_STDAUX_1): the row-local namespace std list / iterator models are gone; the row explicitly instantiates the
//   stlport/fable_containers.h member under its caller list::operator= 0x00ADD020's opt-ins (that row's #define block, engine/CArray.h,
//   stlport/fable_map.h, engine/CVertexGroupBlock.h), spelt as the caller binds it; pick-any, comdat_cmp IDENTICAL to the caller's copy.
#define FABLE_RETAIL_STLP_LIST_ASSIGN_BODY
#define FABLE_RETAIL_STLP_LIST_INSERT_DISPATCH_NOINLINE
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_STLP_MAP_COPY_OUTOFLINE
// Pick-any: FABLE_RETAIL_STLP_TREE_ULONG_LONG_SIZE_OWNER (Fidelity: scaffolding, not retail) as in the caller, so the map<unsigned long,
//   long> tree copies this TU emits keep the size-optimised bodies of their owner rows (0x004507A1, 0x00451046, 0x004518E1).
#define FABLE_RETAIL_STLP_TREE_ULONG_LONG_SIZE_OWNER
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CVERTEXGROUPBLOCK_MEMBERS
#include "engine/CArray.h"
#include "stlport/fable_map.h"
#include "stlport/fable_containers.h"
#include "engine/CVertexGroupBlock.h"

template void std::list<CVertexGroupBlock>::_M_insert_dispatch<std::list<CVertexGroupBlock>::const_iterator>(std::list<CVertexGroupBlock>::iterator,
    std::list<CVertexGroupBlock>::const_iterator, std::list<CVertexGroupBlock>::const_iterator, const std::__false_type&);
