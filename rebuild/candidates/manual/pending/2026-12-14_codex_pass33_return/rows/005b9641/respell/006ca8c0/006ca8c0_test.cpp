#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET_ADDENGINEMORPH
#define FABLE_RETAIL_CCOMPOSITEBLENDDESC_ORIGINAL_CTOR_PASS26
#define FABLE_RETAIL_CRGBCOLOUR_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#include "engine/CEngineTextureMorph.h"
#include <cassert>
#include <cstdio>

class TestMorphs : public CEngineTextureMorphSet {
public:
    CEngineTextureMorph* append(long texture) { return AddEngineMorph(texture); }
};

static long indexFor(unsigned seed, unsigned i)
{
    return long((seed * 7189231u) ^ (i * 34791u));
}
static unsigned colourFor(unsigned seed, unsigned i, unsigned j)
{
    return 0xC175390Bu ^ (seed * 48677u + i * 437u + j * 15537u);
}
int main()
{
    for (unsigned seed = 0; seed < 8192; ++seed) {
        TestMorphs set;
        for (unsigned i = 0; i <= seed % 13; ++i) {
            CEngineTextureMorph* m = set.append(indexFor(seed, i));
            assert(set.Morphs.size() == i + 1);
            assert(m == set.Morphs.begin() + i);
            assert(m->OriginalTextureIndex == indexFor(seed, i));
            assert(m->MorphID == 0 && m->Blends.size() == 0);
            m->MorphID = long(seed + i + 1);
            for (unsigned j = 0; j < (seed + i) % 4; ++j) {
                CRGBColour diffuse, specular;
                diffuse.IntValue = colourFor(seed, i, j);
                specular.IntValue = ~diffuse.IntValue;
                m->Blends.push_back(CCompositeBlendDesc(ECompositeBlendType(j + 1), j + seed, diffuse, specular));
            }
        }
        for (unsigned i = 0; i < set.Morphs.size(); ++i) {
            const CEngineTextureMorph& m = set.Morphs.begin()[i];
            assert(m.OriginalTextureIndex == indexFor(seed, i));
            assert(m.MorphID == long(seed + i + 1));
            assert(m.Blends.size() == (seed + i) % 4);
            for (unsigned j = 0; j < m.Blends.size(); ++j) {
                const CCompositeBlendDesc& b = m.Blends.begin()[j];
                assert(b.BlendType == ECompositeBlendType(j + 1) && b.TextureIndex == j + seed);
                assert(b.DiffuseColour.IntValue == colourFor(seed, i, j));
                assert(b.SpecularColour.IntValue == ~colourFor(seed, i, j));
            }
        }
    }
    puts("006ca8c0_TEST PASS 8192 append and growth cases");
    return 0;
}
