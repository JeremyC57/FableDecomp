// CSurface::ReadOnlyLock -- lock the entire surface and return its extents and stride.
// Leaf: ?ReadOnlyLock@CSurface@@QBE?AVCSurfaceLockedRect@@K@Z
// Flags:
#define FABLE_RETAIL_CSURFACE_READONLYLOCK
#define FABLE_RETAIL_CSURFACE_READONLYLOCK_BODY
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_C2DEXTENTSI_ORIGINAL_CTOR_BODIES_PASS22
#define FABLE_RETAIL_CSURFACELOCKEDRECT_ORIGINAL_IMPLICIT_CTORS_PASS26
#define FABLE_RETAIL_CSURFACE_BITMAP
#define FABLE_RETAIL_CSURFACE_DIMENSIONS_INLINE
#include "engine/Direct3DSurface9.h"
#include "engine/C2DExtentsI.h"
#include "engine/CSurfaceLockedRect.h"
#include "engine/CSurface.h"
#include "engine/CSurfaceImageOperations.h"
namespace {
// Emit the shared retail copy at its catalogued address.
CSurfaceLockedRect (CSurface::*ReferenceReadOnlyLock())(unsigned long) const {
    return &CSurface::ReadOnlyLock;
}
}
