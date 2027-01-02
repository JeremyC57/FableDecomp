// CRenderTarget::CRenderTarget(CSurface& target, CSurface& zbuffer) -- constructs the two embedded surfaces empty and attaches the given ones
// Leaf: ??0CRenderTarget@@QAE@AAVCSurface@@0@Z
// The classes come from the shared headers: slot 0 of CRenderTarget's table 0x0129C800 is its deleting destructor 0x009FBD00, slot 0 of CSurface's table
//   0x0122F84C is ??_GCSurface@@UAEPAXI@Z 0x0041C9C0.
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_CSURFACE_COPYFROMMEMORY     // the inline destructor ~CSurface() { Uninitialise(); }
#define FABLE_RETAIL_CSURFACE_ASSIGN
#include "engine/CSurface.h"                       // ~CSurface is virtual: slot 0 of 0x0122F84C is ??_GCSurface@@UAEPAXI@Z 0x0041C9C0
#include "engine/CRenderTarget.h"

CRenderTarget::CRenderTarget(CSurface& target, CSurface& zbuffer)
{
    RenderToSurface = target;
    ZBufferSurface = zbuffer;
}
