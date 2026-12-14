// std::__uninitialized_fill_n(CNavigationLayerUpdate* first, unsigned int n, const CNavigationLayerUpdate& x, const __false_type&) -- copy-construct n navigation layer update records (line list + switchable blockages) from x, returning the end
// Retail: Fable.exe (TLC, VC7.1) @ 0x0051BBA0, 241 bytes, __fastcall (ecx = first, edx = n; x and the tag on the
//   stack), `ret 8`, returns first + n.
// Identity: the 0x18-byte element is Ego_r.pdb CNavigationLayerUpdate {vector<C2DLineF> LineList;
//   vector<CNavigationAreaUpdate::CSwitchableBlockage> SwitchableBlockages} with 12-byte STLport vectors (the landed
//   __uninitialized_copy 0x0051C590 copies the same record); CSwitchableBlockage is {unsigned __int64 UniqueID;
//   list<C2DLineF> LineList} (16 bytes, landed default ctor 0x005155F0). Callers: the vector's fill-insert paths
//   0x0051D400 / 0x0051D630 (and 0x0051C590's caller). Catalog label "VectorReallocateAndCopyMultipleStructures" is
//   descriptive.
// Callees: malloc 0x00BFEA0E (inline allocate, twice per element), __uninitialized_copy<const CSwitchableBlockage*,
//   CSwitchableBlockage*> 0x0051AC00 (__fastcall, out of line; same-TU noinline stand-in here).
// Shape: STLport 4.6 `for (; n > 0; --n, ++cur) _Construct(&*cur, x);` (unsigned n: `jbe`, the count homed in the
//   `push ecx` slot) over the implicit CNavigationLayerUpdate copy constructor: two vector copy constructors
//   (`_Vector_base(x.size(), x.get_allocator())` zero stores, `n ? malloc(n * 16) : 0`, finish = start, end = start +
//   n), the C2DLineF __uninitialized_copy inlined (null-checked placement copy of four dwords), the blockage copy
//   called out of line with its `__false_type()` temporary homed in the dead x argument slot.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00509a20/respell/0051bba0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Flags: /Gr
// Leaf: ??$__uninitialized_fill_n@PAVCNavigationLayerUpdate@CNavigationAreaUpdate@@IV12@@std@@YIPAVCNavigationLayerUpdate@CNavigationAreaUpdate@@PAV12@IABV12@ABU__false_type@0@@Z
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_DISPATCH_PASS22
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_C2DLINEF_NAVIGATION_COPY_PASS33
#define FABLE_RETAIL_STLP_LIST_ASSIGN_POPBACK_DECL
#define FABLE_RETAIL_C2DVECTOR
#include "rebuild_abi.h"
#include "engine/CNavigationAreaUpdate.h"
typedef CNavigationAreaUpdate::CNavigationLayerUpdate Layer;
typedef CNavigationAreaUpdate::CSwitchableBlockage Block;
namespace std {template Layer* __fastcall __uninitialized_fill_n(Layer*,unsigned int,const Layer&,const __false_type&);}
