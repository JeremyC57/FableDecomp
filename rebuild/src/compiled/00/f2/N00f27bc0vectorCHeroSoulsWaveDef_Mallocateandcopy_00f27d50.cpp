// std::vector<CHeroSoulsWaveDef>::_M_allocate_and_copy -- STLport 4.6: allocate n elements and copy-construct [first, last) into them; returns the new storage
// Leaf: ??$_M_allocate_and_copy@PBVCHeroSoulsWaveDef@@@?$vector@VCHeroSoulsWaveDef@@V?$allocator@VCHeroSoulsWaveDef@@@std@@@std@@IAEPAVCHeroSoulsWaveDef@@IPBV2@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00f27d50, 74 bytes, thiscall (`this` unused), `ret 0Ch`.
// Identity: called by vector<CHeroSoulsWaveDef>::operator= 0x00F27BC0 and _M_fill_insert 0x00F28990; the element copy 0x00F26F00 is _Construct<CHeroSoulsWaveDef>, which stores the class vtable 0x012FB498.
// Callees: malloc 0x00BFEA0E (n * 0x38; 0 when n is 0: the malloc_alloc allocator), _Construct 0x00F26F00 (/Gr __fastcall:
//   destination ecx, source edx; out of line).
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CHEROSOULSWAVEDEF_IMPLICIT_DTOR
#define FABLE_RETAIL_CHEROSOULSWAVEDEF_DEF_VIRTUALS
#define FABLE_RETAIL_CHEROSOULSWAVEDEF_IMPLICIT_COPY
#define FABLE_RETAIL_CHEROSOULSCREATUREDEF_IMPLICIT_DTOR
#define FABLE_RETAIL_CHEROSOULSCREATUREDEF_COPY
#define FABLE_RETAIL_CHEROSOULSCREATUREDEF_TRANSFER_AND_SIZE
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL_DECL
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#include "engine/CHeroSoulsWaveDef.h"
template CHeroSoulsWaveDef* std::vector<CHeroSoulsWaveDef>::_M_allocate_and_copy(unsigned int, const CHeroSoulsWaveDef*, const CHeroSoulsWaveDef*);
