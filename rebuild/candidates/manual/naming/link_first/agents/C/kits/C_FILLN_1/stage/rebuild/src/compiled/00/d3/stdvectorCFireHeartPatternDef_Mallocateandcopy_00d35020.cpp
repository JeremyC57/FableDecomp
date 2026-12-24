// std::vector<CFireHeartPatternDef>::_M_allocate_and_copy(size_type n, const CFireHeartPatternDef* first, const CFireHeartPatternDef* last) -- STLport: allocate n elements and copy-construct [first, last) into them
// Leaf: ??$_M_allocate_and_copy@PBVCFireHeartPatternDef@@@?$vector@VCFireHeartPatternDef@@V?$allocator@VCFireHeartPatternDef@@@std@@@std@@IAEPAVCFireHeartPatternDef@@IPBV2@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00d35020, 74 bytes, thiscall (`this` unused), `ret 0Ch`.
// Identity (probable): its only caller 0x00D34D40 is bound ??4CFireHeartPatternVector@@QAEAAU0@ABU0@@Z (a vector operator=); the element (0x34 bytes) is copied by 0x00D34EC0, which stores the def vtable 0x012CCC50 over CDefClassBase and copies a byte vector at +0x28 -- Ego_r.pdb CFireHeartPatternDef (debug 60 bytes); the landed 0x00D34EC0 calls the class unknown (descriptive).
// Callees: malloc 0x00BFEA0E (n * 0x34; 0 when n is 0: the malloc_alloc allocator), _Construct 0x00D34EC0 (/Gr __fastcall:
//   destination ecx, source edx; out of line).
// Shape (family L142 = the landed N00f27bc0::vector<CHeroSoulsWaveDef> model of 0x00F27BC0): the copy loop is __uninitialized_copy
//   with the out-of-line _Construct (a same-TU noinline body); the output pointer is strength-reduced to source + delta.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL_DECL
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_CFIREHEARTPATTERNDEF_IMPLICIT_COPY
#include "stlport/fable_containers.h"
#include "engine/CFireHeartPatternDef.h"
template CFireHeartPatternDef* std::vector<CFireHeartPatternDef>::_M_allocate_and_copy<const CFireHeartPatternDef*>(unsigned int, const CFireHeartPatternDef*, const CFireHeartPatternDef*);
