// vector<CDefPointer<const CThingBaseDef> >::operator=(const vector& x) -- STLport vector assignment for the hero-morph tattoo defs: reallocate and copy-construct when the source outgrows the capacity, else assign over the live def pointers and destroy the surplus, or assign the overlap and copy-construct the rest
// Leaf: ??4CDefPointerVector
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00721150, 228 bytes (240 with padding), `ret 4`.
// Label correction: the catalog "Vector_CopyOrMove_CountedPtr" is descriptive; its caller CTCHeroMorph::Copy (landed
//   0x0071CD90) assigns the Tattoos member, vector<CDefPointer<const CThingBaseDef> > (Ego_r.pdb).
// Callees: vector::_M_allocate_and_copy @ 0x0071F2E0 (this chunk; thiscall, `ret 0Ch`), __destroy_aux(first, last,
//   const __false_type&) @ 0x005B26E9 (__fastcall), free @ 0x00BFEA14, __copy(first, last, result,
//   const random_access_iterator_tag&, int*) @ 0x0071F430 (__fastcall), __uninitialized_copy(first, last, result,
//   const __false_type&) @ 0x0071EA10 (landed, __fastcall).
// Element: CDefPointer<T> = { CDefPointeeBase* Object } (4 bytes; the pointee keeps its count at +4).
// Shape: the STLport 4.x operator= text (same as the landed vector<SSlot>::operator= 0x006F3C20) with
//   _M_allocate_and_copy out of line and _M_clear inline (`_Destroy(start, finish)` then the allocator's
//   `if (p) free(p)`); the empty tag temporaries share the dead `x` argument slot and __copy's null distance
//   pointer is pushed once ahead of the size() >= xlen test for both remaining arms.
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "rebuild_abi.h"
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/CDefPointer.h"
class CThingBaseDef;
template std::vector<CDefPointer<const CThingBaseDef> >& std::vector<CDefPointer<const CThingBaseDef> >::operator=(const std::vector<CDefPointer<const CThingBaseDef> >&);
