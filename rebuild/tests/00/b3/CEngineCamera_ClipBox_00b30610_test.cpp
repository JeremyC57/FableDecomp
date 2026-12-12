// C32X test port (repo contract): Codex's 00b30610_test.cpp only included clip_chain_test.cpp (and, unlinked, the row text by Codex's
// file name). Its body is inlined here in linked mode (FABLE_TEST_LINK_SUBJECT). The repo test links only the row object, so the
// test defines test models of the two landed functions of the CEngine::ClipBox chain it also checks: C3DBoundingBox::CalculateMatrix
// 0x00ADEBC0 (half extents clamped to DELTA_NOTIONAL_ZERO, centre in row four) and CEngine::ClipBox 0x00B242A0 (CalculateMatrix, then
// GPCamera->ClipBox, the row). It also prints the repo pass line when there are no failures. Codex's cases otherwise unchanged.
#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <math.h>
#include <string.h>
#define FABLE_RETAIL_CPLANE_DISTANCE_GROUP_PRODUCTS_PASS32
#define FABLE_RETAIL_CMATRIX3X4_ZSPRITE_SOURCE_GEOMETRY_PASS26
#define FABLE_RETAIL_CMATRIX3X4_TRANSFORMPOINT_SOURCE_DEST_SUMS
#define FABLE_RETAIL_CENGINECOMPONENT
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CENGINECAMERA_POSITION
#define FABLE_RETAIL_CENGINECAMERA_CLIPBOX
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CENGINE
#define FABLE_RETAIL_CENGINE_OVERRIDES
#define FABLE_RETAIL_CIENGINE_RENDER
#define FABLE_RETAIL_C3DBOUNDINGBOX_SETCENTERDIAG
#define FABLE_RETAIL_C3DBOUNDINGBOX_CALCULATE_MATRIX_PASS32
#include "engine/CEngineCamera.h"
#include "engine/CEngineInterpolationInfo.h"
#include "engine/CEngine.h"
#include "engine/C3DBoundingBox.h"

extern const float DELTA_NOTIONAL_ZERO = 1.0e-4f;
namespace NEngineInternal { CEngineCamera* GPCamera; }
static CPlane* planes;
CEngineComponent::CEngineComponent() {}
CEngineComponent::~CEngineComponent() {}
void CEngineComponent::FrameStart(const CEngineComponentParams&) {}
void CEngineComponent::FrameEnd(const CEngineComponentParams&) {}
bool CEngineComponent::LoadNewScene(const CEngineComponentLoadNewSceneParams&) {return true;}
void CEngineComponent::Render(const CEngineComponentRenderParams&) {}
void CEngineComponent::PreLayerRender(const CEngineComponentRenderParams&) {}
void CEngineComponent::PostLayerRender(const CEngineComponentRenderParams&) {}
void CEngineComponent::WorldFrameUpdate(bool) {}
void CEngineComponent::PausedWorldFrameUpdate() {}
CCharString CEngineComponent::GetConsoleEnableFunctionName() {throw 1;}
void CEngineComponent::OnReleaseDefaultPoolResources() {}
bool CEngineComponent::OnRestoreDefaultPoolResources() {return true;}
CEngineCamera::CEngineCamera(bool) {planes=FrustrumPlanes;}
unsigned long CEngineCamera::PeekSceneFilterFlags() const {return 0;}

// Test models of the landed callers' chain (see the header comment).
void C3DBoundingBox::CalculateMatrix(CMatrix3x4& matrix) const {
    C3DVector centre=(MaxCoord+MinCoord)*0.5f, half=(MaxCoord-MinCoord)*0.5f;
    if (half.X<DELTA_NOTIONAL_ZERO) half.X=DELTA_NOTIONAL_ZERO;
    if (half.Y<DELTA_NOTIONAL_ZERO) half.Y=DELTA_NOTIONAL_ZERO;
    if (half.Z<DELTA_NOTIONAL_ZERO) half.Z=DELTA_NOTIONAL_ZERO;
    matrix.E11=half.X; matrix.E12=0.0f; matrix.E13=0.0f;
    matrix.E21=0.0f; matrix.E22=half.Y; matrix.E23=0.0f;
    matrix.E31=0.0f; matrix.E32=0.0f; matrix.E33=half.Z;
    matrix.E41=centre.X; matrix.E42=centre.Y; matrix.E43=centre.Z;
}
bool CEngine::ClipBox(const C3DBoundingBox& box) const {
    CMatrix3x4 matrix;
    box.CalculateMatrix(matrix);
    return NEngineInternal::GPCamera->ClipBox(matrix);
}

