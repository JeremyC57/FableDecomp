// Leaf: ?AddCompositeTexture@CTCHeroMorph@@ABEXW4EHeroMorphType@@MAAV?$CVectorMap@JVCTextureLayer@CTCHeroMorph@@V?$CKeyPairCompareLess@JVCTextureLayer@CTCHeroMorph@@@@@@@Z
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
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTCHeroMorph.h"
#include "engine/CDefinitionManager.h"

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
