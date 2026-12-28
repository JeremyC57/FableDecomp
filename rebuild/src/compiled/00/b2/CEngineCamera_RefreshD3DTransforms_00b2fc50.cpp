// CEngineCamera::RefreshD3DTransforms() -- hand the window and the matrices of the camera to Direct3D and to the shaders
// Leaf: ?RefreshD3DTransforms@CEngineCamera@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B2FC50. Name: FableWin.pdb and Ego_r.pdb.
#define FABLE_RETAIL_CENGINECOMPONENT
#define FABLE_RETAIL_CENGINECAMERA_POSITION
#define FABLE_RETAIL_CENGINECAMERA_CAMERASTATE
#define FABLE_RETAIL_CENGINECAMERADESC_STRUCT
#define FABLE_RETAIL_CRENDERMANAGERCORE_SETVIEWTRANSFORM
#define FABLE_RETAIL_CRENDERMANAGERCORE_SETPERSPECTIVETRANSFORM
#define FABLE_RETAIL_CRENDERMANAGERCORE
#define FABLE_RETAIL_CRENDERMANAGER2D
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CMATRIX3X4_SETIDENTITY
#define FABLE_RETAIL_CRGBFLOATCOLOUR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DBOXF
#include "engine/C3DVector.h"
#include "engine/CMatrix3x4.h"
#include "engine/C2DBoxF.h"
#include "engine/CRGBFloatColour.h"
#include "engine/CRenderManager.h"
#include "engine/CShaderRenderManager.h"
#include "engine/CEngineCamera.h"
void FABLE_FASTCALL GFABoxToVBox(const C2DBoxF&, C2DBoxF&);
namespace NEngineInternal {
extern CRenderManager* GPRenderManager;
extern CShaderRenderManager* GPShaderRenderManager;
}
void CEngineCamera::RefreshD3DTransforms()
{
    {
        C2DBoxF viewport;
        GFABoxToVBox(CameraDesc.Window, viewport);
        NEngineInternal::GPRenderManager->SetVWindow(viewport);
    }
    NEngineInternal::GPRenderManager->SetViewTransform(ViewTransform);
    NEngineInternal::GPRenderManager->SetPerspectiveTransform(CameraDesc.NearZPlane, CameraDesc.FarZPlane, CameraDesc.ZBufferStart, CameraDesc.ZBufferEnd);
    NEngineInternal::GPShaderRenderManager->SetViewTransform(ViewTransform);
    NEngineInternal::GPShaderRenderManager->SetProjectionTransform(ProjectionTransform);
    NEngineInternal::GPShaderRenderManager->SetCameraPos(CameraDesc.WorldPosition);
    CMatrix3x4 identity;
    identity.SetIdentity();
    NEngineInternal::GPRenderManager->SetWorldTransform(identity);
    NEngineInternal::GPShaderRenderManager->SetWorldTransform(identity);
}
