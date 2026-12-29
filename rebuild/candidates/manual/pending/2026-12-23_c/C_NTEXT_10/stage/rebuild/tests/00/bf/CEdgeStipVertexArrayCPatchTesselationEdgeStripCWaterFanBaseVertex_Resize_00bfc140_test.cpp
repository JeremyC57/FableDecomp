// Behaviour test for 0x00BFC140 CEdgeStipVertexArray<CPatchTesselationEdgeStrip::CWaterFanBaseVertex>::Resize(count, resource), linked with the row object.
#include <cstdio>
#include <cstdlib>
class CMovableResource;
class CPatchTesselationEdgeStrip { public: struct CVertex; struct CWaterVertex; struct CFanBaseVertex; struct CWaterFanBaseVertex; };
template <class T> class CEdgeStipVertexArray { public: bool Resize(long count, CMovableResource* resource); };   // the row
class CEngineLandscapeMemoryManager { public: void* AllocVirtual(long size, CMovableResource* resource); void FreeVirtual(void* block); };
class CEngineLandscapeRenderer { public: unsigned char Head[0x6b0]; CEngineLandscapeMemoryManager* MemoryManager; };
namespace NEngineInternal { CEngineLandscapeRenderer* GPLandscapeRenderer; }
static bool g_ok = true, g_fail = false; static int g_alloc = 0, g_free = 0; static long g_size = 0; static void* g_freed = 0; static CEngineLandscapeMemoryManager* g_manager; static int g_resource; static double g_block[4][64];
void* CEngineLandscapeMemoryManager::AllocVirtual(long size, CMovableResource* resource) { g_ok &= this == g_manager && (void*)resource == &g_resource; g_size = size; return g_fail ? 0 : g_block[g_alloc++]; }   // stubs
void CEngineLandscapeMemoryManager::FreeVirtual(void* block) { g_ok &= this == g_manager; ++g_free; g_freed = block; }
enum { SIZE = 56 };

int main()
{
    static unsigned char renderer[sizeof(CEngineLandscapeRenderer)]; static int manager; NEngineInternal::GPLandscapeRenderer = (CEngineLandscapeRenderer*)renderer;
    g_manager = NEngineInternal::GPLandscapeRenderer->MemoryManager = (CEngineLandscapeMemoryManager*)&manager; CMovableResource* resource = (CMovableResource*)&g_resource; int i;
    static long words[2]; long* q = words; CEdgeStipVertexArray<CPatchTesselationEdgeStrip::CWaterFanBaseVertex>* array = (CEdgeStipVertexArray<CPatchTesselationEdgeStrip::CWaterFanBaseVertex>*)words;
    long& Count = q[1]; long& Data = q[1 - 1]; unsigned char* b0 = (unsigned char*)g_block[0]; unsigned char* b1 = (unsigned char*)g_block[1]; unsigned char* b2 = (unsigned char*)g_block[2];
    bool ok = array->Resize(0, resource) && g_alloc == 0 && g_free == 0;      // nothing to do
    ok &= array->Resize(3, resource) && g_size == 3 * SIZE && Data == (long)b0 && Count == 3 && g_free == 0;
    for (i = 0; i < 5 * SIZE; ++i) { b0[i] = (unsigned char)(i + 1); b1[i] = b2[i] = 0xee; }
    ok &= array->Resize(5, resource) && g_size == 5 * SIZE && Data == (long)b1 && Count == 5 && g_free == 1 && g_freed == b0;   // grows: three are copied
    for (i = 0; i < 5 * SIZE; ++i) ok &= b1[i] == (i < 3 * SIZE ? (unsigned char)(i + 1) : 0xee);
    ok &= array->Resize(5, resource) && g_alloc == 2;
    ok &= array->Resize(2, resource) && g_size == 2 * SIZE && Data == (long)b2 && Count == 2 && g_free == 2 && g_freed == b1;   // shrinks: two are copied
    for (i = 0; i < 5 * SIZE; ++i) ok &= b2[i] == (i < 2 * SIZE ? (unsigned char)(i + 1) : 0xee);
    g_fail = true; ok &= !array->Resize(4, resource) && Data == (long)b2 && Count == 2 && g_free == 2;                         // no memory: unchanged
    ok &= array->Resize(0, resource) && Data == 0 && Count == 0 && g_free == 3 && g_freed == b2 && g_ok;
    std::printf(ok ? "00bfc140_TEST PASS\n" : "00bfc140_TEST FAIL\n");
    return ok ? 0 : 1;
}
