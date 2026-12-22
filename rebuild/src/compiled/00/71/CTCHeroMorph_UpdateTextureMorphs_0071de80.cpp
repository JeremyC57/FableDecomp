// CTCHeroMorph::UpdateTextureMorphs() -- rebuilds the hero's texture morphs and composite textures from the current morph strengths, sorts them by priority and pushes them to the hero's texture-morph component
// Leaf: ?UpdateTextureMorphs@CTCHeroMorph@@AAEXXZ
// Naming wave 18: the shared const float 1e-4f at 0x0129BA3C is ?DELTA_NOTIONAL_ZERO@@3MB (raw Ego_r public + typed data record; was EPSILON).
// B_SH_MORPHS (2026-12-22): the file now holds the five functions of this translation unit (0x0071C120 0x0071CF70 0x0071D3B0 0x0071DBD0 0x0071DE80) on the shared headers; the other four are thin rows of it. The row-local models the notes above mention are gone.
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_CTCHEROMORPH_TEXTURELAYER_UNINIT_BODIES
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_FORCEINLINE_GETSTRING
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE_MESHMORPHSET
#define FABLE_RETAIL_CENGINETEXTUREMORPH_CTORS
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET_ADDTEXTUREMORPH_PASS26
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CRGBCOLOUR_CURSOR_COPY_INLINE_PASS22
#define FABLE_RETAIL_CCOMPOSITEBLENDDESC_COPY_OWNER_PASS26
#define FABLE_RETAIL_CCOMPOSITEBLENDDESC_COPY_NOINLINE
#define FABLE_RETAIL_CTCHEROMORPH_TEXTURELAYERS
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CTHING_HASBASEDEF
#define FABLE_RETAIL_CTATTOODEF
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CTATTOODEF_SIZE_BODY
#define FABLE_RETAIL_CTATTOODEF_MEMBERS
#define FABLE_RETAIL_CTATTOODEF_TYPENAME
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_CTEXTURE_LOADFROMBITMAPFILE
#define FABLE_RETAIL_CDATEANDTIME_CTOR
#define FABLE_RETAIL_CDATEANDTIME_EQUALS
#define FABLE_RETAIL_CAFILE_MODIFIEDTIME
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CUSERPROFILEMANAGER_PROFILENAME_MEMBER
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_DISPLAYENGINE
#define FABLE_RETAIL_CDISPLAYENGINE_GET3DENGINE
#define FABLE_RETAIL_CIENGINE
#define FABLE_RETAIL_NRESOURCEDIRECTORYNAMES_TATTOODIRS
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_MFIND_DECL
#define FABLE_RETAIL_CCOMPOSITEBLENDDESC_ORIGINAL_CTOR_PASS26
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET_CLEARALL
#define FABLE_RETAIL_CTCHEROMORPH_SKELETAL_UNINIT_INLINE
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTCSKELETALMORPH_RANDOM_PASS26
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_SORT_FASTCALL_BODY
#define FABLE_RETAIL_STLP_SORT_FASTCALL_FORCE
#define FABLE_RETAIL_CTCHEROMORPH_TEXTURELAYER_SORT_DECL
#define FABLE_RETAIL_CTHING_GETTC_ORIGINAL_CHAIN
#define FABLE_RETAIL_CVECTORMAP_ORIGINAL_FIND
#define FABLE_RETAIL_CVECTORMAP_INLINE_LOWERBOUND
#define FABLE_RETAIL_CVECTORMAP_SORT_INLINE
#define FABLE_RETAIL_CVECTORMAP_INSERT
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTCHeroMorph.h"
#include "engine/CTattooDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CTexture.h"
#include "engine/CPixelFormat.h"
#include "engine/CAFile.h"
#include "engine/CUserProfileManager.h"
#include "engine/CIEngine.h"
#include "engine/CDisplayEngine.h"
#include "engine/CMainGameComponent.h"
#include "fable_resource_directories.h"
#include "engine/CTCSkeletalMorph.h"
extern const float DELTA_NOTIONAL_ZERO;   // 0x0129BA3C
CWideString __fastcall GetValidProfileName(const CWideString& name);   // 0x00406350

typedef std::pair<CSkeletalMorphs::CEntry, float> TSkeletalMorph;
class CIsSkeletalMorphLowerPriorityThan {
public:
    bool operator()(const TSkeletalMorph& a, const TSkeletalMorph& b) const;
};
namespace {
void __fastcall AddMorph(const CSkeletalMorphs& morphs, EHeroMorphType type, float strength, std::vector<TSkeletalMorph>& out)
{
    std::vector<CSkeletalMorphs::CEntry> entries;
    if (morphs.GetAllMorphsOfType(type, entries))
        for (std::vector<CSkeletalMorphs::CEntry>::iterator it = entries.begin(); it != entries.end(); ++it)
            out.push_back(TSkeletalMorph(*it, strength));
}
void __fastcall AdjustMorphsOfLowerPriority(long count, std::vector<TSkeletalMorph>& morphs, long priority, float multiplier)
{
    for (long i = 0; i < count; ++i)
        if (morphs[i].first.Priority < priority)
            morphs[i].second *= multiplier;
}
}

