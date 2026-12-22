// std::vector<CAppearanceModifierScalingDef>::operator=(const vector&) -- STLport 4.6 _vector.c
// Leaf: ??4?$vector@VCAppearanceModifierScalingDef@@V?$allocator@VCAppearanceModifierScalingDef@@@std@@@std@@QAEAAV01@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0047832D; size TU, thiscall, returns *this. The pointer differences divide by 72, the element size.
// Callees: the range destroy 0x00450AB2, _M_clear 0x00478469, _M_allocate_and_copy (declared only), the element's operator= and copy constructor.
// Identity: the owner's constructor vtable and the PDB member type give the element. STLport spelling, in no PDB name set.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type; it was a made-up Vector<T>::Assign.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CAPPEARANCEMODIFIERSCALINGDEF_COPY_CTOR_DECL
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
#include "fable_string.h"
#include "engine/CAppearanceModifierScalingDef.h"
#include "stlport/fable_containers.h"
template std::vector<CAppearanceModifierScalingDef>& std::vector<CAppearanceModifierScalingDef>::operator=(const std::vector<CAppearanceModifierScalingDef>&);
