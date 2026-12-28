// CTCHeroAttachableAppearanceModifiers::GetMeshesAndMorphSets(vector<pair<CMeshInfo, CEngineTextureMorphSet> >& meshesAndMorphSets) const -- one (mesh info, texture morph set) pair per modifier graphic: the replacement def's texture swaps become base-type blends
// Leaf: ?GetMeshesAndMorphSets@CTCHeroAttachableAppearanceModifiers@@QBEXAAV?$vector@U?$pair@VCMeshInfo@NGraphicAppearance@@VCEngineTextureMorphSet@@@std@@V?$allocator@U?$pair@VCMeshInfo@NGraphicAppearance@@VCEngineTextureMorphSet@@@std@@@2@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00707B10, 526 bytes, __fastcall, `ret 4`.
// PDB: ?GetMeshesAndMorphSets@CTCHeroAttachableAppearanceModifiers@@QBEXAAV?$vector@U?$pair@VCMeshInfo@NGraphicAppearance@@
//   VCEngineTextureMorphSet@@@std@@...@std@@@Z (Ego_r 0x0055D1C0); catalog "RandomAppearance_ProcessMorphList" was
//   descriptive. The landed push_back 0x00709E60 / __uninitialized_copy 0x00709C90 already name this as their user.
// Callees: CEngineTextureMorphSet::AddTextureMorph 0x006CA950, malloc 0x00BFEA0E, free 0x00BFEA14,
//   __uninitialized_copy<CEngineTextureMorph> 0x005BBC93 (/Os-module COMDAT; catalog "_Uninit_copy<CArray<CBodyPartMesh>>"),
//   vector<CEngineTextureMorph>(const vector&) 0x005BBDF1 (/Os-module COMDAT; catalog "CExpressionSet::Add"),
//   vector<pair<CMeshInfo, CEngineTextureMorphSet> >::_M_insert_overflow 0x00709D60.
// Layout (retail STLport, 12-byte vectors): Graphics +0x3C (PDB +0x48) of 12-byte CModifierGraphic {CDefPointer
//   PTextureReplacement, BankIndex, RenderSizeX}; CTextureReplacementDef Entries +0x28 of {OriginalTexture, NewTexture};
//   CEngineTextureMorph 20 bytes {OriginalTextureIndex, MorphID, vector<CCompositeBlendDesc> Blends}.
// Shape: per graphic a local morph set, one AddTextureMorph per replacement entry (blend type 3, diffuse 0,0,0,255 built
//   in place by CRGBColour(r, g, b, a): retail's +2, +1, +0, +3 byte stores), a CMeshInfo with PrimaryMesh set, then
//   push_back(make_pair(meshInfo, morphSet)). Natural VC7.1 inlining gives retail's split: the make_pair copy of the
//   morph vector expands (n / 20, malloc, the 0x005BBC93 call) while the copy inside the inline push_back's _Construct
//   stays a call to 0x005BBDF1; the morph range destroy expands. The STLport helpers this TU instantiated
//   come from stlport/fable_containers.h and engine/CEngineTextureMorph.h: the morph vector's members are size code (0x005BBC93, 0x005BBDF1,
//   0x005BC0D3), the pair vector's 0x00709D60 is speed code.
// Flags: /Gr
// Inline-budget: FABLE_FORCEINLINE on the vector copy and inline_depth(0) on the CArray copy (_ENGINE_MORPH_MESH_ENTRY) -- make_pair expands 0x005BBDF1, push_back calls it; without them the calls go to a CArray copy that Fable.exe does not hold.
// Inline-budget: FABLE_FORCEINLINE on the range destroy dispatch (_STLP_DESTROY_DISPATCH_FORCEINLINE) and noinline on 0x005BBC93 (_ENGINE_MORPH_COPY_SIZE) -- ~vector 0x005BC0D3 calls 0x005BBF80 itself, and the row calls 0x005BBC93.
#define FABLE_RETAIL_CARRAY_ORIGINAL_USER_SPECIAL_MEMBERS_PASS22
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CCOMPOSITEBLENDDESC_ORIGINAL_CTOR_PASS26
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET_ADDTEXTUREMORPH_PASS26
#define FABLE_RETAIL_ENGINE_MORPH_EXTERNAL_ELEMENT_PASS33
#define FABLE_RETAIL_ENGINE_MORPH_ALLOCATE_SIZE_PASS33
#define FABLE_RETAIL_ENGINE_MORPH_BASE_SIZE_PASS33
#define FABLE_RETAIL_ENGINE_MORPH_COPY_SIZE_PASS33
#define FABLE_RETAIL_ENGINE_MORPH_MESH_ENTRY_PASS33     // CArray copy calls 0x005BBDF1
#define FABLE_RETAIL_ENGINE_MORPH_VECTOR_SIZE_PASS33
#define FABLE_RETAIL_HERO_MODIFIER_DRAW_PASS29
#define FABLE_RETAIL_ENGINE_MORPH_DESTROY_SIZE_PASS33
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#include <new>
#include "engine/NGraphicAppearance_CMeshInfo.h"
#include "engine/CEngineTextureMorph.h"

