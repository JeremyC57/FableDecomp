// std::uninitialized_fill_n(first, n, x) on CRGBColour -- STLport 4.6 _uninitialized.h: copy-construct n copies of x into raw storage at first, return the end
// Leaf: ??$uninitialized_fill_n@PAVCRGBColour@@IV1@@std@@YIPAVCRGBColour@@PAV1@IABV1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00469149, 34 bytes, __fastcall `ret 4`; size TU.
// Identity (proven): its one caller is _M_fill_insert 0x00469012 of vector<CRGBColour>.
// Callees: std::_Construct<CRGBColour, CRGBColour> 0x0045BB8F, out of line.
// Form: explicit instantiation of the template of stlport/fable_containers.h on the element of engine/CRGBColour.h; it had an element class of its own.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_UNINIT_FILL_N_FORCEINLINE
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_NOINLINE
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL_DECL
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CRGBColour.h"
template CRGBColour* __fastcall std::uninitialized_fill_n<CRGBColour*, unsigned int, CRGBColour>(CRGBColour*, unsigned int, const CRGBColour&);
