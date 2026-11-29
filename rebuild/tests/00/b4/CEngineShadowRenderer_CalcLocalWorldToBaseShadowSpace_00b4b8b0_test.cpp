#include <stdio.h>
#include <stdlib.h>
#define FABLE_RETAIL_C3DVECTOR_CROSS_XYZ_GROUP
#define FABLE_RETAIL_CMATRIX3X4_POSTSCALE_XYZ
#define FABLE_RETAIL_SHADOW_MATRIX_FULL_CTOR_PASS31
// Leaf: ?CalcLocalWorldToBaseShadowSpace@CEngineShadowRenderer@@AAE?AVCMatrix3x4@@ABVC3DVector@@MM@Z
// Option S owner 00B4B8B0. Both entries belong to Engine_Shadow_Renderer2.obj in Ego_r and FableWin.
// Flags: /d2inlT314
// Inline-budget: The three PostMultiply calls expand in the retail leaf. The matrix helper's measured score is 313.
#ifndef _MSC_VER
#define FABLE_RETAIL_STLP_HOST_TAGS_PASS23
#include "engine/D3D9StateTypes.h"
#include "engine/CEnginePrimitiveEnums.h"
#include "engine/CEngineRenderEnums.h"
#endif
#include "fable_compiler.h"
#ifdef _MSC_VER
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#endif
#include "fable_assert.h"
#define FABLE_RETAIL_CMATRIX3X4_TRANSPOSE
#define FABLE_RETAIL_SUMMONER_ORB_LIMIT_UPPER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CENGINESHADOWRENDERER
#define FABLE_RETAIL_CENGINESHADOWRENDERER_MEMBERS
#define FABLE_RETAIL_CENGINESHADOWRENDERER_UPDATESCENE
#define FABLE_RETAIL_CENGINESHADOWRENDERER_UPDATESPACE
#define FABLE_RETAIL_CENGINESHADOWRENDERER_CALCLOCALWORLD
#define FABLE_RETAIL_CENGINESHADOWRENDERER_CLIPVOLUMES_PASS22
#define FABLE_RETAIL_SPOTLIGHT_MATRIX_BUILD_PASS30
#define FABLE_RETAIL_CENGINECOMPONENT
#define FABLE_RETAIL_CMATRIX4X4_FROMMATRIX3X4
#define FABLE_RETAIL_MATRIX_POST_MULTIPLY_PASS30
#define FABLE_RETAIL_SHADOW_TRANSFORMS_PASS30
#define FABLE_RETAIL_CMATRIX4X4_SHADOWSPACE
#define FABLE_RETAIL_CENGINELIGHTINGMANAGER
#define FABLE_RETAIL_CENGINELIGHTINGMANAGER_MEMBERS
#define FABLE_RETAIL_CENGINELIGHTINGMANAGER_GLOBAL_LIGHTING_PASS23
#define FABLE_RETAIL_C4DVECTOR
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CMATRIX3X4_SETTRANSLATEONLY
#define FABLE_RETAIL_CMATRIX3X4_SETTRANSLATEONLY_FLOATS
#define FABLE_RETAIL_CMATRIX3X4_TRANSFORMPOINT_LTR
#define FABLE_RETAIL_CMATRIX3X4_INVERSE_NO_TRANSLATE_PASS23
#define FABLE_RETAIL_CMATRIX3X4_SETINVERSE_DONOR_PASS26
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DVECTOR_ROTATE
#define FABLE_RETAIL_C2DVECTOR_NORMALISE
#define FABLE_RETAIL_C2DVECTOR_FROM3D
#define FABLE_RETAIL_C2DVECTOR_ASSIGN3D
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE_SQRTF
#define FABLE_RETAIL_SHADOW_ACCURATE_MAGNITUDE_PASS31
#define FABLE_RETAIL_C3DVECTOR_ACCURATE_MAGNITUDE
#include <math.h>
#include "rebuild_abi.h"
#include "engine/GFSqr.h"
#include "engine/C2DVector.h"
#include "engine/CMatrix4x4.h"
#include "engine/CRenderStateCaptureBlock.h"
#include "engine/CRenderTarget.h"
#include "engine/CShadowClipVolume.h"
#include "engine/CShadowRendererSceneData.h"
#include "engine/CEngineLightingManager.h"
#include "engine/CEngineShadowRenderer.h"
#include "engine/GFLimit.h"
#include "engine/CAnimSet.h"
#include "stlport/fable_containers.h"

// The original VC6 for-scope compatibility wrapper is visible at each loop in the debug build.
#define SHADOW_SCOPED_FOR if (false) {} else for

namespace NEngineInternal { extern CEngineLightingManager* GPLightingManager; }   // 0x01436E9C

