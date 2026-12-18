// CEnginePrimitiveManagerParticleGroup::RenderPrimitive(CEngineInternalPrimitiveBase&, EEngineRenderLayer, CEngineSubPrimitiveChain&) -- when enabled, queue a 3D particle group as a pool-allocated sub-primitive at its distance from the camera: in list 1 (water-stage group without z-writes) or 0, or for a screen-displacement group (when the displacement pass is available) in lists 5 and 6 with a second displacement sub-primitive; returns 2 (rendered), 0 when disabled
// Leaf: ?RenderPrimitive@CEnginePrimitiveManagerParticleGroup@@UAE?AW4ERendered@@AAVCEngineInternalPrimitiveBase@@W4EEngineRenderLayer@@AAVCEngineSubPrimitiveChain@@@Z
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BBBF70, length 307 bytes (`ret 0Ch`, virtual).
// Callees: CEngineSubPrimitiveBase::operator new @ 0x00BEB540 (`__fastcall`, size 0x18), CBaseClassNonCopyable::CBaseClassNonCopyable @ 0x0099A2F0,
// CEngineSubPrimitiveParticleGroup::CEngineSubPrimitiveParticleGroup(CEngineInternalPrimitiveBase&) @ 0x00BBBDB0 (second
// construction out of line), CEngineSubPrimitiveRenderer::AddSubPrimitive @ 0x00B84720 (renderer @ 0x01436E74); camera @ 0x01436EA0
// (WorldPosition +0x54), displacement-pass flag byte +0xef of the engine settings @ 0x01436E38.
// Layout: the 2D twin Render2DPrimitive 0x00BE0CD0 (parked) and the landed Decal RenderPrimitive 0x00BBA340; the group's WorldPos
// +0x5c, ScreenDisplacement +0xa0, WaterStage +0xa4, ZBufferWritable +0xa8 (retail offsets of the landed 2D Update 0x00BE0DE0).
// Shape: the 0x1c frame is `this` (spilled: ebp later carries the distance), the camera delta as a C3DVector LOCAL (its X spilled;
// three float locals give a 0x10 frame with dx in the argument slot) and a copy of WorldPos (its Z copied through eax); the
// distance is a named float homed in the dead `primitive` slot; the sort list is the `WaterStage && !ZBufferWritable ? 1 : 0`
// ternary; RenderFlags/Alpha are assigned after each `new`.
// Naming (kit P2_NEI_1, 2026-12-18): 0x01436E74 binds ?GPSubPrimitiveRenderer@NEngineInternal@@3PAVCEngineSubPrimitiveRenderer@@A (was the descriptive g_pEngineSubPrimitiveRenderer) -- the Ego_d.pdb data symbol (one PDB name set, owner 2026-11-30), the spelling of the definer CEngine::Initialise 0x00B26360.
#include "engine/C3DVector.h"
#include <math.h>
enum ESubPrimitiveType { };                       // the renderer's sort-list index (values unused here)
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
};
class CEngineSubPrimitiveParticleGroup : public CEngineSubPrimitiveBase {   // vtable 0x012A5BB0
public:
    CEngineSubPrimitiveParticleGroup(CEngineInternalPrimitiveBase& parent) : CEngineSubPrimitiveBase(parent) { }   // 0x00BBBDB0
    virtual ~CEngineSubPrimitiveParticleGroup();
};

class CEngineCamera { public:
    unsigned char _pad00[0x54];
    C3DVector     WorldPosition;                    // +0x54
};
namespace NEngineInternal { extern CEngineCamera* GPCamera; }              // 0x01436EA0

class CEngineInternalPrimitiveParticleGroup {      // retail layout
public:
    unsigned char _pad00[0x5c];
    C3DVector     WorldPos;                         // +0x5c
    unsigned char _pad68[0x38];
    bool          ScreenDisplacement;               // +0xa0
    unsigned char _pada1[3];
    long          WaterStage;                       // +0xa4
    bool          ZBufferWritable;                  // +0xa8
};