namespace std {
// Only called: the range destroy of the result's old block, 0x005BC29E.
template<> void FABLE_FASTCALL __destroy_aux(pair<NGraphicAppearance::CMeshInfo, CEngineTextureMorphSet>* first,
                                             pair<NGraphicAppearance::CMeshInfo, CEngineTextureMorphSet>* last, const __false_type&);
// Fidelity: scaffolding, not retail. The memberwise value constructor of STLport's pair, spelled through the vector base (the set constructor
// of _ENGINE_MORPH_MESH_ENTRY_PASS33): 0x00707B10 expands the vector copy 0x005BBDF1 once, in make_pair. With the generic text OWN is 439 v 526 bytes.
template<> inline pair<NGraphicAppearance::CMeshInfo, CEngineTextureMorphSet>::pair(const NGraphicAppearance::CMeshInfo& mesh,
                                                                                    const CEngineTextureMorphSet& morphs)
    : first(mesh), second(static_cast<const vector<CEngineTextureMorph>&>(morphs.PeekEngineMorphs())) { }
}

class CDefBase {
public:
    virtual void v00();
    virtual void Destroy();                         // slot 1
    long RefCount;                                  // +0x04
};
class CTextureReplacementDef : public CDefBase {
public:
    class CEntry {                                  // 8 bytes
    public:
        long OriginalTexture;                       // +0x00
        long NewTexture;                            // +0x04
    };
    unsigned char _pad08[0x28 - 0x08];
    CArray<CEntry> Entries;                         // +0x28
};
template <class T> class CDefPointer {
public:
    T* Object;
    T* operator->() const { return Object; }
    operator T*() const { return Object; }
};

class CTCHeroAttachableAppearanceModifiers {
public:
    class CModifierGraphic {                        // 12 bytes
    public:
        CDefPointer<const CTextureReplacementDef> PTextureReplacement;   // +0x00
        long  BankIndex;                            // +0x04
        float RenderSizeX;                          // +0x08
    };
    virtual void v00();
    void* ParentThing;                              // +0x04 (CTCBase)
    unsigned char _pad08[0x3c - 0x08];
    std::vector<CModifierGraphic> Graphics;         // +0x3C (retail; PDB +0x48)
    void GetMeshesAndMorphSets(std::vector<std::pair<NGraphicAppearance::CMeshInfo, CEngineTextureMorphSet> >& meshesAndMorphSets) const;
};

void CTCHeroAttachableAppearanceModifiers::GetMeshesAndMorphSets(std::vector<std::pair<NGraphicAppearance::CMeshInfo, CEngineTextureMorphSet> >& meshesAndMorphSets) const
{
    for (const CModifierGraphic* it = Graphics.begin(); it != Graphics.end(); ++it) {
        CEngineTextureMorphSet morphSet;
        if (it->PTextureReplacement) {
            for (long i = 0; i < (long)it->PTextureReplacement->Entries.size(); ++i) {
                const CTextureReplacementDef::CEntry& entry = it->PTextureReplacement->Entries[i];
                morphSet.AddTextureMorph(entry.OriginalTexture, CCompositeBlendDesc(COMPOSITE_BLEND_SOLID, entry.NewTexture, CRGBColour(0, 0, 0, 255), CRGBColour(0, 0, 0, 0)));
            }
        }
        NGraphicAppearance::CMeshInfo meshInfo;
        meshInfo.Index = it->BankIndex;
        meshInfo.SizeX = it->RenderSizeX;
        meshInfo.PrimaryMesh = true;
        meshesAndMorphSets.push_back(std::make_pair(meshInfo, morphSet));
    }
}