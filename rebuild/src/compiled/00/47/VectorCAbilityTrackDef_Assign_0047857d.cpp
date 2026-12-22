// std::vector<CAbilityTrackDef>::operator=(const vector&) -- STLport 4.6 _vector.c
// Leaf: ??4?$vector@VCAbilityTrackDef@@V?$allocator@VCAbilityTrackDef@@@std@@@std@@QAEAAV01@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0047857D; size TU, thiscall, returns *this. The pointer differences divide by 80, the element size.
// Callees: the range destroy 0x00450ACE, _M_clear 0x004786AC, _M_allocate_and_copy (declared only), the element's operator= and copy constructor.
// Identity: the owner's constructor vtable and the PDB member type give the element. STLport spelling, in no PDB name set.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type; it was a made-up Vector<T>::Assign.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CABILITYTRACKDEF_COPY_CTOR_DECL
#define FABLE_RETAIL_CABILITYTRACKLEVELDEF_COPY_CTOR_DECL
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#define FABLE_RETAIL_STLP_FALSE_TAG_POD
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_COPY_SIZE_FORCEINLINE
#define FABLE_RETAIL_CABILITYTRACKDEF_MEMBERS
#define FABLE_RETAIL_CABILITYTRACKLEVELDEF_VIRTUALS
#define FABLE_RETAIL_CABILITYTRACKDEF_LEVEL_VECTOR_DECLS
#include "fable_string.h"
#include "engine/CAbilityTrackDef.h"
#include "stlport/fable_containers.h"
template std::vector<CAbilityTrackDef>& std::vector<CAbilityTrackDef>::operator=(const std::vector<CAbilityTrackDef>&);