CMatrix3x4 CEngineShadowRenderer::CalcLocalWorldToBaseShadowSpace(const C3DVector& light_vector, float shadow_box_width, float shadow_box_length)
{
    C3DVector pvec;
    C3DVector shadow_light_vector = light_vector;
    if (fabs(shadow_light_vector.X) > fabs(shadow_light_vector.Y))
        pvec.Initialise(0.0f, 1.0f, 0.0f);
    else
        pvec.Initialise(1.0f, 0.0f, 0.0f);
    C3DVector shadow_world_y = pvec ^ shadow_light_vector;
    C3DVector shadow_world_x = shadow_world_y ^ shadow_light_vector;
    shadow_world_x.AccurateNormalise();
    shadow_world_y.AccurateNormalise();
    CMatrix3x4 local_world_to_shadow;
    local_world_to_shadow.Set(shadow_world_x.X, shadow_world_y.X, shadow_light_vector.X,
                              shadow_world_x.Y, shadow_world_y.Y, shadow_light_vector.Y,
                              shadow_world_x.Z, shadow_world_y.Z, shadow_light_vector.Z,
                              0.0f, 0.0f, 0.0f);
    local_world_to_shadow.PostScale(C3DVector(2.0f / shadow_box_width, 2.0f / shadow_box_width, 2.0f / shadow_box_length));
    return local_world_to_shadow;
}


static unsigned checked = 0;
static unsigned normalisations = 0;
C3DVector& C3DVector::AccurateNormalise()
{
    const float magnitude = (float)sqrt(X * X + Y * Y + Z * Z);
    if (magnitude == 0.0f) abort();
    X /= magnitude; Y /= magnitude; Z /= magnitude;
    ++normalisations;
    return *this;
}
static void close_enough(double actual, double expected)
{
    if (fabs(actual - expected) > 0.00002 * (1.0 + fabs(expected))) {
        fprintf(stderr, "00b4b8b0_TEST FAIL case %u actual %.8g expected %.8g\n", checked, actual, expected);
        exit(1);
    }
}
CEngineShadowRenderer::CEngineShadowRenderer()
{
    const double lights[][3] = {{1,0,0},{0,1,0},{0,0,1},{-1,0,0},{0,-1,0},{0,0,-1},{1,1,0},{-1,1,0},{2,-3,4},{-5,2,-1}};
    const float widths[] = {1.0f,2.0f,9.0f};
    const float lengths[] = {1.0f,2.0f,512.0f};
    for (unsigned j = 0; j < 10; ++j) {
        const double* v = lights[j];
        double norm = sqrt(v[0]*v[0] + v[1]*v[1] + v[2]*v[2]);
        double x = v[0]/norm, y = v[1]/norm, z = v[2]/norm;
        C3DVector vector((float)x,(float)y,(float)z);
        double bx,by,bz;
        if (fabs(x)>fabs(y)) { bx=z; by=0; bz=-x; }
        else { bx=0; by=-z; bz=y; }
        double b = sqrt(bx*bx + by*by + bz*bz);
        bx/=b; by/=b; bz/=b;
        double nx=by*z-bz*y, ny=bz*x-bx*z, nz=bx*y-by*x;
        for (unsigned m = 0; m < 3; ++m) for (unsigned n = 0; n < 3; ++n) {
            float width=widths[m], length=lengths[n];
            CMatrix3x4 matrix = CalcLocalWorldToBaseShadowSpace(vector,width,length);
            const double expected[12]={nx*2/width,bx*2/width,x*2/length,ny*2/width,by*2/width,y*2/length,nz*2/width,bz*2/width,z*2/length,0,0,0};
            const float actual[12]={matrix.E11,matrix.E12,matrix.E13,matrix.E21,matrix.E22,matrix.E23,matrix.E31,matrix.E32,matrix.E33,matrix.E41,matrix.E42,matrix.E43};
            for (unsigned k=0;k<12;++k) close_enough(actual[k],expected[k]);
            ++checked;
        }
    }
}
int main()
{
    CEngineShadowRenderer renderer;
    if (checked != 90 || normalisations != 180) return 1;
    puts("00b4b8b0_TEST PASS 90");
    return 0;
}
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
unsigned long CEngineShadowRenderer::PeekSceneFilterFlags() const { return 0; }
CEngineComponent::CEngineComponent() {}
CEngineComponent::~CEngineComponent() {}
void CEngineComponent::FrameStart(const CEngineComponentParams&) {}
void CEngineComponent::FrameEnd(const CEngineComponentParams&) {}
bool CEngineComponent::LoadNewScene(const CEngineComponentLoadNewSceneParams&) { return true; }
void CEngineComponent::Render(const CEngineComponentRenderParams&) {}
void CEngineComponent::PreLayerRender(const CEngineComponentRenderParams&) {}
void CEngineComponent::PostLayerRender(const CEngineComponentRenderParams&) {}
void CEngineComponent::WorldFrameUpdate(bool) {}
void CEngineComponent::PausedWorldFrameUpdate() {}
CCharString CEngineComponent::GetConsoleEnableFunctionName() { abort(); }
void CEngineComponent::OnReleaseDefaultPoolResources() {}
bool CEngineComponent::OnRestoreDefaultPoolResources() { return true; }
bool FABLE_FASTCALL GFAssertFailed(const char*,const char*,const char*,unsigned long) { abort(); }
CRenderStateCaptureBlock::CRenderStateCaptureBlock() {}
CRenderStateCaptureBlock::~CRenderStateCaptureBlock() {}
void CTexture::Uninitialise() {}
