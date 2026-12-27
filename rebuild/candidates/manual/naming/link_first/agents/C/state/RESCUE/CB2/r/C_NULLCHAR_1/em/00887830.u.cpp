// CBlendedEnvironmentTheme::BlendTextureSets(const CIDrawEnvironmentTextureSet& from, const CIDrawEnvironmentTextureSet& to, CIDrawEnvironmentTextureSet& result, float blend) -- lay both sets' textures side by side in the result (to's after from's), weight to's blends by `blend` and from's by 1 - blend, then compact the result
// Leaf: ?BlendTextureSets@CBlendedEnvironmentTheme@NEnvironmentInternal@@QBEXABUCIDrawEnvironmentTextureSet@@0AAU3@M@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00887830, 498 bytes (512 with padding), `ret 10h`.
// Callees: CArray<long>::resize(n, const long&) 0x004428F0 and CArray<float>::resize(n, const float&) 0x00442770
//   (catalog "vector<unsigned int>::resize", as the landed COpinionSet::TransferBinaryIn), CompactTextureSet
//   0x00886E80 (this, set, count).
// Layout: Ego_r.pdb CIDrawEnvironmentTextureSet {CArray<long> Textures, CArray<float> Blends}; retail CArrays are 12-byte
//   STLport vectors (Blends at +0xC, not the PDB's +0x10).
// Shape: the loop is VC7.1's 4x unroll of the plain per-index body; 1 - blend is hoisted.
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#include "engine/CBlendedEnvironmentTheme.h"

void NEnvironmentInternal::CBlendedEnvironmentTheme::BlendTextureSets(const CIDrawEnvironmentTextureSet& from, const CIDrawEnvironmentTextureSet& to,
                                                CIDrawEnvironmentTextureSet& result, float blend) const
{
    long count = from.Textures.size();
    result.Textures.resize(count * 2, 0);
    result.Blends.resize(count * 2, 0.0f);
    for (long i = 0; i < count - 1; ++i) {
        result.Textures[count + i] = to.Textures[i];
        result.Textures[i] = from.Textures[i];
        result.Blends[count + i] = to.Blends[i] * blend;
        result.Blends[i] = from.Blends[i] * (1.0f - blend);
    }
    CompactTextureSet(result, count);
}