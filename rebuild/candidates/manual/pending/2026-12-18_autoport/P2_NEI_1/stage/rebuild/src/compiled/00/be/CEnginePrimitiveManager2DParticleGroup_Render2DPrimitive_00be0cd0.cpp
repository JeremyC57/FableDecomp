// Retry 10b (B-12 sweep): the first sub-primitive is a const REFERENCE to the new-expression's pointer (`CEngineSubPrimitiveParticleGroup* const& subPrimitive = new ...`): the layer-enable byte load then encodes retail's `[eax+ecx+320h]` (layer as the SIB base); a value local gives `[ecx+eax+320h]`.
// CEnginePrimitiveManager2DParticleGroup::Render2DPrimitive(CEngineInternalPrimitiveBase&, CEngineSubPrimitiveChain&, ESubPrimitiveType) -- when the manager and the group's 2D layer are enabled, queue the group as a pool-allocated sub-primitive at its layer's depth: in the given sort list, or (for a screen-displacement group, when the displacement pass is available) in lists 5 and 6 with a second displacement sub-primitive
// Leaf: ?Render2DPrimitive@CEnginePrimitiveManager2DParticleGroup@@UAEXAAVCEngineInternalPrimitiveBase@@AAVCEngineSubPrimitiveChain@@W4ESubPrimitiveType@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BE0CD0, length 256 bytes (`ret 0Ch`, virtual).
// Callees: CEngineSubPrimitiveBase::operator new @ 0x00BEB540 (`__fastcall`, size 0x18), CBaseClassNonCopyable::CBaseClassNonCopyable @ 0x0099A2F0,
// CEngineSubPrimitiveParticleGroup::CEngineSubPrimitiveParticleGroup(CEngineInternalPrimitiveBase&) @ 0x00BBBDB0 (the second
// construction calls it out of line; the first is inlined), CEnginePrimitiveRenderer2D::Layer2DToSortDistance(EEngine2DLayer)
// @ 0x00B4A6A0 (2D renderer @ 0x01436E7C, layer-enable bytes at +0x320), CEngineSubPrimitiveRenderer::AddSubPrimitive(long,
// CEngineSubPrimitiveBase*, float, CEnginePrimitiveManager*) @ 0x00B84720 (renderer @ 0x01436E74); the displacement-pass flag is
// byte +0xee of the engine settings @ 0x01436E38. Vtable 0x012A5BB0 = CEngineSubPrimitiveParticleGroup.
// Layout: the sub-primitive classes as the landed CEnginePrimitiveManagerDecal::RenderPrimitive 0x00BBA340 (RenderFlags +4,
// Alpha +8, Parent +0xc, NextSubPrimitive +0x10); the group's ScreenDisplacement +0xa0 and Layer +0xac as the landed
// CEngineInternalPrimitive2DParticleGroup::Update 0x00BE0DE0; the manager's Enable +8.
// Shape: RenderFlags/Alpha are assigned after `new` (stored through the possibly-null pointer); the layer depth is a named
// float homed in the dead `primitive` argument slot; the chain argument is unused.
// Naming (kit P2_NEI_1, 2026-12-18): 0x01436E74 binds ?GPSubPrimitiveRenderer@NEngineInternal@@3PAVCEngineSubPrimitiveRenderer@@A (was the descriptive g_pEngineSubPrimitiveRenderer) -- the Ego_d.pdb data symbol (one PDB name set, owner 2026-11-30), the spelling of the definer CEngine::Initialise 0x00B26360.
enum EEngine2DLayer { };                         // Ego_r.pdb layer enum (passed as a 32-bit value)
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

class CEngineInternalPrimitive2DParticleGroup {    // retail layout (see the landed Update 0x00BE0DE0)
public:
    unsigned char _pad00[0xa0];
    bool          ScreenDisplacement;               // +0xa0
    unsigned char _pada1[0xb];
    long          Layer;                            // +0xac
};

