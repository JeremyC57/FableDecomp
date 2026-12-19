// CEnginePrimitiveManagerWeatherMask::RenderSubPrimitive(CEngineSubPrimitiveBase&, ERenderPassType) -- copies the parent weather-mask primitive's sphere, box, inverse transform and scale into a CWeatherMask and hands it with the primitive's flags to the weather renderer
// Leaf: ?RenderSubPrimitive@CEnginePrimitiveManagerWeatherMask@@UAEXAAVCEngineSubPrimitiveBase@@W4ERenderPassType@@@Z
// Naming (NF541, 2026-11-30; NF540-4, R489-3): Ego_r.pdb / FableWin.pdb ?RenderSubPrimitive@CEnginePrimitiveManagerWeatherMask@@UAEXAAVCEngine
//   SubPrimitiveBase@@W4ERenderPassType@@@Z (the catalog signature); the pass type is the ERenderPassType enum from engine/CEngineRenderEnums.h
//   (was `long`; unused). No engine header declares CEnginePrimitiveManagerWeatherMask, so the row-local model is respelled (NF533-1). The
//   AddWeatherMask stand-in body is HEAD's, unchanged (the 0x00B50C80 unit is header-lane work, NF540-4). Was
//   ?RenderSubPrimitive@CEnginePrimitiveManagerWeatherMask@@UAEXAAVCEngineSubPrimitiveBase@@J@Z.
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Link fix (LF2_WEATHERMASK_1): the row-local stand-in body of AddWeatherMask (a strong copy of ?AddWeatherMask@CEngineWeatherRenderer@@QAEXABVCWeatherMask@@K@Z
//   that this object bound instead of the row at 0x00B50C80) is removed; the call now resolves to that row. The mask is passed as a
//   temporary built in the call (retail's shape: the temporary's stores schedule with the loads, RELOCATION_MATCH), not a named local.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BB6B50, length 136 bytes (+ int3 padding).
// Signature from the catalog (mangled): ?RenderSubPrimitive@CEnginePrimitiveManagerWeatherMask@@UAEXAAVCEngineSubPrimitiveBase@@W4ERenderPassType@@@Z
// (`ret 8`; `this` and the pass type are unused).
// Callees: 0x00B50C80 CEngineWeatherRenderer::AddWeatherMask(const CWeatherMask&, unsigned long) on the global weather
// renderer @ 0x01436E44.
// Layout: CEngineSubPrimitiveBase (PDB, 0x18): Parent at +0xc. CEngineInternalPrimitiveWeatherMask (PDB): BSphere
// +0x48, BBox +0x58, InvTransform +0x70, Scale +0xa0, Flags +0xa4. CWeatherMask (PDB, 0x5c): BSphere +0, BBox +0x10,
// InvTransform +0x28, Scale +0x58 -- the whole 0x5c-byte frame.
// Shape: the mask is built by its member-initialising constructor: the sphere and the box copy memberwise
// (C3DVector has a user copy constructor: one register per dword, ecx/edx alternating), the 0x30-byte matrix is a
// POD block (`rep movsd`), the scale a dword move; the flags argument is loaded before the matrix copy ends.

// Ported (LF2_WEATHERMASK_1) off its local C3DBoundingSphere / C3DBoundingBox / CMatrix3x4 / CWeatherMask / CEngineSubPrimitiveBase /
//   CEngineWeatherRenderer models onto the shared headers (CWeatherMask's member-initialising constructor and AddWeatherMask through guarded
//   opt-ins). CEngineInternalPrimitiveWeatherMask has no engine header: it stays a row-local class over the shared
//   CEngineInternalPrimitiveBase (0x48 bytes), with the mask data at its PDB offsets.
#include "fable_compiler.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINESUBPRIMITIVEBASE_PARENTBASE
#define FABLE_RETAIL_CENGINECOMPONENT
#define FABLE_RETAIL_CENGINEWEATHERRENDERER
#define FABLE_RETAIL_CENGINEWEATHERRENDERER_ADDWEATHERMASK
#define FABLE_RETAIL_CWEATHERMASK_CTOR
#define FABLE_RETAIL_C3DVECTOR
#include "engine/C3DVector.h"
#include "engine/CEngineRenderEnums.h"
#include "engine/C3DBoundingSphere.h"
#include "engine/C3DBoundingBox.h"
#include "engine/CMatrix3x4.h"
#include "engine/CWeatherMask.h"
#include "engine/CEngineInternalPrimitiveBase.h"
#include "engine/CEngineSubPrimitiveBase.h"
#include "engine/CEngineWeatherRenderer.h"

class CEngineInternalPrimitiveWeatherMask : public CEngineInternalPrimitiveBase { public:   // PDB: the mask data after the 0x48-byte base
    C3DBoundingSphere BSphere;                           // +0x48
    C3DBoundingBox    BBox;                              // +0x58
    CMatrix3x4        InvTransform;                      // +0x70
    float             Scale;                             // +0xa0
    unsigned long     Flags;                             // +0xa4
};

extern CEngineWeatherRenderer* g_pEngineWeatherRenderer;  // 0x01436E44

class CEnginePrimitiveManagerWeatherMask { public:
    virtual void RenderSubPrimitive(CEngineSubPrimitiveBase& subPrimitive, ERenderPassType passType);
};

void CEnginePrimitiveManagerWeatherMask::RenderSubPrimitive(CEngineSubPrimitiveBase& subPrimitive, ERenderPassType passType)
{
    CEngineInternalPrimitiveWeatherMask* primitive = static_cast<CEngineInternalPrimitiveWeatherMask*>(subPrimitive.GetParentBase());
    g_pEngineWeatherRenderer->AddWeatherMask(CWeatherMask(primitive->BSphere, primitive->BBox, primitive->InvTransform, primitive->Scale), primitive->Flags);
}