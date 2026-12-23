// std::vector<CMusicSetEntry>::_M_allocate_and_copy(size_type n, const CMusicSetEntry* first, const CMusicSetEntry* last) -- STLport 4.6 _vector.h: allocate n elements (none for zero) and copy-construct [first, last) into them; returns the block
// Leaf: ??$_M_allocate_and_copy@PBVCMusicSetEntry@@@?$vector@VCMusicSetEntry@@V?$allocator@VCMusicSetEntry@@@std@@@std@@IAEPAVCMusicSetEntry@@IPBV2@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00460FC6, 67 bytes, thiscall (this unused), `ret 0Ch` (size-optimised module).
// Identity (proven): its one caller is the operator= of the same vector, 0x00460EB5, which binds this name.
// Callees: malloc 0x00BFEA0E (not called for n == 0).
// Form: explicit instantiation of the protected member template of stlport/fable_containers.h on the element of engine/CSoundDef.h; it had a vector of its own.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CSOUNDDEF_MUSICSETENTRIES
#define FABLE_RETAIL_CSOUNDDEF_ENTRY_VECTORS
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CSoundDef.h"
template CMusicSetEntry* std::vector<CMusicSetEntry>::_M_allocate_and_copy<const CMusicSetEntry*>(unsigned int, const CMusicSetEntry*, const CMusicSetEntry*);