void CTCHeroMorph::AddCompositeTexture(EHeroMorphType type, float strength, CTextureLayerMap& layers) const
{
    if (strength > 1e-4f) {
        CDefPointer<const CHeroMorphDef> def;
        if (ParentThing->PeekBaseDef().GetSubDef(&def)) {
            std::vector<CTextureMorphEntry> entries;
            if (def->TextureMorphs.GetAllMorphsOfType(type, entries) && !entries.empty()) {
                CRGBColour diffuse(0xff, 0xff, 0xff, (unsigned char)(strength * 255.0f));
                CRGBColour specular(0, 0, 0, 0);
                for (std::vector<CTextureMorphEntry>::iterator it = entries.begin(); it != entries.end(); ++it)
                    layers.Insert(it->TextureLayer,
                                  CTextureLayer(it->ReplacingTextureIndex, CCompositeBlendDesc(it->Blend, it->BankIndex, diffuse, specular)));
            }
        }
    }
}

void CTCHeroMorph::UpdateTattoos(CTextureLayerMap& layers) const
{
    for (std::vector<CDefPointer<const CThingBaseDef> >::const_iterator it = Tattoos.begin(); it != Tattoos.end(); ++it) {
        CDefPointer<const CThingBaseDef> item = *it;
        CDefPointer<const CTattooDef> tattoo(NULL_DEF);
        item->GetSubDef(&tattoo);
        if (tattoo->ReplacingTextureIndex != 0 && tattoo->BankIndex != 0) {
            long textureID = tattoo->BankIndex;
            if (tattoo->BankIndex == -1) {
                if (tattoo->IsInvalidCustomTattoo())
                    goto next;
                CUserProfileManager* profiles = &CUserProfileManager::Get();
                CWideString path = NResourceDirectoryNames::GetTattooUserDir() + GetValidProfileName(profiles->ProfileName) + L"\\"
                    + tattoo->CustomFileName.ToWideString();
                std::map<CCharString, std::pair<long, CDateAndTime> >::iterator found = CustomToBankIndex.find(tattoo->CustomFileName);
                if (found != CustomToBankIndex.end() && found->second.second == CAFile::GetFileModifiedTime(path)) {
                    textureID = found->second.first;
                } else {
                    CTexture texture;
                    CPixelFormat format(D3DFMT_A8R8G8B8);
                    if (!texture.LoadFromBitmapFile(path, 0, &format, 1, 0, SURFACE_POOL_SYSTEM_MEM, 1, 1, 0, false))
                        continue;
                    CTexture alpha;
                    if (!alpha.LoadFromBitmapFile(NResourceDirectoryNames::GetTattooDataDir() + tattoo->CustomFileNameBase.ToWideString(),
                                                  0, &format, 1, 0, SURFACE_POOL_SYSTEM_MEM, 1, 1, 0, false))
                        continue;
                    CreateAlphaChannel(texture, alpha);
                    textureID = CMainGameComponent::Get()->GetDisplayEngine().Get3DEngine().AddCustomMorphTexture(texture, tattoo->CustomFileName);
                    CustomToBankIndex[tattoo->CustomFileName] = std::pair<long, CDateAndTime>(textureID, CAFile::GetFileModifiedTime(path));
                }
            }
            layers.Insert(tattoo->TextureLayer,
                          CTextureLayer(tattoo->ReplacingTextureIndex,
                                        CCompositeBlendDesc((ECompositeBlendType)tattoo->Blend, textureID, CRGBColour(0xff, 0xff, 0xff, 0xff),
                                                            CRGBColour(0, 0, 0, 0))));
        }
    next:
        ;
    }
}

void CTCHeroMorph::UpdateTextureMorphs()
{
    CEngineTextureMorphSet& maps = PMeshMorphSet->OriginalMeshTextureMorphs;
    std::vector<TSkeletalMorph> morphs;
    maps.ClearAll();
    CDefPointer<const CHeroMorphDef> def;
    ParentThing->PeekBaseDef().GetSubDef(&def);
    KillParticles();
    CTextureLayerMap layers;
    for (long type = 0; type < NO_HERO_MORPHS; ++type) {
        float strength = GetMorphStrength((EHeroMorphType)type);
        if (strength > DELTA_NOTIONAL_ZERO) {
            AddCompositeTexture((EHeroMorphType)type, strength, layers);
            AddMorph(def->SkeletalMorphs, (EHeroMorphType)type, strength, morphs);
            AddParticles((EHeroMorphType)type, strength);
        }
    }
    UpdateTattoos(layers);
    layers.Update();
    unsigned count = layers.size();
    CTextureLayerMap::iterator layer = layers.begin();
    for (unsigned i = 0; i < count; ++i, ++layer)
        maps.AddTextureMorph(layer->second.TextureIndex, layer->second.CompositeDesc);
    CThing& thing = *ParentThing;
    if (thing.HasTC(TCI_SKELETAL_MORPH)) {
        CTCSkeletalMorph* skeletal = static_cast<CTCSkeletalMorph*>(&thing.GetTC(TCI_SKELETAL_MORPH));
        skeletal->ClearSkeletalMorphs('HERO');
        CIsSkeletalMorphLowerPriorityThan lower_priority;
        std::sort(morphs.begin(), morphs.end(), lower_priority);
        unsigned j = 1;
        unsigned n = morphs.size();
        for (; j < n; ++j) {
            TSkeletalMorph& morph = morphs[j];
            if (morph.first.SupressesLowerMorphs)
                AdjustMorphsOfLowerPriority(j, morphs, morph.first.Priority, 1.0f - morph.second);
        }
        for (unsigned k = 0; k < n; ++k) {
            TSkeletalMorph& morph = morphs[k];
            float strength = morph.second;
            CCharString name = morph.first.MorphName.GetString();
            skeletal->AddSkeletalMorph('HERO', name, strength);
        }
    }
}
