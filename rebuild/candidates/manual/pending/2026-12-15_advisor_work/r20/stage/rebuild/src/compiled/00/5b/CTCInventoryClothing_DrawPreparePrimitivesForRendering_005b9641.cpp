// CTCInventoryClothing::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&) -- the inventory hero doll: build the
//   mannequin's blend state, clip box, bounding sphere and orientation from the UI misc-things def, drop morph primitive handles whose
//   mesh is gone, and set one 2D morphed animating mesh primitive per mesh and per (mesh, morph set).
// Retail: Fable.exe (TLC, VC7.1) @ 0x005B9641, 1,455 bytes, /Gr /Os (CTCInventoryClothing vftable slot 11).
// Text: the Codex pass 33 unit (pending/2026-12-14_codex_pass33_return/rows/005b9641/compatibility/skeletal63/preview/005b9641.cpp),
//   read as text, with its FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA define kept (advisor kit r20, 2026-12-15). Codex's 2026-12-15
//   answer dropped that define to make the two ~CCountedPointer<(const) C3DSkeletalMorph> copies 44 bytes, matching the table's
//   2026-12-14 spelling of 0x005BA0CC / 0x005BA0F8 as destructors. Retail says the reverse: 0x005BA0CC / 0x005BA0F8 are ReleaseData
//   and the destructors are the 5-byte jumps 0x005BA4E5 / 0x005BA4F1 (0x007874C0 destroys its CCountedPointer<C3DSkeletalMorph>
//   member by `call 0x005BA4F1`; README of kit r20). With the define the leaf calls ReleaseData at +2C1 / +2C9 (retail 0x005B9901 /
//   0x005B9909 -> 0x005BA0CC / 0x005BA0F8) and the TU's destructor copies are the 5-byte forwarders, as retail's.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CUTSCENE_SPEED_SET_DTOR_PASS30
#define FABLE_RETAIL_CUTSCENE_STRING_CONTAINER_OWNERS
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_GENERATED_SPECIALS_PASS23
#define FABLE_RETAIL_CLOTHING_TREE_ITERATOR_SPEED_PASS33
#define FABLE_RETAIL_C2DBOXF_COPY
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_TYPED_DATA
#define FABLE_RETAIL_C3DORIENTATIONINTERPOLATOR_GENERATED_COPY_PASS23
#define FABLE_RETAIL_SPEECH_SET_DTOR26
#define FABLE_RETAIL_STLP_TREE_ERASE_NOINLINE
#define FABLE_RETAIL_CRGBCOLOUR_CURSOR_COPY_INLINE_PASS22
#define FABLE_RETAIL_TRADE_COMPONENT_QUERY_PASS33
#define FABLE_RETAIL_CTHING_COMPONENT_QUERY_PASS27
#define FABLE_RETAIL_CLOTHING_INTERPOLATOR_STATE_CTOR_PASS33
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_CVECTORMAP_CONST_LOWERBOUND_SPEED_OWNER_PASS27
#define FABLE_RETAIL_UPDATE_CURFEW_PASS29
#ifndef FABLE_MODEL_005B9641
#define FABLE_RETAIL_CUISCREENUNITCONVERTER_ORIGINAL_DIMENSIONS
#define FABLE_RETAIL_CUISCREENUNITCONVERTER_INLINE
#define FABLE_RETAIL_CUISCREENUNITCONVERTER_VECTOR_INLINE
#define FABLE_RETAIL_DRAW_TYPED_ANIMATION
#define FABLE_RETAIL_CENGINEPRIMITIVE_ID_CTOR
#define FABLE_RETAIL_STLP_SET_COPY
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_SCREEN
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_FIND_IF_RANDOM_ACCESS
#define FABLE_RETAIL_STLP_FIND_IF_RANDOM_ACCESS_BODY
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_CUIMISCTHINGSDEF_SIZE_BODY
#define FABLE_RETAIL_C3DORIENTATIONINTERPOLATOR_IMPLICIT_DTOR
#define FABLE_RETAIL_C2DBOXF_CORNERS
#define FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29
// Leaf: ?DrawPreparePrimitivesForRendering@CTCInventoryClothing@@UAEXABVCEnginePrimitivePrepareInfo@@@Z
// Flags: /Gr /Os
#define FABLE_RETAIL_CLOTHING_MANNEQUIN_DRAW
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_POINTEE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ISOPEN
#define FABLE_RETAIL_CTCINVENTORYBASE_PDEF
#define FABLE_RETAIL_CTCINVENTORYBASE_GETPDEF_INLINE
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_CALCULATE
#define FABLE_RETAIL_CINVENTORYDEF_FULL
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_C3DBOUNDINGSPHERE
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_CTOR
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_SETSKELETALMORPH
#define FABLE_RETAIL_CANIMATETHING_MESHANIMS
#define FABLE_RETAIL_CENGINEPRIMITIVEPREPAREINFO
#define FABLE_RETAIL_CMANAGER
#define FABLE_RETAIL_CUISCREENUNITCONVERTER_VECTOR
#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#define FABLE_RETAIL_STLP_TREE_POSTINC
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_CIENGINE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CTCHEROMORPH
#define FABLE_RETAIL_HERO_MORPH_SERIALISE_PASS29
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE_MESHMORPHSET
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_HIDDENMATERIALS
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_TCBASE
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_LIST
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_COVERS

