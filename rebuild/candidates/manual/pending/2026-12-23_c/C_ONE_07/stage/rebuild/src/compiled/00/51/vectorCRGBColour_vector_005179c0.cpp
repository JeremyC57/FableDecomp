// vector<CRGBColour>::vector(unsigned int n) -- STLport sized constructor: allocate n colours and fill them with copies of a default-constructed (uninitialised) CRGBColour
// Leaf: ??0?$vector@VCRGBColour@@V?$allocator@VCRGBColour@@@std@@@std@@QAE@I@Z
//
// Retail 0x005179C0, 78 bytes (+ int3 padding to 80), thiscall `ret 4`.  Callees: 0x00BFEA0E malloc, 0x00513B00 __uninitialized_fill_n(first,
//   n, const CRGBColour& x, const __false_type&) (__fastcall, the colour copied channel by channel).
// Caller: CWorldMap::ShowPassabilityOverlay 0x004FF570 (a width * height colour buffer).
// Shape: STLport `explicit vector(size_type n) : _Vector_base(n, allocator_type()) { _M_finish =
//   uninitialized_fill_n(_M_start, n, _Tp()); }` with `_Vector_base(n, a) : _M_start(0), _M_finish(0),
//   _M_end_of_storage(a, 0) { _M_start = allocate(n); _M_finish = _M_start; _M_end_of_storage._M_data = _M_start + n; }`
//   (allocate = `n ? malloc(n * 4) : 0`).  CRGBColour's default constructor is user-written and empty, so `_Tp()` stores
//   nothing; that temporary and the `__false_type()` tag are both homed in the dead n slot (`lea edx,[esp+0Ch]`,
//   `lea ecx,[esp+10h]` after one push).
// Lever: __uninitialized_fill_n gets a same-TU __declspec(noinline) body (STLport's `for (; n > 0; --n, ++cur)
//   _Construct(&*cur, x)`, tag unnamed and unused).  With only a declaration the CRGBColour temporary takes its own
//   frame slot (`push ecx`, 80 v 78 bytes); with the body VC sees neither reference escapes and overlays both on n.
//   The copy constructor is the landed 0x0046916B model (channels copied one by one, as 0x00513B00 does).
// Model: Ego_r.pdb CRGBColour = union { struct { uchar B, G, R, A; }; } (4 bytes), FableWin.pdb ??0CRGBColour@@QAE@XZ.
// Label: catalog "std_vector_ulong_Initialize" (propagated).
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CRGBCOLOUR_EMPTY_CTOR_PASS27
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_VECTOR_C
#include "stlport/fable_containers.h"
#include "engine/CRGBColour.h"
template std::vector<CRGBColour>::vector(unsigned int);
