// CEnginePrimitiveManagerWeaponTrails::RenderPrimitive(CEngineInternalPrimitiveBase&, EEngineRenderLayer, CEngineSubPrimitiveChain&) -- when the manager is enabled and the first trail strip has points, wrap the trail in a pool-allocated sub-primitive and queue it on the sub-primitive renderer at the camera distance of its head point; returns 2 (rendered) when enabled, else 0
// Leaf: ?RenderPrimitive@CEnginePrimitiveManagerWeaponTrails@@UAE?AW4ERendered@@AAVCEngineInternalPrimitiveBase@@W4EEngineRenderLayer@@AAVCEngineSubPrimitiveChain@@@Z
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12). Also: local GetMagnitude replaced by the header GetMagnitude (same computation).
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BCC700, length 192 bytes (ret 0Ch, virtual).
// Callees: CEngineSubPrimitiveBase::operator new 0x00BEB540 (`__fastcall`, size 0x18 in ecx: the sub-primitive pool),
// CBaseClassNonCopyable::CBaseClassNonCopyable 0x0099A2F0, CEngineSubPrimitiveRenderer::AddSubPrimitive(CEngineSubPrimitiveBase*,
// float distance, unsigned char alpha, unsigned long flags, CEnginePrimitiveManager*) 0x00B846E0 on the renderer @ 0x01436E74;
// the camera global @ 0x01436EA0 (world position +0x54). Vtable 0x012A6AD0 = CEngineSubPrimitiveWeaponTrail (RTTI).
// Layout: CEnginePrimitiveManager::Enable +8; CEngineInternalPrimitiveWeaponTrail::Trail +0x5C (PDB, CArray of CArray<C3DVector>;
// only strip 0 is looked at, without an emptiness test of the outer array); CEngineSubPrimitiveBase (PDB 0x18): Parent +0xC, NextSubPrimitive +0x10.
// Shape: the landed Decal body (0x00BBA340) with the distance computed first: the head point is copied into a C3DVector
// local (X/Y forwarded to the FPU, Z through a register into the frame), the camera is subtracted with the inline
// operator-, and the magnitude is homed in the dead layer-argument slot across the new. Trail is the shared CArray model
// (FABLE_RETAIL_CARRAY: index through begin()) read through a const reference: `!Trail[0].empty()` then `Trail[0][0]` gives
// retail's strip load (`mov ecx,[eax]` compare, then `mov eax,ecx`) and the renderer/distance loads before the pushes; a
// raw first/last struct or a bound strip reference reloads the pointer (dl 13-15).
// Naming (kit P2_NEI_1, 2026-12-18): 0x01436E74 binds ?GPSubPrimitiveRenderer@NEngineInternal@@3PAVCEngineSubPrimitiveRenderer@@A (was the descriptive g_pEngineSubPrimitiveRenderer) -- the Ego_d.pdb data symbol (one PDB name set, owner 2026-11-30), the spelling of the definer CEngine::Initialise 0x00B26360.
#include <math.h>
#define FABLE_RETAIL_CARRAY
#include "engine/CArray.h"

#include "engine/C3DVector.h"

#include "engine/CBaseClassNonCopyable.h"   // NF79 (q10957): the protected root ctor ??0CBaseClassNonCopyable@@IAE@XZ 0x0099A2F0 (was a local public model)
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

// NF46 (round 7): the 0x01436EA0 global is NEngineInternal::GPCamera (Ego_r.pdb / FableWin.pdb ?GPCamera@NEngineInternal@@3PAVCEngineCamera@@A),
// the position its inline PeekCameraPos() (CameraDesc.WorldPosition +0x54, engine/CEngineCamera.h); was a local struct CEngineCamera
// model / g_pEngineCamera.
#define FABLE_RETAIL_CENGINECOMPONENT
#define FABLE_RETAIL_CENGINECAMERA_POSITION
#include "engine/CEngineCamera.h"
namespace NEngineInternal { extern CEngineCamera* GPCamera; }                          // 0x01436EA0

class CEngineInternalPrimitiveWeaponTrail {
public:
    unsigned char     _base[0x5c];
    CArray<CArray<C3DVector> > Trail;               // +0x5c
};
class CEngineSubPrimitiveWeaponTrail : public CEngineSubPrimitiveBase {   // vtable 0x012A6AD0
public:
    CEngineSubPrimitiveWeaponTrail(CEngineInternalPrimitiveBase& parent) : CEngineSubPrimitiveBase(parent) { }
};
class CEngineSubPrimitiveRenderer {
public:
    void AddSubPrimitive(CEngineSubPrimitiveBase* subPrimitive, float distance, unsigned char alpha, unsigned long flags,
                         CEnginePrimitiveManager* manager);   // 0x00B846E0
};
namespace NEngineInternal { extern CEngineSubPrimitiveRenderer* GPSubPrimitiveRenderer; }   // 0x01436E74

enum ERendered { RENDERED_NOTHING = 0, RENDERED_SUB_PRIMITIVES = 2 };
enum EEngineRenderLayer { ENGINE_RENDER_LAYER_DEFAULT = 0 };
class CEngineSubPrimitiveChain;

class CEnginePrimitiveManagerWeaponTrails {
public:
    void*         SceneList;                        // +0x04
    bool          Enable;                           // +0x08
    virtual ERendered RenderPrimitive(CEngineInternalPrimitiveBase& primitive, EEngineRenderLayer layer,
                                      CEngineSubPrimitiveChain& chain);
};

ERendered CEnginePrimitiveManagerWeaponTrails::RenderPrimitive(CEngineInternalPrimitiveBase& primitive, EEngineRenderLayer layer,
                                                               CEngineSubPrimitiveChain& chain)
{
    if (!Enable)
        return RENDERED_NOTHING;
    const CEngineInternalPrimitiveWeaponTrail& trail = (const CEngineInternalPrimitiveWeaponTrail&)primitive;
    if (!trail.Trail[0].empty()) {
        C3DVector head = trail.Trail[0][0];
        float distance = (head - NEngineInternal::GPCamera->PeekCameraPos()).GetMagnitude();
        NEngineInternal::GPSubPrimitiveRenderer->AddSubPrimitive(new CEngineSubPrimitiveWeaponTrail(primitive), distance, 0xff, 1,
                                                       (CEnginePrimitiveManager*)this);
    }
    return RENDERED_SUB_PRIMITIVES;
}