#define FABLE_RETAIL_ASSERT_DEAD_ARM
#define FABLE_RETAIL_PARTICLE_GROUP_DESTRUCTOR_PASS29
#pragma optimize("t",on)
#include "engine/C3DAnimationInterpolator.h"
#pragma optimize("s",on)
#include "engine/CEnginePrimitiveEnums.h"
#include "engine/CThing.h"
#include "engine/CDefString.h"
#include "engine/NUISystem_CUIMiscThingsDef.h"
#include "engine/CInventoryDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CDefinitionManager.h"
#include "engine/CEnginePrimitivePrepareInfo.h"
#include "engine/CIEngine.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CTCInventoryClothing.h"
#include "engine/CTCAnimationComplex.h"
#include "engine/CAnimateThing.h"
#include "engine/C3DAnimationBlendState.h"
#include "engine/CEnginePrimitive2DMorphedAnimatingMesh.h"
#include "engine/CTCHeroMorph.h"
#include "engine/C3DSkeletalMorph.h"
#include "engine/CTCSkeletalMorph.h"
#include "engine/NGraphicAppearance_CMeshInfo.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearanceAnimatedMesh.h"
#include "engine/CTCHeroAttachableAppearanceModifiers.h"
#pragma optimize("t",on)
#include "engine/NUISystem_CUIScreenUnitConverter.h"
#pragma optimize("s",on)
#include "engine/NUISystem_CManager.h"
#include "engine/C2DExtentsF.h"
#include "stlport/fable_algorithm.h"
#include "fable_assert.h"

#pragma optimize("t",on)
namespace std {
typedef _Rb_tree<CCharString,CCharString,_Identity<CCharString>,less<CCharString>,allocator<CCharString> > NameTree;
template<> inline set<CCharString>::set() : _M_t(less<CCharString>(),allocator<CCharString>()) {}
}
#pragma optimize("s",on)

#define FABLE_RETAIL_CLOTHING_PRIMITIVE_CTORS_PASS33
#include "engine/CEnginePrimitive2DMorphedAnimatingMesh.h"

#endif
class CIsMeshInfoWithIndex {
public:
    explicit CIsMeshInfoWithIndex(long index) : Index(index) {}
    bool operator()(const NGraphicAppearance::CMeshInfo& mesh) const { return mesh.Index == Index; }
private:
    long Index;
};

class CIsMeshAndMorphInfoWithIndex {
public:
    explicit CIsMeshAndMorphInfoWithIndex(long index) : Index(index) {}
    bool operator()(const std::pair<NGraphicAppearance::CMeshInfo, CEngineTextureMorphSet>& mesh) const {
        return mesh.first.Index == Index;
    }
private:
    long Index;
};