// NF45 (round 7): 0x01436E38 is NEngineInternal::GPScreenEffectDisplacementRenderer (Ego_r.pdb / FableWin.pdb
//   ?GPScreenEffectDisplacementRenderer@NEngineInternal@@3PAVCEngineScreenEffectDisplacementRenderer@@A) and its +0xEF byte is
//   Enable3DDisplacement, read through the FableWin.pdb inline GetEnable3DDisplacement() (engine/CEngineScreenEffectDisplacementRenderer.h
//   repo opt-in _GETENABLE3D); was the address-named CEngineSettings_01436e38 / g_pEngineSettings_01436e38 view.
#define FABLE_RETAIL_CENGINESCREENEFFECTDISPLACEMENTRENDERER_GETENABLE3D
#include "engine/CEngineScreenEffectDisplacementRenderer.h"
namespace NEngineInternal { extern CEngineScreenEffectDisplacementRenderer* GPScreenEffectDisplacementRenderer; }   // 0x01436E38

class CEngineSubPrimitiveRenderer {
public:
    void AddSubPrimitive(ESubPrimitiveType type, CEngineSubPrimitiveBase* subPrimitive, float distance, CEnginePrimitiveManager* manager);   // 0x00B84720 (Ego_r/FableWin ?AddSubPrimitive@CEngineSubPrimitiveRenderer@@QAEXW4ESubPrimitiveType@@PAVCEngineSubPrimitiveBase@@MPAVCEnginePrimitiveManager@@@Z)
};
namespace NEngineInternal { extern CEngineSubPrimitiveRenderer* GPSubPrimitiveRenderer; }   // 0x01436E74

enum ERendered { RENDERED_NOTHING = 0, RENDERED_SUB_PRIMITIVES = 2 };
enum EEngineRenderLayer { ENGINE_RENDER_LAYER_DEFAULT = 0 };
class CEngineSubPrimitiveChain;

class CEnginePrimitiveManagerParticleGroup {
public:
    void*         SceneList;                        // +0x04
    bool          Enable;                           // +0x08
    virtual ERendered RenderPrimitive(CEngineInternalPrimitiveBase& primitive, EEngineRenderLayer layer, CEngineSubPrimitiveChain& chain);
};

ERendered CEnginePrimitiveManagerParticleGroup::RenderPrimitive(CEngineInternalPrimitiveBase& primitive, EEngineRenderLayer layer,
                                                                CEngineSubPrimitiveChain& chain)
{
    if (!Enable)
        return RENDERED_NOTHING;
    CEngineInternalPrimitiveParticleGroup& group = (CEngineInternalPrimitiveParticleGroup&)primitive;
    CEngineSubPrimitiveParticleGroup* subPrimitive = new CEngineSubPrimitiveParticleGroup(primitive);
    subPrimitive->RenderFlags = 0;
    subPrimitive->Alpha = 0xff;
    C3DVector position = group.WorldPos;
    C3DVector delta(position.X - NEngineInternal::GPCamera->WorldPosition.X, position.Y - NEngineInternal::GPCamera->WorldPosition.Y,
                    position.Z - NEngineInternal::GPCamera->WorldPosition.Z);
    float distance = (float)sqrt(delta.X * delta.X + delta.Y * delta.Y + delta.Z * delta.Z);
    if (group.ScreenDisplacement) {
        if (NEngineInternal::GPScreenEffectDisplacementRenderer->GetEnable3DDisplacement()) {
            NEngineInternal::GPSubPrimitiveRenderer->AddSubPrimitive((ESubPrimitiveType)5, subPrimitive, distance, (CEnginePrimitiveManager*)this);
            CEngineSubPrimitiveParticleGroup* displacement = new CEngineSubPrimitiveParticleGroup(primitive);
            displacement->RenderFlags = 0;
            displacement->Alpha = 0xff;
            NEngineInternal::GPSubPrimitiveRenderer->AddSubPrimitive((ESubPrimitiveType)6, displacement, distance, (CEnginePrimitiveManager*)this);
        }
    } else {
        NEngineInternal::GPSubPrimitiveRenderer->AddSubPrimitive((ESubPrimitiveType)(group.WaterStage != 0 && !group.ZBufferWritable ? 1 : 0), subPrimitive, distance,
                                                       (CEnginePrimitiveManager*)this);
    }
    return RENDERED_SUB_PRIMITIVES;
}