// 009f33e0 CSurface::Lock
// Leaf: ?Lock@CSurface@@QAE?AVCSurfaceLockedRect@@K@Z
// Flags:
// Retail: Fable.exe (TLC, VC7.1) @ 0x009F33E0, 141 bytes: GetDimensions (inline: GetDesc), a RECT over the whole surface, LockRect; on
//   success the locked rect {dimensions, pitch, bits}, else all zero (the zero extents built through C2DExtentsI::Initialise).
// Header port (HP5, 2026-11-29; RHP4-5): the local D3D / C2DExtentsI / CSurfaceLockedRect / CSurface models (and the
//   `#define CSurface CSurfaceFields` layout check) are replaced by engine/CSurface.h, whose FABLE_RETAIL_CSURFACE_LOCK_BODY is this
//   row's body verbatim as a noinline inline. Its TU-mates 0x009F40A0 / 0x009F3B00 carried same-TU STRONG copies (124 / 135 B, NEQ):
//   the whole-set LNK2005 on this name. Now every copy is the header's pick-any COMDAT, and this row emits it through the helper below
//   (GOTCHAS nf86 / nf88). C2DExtentsI is the landed FABLE_RETAIL_C2DEXTENTSI_INITIALISE spelling (the owner's local model: the (x, y)
//   ctor through Initialise, a user copy ctor); with the default C2DExtentsI the body is 135 B (measured). Leaf raw-equal HEAD v new.
#define FABLE_RETAIL_C2DEXTENTSI_INITIALISE
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_CSURFACE_LOCK
#define FABLE_RETAIL_CSURFACE_BITMAP
#define FABLE_RETAIL_CSURFACE_DIMENSIONS_INLINE
#define FABLE_RETAIL_CSURFACE_LOCK_BODY
#include <stddef.h>
#include "engine/Direct3DSurface9.h"
#include "engine/C2DExtentsI.h"
#include "engine/CSurfaceLockedRect.h"
#include "engine/CSurface.h"
namespace {
// Fidelity: scaffolding, not retail: takes the address of the header's noinline inline CSurface::Lock so this object emits it out of
// line as a pick-any COMDAT (retail 0x009F33E0 is that copy). Internal to this TU; never called.
CSurfaceLockedRect (CSurface::* ReferenceLock())(unsigned long)
{
    return &CSurface::Lock;
}
}
