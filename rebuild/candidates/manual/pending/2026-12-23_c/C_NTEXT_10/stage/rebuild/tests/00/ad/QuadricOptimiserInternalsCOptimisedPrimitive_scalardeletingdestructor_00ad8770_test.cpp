// Behaviour test for 0x00AD8770 the scalar deleting destructor of QuadricOptimiserInternals::COptimisedPrimitive, reached through a delete-expression of the row, linked with the row object.
#include <cstdio>
static int g_n = 0; static void* g_dtor = 0; static void* g_free = 0; static int g_dtorStep = 0, g_freeStep = 0;
namespace QuadricOptimiserInternals { class COptimisedPrimitive { public: int Value; ~COptimisedPrimitive(); }; }
QuadricOptimiserInternals::COptimisedPrimitive::~COptimisedPrimitive() { g_dtor = this; g_dtorStep = ++g_n; }   // stub: 0x00AD84D0
void __cdecl operator delete(void* p) { g_free = p; g_freeStep = ++g_n; }
void DeleteOptimisedPrimitive(QuadricOptimiserInternals::COptimisedPrimitive* primitive);

int main()
{
    static int block[64]; QuadricOptimiserInternals::COptimisedPrimitive* primitive = (QuadricOptimiserInternals::COptimisedPrimitive*)block;
    g_n = 0; DeleteOptimisedPrimitive(primitive);
    bool ok = g_n == 2 && g_dtor == block && g_free == block && g_dtorStep == 1 && g_freeStep == 2;
    DeleteOptimisedPrimitive(0);
    ok &= g_n == 2;
    std::printf(ok ? "PASS_00ad8770\n" : "00ad8770_TEST FAIL\n");
    return ok ? 0 : 1;
}
