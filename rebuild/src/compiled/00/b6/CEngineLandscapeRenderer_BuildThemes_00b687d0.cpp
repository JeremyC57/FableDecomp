// 0x00B687D0 CEngineLandscapeRenderer::BuildThemes (retail extent 1483 bytes: the body runs to its ret at 0x00B68D9A; the catalog's 1476 cut
// the `pop esi / pop ebp / pop ebx / add esp,4Ch / ret` tail, see the run's REBOUNDS.tsv).
// Leaf: ?BuildThemes@CEngineLandscapeRenderer@@AAEXXZ
// Re-authored by agent FIX6 on agent FIX5's draft, in FableWin.pdb statement order (0x02C85100; the debug build's DoErrorMessage texture
// checks are absent in retail): resize the theme vector to the ENGINE_THEME def count, then for each class index from 1 copy the def's
// six texture ids, water height / type and self illumination into the theme, zero the four min mipmaps, and for each texture with a
// positive max size set its min mipmap to GFGetTopBit(width / max size).
// - FABLE_RETAIL_CDEFINITIONMANAGER_PASS22_GETDEF_INDEX_BODY (landed opt-in, the one the landed callee row 0x00B6BD40
//   ??$GetDef@VCEngineThemeDef@@@CDefinitionManager@@QBE_NABVCCharString@@JPAV?$CDefPointer@$$CBVCEngineThemeDef@@@@@Z uses): the
//   by-class-index GetDef<T> body is visible but not inlined (retail calls 0x00B6BD40 out of line). With the body in the TU VC7.1 sees that
//   the out handle does not escape: it keeps the def in ebp, rereads it from the handle in the last texture block and drops the release's
//   null test (`dec dword ptr [ebp+4] ; jne`, 0x00B68D58). With the declaration only it reloads and null-tests the handle and the frame
//   grows by 4 (graded DIFFER(1509v1476)). GOTCHAS chunk Q19 / chunk 1012 (0x006B1A20) describe the same effect.
// - FABLE_RETAIL_CLANDSCAPETHEME_CTOR (header opt-in): resize(n)'s default element is the FableWin.pdb ??0CLandscapeTheme@@QAE@XZ
//   (0x02C922D0, one PDB), whose eight stores retail expands at 0x00B68814..0x00B68830.
// - The loop uses the VC6 for-scope idiom `if (0) ; else for`, as FableWin 0x02C85171 has the `xor/je/jmp` prefix.
#define FABLE_RETAIL_CDEFINITIONMANAGER_PASS22_GETDEF_INDEX_BODY
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_LOADFOREGROUND_PASS30
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_GETSETTINGS
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_GPLANDSCAPERENDERER
#define FABLE_RETAIL_CENGINECAMERA_POSITION
#define FABLE_RETAIL_CENGINECAMERA_ZSPRITE_ACCESSORS
#define FABLE_RETAIL_RADIAL_WORLD_TRACK_PASS29
#define FABLE_RETAIL_CENGINECAMERA_PEEKWINDOWHEIGHT_PASS30
#define FABLE_RETAIL_CENGINERESOURCEMANAGER
#define FABLE_RETAIL_CENGINERESOURCEMANAGER_TERRAIN_ACCESSORS_PASS30
#define FABLE_RETAIL_CGRAPHICINFOFRAME_ISLOADING_PASS30
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_LANDSCAPE_INLINE_COPIES_PASS30
#define FABLE_RETAIL_STLP_VECTOR_ULONG_ERASE_COPY_PASS27
#define FABLE_RETAIL_STLP_VECTOR_ORIGINAL_RESIZE_INSERT_CHAIN_PASS22
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_FORCEINLINE
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
#define FABLE_RETAIL_MESH_MIPMAP_PASS30
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_ISNULL
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_COUNT
#define FABLE_RETAIL_CGRAPHICFRAME_RELEASEDATA
#define FABLE_RETAIL_CGRAPHICINFOFRAME_TOUCHFRAME
#define FABLE_RETAIL_CGRAPHICINFOFRAME_GETBANK_DIRECT
#define FABLE_RETAIL_CRESOURCEBANK_CURRENTFRAME_DIRECT
#define FABLE_RETAIL_CFRAMEDATA_ISLOADING
#define FABLE_RETAIL_CFRAMEDATA_ISLOADING_ISNULL
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_GET
#define FABLE_RETAIL_CMANAGEDTEXTURE_TOUCHTEXTURE_GET
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C4DVECTOR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CGRAPHICINFO_SPRITE
#define FABLE_RETAIL_CGRAPHICINFO_PASS22_SPRITE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CRESOURCE_TOUCHRESOURCE
#define FABLE_RETAIL_CGRAPHICFRAME
#define FABLE_RETAIL_CGRAPHICFRAME_CTOR
#define FABLE_RETAIL_CGRAPHICFRAME_GETTEXTURE
#define FABLE_RETAIL_CGRAPHICFRAME_DTOR_FORCEINLINE
#define FABLE_RETAIL_CGRAPHICINFOFRAME_GETFRAME
#define FABLE_RETAIL_CGRAPHICINFOFRAME_ORIGINAL_GETFRAME_POINTER_GUARD_PASS22
#define FABLE_RETAIL_CGRAPHICINFOFRAME_ORIGINAL_FORCED_SUCCESS_SCOPE_PASS22
#define FABLE_RETAIL_CGRAPHICINFOFRAME_BEGINLOADING
#define FABLE_RETAIL_CGRAPHICDATABANK_PEEKGRAPHIC
#define FABLE_RETAIL_CGRAPHICDATABANK_PEEKGRAPHICINFOFRAME
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_CTOR
#define FABLE_RETAIL_CLANDSCAPETHEME_CTOR
#define FABLE_RETAIL_GFGETTOPBIT_FORCEINLINE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_NOINSTANTIATED
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_MINIMAP_THEME_GRID_PASS31
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CEngineLandscapeRenderer.h"
#include "engine/CEngineResourceManager.h"
#include "engine/CDefinitionManager.h"
#include "engine/CEngineThemeDef.h"
#include "engine/GFGetNextPowerOfTwo.h"

