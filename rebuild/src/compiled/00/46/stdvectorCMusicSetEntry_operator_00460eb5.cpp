// std::vector<CMusicSetEntry>::operator=(const vector&) -- STLport 4.6 _vector.c: reallocate when the source outgrows the capacity, else copy over the live elements and construct the tail; returns *this
// Leaf: ??4?$vector@VCMusicSetEntry@@V?$allocator@VCMusicSetEntry@@@std@@@std@@QAEAAV01@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00460EB5, 273 bytes, thiscall, `ret 4`; size TU
// Identity: CSoundDef::operator= 0x00460A61 calls it for MusicSetEntries (Ego_r.pdb).
// Callees: _M_allocate_and_copy 0x00460FC6 and _M_clear 0x00461009, both out of line.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type; it was the operator= of a made-up class.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CSOUNDDEF_MUSICSETENTRIES
#define FABLE_RETAIL_CSOUNDDEF_ENTRY_VECTORS
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_COPY_SIZE_FORCEINLINE
#define FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CSoundDef.h"
template std::vector<CMusicSetEntry>& std::vector<CMusicSetEntry>::operator=(const std::vector<CMusicSetEntry>&);