class CEnginePrimitiveRenderer2D {
public:
    unsigned char _pad[0x320];
    bool          LayerEnabled[1];                  // +0x320 (indexed by layer)
    float Layer2DToSortDistance(EEngine2DLayer layer); // 0x00B4A6A0
};
namespace NEngineInternal { extern CEnginePrimitiveRenderer2D* GPPrimitiveRenderer2D; }   // 0x01436E7C

// NF45 (round 7): 0x01436E38 is NEngineInternal::GPScreenEffectDisplacementRenderer (Ego_r.pdb / FableWin.pdb
//   ?GPScreenEffectDisplacementRenderer@NEngineInternal@@3PAVCEngineScreenEffectDisplacementRenderer@@A) and its +0xEE byte is the
//   Ego_r.pdb member Enable2DDisplacement (engine/CEngineScreenEffectDisplacementRenderer.h); was the address-named
//   CEngineSettings_01436e38 / g_pEngineSettings_01436e38 view.
#include "engine/CEngineScreenEffectDisplacementRenderer.h"
namespace NEngineInternal { extern CEngineScreenEffectDisplacementRenderer* GPScreenEffectDisplacementRenderer; }   // 0x01436E38

class CEngineSubPrimitiveRenderer {
public:
    void AddSubPrimitive(ESubPrimitiveType type, CEngineSubPrimitiveBase* subPrimitive, float distance, CEnginePrimitiveManager* manager);   // 0x00B84720 (Ego_r/FableWin ?AddSubPrimitive@CEngineSubPrimitiveRenderer@@QAEXW4ESubPrimitiveType@@PAVCEngineSubPrimitiveBase@@MPAVCEnginePrimitiveManager@@@Z)
};
namespace NEngineInternal { extern CEngineSubPrimitiveRenderer* GPSubPrimitiveRenderer; }   // 0x01436E74

class CEngineSubPrimitiveChain;

class CEnginePrimitiveManager2DParticleGroup {
public:
    void*         SceneList;                        // +0x04
    bool          Enable;                           // +0x08
    virtual void Render2DPrimitive(CEngineInternalPrimitiveBase& primitive, CEngineSubPrimitiveChain& chain, ESubPrimitiveType type);
};

void CEnginePrimitiveManager2DParticleGroup::Render2DPrimitive(CEngineInternalPrimitiveBase& primitive, CEngineSubPrimitiveChain& chain,
                                                               ESubPrimitiveType type)
{
    if (!Enable)
        return;
    CEngineInternalPrimitive2DParticleGroup& group = (CEngineInternalPrimitive2DParticleGroup&)primitive;
    if (!NEngineInternal::GPPrimitiveRenderer2D->LayerEnabled[group.Layer])
        return;
    CEngineSubPrimitiveParticleGroup* const& subPrimitive = new CEngineSubPrimitiveParticleGroup(primitive);
    subPrimitive->Alpha = 0xff;
    subPrimitive->RenderFlags = 1;
    float depth = NEngineInternal::GPPrimitiveRenderer2D->Layer2DToSortDistance((EEngine2DLayer)group.Layer);
    if (group.ScreenDisplacement) {
        if (!NEngineInternal::GPScreenEffectDisplacementRenderer->Enable2DDisplacement)
            return;
        NEngineInternal::GPSubPrimitiveRenderer->AddSubPrimitive((ESubPrimitiveType)5, subPrimitive, depth, (CEnginePrimitiveManager*)this);
        CEngineSubPrimitiveParticleGroup* displacement = new CEngineSubPrimitiveParticleGroup(primitive);
        displacement->Alpha = 0xff;
        displacement->RenderFlags = 0x80;
        NEngineInternal::GPSubPrimitiveRenderer->AddSubPrimitive((ESubPrimitiveType)6, displacement, depth, (CEnginePrimitiveManager*)this);
        return;
    }
    NEngineInternal::GPSubPrimitiveRenderer->AddSubPrimitive(type, subPrimitive, depth, (CEnginePrimitiveManager*)this);
}