// CSurface::Clear() -- zero all bytes in the surface and unlock it
// Leaf: ?Clear@CSurface@@QAEXXZ
// Retail: 0x009F40A0,120 bytes,thiscall
// Header port (HP5, 2026-11-29; RHP4-5, the CSurface Lock whole-set duplicate): the same-TU STRONG copy of CSurface::Lock 0x009F33E0
//   (124 B here, NEQ at the 141 B owner) is replaced by engine/CSurface.h's FABLE_RETAIL_CSURFACE_LOCK_BODY: the owner's body as a
//   noinline inline, a pick-any COMDAT that is EQ at 0x009F33E0 (pk) with the landed C2DExtentsI opt-in
//   FABLE_RETAIL_C2DEXTENTSI_INITIALISE (the owner's (x, y) ctor through Initialise: with the default C2DExtentsI the copy is 135 B,
//   NEQ, measured). The body needs GetDimensions inline (_BITMAP + _DIMENSIONS_INLINE). Leaf raw-equal HEAD v new.
// GetPixelFormat (HP6, 2026-11-29; RHP5-3): the TU-mate copy below is a plain inline (it was a strong out-of-line copy, the whole-set
//   duplicate with 0x009F3B00's pick-any one); GetByteLength still expands it, the Clear leaf is raw-equal, and the pick-any copy
//   this object now emits is EQ at 0x009F2F60 (pk).
#define FABLE_RETAIL_C2DEXTENTSI_INITIALISE
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_CPIXELFORMAT_COLOURDEPTH
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_CSURFACE_PIXELFORMAT
#define FABLE_RETAIL_CSURFACE_CLEAR
#define FABLE_RETAIL_CSURFACE_BITMAP
#define FABLE_RETAIL_CSURFACE_DIMENSIONS_INLINE
#define FABLE_RETAIL_CSURFACE_LOCK_BODY
#include <stddef.h>
#include "engine/Direct3DSurface9.h"
#include "engine/CSurfaceLockedRect.h"
#include "engine/CPixelFormat.h"
#include "engine/CSurface.h"
inline CPixelFormat CSurface::GetPixelFormat()const{_D3DSURFACE_DESC desc;PD3DSurface->GetDesc(&desc);return CPixelFormat(desc.Format);}
extern "C" void* FABLE_CDECL memset(void*,int,size_t);
#ifdef _MSC_VER
#pragma intrinsic(memset)
#endif
void CSurface::Clear(){CSurfaceLockedRect locked=Lock(0);unsigned char* pmem=locked.PMem;memset(pmem,0,GetByteLength());Unlock();}