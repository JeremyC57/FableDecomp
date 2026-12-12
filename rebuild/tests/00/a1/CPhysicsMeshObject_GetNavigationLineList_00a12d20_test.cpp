// Test for 0x00A12D20 CPhysicsMeshObject::GetNavigationLineList (C32X port of the Codex test). FABLE_TEST_LINK_SUBJECT: the
// row's source is not compiled here; GetNavigationLineList is declared by the shared header and the test links with the row object.
#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
// The fixture installs real input arrays, a counted mesh and its matrix on the declared classes.
#define private public
#define protected public
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR
#define FABLE_RETAIL_CPHYSICSMESHOBJECT
#define FABLE_RETAIL_CPHYSICSMESHOBJECT_MATRIX
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CPHYSICSMESH_NAVIGATIONLINELEVELS
#define FABLE_RETAIL_CPHYSICSMESH_GET_NAVIGATION_LINES_PASS32
#define FABLE_RETAIL_NAVIGATION_MESH_HELPER_CALLERS_PASS31
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C2DVECTOR_FROM3D
#define FABLE_RETAIL_C2DLINEF_FROM3D
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CMATRIX3X4_TRANSFORMPOINT_LTR
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "engine/C2DLineF.h"
#include "engine/CPhysicsMesh.h"
#include "engine/CPhysicsMeshObject.h"
#undef protected
#undef private

// CPhysicsMesh::GetNavigationLines is retail 0x00A73D70 (landed, its own row): the row object calls it out of line, and this test
// links with the row object alone, so the fixture supplies the landed body (rebuild/src/compiled 0x00A73D70, S1A respell).
const CArray<C2DLineF>& CPhysicsMesh::GetNavigationLines(long level) const
{
    if (level < (long)NavigationLines.size())
        return NavigationLines[level];
    return NavigationLines[0];
}

CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CPhysicsMesh::~CPhysicsMesh() {}
CPhysicsMeshObject::~CPhysicsMeshObject() {}
void CIVCountedPointeeBase::Delete() const {}

static bool check(float got, float want)
{
    return got == want;
}

int main()
{
    int failures = 0;
    int cases = 0;
    for (int variant = 0; variant < 8; ++variant) {
        CPhysicsMesh mesh;
        CPhysicsMeshObject object;
        object.Mesh.Object = &mesh;
        mesh.AddRef();
        CArray<C2DLineF> levels[4];
        mesh.NavigationLines._M_start = levels + 1;
        mesh.NavigationLines._M_finish = levels + 4;
        mesh.NavigationLines._M_end_of_storage._M_data = levels + 4;
        // The signed retail test allows -1 to index the preceding element.
        // All four elements are live members of one fixture array.
        for (int layer = 0; layer != 4; ++layer) {
            for (int i = 0; i < layer + (variant & 1); ++i) {
                C3DVector start((float)(2*i - 3*layer), (float)(layer + i + 1), 0);
                C3DVector end((float)(3*layer + i), (float)(i - layer - 4), 0);
                levels[layer].push_back(C2DLineF(start, end));
            }
        }
        CMatrix3x4& matrix = object.PositionMatrix;
        matrix.E11 = (variant & 1) ? -2.0f : 1.0f;
        matrix.E12 = (variant & 2) ? 3.0f : 0.0f;
        matrix.E13 = 13.0f;
        matrix.E21 = (variant & 4) ? -4.0f : 0.0f;
        matrix.E22 = (variant & 2) ? 0.5f : 1.0f;
        matrix.E23 = -7.0f;
        matrix.E31 = 11.0f; matrix.E32 = 9.0f; matrix.E33 = -2.0f;
        matrix.E41 = (float)(variant - 3); matrix.E42 = (float)(2 - variant);
        matrix.E43 = 101.0f;
        for (long level = -1; level < 6; ++level) {
            const CArray<C2DLineF>& input = levels[level < 3 ? level + 1 : 1];
            if (&mesh.GetNavigationLines(level) != &input)
                ++failures;
            for (int initial_count = 0; initial_count < 6; ++initial_count) {
                std::vector<C2DLineF> output;
                const C2DLineF sentinel(C3DVector(7, 6, 0), C3DVector(5, 4, 0));
                for (int j = 0; j < initial_count; ++j)
                    output.push_back(sentinel);
                object.GetNavigationLineList(output, level);
                if (output.size() != (unsigned int)initial_count + input.size())
                    ++failures;
                for (int j = 0; j < initial_count; ++j)
                    if (output[j].Point1.X != 7 || output[j].Point1.Y != 6 ||
                        output[j].Point2.X != 5 || output[j].Point2.Y != 4)
                        ++failures;
                for (unsigned int j = 0; j < input.size(); ++j) {
                    const C2DLineF& got = output[initial_count + j];
                    const C2DLineF& src = input[j];
                    if (!check(got.Point1.X, matrix.E11 * src.Point1.X + matrix.E21 * src.Point1.Y + matrix.E41) ||
                        !check(got.Point1.Y, matrix.E12 * src.Point1.X + matrix.E22 * src.Point1.Y + matrix.E42) ||
                        !check(got.Point2.X, matrix.E11 * src.Point2.X + matrix.E21 * src.Point2.Y + matrix.E41) ||
                        !check(got.Point2.Y, matrix.E12 * src.Point2.X + matrix.E22 * src.Point2.Y + matrix.E42))
                        ++failures;
                }
                ++cases;
            }
        }
        mesh.NavigationLines._M_start = mesh.NavigationLines._M_finish =
            mesh.NavigationLines._M_end_of_storage._M_data = 0;
    }
    printf("%d cases, %d failures\n", cases, failures);
    if (failures)
        return 1;
    puts("00a12d20_TEST PASS");
    return 0;
}