#define XA
#include "fable_compiler.h"
#define FABLE_RETAIL_CENGINECOMPONENT
#define FABLE_RETAIL_CENGINEWEATHERRENDERER
#define FABLE_RETAIL_CENGINEWEATHERRENDERER_BUFFERS
#define FABLE_RETAIL_CENGINEWEATHERRENDERER_RENDERRAIN
#define FABLE_RETAIL_CENGINEWEATHERSETTINGS_TAIL
#define FABLE_RETAIL_CENGINERESOURCEMANAGER
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CGRAPHICINFO_GETVOLUMETEXTURE
#define FABLE_RETAIL_CRENDERMANAGERCORE
#define FABLE_RETAIL_CRENDERMANAGERCORE_VOLUMETEXTURE_INLINE
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CENGINECAMERA_POSITION
#define FABLE_RETAIL_CENGINECAMERA_NONHOMOGENOUS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENVIRONMENTDEF_PARENT
#define FABLE_RETAIL_C3DBOUNDINGBOX
#define FABLE_RETAIL_C3DBOUNDINGSPHERE_CENTER_VALUE
#define FABLE_RETAIL_CENGINECAMERA_CLIPBOX
#define FABLE_RETAIL_CENGINEWEATHERRENDERER_CLIPBODIES
#define FABLE_RETAIL_CENGINEMAP_PEEK
#define FABLE_RETAIL_CENGINEMAP_PEEK_BODIES
#define FABLE_RETAIL_CENGINEMAP_GPENGINEWORLDMAP   // 0x01436E8C ?GPEngineWorldMap@NEngineInternal@@3PAVCEngineWorldMap@@A (Ego_r.pdb + FableWin.pdb): the header bodies and this row read the PDB spelling
#define FABLE_RETAIL_CIDRAWMAP
#define FABLE_RETAIL_CIDRAWMAP_DRAW
#define FABLE_RETAIL_CENGINEWORLDMAP
#define FABLE_RETAIL_CENGINEWORLDMAP_GETMAPXY
#define FABLE_RETAIL_CENGINEMAP_PEEKLANDSCAPEHEIGHT_ORIGINAL
#define FABLE_RETAIL_CENGINEWORLDMAP_GETMAP_ORIGINAL_PASS26
#define FABLE_RETAIL_CENGINEWORLDMAP_PEEKLANDSCAPE
#define FABLE_RETAIL_CENGINEWEATHERRENDERER_RENDERSNOW
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_CRESOURCE_TOUCHRESOURCE
#define FABLE_RETAIL_CGRAPHICFRAME
#define FABLE_RETAIL_CGRAPHICFRAME_CTOR
#define FABLE_RETAIL_CGRAPHICFRAME_GETTEXTURE
#define FABLE_RETAIL_CGRAPHICFRAME_DTOR_FORCEINLINE
#define FABLE_RETAIL_CGRAPHICINFOFRAME_GETFRAME
#define FABLE_RETAIL_CRENDERMANAGERCORE_FORCEINLINE_HELPERS
#define FABLE_RETAIL_CRENDERSTATEMANAGER_POINTSPRITE_INLINE
#define FABLE_RETAIL_CENGINEENVIRONMENT
#define FABLE_RETAIL_CENGINEENVIRONMENT_WIND
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CDISPLAYMANAGER_GETVIEWPORT
#define FABLE_RETAIL_C2DBOXI_GETHEIGHT
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CEngineWeatherRenderer.h"
#include "engine/CEngineResourceManager.h"
#include "engine/CGraphicInfo.h"
#include "engine/CVolumeTexture.h"
#include "engine/CRenderManager.h"
#include "engine/CShaderRenderManager.h"
#include "engine/CRenderStateCaptureBlock.h"
#include "engine/CEngineEnvironment.h"
#include "engine/Win32Types.h"
#include "engine/Direct3D9Types.h"
#include "engine/CDisplayManager.h"
#include "engine/CEnvironmentDef.h"
#include "engine/CArray.h"
#include "engine/CEngineCamera.h"
#include "engine/C3DBoundingSphere.h"
#include "engine/CEngineMap.h"
#include "engine/CEngineWorldMap.h"
#include "engine/CIDrawMap.h"
#include "engine/GFFloatToLongFloor.h"
#include "engine/GFFloatToLongCeil.h"
extern "C" double __cdecl sqrt(double value);
#pragma intrinsic(sqrt)
#define WEATHER_MIN(a, b) ((a) < (b) ? (a) : (b))

