#include <math.h>
#include <stdio.h>
#include <string.h>
#ifndef FABLE_TEST_LINK_SUBJECT
#include "00bcee20.cpp"
#else
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_DEBUG_BONE_PASS29
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_ANIMATED_MESH_WORLD_BOUNDS_PASS32
#define FABLE_RETAIL_C3DBOUNDINGBOX_SETCENTERDIAG
#define FABLE_RETAIL_C3DMESHINFO_BOUNDINGSPHERE
#define FABLE_RETAIL_C3DBOUNDINGSPHERE_CENTER_VALUE
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CMATRIX3X4_TRANSFORMPOINT_SUMS
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_CURRENTINTERPOLATE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEOCCLUSIONBASE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEOCCLUSIONBASE_RESETOCCLUSIONINFO
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_CMESHDATABANKENTRY
#define FABLE_RETAIL_CMESHDATABANK_BASES
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_CGRAPHICDATABANK_BANKFILE
#define FABLE_RETAIL_C3DMESHINFO_BOUNDINGBOX
#define FABLE_RETAIL_C3DBOUNDINGBOX
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERERSHAREDDATA_RENDERSETTINGS
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERERSHAREDDATA_SILHOUETTES
#include "engine/CMatrix3x4.h"
#include "engine/C3DMeshInfo.h"
#include "engine/CEngineInternalPrimitiveAnimatedMesh.h"
#include "engine/CEnginePrimitiveRenderer.h"

namespace NEngineInternal { extern CEnginePrimitiveRenderer* GPPrimitiveRenderer; }
#endif

// The virtual transform is the sole callback. The subject loads the center before it
// and reads the mesh, scale and renderer again afterwards.
static unsigned char primitive[sizeof(CEngineInternalPrimitiveAnimatedMesh)];
static unsigned char meshes[2][sizeof(C3DMeshInfo)];
static unsigned char renderers[2][sizeof(CEnginePrimitiveRenderer)];
static void* slots[35];
static CEngineInterpolationInfo* interpolation;
static CMatrix3x4 transform;
static float fractions[3] = { -0.25f, 0.5f, 1.25f };
static int current_set, replace, calls, cases, checks, errors;
static float size_after;

CEngineInterpolationInfo::CEngineInterpolationInfo() { interpolation = this; }
#ifndef FABLE_TEST_LINK_INITIALIZER
CEngineInterpolationInfo CEngineInternalPrimitiveBase::CurrentInterpolationInfo;
#endif
namespace NEngineInternal { CEnginePrimitiveRenderer* GPPrimitiveRenderer; }

static void check(bool pass)
{
    ++checks;
    if (!pass) ++errors;
}

static void write_float(void* dst, unsigned int offset, float value)
{
    memcpy(static_cast<unsigned char*>(dst) + offset, &value, sizeof(value));
}

static void __fastcall supply_transform(void* object, void*, CMatrix3x4& out,
                                        float interpolation_factor, bool world)
{
    ++calls;
    check(object == primitive && interpolation_factor == fractions[current_set] && world);
    out = transform;
    if (replace) {
        C3DMeshInfo* value = reinterpret_cast<C3DMeshInfo*>(meshes[1]);
        memcpy(primitive + 0x50, &value, sizeof(value));
        write_float(primitive, 0x58, size_after);
        NEngineInternal::GPPrimitiveRenderer = reinterpret_cast<CEnginePrimitiveRenderer*>(renderers[1]);
    }
}

static void set_sphere(int mesh, const C3DVector& center, float radius)
{
    memcpy(meshes[mesh] + 0x28, &center, sizeof(center));
    write_float(meshes[mesh], 0x34, radius);
}

static bool near(float a, double b)
{
    return fabs(a - b) <= 0.00003 * (1.0 + fabs(b));
}

int main()
{
    void** table = slots;
    slots[33] = reinterpret_cast<void*>(&supply_transform);
    memcpy(primitive, &table, sizeof(table));
    for (int i = 0; i < 3; ++i)
        interpolation->InterpolationSetList[i].WFInterpolate = fractions[i];
    for (int i = 0; i < 1152; ++i) {
        ++cases;
        current_set = i % 3;
        replace = (i / 3) % 2;
        calls = 0;
        memcpy(primitive + 0x2c, &current_set, sizeof(current_set));
        C3DMeshInfo* mesh = reinterpret_cast<C3DMeshInfo*>(meshes[0]);
        memcpy(primitive + 0x50, &mesh, sizeof(mesh));
        C3DVector from((i%7)-3.0f, (i%11)*0.25f-1.25f, (i%5)-2.0f);
        C3DVector moved((i%13)-6.0f, (i%17)*0.125f, (i%9)-4.0f);
        float radii[2] = { (i%8)*0.25f, (i%13)*0.125f };
        float fixes[2] = { (i%7-3)*0.5f, (i%5-2)*0.25f };
        float scale = (i%11-5)*0.5f;
        size_after = (i%9-4)*0.25f;
        set_sphere(0,from,radii[0]);
        set_sphere(1,moved,radii[1]);
        write_float(primitive,0x58,scale);
        write_float(renderers[0],0x23c,fixes[0]);
        write_float(renderers[1],0x23c,fixes[1]);
        NEngineInternal::GPPrimitiveRenderer = reinterpret_cast<CEnginePrimitiveRenderer*>(renderers[0]);
        float matrix[12];
        for (int j = 0; j < 12; ++j)
            matrix[j] = ((i*(j+1)+j*5)%19-9)*0.25f;
        memcpy(&transform,matrix,sizeof(matrix));
        struct { unsigned before; C3DBoundingBox box; unsigned after; } answer;
        answer.before=0x12345678;
        answer.after=0xfdcba987;
        CEngineInternalPrimitiveAnimatedMesh* subject =
            reinterpret_cast<CEngineInternalPrimitiveAnimatedMesh*>(primitive);
        check(subject->CEngineInternalPrimitiveAnimatedMesh::GetBoundingBoxWorldSpace(answer.box));
        check(calls==1 && answer.before==0x12345678 && answer.after==0xfdcba987);
        const C3DVector& v=replace ? moved : from;
        double magnitude=sqrt(double(v.X)*v.X + double(v.Y)*v.Y + double(v.Z)*v.Z);
        double radius=(magnitude+radii[replace])*(replace ? size_after : scale)+fixes[replace];
        float corners[6];
        memcpy(corners,&answer.box,sizeof(corners));
        for (int k=0;k<3;++k) {
            double center=from.X*matrix[k]+from.Y*matrix[k+3]+from.Z*matrix[k+6]+matrix[k+9];
            check(near(corners[k],center-radius));
            check(near(corners[k+3],center+radius));
        }
    }
    printf("00bcee20_TEST %s: %d cases, %d checks, %d errors\n",errors ? "FAIL" : "PASS",cases,checks,errors);
    return errors!=0;
}