static unsigned cases,checks,errors;
static void check(bool yes,int line) {
    ++checks;
    if (!yes) { if(errors<8) printf("case %u line %d\n",cases,line); ++errors; }
}
#define CHECK(x) check((x),__LINE__)
static bool visible(const CMatrix3x4& m) {
    for(int i=0;i<4;++i) {
        const C3DVector& n=planes[i].Normal;
        double centre=m.E41*n.X+m.E42*n.Y+m.E43*n.Z;
        double u=m.E11*n.X+m.E12*n.Y+m.E13*n.Z;
        double v=m.E21*n.X+m.E22*n.Y+m.E23*n.Z;
        double w=m.E31*n.X+m.E32*n.Y+m.E33*n.Z;
        if(!(centre-fabs(u)-fabs(v)-fabs(w)<planes[i].Distance)) return false;
    }
    return true;
}
int main() {
    CEngineCamera camera(false);
    NEngineInternal::GPCamera=&camera;
    // The qualified wrapper's native code never reads its engine receiver.
    union {double align; unsigned char bytes[sizeof(CEngine)];} engineStorage;
    CEngine* receiver=reinterpret_cast<CEngine*>(engineStorage.bytes);
    const float vals[]={-4,-1.5f,0,0.25f,1,2.5f,5};
    for(int style=0;style<6;++style) for(int axis=0;axis<4;++axis)
    for(int px=0;px<7;++px) for(int py=0;py<7;++py) for(int pz=0;pz<7;++pz) {
        CMatrix3x4 m;
        m.E11=style%3;m.E12=style-2;m.E13=0.25f;
        m.E21=-0.5f;m.E22=style%4;m.E23=-1;
        m.E31=0.25f;m.E32=1.5f;m.E33=style-1;
        m.E41=vals[px];m.E42=vals[py];m.E43=vals[pz];
        planes[0].Normal=C3DVector(1,0,1);
        planes[1].Normal=C3DVector(-1,0,1);
        planes[2].Normal=C3DVector(0,1,1);
        planes[3].Normal=C3DVector(0,-1,1);
        for(int i=0;i<4;++i) planes[i].Distance=axis==i?vals[(style+axis)%7]:3;
        CMatrix3x4 saved=m;
        CHECK(camera.ClipBox(m)==visible(m));
        CHECK(memcmp(&m,&saved,sizeof(m))==0);
        C3DVector centre(m.E41,m.E42,m.E43),half(style%2?1:0.25f,0.5f,2);
        C3DBoundingBox box;
        box.SetCenterDiag(centre,half);
        CMatrix3x4 bm;
        box.CalculateMatrix(bm);
        CHECK(receiver->CEngine::ClipBox(box)==visible(bm));
        ++cases;
    }
    CMatrix3x4 identity;
    memset(&identity,0,sizeof(identity));
    identity.E11=identity.E22=identity.E33=1;
    for(int i=0;i<4;++i) { planes[i].Normal=C3DVector(1,0,0);planes[i].Distance=2; }
    for(int i=0;i<4;++i) {
        planes[i].Distance=-1;
        CHECK(!camera.ClipBox(identity));
        planes[i].Distance=-0.99999f;
        CHECK(camera.ClipBox(identity));
        planes[i].Distance=2;
        ++cases;
    }
    printf("%u clip paths, %u checks, %u failures\n",cases,checks,errors);
    if (!errors) puts("00b30610_TEST PASS");
    return errors!=0;
}