namespace NEngineInternal { extern CEngineResourceManager* GPResourceManager; }        // 0x01436E98
namespace NEngineInternal { extern CRenderManager* GPRenderManager; }                  // 0x01436E18
namespace NEngineInternal { extern CShaderRenderManager* GPShaderRenderManager; }      // 0x01436E14
namespace NEngineInternal { extern const CEnvironmentDef* GPEnvironmentDef; }   // 0x01436E24 ?GPEnvironmentDef@NEngineInternal@@3PBVCEnvironmentDef@@B (Ego_r.pdb + FableWin.pdb)
// Naming (NF481 gen): 0x01436E48 ?GPEngineEnvironment@NEngineInternal@@3PAVCEngineEnvironment@@A (was ?g_pEngineEnvironment_01436e48@@3PAVCEngineEnvironment@@A, DATA)
class CEngineEnvironment;  // NF481: forward declaration
namespace NEngineInternal { extern CEngineEnvironment * GPEngineEnvironment; }  /* NF481: PDB declaration (bodiless, r3) */                             // 0x01436E48
namespace NEngineInternal { extern CDisplayManager* GPDisplayManager; }                // 0x01436E1C ?GPDisplayManager@NEngineInternal@@3PAVCDisplayManager@@A (Ego_r.pdb + FableWin.pdb)

inline const CGraphicInfo* CGraphicDataBank::PeekGraphic(unsigned long index) const
{
    return index < GraphicList.size() ? &GraphicList[index] : 0;
}
FABLE_FORCEINLINE const CGraphicInfoFrame* CGraphicDataBank::PeekGraphicInfoFrame(unsigned long graphic, unsigned long frame) const
{
    return PeekGraphic(graphic) ? PeekGraphic(graphic)->PeekInfoFrame(frame) : 0;
}

namespace NEngineInternal { extern CEngineCamera* GPCamera; }                          // 0x01436EA0


CEngineWeatherRenderer::EWeatherBoxVisible CEngineWeatherRenderer::ClipBoxToLandscape(const C3DVector& box_centre) const
{
    const float half_side_x = Settings.ParticleBoxSpan.X * 0.5f;
    const float half_side_y = Settings.ParticleBoxSpan.Y * 0.5f;
    const float half_side_z = Settings.ParticleBoxSpan.Z * 0.5f;
    const float test_z = box_centre.Z + half_side_z;
    long test_pos_x = GFFloatToLongFloor(box_centre.X - half_side_x);
    long test_pos_y = GFFloatToLongFloor(box_centre.Y - half_side_y);
    if (!NEngineInternal::GPEngineWorldMap->MapHasDataAtPoint(test_pos_x, test_pos_y) || NEngineInternal::GPEngineWorldMap->PeekLandscapeHeight(test_pos_x, test_pos_y) < test_z)
    {
        return WEATHER_BOX_VISIBLE;
    }
    test_pos_x = GFFloatToLongFloor(box_centre.X - half_side_x);
    test_pos_y = GFFloatToLongCeil(box_centre.Y + half_side_y);
    if (!NEngineInternal::GPEngineWorldMap->MapHasDataAtPoint(test_pos_x, test_pos_y) || NEngineInternal::GPEngineWorldMap->PeekLandscapeHeight(test_pos_x, test_pos_y) < test_z)
    {
        return WEATHER_BOX_VISIBLE;
    }
    test_pos_x = GFFloatToLongCeil(box_centre.X + half_side_x);
    test_pos_y = GFFloatToLongFloor(box_centre.Y - half_side_y);
    if (!NEngineInternal::GPEngineWorldMap->MapHasDataAtPoint(test_pos_x, test_pos_y) || NEngineInternal::GPEngineWorldMap->PeekLandscapeHeight(test_pos_x, test_pos_y) < test_z)
    {
        return WEATHER_BOX_VISIBLE;
    }
    test_pos_x = GFFloatToLongCeil(box_centre.X + half_side_x);
    test_pos_y = GFFloatToLongCeil(box_centre.Y + half_side_y);
    if (!NEngineInternal::GPEngineWorldMap->MapHasDataAtPoint(test_pos_x, test_pos_y) || NEngineInternal::GPEngineWorldMap->PeekLandscapeHeight(test_pos_x, test_pos_y) < test_z)
    {
        return WEATHER_BOX_VISIBLE;
    }
    return WEATHER_BOX_CLIPPED;
}




