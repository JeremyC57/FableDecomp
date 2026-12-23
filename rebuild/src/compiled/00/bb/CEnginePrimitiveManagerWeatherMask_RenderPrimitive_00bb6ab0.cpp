// Leaf: ?RenderPrimitive@CEnginePrimitiveManagerWeatherMask@@UAE?AW4ERendered@@AAVCEngineInternalPrimitiveBase@@W4EEngineRenderLayer@@AAVCEngineSubPrimitiveChain@@@Z
// CEnginePrimitiveManagerWeatherMask::RenderPrimitive(CEngineInternalPrimitiveBase&, EEngineRenderLayer, CEngineSubPrimitiveChain&) -- when enabled, queues the weather mask as a pool-allocated sub-primitive at the distance of its bounding-sphere centre from the camera (alpha 0xff, render flags 1); returns 2 (rendered), else 0
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Grade: RELOCATION_MATCH -- the squared distance is accumulated in three statements (`float d2 = dy * dy; d2 += dz * dz; d2 += dx * dx;`), which fixes the x87 square order to Y, Z, X as retail; a single-expression sum squares Z first
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BB6AB0, length 150 bytes (+ int3 padding).
// Callees: 0x00BEB540 CEngineSubPrimitiveBase::operator new (`__fastcall`, size 0x18 in ecx), 0x0099A2F0 CBaseClassNonCopyable::CBaseClassNonCopyable(),
// 0x00B846E0 CEngineSubPrimitiveRenderer::AddSubPrimitive(CEngineSubPrimitiveBase*, float, unsigned char,
// unsigned long, CEnginePrimitiveManager*) on the global renderer @ 0x01436E74; the camera global @ 0x01436EA0
// (world position at +0x54). Vtable 0x012A5704 = CEngineSubPrimitiveWeatherMask.
// Layout: CEnginePrimitiveManager::Enable at +8 (PDB); CEngineInternalPrimitiveWeatherMask::BSphere at +0x48 (PDB);
// CEngineSubPrimitiveBase (PDB, 0x18): Parent +0xc, NextSubPrimitive +0x10.
// Shape: the distance is computed BEFORE the allocation (a named float local, parked in the dead `primitive`
// argument slot across the operator new call), the sub-primitive's constructor chain is inlined as in 0x00BBA340.
// Naming (kit P2_NEI_1, 2026-12-18): 0x01436E74 binds ?GPSubPrimitiveRenderer@NEngineInternal@@3PAVCEngineSubPrimitiveRenderer@@A (was the descriptive g_pEngineSubPrimitiveRenderer) -- the Ego_d.pdb data symbol (one PDB name set, owner 2026-11-30), the spelling of the definer CEngine::Initialise 0x00B26360.
#include <math.h>

#include "engine/C3DVector.h"

class CBaseClassNonCopyable {
protected:
    virtual ~CBaseClassNonCopyable();
    CBaseClassNonCopyable();                                       // 0x0099A2F0
};
class CEngineInternalPrimitiveBase;
class CEnginePrimitiveManager;
class __declspec(novtable) CEngineSubPrimitiveBase : public CBaseClassNonCopyable {   // PDB, 0x18 bytes
public:
    unsigned long                 RenderFlags;      // +0x04
    unsigned char                 Alpha;            // +0x08
    CEngineInternalPrimitiveBase* Parent;           // +0x0c
    CEngineSubPrimitiveBase*      NextSubPrimitive; // +0x10
    CEnginePrimitiveManager*      Manager;          // +0x14
    CEngineSubPrimitiveBase(CEngineInternalPrimitiveBase& parent) : Parent(&parent), NextSubPrimitive(0) { }
    static void* __fastcall operator new(unsigned int size);   // 0x00BEB540 (sub-primitive pool)
    static void __fastcall operator delete(void* object);   // 0x00BEB550
};

class CEngineCamera { public:
    unsigned char _pad00[0x54];
    C3DVector     WorldPosition;                    // +0x54 (CameraDesc +0x14, its WorldPosition +0x40)
};
namespace NEngineInternal { extern CEngineCamera* GPCamera; }              // 0x01436EA0

class C3DBoundingSphere { public: C3DVector Center; float Radius; };
class CEngineInternalPrimitiveWeatherMask {         // CEngineInternalPrimitiveBase (0x48) + mask data (PDB)
public:
    unsigned char     _base[0x48];
    C3DBoundingSphere BSphere;                      // +0x48
};
class CEngineSubPrimitiveWeatherMask : public CEngineSubPrimitiveBase {   // vtable 0x012A5704
public:
    CEngineSubPrimitiveWeatherMask(CEngineInternalPrimitiveBase& parent) : CEngineSubPrimitiveBase(parent) { }
};
class CEngineSubPrimitiveRenderer {
public:
    void AddSubPrimitive(CEngineSubPrimitiveBase* subPrimitive, float distance, unsigned char alpha,
                         unsigned long renderFlags, CEnginePrimitiveManager* manager);   // 0x00B846E0
};
namespace NEngineInternal { extern CEngineSubPrimitiveRenderer* GPSubPrimitiveRenderer; }   // 0x01436E74

enum ERendered { RENDERED_NOTHING = 0, RENDERED_SUB_PRIMITIVES = 2 };
enum EEngineRenderLayer { ENGINE_RENDER_LAYER_DEFAULT = 0 };
class CEngineSubPrimitiveChain;

class CEnginePrimitiveManagerWeatherMask {
public:
    void*         SceneList;                        // +0x04
    bool          Enable;                           // +0x08
    virtual ERendered RenderPrimitive(CEngineInternalPrimitiveBase& primitive, EEngineRenderLayer layer,
                                      CEngineSubPrimitiveChain& chain);
};

ERendered CEnginePrimitiveManagerWeatherMask::RenderPrimitive(CEngineInternalPrimitiveBase& primitive,
                                                              EEngineRenderLayer layer, CEngineSubPrimitiveChain& chain)
{
    if (!Enable)
        return RENDERED_NOTHING;
    const CEngineInternalPrimitiveWeatherMask& mask = (const CEngineInternalPrimitiveWeatherMask&)primitive;
    float dx = mask.BSphere.Center.X - NEngineInternal::GPCamera->WorldPosition.X;
    float dy = mask.BSphere.Center.Y - NEngineInternal::GPCamera->WorldPosition.Y;
    float dz = mask.BSphere.Center.Z - NEngineInternal::GPCamera->WorldPosition.Z;
    float d2 = dy * dy;
    d2 += dz * dz;
    d2 += dx * dx;
    float distance = (float)sqrt(d2);
    CEngineSubPrimitiveWeatherMask* subPrimitive = new CEngineSubPrimitiveWeatherMask(primitive);
    NEngineInternal::GPSubPrimitiveRenderer->AddSubPrimitive(subPrimitive, distance, 0xff, 1, (CEnginePrimitiveManager*)this);
    return RENDERED_SUB_PRIMITIVES;
}