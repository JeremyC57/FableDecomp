#define FABLE_RETAIL_QUADRIC_BEGIN_OPTIMISATION
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CARRAY_ORIGINAL_USER_SPECIAL_MEMBERS_PASS22
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_BASE_PASS22
#define FABLE_RETAIL_CARRAY_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#define FABLE_RETAIL_C3DMESHFILESUBMESHCHUNK
#define FABLE_RETAIL_C3DMESHFILEPRIMITIVECHUNK
#define FABLE_RETAIL_C3DMESHFILEBONECHUNK_GETBONE
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_QUADRIC_CUNIQUEVERTEX
#define FABLE_RETAIL_QUADRIC_COPTIMISEDVERTEX_GROUPS
#define FABLE_RETAIL_QUADRIC_COPTIMISEDFACE
#define FABLE_RETAIL_QUADRIC_COPTIMISEDEDGE
#define FABLE_RETAIL_QUADRIC_COPTIMISEDPRIMITIVE
#define FABLE_RETAIL_QUADRIC_COPTIMISEDPRIMITIVE_CTOR
#define FABLE_RETAIL_COPTIMISEDSUBMESH_PASS22
#define FABLE_RETAIL_QUADRIC_MESH_CTOR_PASS30
#include "engine/CArray.h"
#include "engine/C3DMeshFileRootChunk.h"
#include "engine/C3DMeshFile.h"
#include "engine/C3DMeshFileSubMeshChunk.h"
#include "engine/C3DMeshFilePrimitiveChunk.h"
#include "engine/C3DMeshFileBoneChunk.h"
#include "engine/QuadricOptimiserTypes.h"
#include "engine/COptimisedPrimitive.h"
#include "engine/COptimisedMesh.h"
#include "engine/C3DQuadricBasedMeshOptimiser.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>
namespace std {
template<> vector<QuadricOptimiserInternals::COptimisedSubMesh>::~vector()
{
    // The mock mesh constructor builds an empty submesh array.
    assert(this->_M_start == this->_M_finish);
}
}
using namespace QuadricOptimiserInternals;
static C3DMeshFile* expectedFile;
static float expectedQuality;
static unsigned int constructions, initialisations;
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
CChunkedFile::CChunkedFile(const CCountedPointer<CChunkedFileSuperChunk>& root)
    : RootChunk(root), Version(0) {}
CChunkedFile::~CChunkedFile() {}
CCharString::CCharString() : PStringData(0) {}
CCharString::~CCharString() { assert(!PStringData); }
C3DMeshFile::C3DMeshFile() : CChunkedFile(CCountedPointer<CChunkedFileSuperChunk>()) {}
COptimisedMesh::COptimisedMesh(C3DMeshFile& file)
{
    assert(&file == expectedFile);
    ++constructions;
}
void COptimisedMesh::RemoveBones(const std::set<CCharString>&) { assert(false); }
void COptimisedMesh::CopyTo(C3DMeshFile&) { assert(false); }
// The row declares CCountedPointer<COptimisedMesh>::DeleteData only (its strong home is row 0x00AA4310, not linked here): the header's
// body, instantiated for the test link.
template void FABLE_FASTCALL CCountedPointer<COptimisedMesh>::DeleteData(void*);
void COptimisedMesh::Initialise(const COptimisationParameters& p)
{
    assert(!memcmp(&p.Scaling, &expectedQuality, sizeof(float)));
    assert(p.EdgeWeight == 1000.0f && p.EdgeCost == 1000000.0f && p.GroupWeight == 2.5f);
    assert(p.TextureWeight == 0.00075f && p.TexturePenalty == 1000000.0f);
    assert(p.UnsplitTextureWeight == 25000.0f && p.UnsplitNormalWeight == 50.0f);
    assert(p.HighPenalty == 1000000.0f && p.MaximumBonesPerVertex == 3);
    ++initialisations;
}
int main()
{
    C3DQuadricBasedMeshOptimiser optimiser;
    C3DMeshFile file;
    expectedFile = &file;
    for (int i = -64; i <= 64; ++i) {
        expectedQuality = i * 0.125f;
        CCountedPointer<C3DOptimisedMeshBase> result = optimiser.BeginOptimisation(file, expectedQuality);
        assert(result.Get() && result.GetReferenceCount() == 1);
        {
            CCountedPointer<C3DOptimisedMeshBase> copy(result);
            assert(copy.Get() == result.Get() && result.GetReferenceCount() == 2);
        }
        assert(result.GetReferenceCount() == 1);
    }
    assert(constructions == 129 && initialisations == 129);
    puts("00aa4210_TEST PASS");
    return 0;
}
