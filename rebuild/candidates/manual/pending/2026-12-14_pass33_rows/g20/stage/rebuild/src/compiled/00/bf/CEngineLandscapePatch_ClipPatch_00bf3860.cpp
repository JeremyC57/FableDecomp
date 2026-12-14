// Leaf: ?ClipPatch@CEngineLandscapePatch@@AAE_NXZ
// CEngineLandscapePatch::ClipPatch() -- the patch's bounding box against the engine camera: NEngineInternal::GPCamera->
// ClipWorldSpaceBoundingBox(BoundingBox) (FableWin 0x02DF94E0 calls the camera's one-argument box clipper), its first four frustum
// planes tested with the box corner nearest each plane's negative side; false as soon as the box lies wholly outside one plane.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BF3860, 140 bytes (144 with padding), no calls; Ego_r.pdb / FableWin.pdb ?ClipPatch@CEngineLandscapePatch@@AAE_NXZ.
// Coordinator fix (pass 33 rows, route R-LNK2005-HEADER, 2026-12-14): retail emitted ?ClipPatch@CEngineLandscapePatch@@AAE_NXZ as the
//   pick-any COMDAT of an in-class definition (engine/CEngineLandscapeMap.h, FABLE_RETAIL_CENGINELANDSCAPEPATCH_RENDER_FOREGROUND_PASS32);
//   this row defined it strongly on a row-local model (stand-in CEngineCamera / padded patch), so held row 0x00BF4570, which emits
//   the same header body, gave LNK2005 in the real link. The row now takes 0x00BF4570's preprocessor prelude (below) and emits the one
//   pick-any COMDAT. ClipPatch is private in the shared header, so the member address is named in an explicit instantiation, where
//   the usual access checking does not apply (ISO C++ [temp.explicit]); the g05 member-address helper form otherwise.
//   Was: a row-local model and strong definition (44 lines).
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_SQUARE_HELPER
#define FABLE_RETAIL_CSHADOWCLIPVOLUME_ORIGINAL_BOX_TEST_PASS32
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COPY_FORMAL
#define FABLE_RETAIL_CENGINECAMERA_CLIPWORLDSPACEBOUNDINGBOX_BOX
#define FABLE_RETAIL_CPLANE_ACCESSORS
#define FABLE_RETAIL_CENGINELANDSCAPEPATCH_RENDER_FOREGROUND_PASS32
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#define FABLE_RETAIL_PASS22_SHADER_ORIGINAL_METHOD_ORDER
#define FABLE_RETAIL_PASS22_D3D_TEXTURE_ORIGINAL_BASES
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_VECTOR_CHAIN_PASS22
#define FABLE_RETAIL_CGRAPHICINFOFRAME_ORIGINAL_FORCED_SUCCESS_SCOPE_PASS22
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ORIGINAL_CASTTOBASE_PASS22
#define FABLE_RETAIL_STLP_VECTOR_ORIGINAL_FRONT_PASS22
#define FABLE_RETAIL_PASS22_CORE_ORIGINAL_TEXTURE_BINDING
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CARRAY_ORIGINAL_AT_VECTOR_INDEX_PASS22
#define FABLE_RETAIL_PASS22_STATE_ORIGINAL_CAPTURE_STORE_SEQUENCE
#define FABLE_RETAIL_PASS22_RESOURCE_ORIGINAL_SPECIAL_MEMBERS
#define FABLE_RETAIL_CGRAPHICFRAMEDATA_ORIGINAL_TEXTURE_GET_PASS22
#define FABLE_RETAIL_CGRAPHICDATABANK_ORIGINAL_METHODS_PASS22
#define FABLE_RETAIL_PASS22_RENDERSTATE_ORIGINAL_METHOD_ORDER
#define FABLE_RETAIL_CVERTEXSHADER
#define FABLE_RETAIL_CMATRIX3X4_DATA_UNION
#define FABLE_RETAIL_CRGBFLOATCOLOUR_ORIGINAL_FLOAT_CTORS
#define FABLE_RETAIL_CMATRIX3X4_ENUM_CTOR
#define FABLE_RETAIL_CMATRIX3X4_SETTRANSLATEONLY
#define FABLE_RETAIL_CENGINECAMERA_POSITION
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CGRAPHICDATABANK_PEEKGRAPHIC
#define FABLE_RETAIL_CGRAPHICINFOFRAME_GETFRAME
#define FABLE_RETAIL_CGRAPHICINFOFRAME_ORIGINAL_GETFRAME_POINTER_GUARD_PASS22
#define FABLE_RETAIL_CGRAPHICFRAME_RELEASEDATA
#define FABLE_RETAIL_CGRAPHICINFOFRAME_TOUCHFRAME
#define FABLE_RETAIL_CGRAPHICINFOFRAME_ORIGINAL_TOUCHFRAME_POINTER_GUARD_PASS22
#define FABLE_RETAIL_CGRAPHICINFOFRAME_GETBANK_DIRECT
#define FABLE_RETAIL_CRESOURCEBANK_CURRENTFRAME_DIRECT
#define FABLE_RETAIL_CFRAMEDATA_ISLOADING
#define FABLE_RETAIL_CFRAMEDATA_ISLOADING_ISNULL
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_GET
#define FABLE_RETAIL_CMANAGEDTEXTURE_TOUCHTEXTURE_GET
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_MEMBER
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CRESOURCE_TOUCHRESOURCE
#define FABLE_RETAIL_CGRAPHICFRAME_DTOR_FORCEINLINE
#define FABLE_RETAIL_CGRAPHICFRAME_CTOR
#define FABLE_RETAIL_CGRAPHICFRAME
#define FABLE_RETAIL_CGRAPHICFRAME_GETTEXTURE
#define FABLE_RETAIL_CRENDERMANAGERCORE
#define FABLE_RETAIL_CRENDERMANAGERCORE_FORCEINLINE_HELPERS
#define FABLE_RETAIL_CRGBFLOATCOLOUR
#define FABLE_RETAIL_C4DVECTOR_INITIALISEFROMCOLOUR
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_GPLANDSCAPERENDERER
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_GETSETTINGS
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_FOREGROUND_SHADERS
#define FABLE_RETAIL_CVERTEXBUFFERWIN32
#define FABLE_RETAIL_CINDEXBUFFER
#define FABLE_RETAIL_PASS22_CORE_ORIGINAL_BUFFER_ACCESSORS
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DBOUNDINGBOX
#define FABLE_RETAIL_CSHADOWCLIPVOLUME_CLIPBOUNDINGBOX
#define FABLE_RETAIL_CSHADOWRENDERERSCENEDATA_COPY
#define FABLE_RETAIL_CENGINESHADOWRENDERER
#define FABLE_RETAIL_CENGINESHADOWRENDERER_MEMBERS
#define FABLE_RETAIL_CENGINESHADOWRENDERER_PEEKSCENEDATA
#define FABLE_RETAIL_CENGINELIGHTINGMANAGER
#define FABLE_RETAIL_CENGINELIGHTINGMANAGER_MEMBERS
#define FABLE_RETAIL_CENGINELIGHTINGMANAGER_SPOTLIGHT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINELIGHTINGMANAGER_SETFADED_SHADOWGUARD
#define FABLE_RETAIL_CENGINELIGHTINGMANAGER_SETFADED_SHADOWGUARD_DIRECT
#define FABLE_RETAIL_CENGINELIGHTINGMANAGER_PEEKPRIMITIVECOLOURS
#define FABLE_RETAIL_CSHADERRENDERMANAGER_GETMAXIMUMLIGHTS
#define FABLE_RETAIL_CSHADERRENDERMANAGER_PSCONST_INDEX
#define FABLE_RETAIL_CENGINESHADOWRENDERER_SHADOWFUNC
#define FABLE_RETAIL_CENGINESHADOWRENDERER_SHADOWFUNC_CTOR
#define FABLE_RETAIL_CENGINEMAP_PEEK
#define FABLE_RETAIL_CSCOPEDSHADERSENABLE_FORCEINLINE
#define FABLE_RETAIL_CENGINELIGHTINGMANAGER_SETUPSHADERSPOTLIGHT_NOARGS
#define FABLE_RETAIL_LANDSCAPE_BUILD_DEFAULT_SECTION_PASS28
#include "fable_compiler.h"
#include "fable_assert.h"
#include "engine/CDataInputStream.h"
#include "engine/CRenderManager.h"
#define FABLE_RETAIL_CBANKFILEASYNCDATA_WATER
#include "engine/CRenderStateCaptureBlock.h"
#include "engine/CScopedShadersEnable.h"
#include "engine/CShaderRenderManager.h"
#include "engine/CEngineLandscapeRenderer.h"
#include "engine/CEngineLightingManager.h"
#include "engine/CEngineShadowRenderer.h"
#include "engine/CShadowRendererSceneData.h"
#include "engine/CShadowClipVolume.h"
#include "engine/CEnginePrimitiveThemeChannelDesc.h"
#include "engine/CGraphicInfo.h"
#include "engine/CGraphicFrame.h"
#include "engine/CMatrix3x4.h"
#include "engine/CRGBFloatColour.h"
#include "engine/C4DVector.h"
#include "engine/C3DVector.h"
#include "engine/C3DBoundingBox.h"
#include "engine/CEngineCamera.h"
#include "engine/CEngineMap.h"
#include "engine/CVertexBufferWin32.h"
#include "engine/CIndexBuffer.h"
#include "engine/RenderStateEnums.h"
#include "engine/C3DBoundingBoxSSE.h"

