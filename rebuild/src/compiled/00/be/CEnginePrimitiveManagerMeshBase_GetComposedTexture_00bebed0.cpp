// CEnginePrimitiveManagerMeshBase::GetComposedTexture(long& graphic_index, CVectorMap<long, CCompositeSurfaceInfo, ..>& composite_surfaces,
// unsigned long mipmap_level, bool is_bump, const CGraphicDataBank* graphic_bank) -- look the graphic index up in the composite surfaces;
// when its current morph blends more than one texture and surface composition is enabled, ask the composition manager for the composed
// surface and return its texture; otherwise (or when composition fails) redirect graphic_index to the morph's first blend texture and
// return 0
// Leaf: ?GetComposedTexture@CEnginePrimitiveManagerMeshBase@@CIPBVCTexture@@AAJAAV?$CVectorMap@JVCCompositeSurfaceInfo@@V?$CKeyPairCompareLess@JVCCompositeSurfaceInfo@@@@@@K_NPBVCGraphicDataBank@@@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BEBED0, 300 bytes, private static __fastcall (graphic_index ecx, composite_surfaces edx; `ret 0Ch`).
// Identity: Ego_r.pdb 0x00AA4070 / FableWin.pdb 0x02EE4D10 (same spelling). Parameter and local names: Ego_r.pdb (graphic_index,
//   composite_surfaces, mipmap_level, is_bump, graphic_bank; the CGraphicFrame local `graphic`, the 4-byte frame).
// Callees: CVectorMap<long, CCompositeSurfaceInfo>::LowerBound 0x00BED2A0 (out of line; Find expanded), CEngineSurfaceCompositionManager::
//   GetComposedSurface 0x00B2B9B0 on NEngineInternal::GPSurfaceCompositionManager 0x01436EAC (Ego_r.pdb / FableWin.pdb publics
//   ?GPSurfaceCompositionManager@NEngineInternal@@3PAVCEngineSurfaceCompositionManager@@A; Enable +0x10D4), the inline ~CGraphicFrame
//   (CGraphicFrameData::Release: Uninitialise 0x009FCBA0 when IsInitialised, the CCountedPointer<CTexture> release, operator delete
//   0x00BFE9BC), expanded on both the success and the failure path.
#define FABLE_RETAIL_CENGINESURFACECOMPOSITIONMANAGER
#define FABLE_RETAIL_CENGINESURFACECOMPOSITIONMANAGER_MEMBERS
#define FABLE_RETAIL_CENGINESURFACECOMPOSITION_GETCOMPOSED_PASS26
#define FABLE_RETAIL_CCOMPOSITESURFACEINFO_MORPH_PASS26
#define FABLE_RETAIL_PASS22_STATIC_MESH_RENDER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE_TOUCHRESOURCE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_GET
#define FABLE_RETAIL_CGRAPHICFRAME
#define FABLE_RETAIL_CGRAPHICFRAME_CTOR
#define FABLE_RETAIL_CGRAPHICFRAME_GETTEXTURE
#define FABLE_RETAIL_CGRAPHICFRAME_DTOR_FORCEINLINE
#define FABLE_RETAIL_CGRAPHICINFO_SPRITE
#include "engine/CEngineSurfaceCompositionManager.h"
#include "engine/CCompositeSurfaceInfo.h"
#include "engine/CEngineRenderEnums.h"
#include "engine/CVectorMap.h"
#include "engine/CEnginePrimitiveManagerMeshBase.h"
namespace NEngineInternal { extern CEngineSurfaceCompositionManager* GPSurfaceCompositionManager; }

const CTexture* FABLE_FASTCALL CEnginePrimitiveManagerMeshBase::GetComposedTexture(long& graphic_index,
    CVectorMap<long, CCompositeSurfaceInfo, CKeyPairCompareLess<long, CCompositeSurfaceInfo> >& composite_surfaces,
    unsigned long mipmap_level, bool is_bump, const CGraphicDataBank* graphic_bank)
{
    CVectorMap<long, CCompositeSurfaceInfo, CKeyPairCompareLess<long, CCompositeSurfaceInfo> >::iterator it = composite_surfaces.Find(graphic_index);
    if (it != composite_surfaces.end())
    {
        CCompositeSurfaceInfo& info = it->second;
        if (info.GetCurrentMorph().Blends.size() > 1 && NEngineInternal::GPSurfaceCompositionManager->Enable)
        {
            CGraphicFrame graphic;
            if (NEngineInternal::GPSurfaceCompositionManager->GetComposedSurface(graphic, info, mipmap_level, is_bump))
                return graphic.GetTexture();
        }
        graphic_index = info.GetCurrentMorph().Blends[0].TextureIndex;
    }
    return 0;
}
