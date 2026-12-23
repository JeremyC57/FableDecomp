// Leaf: ??0CEngineInternalPrimitive2DViewport@@QAE@XZ
// CEngineInternalPrimitive2DViewport::CEngineInternalPrimitive2DViewport() -- 2D viewport primitive constructor: base primitive of type 0x21 on render layer 0x80000000, cleared alpha-mask info and child handle array, post-render enabled
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BE21F0, length 105 bytes.
// Callees: CEngineInternalPrimitiveBase::CEngineInternalPrimitiveBase(long type, unsigned long renderLayerMask) @ 0x00B8FF00 (out of line).
// Vtable 0x012A7F14 (rtti-vtables.tsv: CEngineInternalPrimitive2DViewport). The classes come from the shared headers
// (kit C_IPRIM_1); they were models of this row.
// Shape: the 16-byte frame that is zeroed and never read is the C4DVector TEMPORARY of `AlphaMaskPositionFactors = C4DVector(0,0,0,0)`
// in the C2DAlphaMaskInfo constructor body (VC7.1 keeps the dead temporary stores; the member is written through `lea ecx,[esi+6Ch]`
// with its own zero register edx); the two bools are body assignments AFTER that copy (as initialisers their byte stores move above
// the third vector word); AlphaMaskClipBox, Viewport, the FOVs and Layer are left uninitialised; `or byte ptr [esi+34h],8` is
// PostRenderEnable = 1 (bit 3 of the base flag byte).
#define FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVE2DVIEWPORT
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVE2DVIEWPORT_CTOR
#define FABLE_RETAIL_PARTICLE_GROUP_DESTRUCTOR_PASS29
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_SETPOSTRENDERENABLE
#define FABLE_RETAIL_C2DALPHAMASKINFO_RESET_DECL
#define FABLE_RETAIL_CENGINEPRIMITIVE2DVIEWPORTMANAGER
#define FABLE_RETAIL_CENGINEPRIMITIVE2DVIEWPORTMANAGER_IMPLICIT_DTOR
#define FABLE_RETAIL_PASS22_PRIMITIVE_IMPLICIT_DESTRUCTORS
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERUTIL_IMPLICIT_DTOR
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGER_SUBPRIMITIVE
#include "engine/CEngineInternalPrimitive2DViewport.h"
#include "engine/CEnginePrimitive2DViewportManager.h"
#define FABLE_RETAIL_CENGINESUBPRIMITIVEBASE_ACCESSORS
#include "engine/CEngineSubPrimitiveBase.h"

void C2DAlphaMaskInfo::Reset()                       // 0x00BE24D0
{
    AlphaMaskBank = 0;
    AlphaMaskBankIndex = 0;
    AlphaMaskPositionFactors = C4DVector(0.0f, 0.0f, 0.0f, 0.0f);
    MaskObjectsOutsideAlphaMask = false;
    FilterMask = false;
}

C2DAlphaMaskInfo::C2DAlphaMaskInfo()                 // 0x00BE2540
{
    Reset();
}

CEngineInternalPrimitive2DViewport::CEngineInternalPrimitive2DViewport()
    : CEngineInternalPrimitiveBase(0x21, 0x80000000)
{
    SetPostRenderEnable(true);
}

CEnginePrimitive2DViewportManager::CEnginePrimitive2DViewportManager(CArray<CEngineScene*>& scenes)   // 0x00BE1E20
    : CEnginePrimitiveManager(scenes)
{
}

void CEnginePrimitive2DViewportManager::RenderSubPrimitive(CEngineSubPrimitiveBase& subPrimitive, ERenderPassType)   // 0x00BE2190
{
    CEngineInternalPrimitive2DViewport& viewport = static_cast<CEngineInternalPrimitive2DViewport&>(*subPrimitive.GetParentBase());
    AlphaMaskInfo = viewport.AlphaMaskInfo;
    viewport.Render();
    AlphaMaskInfo.Reset();
}