namespace NEngineInternal {
    extern CRenderManager* GPRenderManager;                    // 0x01436E18
    extern CShaderRenderManager* GPShaderRenderManager;        // 0x01436E14
    extern CEngineLandscapeRenderer* GPLandscapeRenderer;      // 0x01436EA8
    extern CEngineLightingManager* GPLightingManager;          // 0x01436E9C
    extern CEngineShadowRenderer* GPShadowRenderer;            // 0x01436E60
    extern CEngineCamera* GPCamera;                            // 0x01436EA0
}

enum EForegroundRenderMode {                                   // FableWin.pdb W4EForegroundRenderMode@@ (global)
    FOREGROUND_RENDER_MODE_NULL = 0,
    FOREGROUND_RENDER_MODE_STANDARD = 1,
    FOREGROUND_RENDER_MODE_SPOT_LIGHT = 2,
    FOREGROUND_RENDER_MODE_SHADOWED = 3,
    FOREGROUND_RENDER_MODE_BUMP_SHADOWED = 4,
    FOREGROUND_RENDER_MODE_SPOT_SHADOWED = 5
};

#include "engine/CLandscapeLayerMesh.h"
#include "engine/CEngineLandscapeMap.h"

namespace {
// Fidelity: scaffolding, not retail: makes this object emit the shared in-class body out of line as a pick-any COMDAT (retail
// 0x00BF3860 is that out-of-line copy). Internal to this TU; never called.
typedef bool (CEngineLandscapePatch::*ClipPatchFn)();
template<ClipPatchFn Fn> struct ClipPatchOwner { static ClipPatchFn Reference() { return Fn; } };
template struct ClipPatchOwner<&CEngineLandscapePatch::ClipPatch>;
}
