// CSurface::InitialiseAsImage -- create a scratch image with the requested dimensions and format.
// Leaf: ?InitialiseAsImage@CSurface@@QAE_NABVC2DExtentsI@@ABVCPixelFormat@@_N@Z
// Flags:
#define FABLE_RETAIL_CSURFACE_INITIALISE_AS_IMAGE_BODY
#define FABLE_RETAIL_CSURFACE_COPYTOMEMORY_PASS26
#define FABLE_RETAIL_CSURFACE_COPYFROMMEMORY
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_CPIXELFORMAT_SIGNED
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_CSYSTEMMANAGER
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_C2DEXTENTSI_ORIGINAL_CTOR_BODIES_PASS22
#define FABLE_RETAIL_CSURFACELOCKEDRECT_ORIGINAL_IMPLICIT_CTORS_PASS26
#define FABLE_RETAIL_CSURFACE_BITMAP
#define FABLE_RETAIL_CSURFACE_DIMENSIONS_INLINE
#include "engine/Direct3DSurface9.h"
#include "engine/C2DExtentsI.h"
#include "engine/CSurfaceLockedRect.h"
#include "engine/CPixelFormat.h"
#include "engine/CSurface.h"
#include "engine/IDirect3DDevice9.h"
#include "engine/CDisplayManager.h"
#include "engine/CSystemManager.h"
#include "engine/CSurfaceImageOperations.h"
namespace {
// Emit the shared retail copy at its catalogued address.
bool (CSurface::*ReferenceInitialiseAsImage())(const C2DExtentsI&, const CPixelFormat&, bool) {
    return &CSurface::InitialiseAsImage;
}
}