namespace NEngineInternal {
extern CEngineResourceManager* GPResourceManager;                       // 0x01436E98
extern const CDefinitionManager* GPDefinitionManager;                   // 0x01436E28
}

void CEngineLandscapeRenderer::BuildThemes()
{
    long no_engine_theme_defs = NEngineInternal::GPDefinitionManager->GetNoInstantiatedDefsOfType("ENGINE_THEME");
    LandscapeThemes.resize(no_engine_theme_defs);
    if (0) ; else for (unsigned long c1 = 1; c1 < LandscapeThemes.size(); ++c1) {
        CDefPointer<const CEngineThemeDef> ptheme_def;
        NEngineInternal::GPDefinitionManager->GetDef("ENGINE_THEME", c1, &ptheme_def);
        const CEngineThemeDef* theme_def = ptheme_def.Get();
        LandscapeThemes[c1].BaseTexture = theme_def->BaseTexture;
        LandscapeThemes[c1].BackgroundBaseTexture = theme_def->BackgroundTexture;
        LandscapeThemes[c1].CliffTexture = theme_def->CliffBaseTexture;
        LandscapeThemes[c1].BackgroundCliffTexture = theme_def->CliffBackgroundTexture;
        LandscapeThemes[c1].BaseBumpMap = theme_def->BaseBumpMap;
        LandscapeThemes[c1].CliffBumpMap = theme_def->CliffBumpMap;
        LandscapeThemes[c1].WaterHeight = theme_def->WaterHeight;
        LandscapeThemes[c1].WaterType = theme_def->WaterType;
        LandscapeThemes[c1].BaseTextureMinMipMap = 0;
        LandscapeThemes[c1].CliffTextureMinMipMap = 0;
        LandscapeThemes[c1].BaseBumpMapMinMipMap = 0;
        LandscapeThemes[c1].CliffBumpMapMinMipMap = 0;
        LandscapeThemes[c1].BaseSelfIllumination = theme_def->BaseTextureSelfIllumination;
        LandscapeThemes[c1].CliffSelfIllumination = theme_def->CliffTextureSelfIllumination;
        if (theme_def->BaseTextureMaxSize > 0)
            LandscapeThemes[c1].BaseTextureMinMipMap = GFGetTopBit(
                NEngineInternal::GPResourceManager->GetTerrainTexture(LandscapeThemes[c1].BaseTexture)->GetWidth() / theme_def->BaseTextureMaxSize);
        if (theme_def->CliffTextureMaxSize > 0)
            LandscapeThemes[c1].CliffTextureMinMipMap = GFGetTopBit(
                NEngineInternal::GPResourceManager->GetTerrainTexture(LandscapeThemes[c1].CliffTexture)->GetWidth() / theme_def->CliffTextureMaxSize);
        if (theme_def->BaseBumpMapMaxSize > 0)
            LandscapeThemes[c1].BaseBumpMapMinMipMap = GFGetTopBit(
                NEngineInternal::GPResourceManager->GetTerrainTexture(LandscapeThemes[c1].BaseBumpMap)->GetWidth() / theme_def->BaseBumpMapMaxSize);
        if (theme_def->CliffBumpMapMaxSize > 0)
            LandscapeThemes[c1].CliffBumpMapMinMipMap = GFGetTopBit(
                NEngineInternal::GPResourceManager->GetTerrainTexture(LandscapeThemes[c1].CliffBumpMap)->GetWidth() / theme_def->CliffBumpMapMaxSize);
    }
}
