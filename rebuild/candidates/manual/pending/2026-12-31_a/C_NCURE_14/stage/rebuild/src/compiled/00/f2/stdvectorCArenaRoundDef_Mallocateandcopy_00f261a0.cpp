// std::vector<CArenaRoundDef>::_M_allocate_and_copy(size_type n, const CArenaRoundDef* first, const CArenaRoundDef* last) -- STLport: allocate n elements and copy-construct [first, last) into them
// Leaf: ??$_M_allocate_and_copy@PBVCArenaRoundDef@@@?$vector@VCArenaRoundDef@@V?$allocator@VCArenaRoundDef@@@std@@@std@@IAEPAVCArenaRoundDef@@IPBV2@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00f261a0, 74 bytes, thiscall (`this` unused), `ret 0Ch`.
// Identity (probable): its only caller 0x00F25980 is bound ??4CArenaRoundVector@@QAEAAU0@ABU0@@Z; the element (0x38 bytes, Ego_r.pdb CArenaRoundDef is 60 in the debug layout, retail 56 as the landed CHeroSoulsWaveDef) is copied by 0x00F25B00 (def vtable 0x012FB288 over CDefClassBase, then its vector member).
// Callees: malloc 0x00BFEA0E (n * 0x38; 0 when n is 0: the malloc_alloc allocator), _Construct 0x00F25B00 (/Gr __fastcall:
//   destination ecx, source edx; out of line).
// Shape (family L142 = the landed N00f27bc0::vector<CHeroSoulsWaveDef> model of 0x00F27BC0): the copy loop is __uninitialized_copy
//   with the out-of-line _Construct (declared only); the output pointer is strength-reduced to source + delta.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CARENAROUNDDEF_IMPLICIT_DTOR
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL_DECL
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#include "engine/CArenaWaveDef.h"
#include "engine/CArenaRoundDef.h"
template CArenaRoundDef* std::vector<CArenaRoundDef>::_M_allocate_and_copy(unsigned int, const CArenaRoundDef*, const CArenaRoundDef*);
