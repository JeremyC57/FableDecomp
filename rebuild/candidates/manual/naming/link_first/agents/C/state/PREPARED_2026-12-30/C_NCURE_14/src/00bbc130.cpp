// CEnginePrimitiveManagerParticleGroup::RenderSubPrimGroups(CEngineInternalPrimitiveBase& primitive, ERenderPassType pass, const CMatrix3x4& transform) -- render a particle group's member primitive by type: nested groups recurse over their children, sprites and sprite trails go straight to their managers (the trail restoring the vertex-shader constant layout), everything else through its manager's virtual sub-primitive render
// NF151 (2026-11-20, q4669): the local CShaderRenderManager model and its `g_ShaderRenderManager` global are replaced by
//   engine/CShaderRenderManager.h: the singleton is the private static ?SingletonInstance@CShaderRenderManager@@0V1@A (0x013BC470) reached through
//   the inline ?Get@CShaderRenderManager@@SIAAV1@XZ, the current layout through the inline PeekVertexShaderConstantLayout (+0x08).
// Naming (NF172, 2026-11-20, q4810 / q4811): RenderSingleSprite 0x00BC04F0 / RenderSingleSpriteTrail 0x00BBE090 take the sub-primitive by
//   reference (Ego_r.pdb 0x00A759A0 / 0x00A73690 + FableWin.pdb 0x02EB58B0 / 0x02EB27E0 ...QAEXAAVCEngineSubPrimitiveBase@@W4ERenderPassType@@@Z);
//   were the pointer forms PAV; both managers come from their shared headers.
// Leaf: ?RenderSubPrimGroups@CEnginePrimitiveManagerParticleGroup@@IAEXAAVCEngineInternalPrimitiveBase@@W4ERenderPassType@@ABVCMatrix3x4@@@Z
// NF95 (part 2, q11381): 0x01436EB0 is NEngineInternal::GPVideoOptions (FableWin.pdb public ?GPVideoOptions@NEngineInternal@@3PBVCEngineVideoOptions@@B,
//   FableWin 0x04AC8094; Ego_r.pdb data order GPLightingManager / GPEngine / GPVideoOptions; CEngine::SetVideoOptions 0x00B24690 stores
//   &VideoOptions there), a pointer to const CEngineVideoOptions (Ego_r.pdb layout, 0x34 bytes).
// Naming wave 35c: FableWin.pdb + Ego_r.pdb protected (IAE); queue land0411f.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BBC130, length 480 bytes (switch tables inline), `ret 0Ch`.
// Callees: CBaseClassNonCopyable::CBaseClassNonCopyable 0x0099A2F0 / CBaseClassNonCopyable::~CBaseClassNonCopyable 0x0099A300 (the CEngineSubPrimitiveBase local, vtable 0x012A3E7C;
//   its out-of-line ctor 0x00B98A50 in the type-30 case), CEnginePrimitiveManagerParticleSpriteGroup::RenderSingleSprite
//   0x00BC04F0, CEnginePrimitiveManagerParticleSpriteTrailGroup::RenderSingleSpriteTrail 0x00BBE090,
//   CShaderRenderManager::SetVertexShaderConstantLayout 0x0098B5E0 (singleton 0x013BC470, current layout +8),
//   virtual slot 5 of the type's primitive manager.
// Globals: the primitive manager table @ 0x01436E84 (managers by type at +0x10), NEngineInternal::GPVideoOptions @ 0x01436EB0
//   (EffectsQuality +0x2c >= HIGH gates type 30).
// Layout: the primitive's type at +8, a group's member list (STLport list, element primitive at node +0xc) at +0x48.
// Shape: switch over the type (7 sprite, 20 trail, 24 group, 30 gated, default); the sub-primitive is a stack
//   CEngineSubPrimitiveBase(primitive) with the implicit destructor (no vtable re-store, just ~CBase) at the end of each
//   case; VC7.1's per-function inline budget leaves the fourth constructor (type 30) out of line, as retail.
class CMatrix3x4;
#include "engine/CEngineRenderEnums.h"

#define FABLE_RETAIL_PASS22_PRIMITIVE_IMPLICIT_DESTRUCTORS   // the ??_G 0x00B9C110 stores no own vtable and frees through the class operator delete 0x00BEB550
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#include "engine/CEngineSubPrimitiveBase.h"


