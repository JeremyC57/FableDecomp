// CEnginePrimitiveManagerWeatherMask::RenderSubPrimitive(CEngineSubPrimitiveBase&, ERenderPassType) -- copies the parent weather-mask primitive's sphere, box, inverse transform and scale into a CWeatherMask and hands it with the primitive's flags to the weather renderer
// Leaf: ?RenderSubPrimitive@CEnginePrimitiveManagerWeatherMask@@UAEXAAVCEngineSubPrimitiveBase@@W4ERenderPassType@@@Z
// Naming (NF540, 2026-11-30; NF533-1, R489-3): Ego_r.pdb / FableWin.pdb ?RenderSubPrimitive@CEnginePrimitiveManagerWeatherMask@@UAEXAAVCEngine
//   SubPrimitiveBase@@W4ERenderPassType@@@Z (the catalog signature); the pass type is the ERenderPassType enum from engine/CEngineRenderEnums.h
//   (was `long`; unused). No engine header declares CEnginePrimitiveManagerWeatherMask, so the row-local model is respelled. Was
//   ?RenderSubPrimitive@CEnginePrimitiveManagerWeatherMask@@UAEXAAVCEngineSubPrimitiveBase@@J@Z.
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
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

#include "engine/C3DVector.h"
#include "engine/CEngineRenderEnums.h"
class C3DBoundingSphere { public: C3DVector Center; float Radius; };
class C3DBoundingBox { public: C3DVector Min; C3DVector Max; };
class CMatrix3x4 { public: float m[12]; };                      // XAxis, YAxis, ZAxis, Position: a POD block

class CWeatherMask { public:                                    // 0x5c bytes (PDB)
    C3DBoundingSphere BSphere;                           // +0x00
    C3DBoundingBox    BBox;                              // +0x10
    CMatrix3x4        InvTransform;                      // +0x28
    float             Scale;                             // +0x58
    CWeatherMask(const C3DBoundingSphere& bSphere, const C3DBoundingBox& bBox, const CMatrix3x4& invTransform, const float& scale)
        : BSphere(bSphere), BBox(bBox), InvTransform(invTransform), Scale(scale) { }
};

class CEngineInternalPrimitiveWeatherMask { public:             // CEngineInternalPrimitiveBase (0x48) + the mask data
    unsigned char     _base[0x48];
    C3DBoundingSphere BSphere;                           // +0x48
    C3DBoundingBox    BBox;                              // +0x58
    CMatrix3x4        InvTransform;                      // +0x70
    float             Scale;                             // +0xa0
    unsigned long     Flags;                             // +0xa4
};
class CEngineSubPrimitiveBase { public:                         // PDB, 0x18 bytes
    void*                                vptr;           // +0x00
    unsigned long                        RenderFlags;    // +0x04
    unsigned char                        Alpha;          // +0x08
    CEngineInternalPrimitiveWeatherMask* Parent;         // +0x0c
    CEngineSubPrimitiveBase*             NextSubPrimitive; // +0x10
    void*                                Manager;        // +0x14
};

class CEngineWeatherRenderer { public:
    unsigned char _pad0[0x66c];
    CWeatherMask  WeatherMaskList[3];             // +0x66c (engine/CEngineWeatherRenderer.h)
    long          CurrentMask;                    // +0x780
    void AddWeatherMask(const CWeatherMask& mask, unsigned long flags);   // 0x00B50C80
};
// NF540 (F538-2): 0x00B50C80's body (the 0x00B50C80 row's, over the engine/CEngineWeatherRenderer.h offsets WeatherMaskList +0x66C,
//   CurrentMask +0x780) replaces the stand-in body; the call stays out of line, as retail. Defined `inline` and kept out of line, it is a
//   pick-any COMDAT that reads EQ at 0x00B50C80 (a strong body would duplicate the row's self). VC7.1 then sees that the address-taken
//   mask does not escape; a declaration-only call moves this leaf (raw-unequal, 136 v 136). That retail had the body visible here is
//   not proven (DEBT); it is the only form measured to keep the leaf.
#ifdef _MSC_VER
__declspec(noinline)
#endif
inline void CEngineWeatherRenderer::AddWeatherMask(const CWeatherMask& mask, unsigned long)
{
    WeatherMaskList[CurrentMask] = mask;
    CurrentMask = (CurrentMask + 1) % 3;
}
extern CEngineWeatherRenderer* g_pEngineWeatherRenderer;  // 0x01436E44

class CEnginePrimitiveManagerWeatherMask { public:
    virtual void RenderSubPrimitive(CEngineSubPrimitiveBase& subPrimitive, ERenderPassType passType);
};

void CEnginePrimitiveManagerWeatherMask::RenderSubPrimitive(CEngineSubPrimitiveBase& subPrimitive, ERenderPassType passType)
{
    CEngineInternalPrimitiveWeatherMask* primitive = subPrimitive.Parent;
    CWeatherMask mask(primitive->BSphere, primitive->BBox, primitive->InvTransform, primitive->Scale);
    g_pEngineWeatherRenderer->AddWeatherMask(mask, primitive->Flags);
}