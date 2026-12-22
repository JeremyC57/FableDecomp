// Leaf: ?UpdateTattoos@CTCHeroMorph@@ABEXAAV?$CVectorMap@JVCTextureLayer@CTCHeroMorph@@V?$CKeyPairCompareLess@JVCTextureLayer@CTCHeroMorph@@@@@@@Z
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_CTCHEROMORPH_TEXTURELAYER_UNINIT_BODIES
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_OUTOFLINE_CONVERSION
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
#define FABLE_RETAIL_CSUBDEF_CLASS_BASE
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
CWideString __fastcall GetValidProfileName(const CWideString& name);   // 0x00406350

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
