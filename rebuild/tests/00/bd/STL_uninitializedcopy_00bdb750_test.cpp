// Test for 0x00BDB750 std::__uninitialized_copy<const CVertexShaderConstant*, CVertexShaderConstant*> (C32X s1e respell).
// FABLE_TEST_LINK_SUBJECT: the row is linked, not compiled here. The instance is declared below as an explicit specialization without
// a body, so the call resolves to the row object's /O2 __fastcall COMDAT. Checks: every element copied memberwise, the advanced
// result returned, nothing written past the range, an empty range returns `result` unchanged, and overlapping-free offsets.
#define FABLE_TEST_LINK_SUBJECT
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#include <cstdio>
#include <cstdlib>
#include "engine/CVertexShaderConstant.h"
#include "stlport/fable_containers.h"

namespace std {
template<> CVertexShaderConstant* __fastcall __uninitialized_copy<const CVertexShaderConstant*, CVertexShaderConstant*>(
    const CVertexShaderConstant*, const CVertexShaderConstant*, CVertexShaderConstant*, const __false_type&);
}

static unsigned checks;
static void require(bool ok, int line) { if (!ok) { std::printf("00bdb750_TEST FAIL at check %u (line %d)\n", checks, line); std::exit(1); } ++checks; }
#define REQUIRE(x) require((x), __LINE__)

int main()
{
    CVertexShaderConstant src[8];
    for (int i = 0; i < 8; ++i) { src[i].X = i + 0.5f; src[i].Y = -2.0f * i; src[i].Z = 100.0f + i; src[i].W = 1.0f / (i + 1); }
    const std::__false_type tag = std::__false_type();
        for (int count = 0; count <= 8; ++count) for (int offset = 0; offset < 3; ++offset) {
            CVertexShaderConstant dst[12];
            for (int i = 0; i < 12; ++i) { dst[i].X = dst[i].Y = dst[i].Z = dst[i].W = 77.0f; }
            CVertexShaderConstant* end = std::__uninitialized_copy<const CVertexShaderConstant*, CVertexShaderConstant*>(
                src, src + count, dst + offset, tag);
            REQUIRE(end == dst + offset + count);
            for (int i = 0; i < 12; ++i) {
                bool in = i >= offset && i < offset + count;
                const CVertexShaderConstant& want = in ? src[i - offset] : dst[i];
                if (!in) { REQUIRE(dst[i].X == 77.0f && dst[i].Y == 77.0f && dst[i].Z == 77.0f && dst[i].W == 77.0f); continue; }
                REQUIRE(dst[i].X == want.X && dst[i].Y == want.Y && dst[i].Z == want.Z && dst[i].W == want.W);
            }
        }
    std::printf("%u checks\n00bdb750_TEST PASS\n", checks);
    return 0;
}