void CTCInventoryClothing::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo& info)
{
    C2DVector renderPos;
    C2DExtentsF renderExt;
    if (IsInventoryOpen() && PMannequin) {
        CTCAnimationComplex* ptc_animation = 0;
        if (!PMannequin->GetTC(&ptc_animation)) FABLE_RETAIL_ASSERT(false);
        C3DAnimationBlendState anim_blend;
        ptc_animation->GetAnimation().GetInterpolatedMeshAnim(anim_blend, info.Interpolate.PausedCurrent.WFInterpolate);
        CDefPointer<const NUISystem::CUIMiscThingsDef> pmiscthingsdef;
        long misc_thing_def_index = CGameDefinitionManager::Get().GetGlobalIndexFromClassIndex("UI_MISC_THINGS_DEF", 1);
        FABLE_RETAIL_ASSERT(misc_thing_def_index);
        if (!CGameDefinitionManager::Get().GetDef(misc_thing_def_index, &pmiscthingsdef)) FABLE_RETAIL_ASSERT(false);
        C2DVector topleft = NUISystem::CUIScreenUnitConverter::ConvertVector(pmiscthingsdef->HeroDollFrameTL_PC);
        topleft.Y += pmiscthingsdef->HeroDollFrameEmulateListOffset * NUISystem::CManager::GetInstance()->GetUIScale().Y;
        C2DVector tl, br;
        float ratiox = NUISystem::CManager::GetInstance()->GetUIScale().X;
        float ratioy = NUISystem::CManager::GetInstance()->GetUIScale().Y;
        tl.X = pmiscthingsdef->HeroDollTL_PC.X * ratiox;
        tl.Y = pmiscthingsdef->HeroDollTL_PC.Y * ratioy;
        br.X = (pmiscthingsdef->HeroDollBR_PC.X - pmiscthingsdef->HeroDollTL_PC.X) * ratiox + tl.X;
        br.Y = (pmiscthingsdef->HeroDollBR_PC.Y - pmiscthingsdef->HeroDollTL_PC.Y) * ratioy + tl.Y;
        tl += topleft;
        br += topleft;
        C2DBoxF clip_box(tl, br);
        C3DBoundingSphere bounding_sphere(GetPDef()->DollCentreOffset, pmiscthingsdef->HeroDollSphereRadius_PC);
        CRightHandedSet rhset(C3DVector(0.0f, -1.0f, 0.0f), C3DVector(0.0f, 0.0f, -1.0f));
        C3DOrientationInterpolator orientation(rhset, rhset);
        std::vector<CEngineTextureMorph> texture_morphs;
        const std::vector<CEngineTextureMorph>* ptexture_morphs = &texture_morphs;
        const CTCHeroMorph* ptc_hero_appearance = 0;
        if (PMannequin->PeekTC(&ptc_hero_appearance))
            ptexture_morphs = &ptc_hero_appearance->GetMeshTextureMorphs()->OriginalMeshTextureMorphs.PeekEngineMorphs();
        const CTCSkeletalMorph* ptc_skeletal_morph = 0;
        if (PMannequin->PeekTC(&ptc_skeletal_morph))
            anim_blend.SetSkeletalMorph(ptc_skeletal_morph->GetPSkeletalMorph());
        std::set<CCharString> hide_materials;
        const CTCHeroAttachableAppearanceModifiers* ptc_appearance_modifiers = 0;
        if (PMannequin->PeekTC(&ptc_appearance_modifiers))
            ptc_appearance_modifiers->GetHiddenMaterialNames(hide_materials);
        const NGraphicAppearance::CTCGraphicAppearanceAnimatedMesh* ptc_animated_mesh;
        if (!PMannequin->PeekTC(&ptc_animated_mesh)) FABLE_RETAIL_ASSERT(false);
        std::vector<NGraphicAppearance::CMeshInfo> meshes;
        ptc_animated_mesh->GetMeshesUsed(meshes);
        std::vector<std::pair<NGraphicAppearance::CMeshInfo, CEngineTextureMorphSet> > mesh_and_morphs;
        ptc_appearance_modifiers->GetMeshesAndMorphSets(mesh_and_morphs);
        for (std::map<long, CEnginePrimitiveHandle>::iterator it = MorphPrimitiveHandles.begin(); it != MorphPrimitiveHandles.end();) {
            if (std::find_if(meshes.begin(), meshes.end(), CIsMeshInfoWithIndex(it->first)) == meshes.end() &&
                std::find_if(mesh_and_morphs.begin(), mesh_and_morphs.end(), CIsMeshAndMorphInfoWithIndex(it->first)) == mesh_and_morphs.end())
                MorphPrimitiveHandles.erase(it++);
            else
                ++it;
        }
        for (long c1 = 0; c1 < meshes.size(); ++c1) {
            CEnginePrimitive2DMorphedAnimatingMesh primitive(0, meshes[c1].Index, *ptexture_morphs, hide_materials,
                anim_blend, clip_box, bounding_sphere, orientation, ENGINE_INTERPOLATION_SET_PAUSED, 255, CRGBColour(255, 255, 255, 255));
            info.Engine.SetPersistentPrimitive(MorphPrimitiveHandles[meshes[c1].Index], primitive, EPF_2D | EPF_BLOCK_ON_LOAD);
        }
        for (long meshIndex = 0; meshIndex < mesh_and_morphs.size(); ++meshIndex) {
            const std::vector<CEngineTextureMorph>* pcurrent_morphs = &mesh_and_morphs[meshIndex].second.PeekEngineMorphs();
            if (pcurrent_morphs->empty()) pcurrent_morphs = ptexture_morphs;
            CEnginePrimitive2DMorphedAnimatingMesh primitive(0, mesh_and_morphs[meshIndex].first.Index, *pcurrent_morphs,
                hide_materials, anim_blend, clip_box, bounding_sphere, orientation, ENGINE_INTERPOLATION_SET_PAUSED, 255, CRGBColour(255, 255, 255, 255));
            info.Engine.SetPersistentPrimitive(MorphPrimitiveHandles[mesh_and_morphs[meshIndex].first.Index], primitive, EPF_2D | EPF_BLOCK_ON_LOAD);
        }
    }
}
