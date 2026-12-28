// Behaviour test for 0x00AD4010, vector<COptimisedVertex::CGroup>::reserve, linked with the row's object: nothing up to the capacity; above it a block for n by _M_allocate_and_copy,
// or by malloc when the vector has no storage, the old block is freed, the size stays.
// The headers with the switches of the row.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL
#define FABLE_RETAIL_STLP_VECTOR_RESERVE
#define FABLE_RETAIL_STLP_VECTOR_RESERVE_ALLOCATE_AND_COPY
#define FABLE_RETAIL_QUADRIC_COPTIMISEDVERTEX_CGROUP
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/QuadricOptimiserTypes.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int Fail(const char* what, int n) { printf("FAIL %s %d\n", what, n); return 1; }
static char g_log[256]; static int g_watch = 0; static size_t g_used = 0;
static unsigned long g_pool[0x4000];
struct Group { unsigned long Bone; float Weight; };                     // COptimisedVertex::CGroup has 8 bytes
struct Vector { Group* first; Group* last; Group* end; };
static Group g_block[8], g_old[8];
extern "C" void* __cdecl malloc(size_t size)
{
    if (g_watch) { sprintf(g_log + strlen(g_log), "malloc %u; ", (unsigned)size); return g_block; }
    void* p = g_pool + g_used; g_used += (size + 7) / 8 * 2;           // for the C library itself
    return g_used > sizeof g_pool / 4 ? 0 : p;
}
extern "C" void __cdecl free(void* p) { if (g_watch) sprintf(g_log + strlen(g_log), "free %s; ", p == g_old ? "the old block" : "another block"); }
typedef QuadricOptimiserInternals::COptimisedVertex::CGroup CGroup;
template<> template<> CGroup* std::vector<CGroup>::_M_allocate_and_copy<CGroup*>(unsigned int n, CGroup* first, CGroup* last)
{
    sprintf(g_log + strlen(g_log), "block of %u, %d to %d; ", n, (int)((Group*)first - g_old), (int)((Group*)last - g_old)); return (CGroup*)g_block;
}
extern "C" void __fastcall Reserve(Vector* self, int, unsigned n);
#pragma comment(linker, "/alternatename:@Reserve@12=?reserve@?$vector@VCGroup@COptimisedVertex@QuadricOptimiserInternals@@V?$allocator@VCGroup@COptimisedVertex@QuadricOptimiserInternals@@@std@@@std@@QAEXI@Z")
static bool Try(Vector v, unsigned n, const char* log, Vector want)
{
    g_log[0] = 0; g_watch = 1; Reserve(&v, 0, n); g_watch = 0;
    return strcmp(g_log, log) == 0 && memcmp(&v, &want, sizeof v) == 0;
}

int main()
{
    const Vector none = { 0, 0, 0 }, two = { g_old, g_old + 2, g_old + 4 };
    const Vector moved = { g_block, g_block + 2, g_block + 5 }, fresh = { g_block, g_block, g_block + 3 };
    if (!Try(two, 4, "", two) || !Try(two, 1, "", two)) return Fail("room enough", 0);
    if (!Try(two, 5, "block of 5, 0 to 2; free the old block; ", moved)) return Fail("too little room", 0);
    if (!Try(none, 3, "malloc 24; ", fresh)) return Fail("no storage yet", 0);
    if (!Try(none, 0, "", none)) return Fail("no storage and none wanted", 0);
    printf("00ad4010_TEST PASS\n");
    return 0;
}
