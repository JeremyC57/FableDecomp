#define FABLE_RETAIL_TRIANGLE_BOOL_INSERT
#define FABLE_RETAIL_TRIANGLE_BOOL_FILL
#define FABLE_RETAIL_STLP_BOOL_FILL_OWNER_PASS26
#define FABLE_RETAIL_STLP_BOOL_VECTOR_SIZE_OWNERS_PASS26
// Leaf: ?CheckForReshadedVerts@CTriangleStripifier2@@AAEXAAV?$CArray@G@@@Z
// Flags: /Gr /d2inlT70
// Retail: 0x00F3D200, 284 bytes.
#define FABLE_RETAIL_CBASECLASSNONCOPYABLE_ORIGINAL_ASSIGNMENT_RESULT_PASS22
#define FABLE_RETAIL_PASS22_SCOREBOARD_ORIGINAL_OVERFLOW_SCOPE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_DISPATCH_PASS22
#define FABLE_RETAIL_STLP_ORIGINAL_TRUE_UNINIT_COPY_PASS22
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_TRIVIAL_BACKWARD_PASS22
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ORIGINAL_RESIZE_INSERT_CHAIN_PASS22
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_CARRAY_PUSHBACK
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CARRAY_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_CARRAY_ORIGINAL_USER_SPECIAL_MEMBERS_PASS22
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_BASE_PASS22
#define FABLE_RETAIL_PASS22_TRIANGLE_BEST_START
#define FABLE_RETAIL_PASS22_TRIANGLE_ORIGINAL_COMPLETE_DECLARATIONS
#include "engine/CTriangleStripifier2.h"

static const float MAX_SECTION_SCORE = 1.0e30f;

#define FABLE_RETAIL_ASSERT_DEAD_ARM
#include "fable_assert.h"
#define FABLE_RETAIL_C3DTRIANGLE2_SETVERTEXINDEX
#include "engine/C3DTriangle2.h"

void CTriangleStripifier2::CheckForReshadedVerts(CArray<unsigned short>& strip)
{
    CArray<bool> verts_shaded;
    CArray<long> verts_cache_stamp;
    long current_stamp = 0;
    for (long n = 0; n < strip.size(); ++n) {
        long vert = strip[n];
        if (vert >= verts_shaded.size()) {
            verts_shaded.resize(vert + 1, false);
            verts_cache_stamp.resize(vert + 1, -0x40000000L);
        }
        if (current_stamp - verts_cache_stamp[vert] >= 16) {
            FABLE_RETAIL_ASSERT(!verts_shaded[vert]);
            ++current_stamp;
            verts_cache_stamp[vert] = current_stamp;
            verts_shaded[vert] = true;
        }
    }
}
