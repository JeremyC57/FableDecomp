// std::vector<CHeroSoulsRoundDef>::_M_allocate_and_copy(size_type n, const CHeroSoulsRoundDef* first, const CHeroSoulsRoundDef* last) -- STLport: allocate n elements and copy-construct [first, last) into them
// Leaf: ??$_M_allocate_and_copy@PBVCHeroSoulsRoundDef@@@?$vector@VCHeroSoulsRoundDef@@V?$allocator@VCHeroSoulsRoundDef@@@std@@@std@@IAEPAVCHeroSoulsRoundDef@@IPBV2@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00f27440, 74 bytes, thiscall (`this` unused), `ret 0Ch`.
// Identity (probable): its only caller is the vector operator= 0x00F26C30 next to the landed CHeroSoulsWaveDef vector code; the element (0x38 bytes) is copied by 0x00F26DB0 (def vtable 0x012FB430, adjacent to CHeroSoulsWaveDef's 0x012FB498) -- Ego_r.pdb CHeroSoulsRoundDef (debug 60, retail 56; it holds the wave vector).
// Callees: malloc 0x00BFEA0E (n * 0x38; 0 when n is 0: the malloc_alloc allocator), _Construct 0x00F26DB0 (/Gr __fastcall:
//   destination ecx, source edx; out of line).
// Shape (family L142 = the landed N00f27bc0::vector<CHeroSoulsWaveDef> model of 0x00F27BC0): the copy loop is __uninitialized_copy
//   with the out-of-line _Construct (declared only); the output pointer is strength-reduced to source + delta.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CHEROSOULSROUNDDEF_IMPLICIT_DTOR
#define FABLE_RETAIL_CHEROSOULSWAVEDEF_DEF_VIRTUALS
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL_DECL
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#include "engine/CHeroSoulsWaveDef.h"
#include "engine/CHeroSoulsRoundDef.h"
template CHeroSoulsRoundDef* std::vector<CHeroSoulsRoundDef>::_M_allocate_and_copy(unsigned int, const CHeroSoulsRoundDef*, const CHeroSoulsRoundDef*);