// NF46 (round 7): the 0x01436E84 global is NEngineInternal::GPPrimitiveTypeInfo (Ego_r.pdb / FableWin.pdb
// ?GPPrimitiveTypeInfo@NEngineInternal@@3PAVCEnginePrimitiveTypeInfo@@A); the manager is its FableWin.pdb inline GetPrimitiveManager(type)
// (PrimitiveManagers +0x10, engine/CEnginePrimitiveTypeInfo.h), a CEnginePrimitiveManager
// (engine/CEnginePrimitiveManager.h: the Ego_r.pdb virtuals in retail slot order, RenderSubPrimitive slot 5). Were the
// CEnginePrimitiveManagerTable / g_pPrimitiveManagers and local CEnginePrimitiveManager slot-view stand-ins.
#define FABLE_RETAIL_CENGINEPRIMITIVETYPEINFO
#include "engine/CEnginePrimitiveTypeInfo.h"
namespace NEngineInternal { extern CEnginePrimitiveTypeInfo* GPPrimitiveTypeInfo; }   // 0x01436E84
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERPARTICLESPRITEGROUP
#include "engine/CEnginePrimitiveManagerParticleSpriteGroup.h"
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERPARTICLESPRITETRAILGROUP_CLASS
#define FABLE_RETAIL_SPRITETRAILGROUP_RENDER_SINGLE_DECL
#include "engine/CEnginePrimitiveManagerParticleSpriteTrailGroup.h"


#define FABLE_RETAIL_CENGINEVIDEOOPTIONS_CTOR
#include "engine/CEngineVideoOptions.h"
namespace NEngineInternal { extern const CEngineVideoOptions* GPVideoOptions; }   // 0x01436EB0 (NF95 q11381: FableWin.pdb ?GPVideoOptions@NEngineInternal@@3PBVCEngineVideoOptions@@B)

#include "engine/CShaderRenderManager.h"

#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEPARTICLEGROUP
#include "engine/CEngineInternalPrimitiveParticleGroup.h"

#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERPARTICLEGROUP_RENDER
#include "engine/CEnginePrimitiveManagerParticleGroup.h"

void CEnginePrimitiveManagerParticleGroup::RenderSubPrimGroups(CEngineInternalPrimitiveBase& primitive, ERenderPassType pass,
                                                               const CMatrix3x4& transform)
{
    switch (primitive.GetType()) {
    case 24: {
        CEngineInternalPrimitiveParticleGroup& group = static_cast<CEngineInternalPrimitiveParticleGroup&>(primitive);
        for (std::list<CEnginePrimitiveHandle>::iterator it = group.Primitives.begin(); it != group.Primitives.end(); ++it)
            RenderSubPrimGroups(static_cast<CEngineInternalPrimitiveBase&>((*it).GetData()), pass, transform);
        break;
    }
    case 7: {
        CEnginePrimitiveManagerParticleSpriteGroup* manager = (CEnginePrimitiveManagerParticleSpriteGroup*)NEngineInternal::GPPrimitiveTypeInfo->GetPrimitiveManager(27);
        CEngineSubPrimitiveBase subPrimitive(&primitive);
        manager->RenderSingleSprite(subPrimitive, pass);
        break;
    }
    case 20: {
        CEnginePrimitiveManagerParticleSpriteTrailGroup* manager = (CEnginePrimitiveManagerParticleSpriteTrailGroup*)NEngineInternal::GPPrimitiveTypeInfo->GetPrimitiveManager(29);
        CEngineSubPrimitiveBase subPrimitive(&primitive);
        manager->RenderSingleSpriteTrail(subPrimitive, pass);
        long layout = CShaderRenderManager::Get().PeekVertexShaderConstantLayout();
        CShaderRenderManager::Get().SetVertexShaderConstantLayout(5);
        CShaderRenderManager::Get().SetVertexShaderConstantLayout(layout);
        break;
    }
    case 30: {
        if (NEngineInternal::GPVideoOptions && NEngineInternal::GPVideoOptions->EffectsQuality >= ENGINE_VIDEO_OPTION_QUALITY_HIGH) {
            CEnginePrimitiveManager* manager = NEngineInternal::GPPrimitiveTypeInfo->GetPrimitiveManager(primitive.GetType());
            CEngineSubPrimitiveBase subPrimitive(&primitive);
            manager->RenderSubPrimitive(subPrimitive, pass);
        }
        break;
    }
    default: {
        CEnginePrimitiveManager* manager = NEngineInternal::GPPrimitiveTypeInfo->GetPrimitiveManager(primitive.GetType());
        CEngineSubPrimitiveBase subPrimitive(&primitive);
        manager->RenderSubPrimitive(subPrimitive, pass);
        break;
    }
    }
}