// std::fill(CIDrawEnvironmentParams::CThemeChannel* first, CThemeChannel* last, const CThemeChannel& value) -- STLport fill over 496-byte environment theme channels: one out-of-line assignment per element
// Leaf: ??$fill@PAUCThemeChannel@CIDrawEnvironmentParams@@U12@@std@@YIXPAUCThemeChannel@CIDrawEnvironmentParams@@0ABU12@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006B6560, 40 bytes (+ int3 padding), `ret 4`.
// Callees: CThemeChannel::operator= @ 0x006B6180 (landed; catalog "CBlendedEnvironmentTheme::operator=" is propagated).
// Shape: STLport 4.x `fill(first, last, const T& val)` from a /Gr TU (`__fastcall`: first in ecx, last in edx, the
//   value reference on the stack): `for (; first != last; ++first) *first = val;`. The element is 0x1F0 bytes -- the
//   Ego_r CThemeChannel (520 bytes) with its three CIDrawEnvironmentTextureSet pairs of CArrays shrunk to the retail
//   12-byte STLport vectors -- and its compiler-generated operator= is out of line, so the loop is `push ebx ;
//   mov ecx,esi ; call`.
// Label correction: the catalog `fill<CArray<unsigned short>*,CArray<unsigned short> >` is propagated; the stride
//   (0x1F0) and the callee (the landed CThemeChannel::operator=) name the element.
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CIDRAWENVIRONMENTPARAMS_THEMECHANNEL_ASSIGN_DECL_ONLY
#include "engine/CIDrawEnvironment.h"

template void __fastcall std::fill<CIDrawEnvironmentParams::CThemeChannel*, CIDrawEnvironmentParams::CThemeChannel>(CIDrawEnvironmentParams::CThemeChannel*, CIDrawEnvironmentParams::CThemeChannel*, const CIDrawEnvironmentParams::CThemeChannel&);
