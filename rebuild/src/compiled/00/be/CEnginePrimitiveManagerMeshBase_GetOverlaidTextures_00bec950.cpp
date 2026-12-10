// CEnginePrimitiveManagerMeshBase::GetOverlaidTextures(const CEngineTextureDecal& decal, CArray<const CTexture*>& textures,
// unsigned long mipmap, const CGraphicDataBank* graphic_bank) -- size `textures` to the decal's overlaid blends and fetch each blend's bank
// frame texture at the mipmap into its slot (starting loads as needed); true only when every present frame returned its texture
// Leaf: ?GetOverlaidTextures@CEnginePrimitiveManagerMeshBase@@KI_NABVCEngineTextureDecal@@AAV?$CArray@PBVCTexture@@@@KPBVCGraphicDataBank@@@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BEC950, 578 bytes, protected static __fastcall (decal ecx, textures edx; `ret 8`).
// Identity: Ego_r.pdb 0x00AA4880 / FableWin.pdb 0x02EE4C40 (same spelling; declared by the header's _ANIMATEDMESH opt-in). Statement order:
//   FableWin debug 0x02EE4C40 (size, resize, the bool set true, the loop of PeekGraphicInfoFrame / GetTexture into textures[i]).
// Callees: vector<const CTexture*>::resize(size_type, const value_type&) 0x00BEE5D0 (out of line; the one-argument resize expanded),
//   inline PeekGraphicInfoFrame and GetTexture (ListRemove 0x009FBFB0 / ListInsert 0x009FBF90, BeginLoading 0x009FDE80, operator new
//   0x00BFEA1A + CFrameData ctor 0x009FE380).
// Inferred: local names descriptive (num_blends, all_loaded).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CGRAPHICINFOFRAME_GETTEXTURE_INLINE
#define FABLE_RETAIL_CGRAPHICINFOFRAME_TOUCHFRAME
#define FABLE_RETAIL_CGRAPHICINFOFRAME_GETFRAME
#define FABLE_RETAIL_CGRAPHICDATABANK_PEEKGRAPHIC
#define FABLE_RETAIL_CGRAPHICDATABANK_PEEKGRAPHICINFOFRAME
#define FABLE_RETAIL_CRESOURCE_TOUCHRESOURCE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CGRAPHICFRAME
#define FABLE_RETAIL_CGRAPHICFRAME_GETTEXTURE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_ISNULL
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_COUNT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERMESHBASE_ANIMATEDMESH
#include "engine/CEnginePrimitiveManagerMeshBase.h"
#include "engine/CEngineTextureDecal.h"
#include "engine/CGraphicInfo.h"

bool FABLE_FASTCALL CEnginePrimitiveManagerMeshBase::GetOverlaidTextures(const CEngineTextureDecal& decal, CArray<const CTexture*>& textures,
    unsigned long mipmap, const CGraphicDataBank* graphic_bank)
{
    long num_blends = decal.OverlaidBlends.size();
    textures.resize(num_blends);
    bool all_loaded = true;
    for (long i = 0; i < num_blends; ++i)
    {
        const CGraphicInfoFrame* frame = graphic_bank->PeekGraphicInfoFrame(decal.OverlaidBlends[i].TextureIndex, 0);
        if (frame && !frame->GetTexture(&textures[i], mipmap, 0))
            all_loaded = false;
    }
    return all_loaded;
}
