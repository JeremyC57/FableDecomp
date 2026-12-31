// Links the row's object: CCountedPointer<NParticleEngine::CParticleEmitter>::CCountedPointer(T*). An object gets a count block {1, DeleteData, object}, a null pointer none, and
// a failed allocation of the block leaves none. operator new is this program's.
#include <cstdio>
#include <cstring>
#include <cstdlib>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct Count { long Refs; void (__fastcall* Gone)(void*); void* Object; };
struct Pointer { void* Object; Count* Info; };
static double g_block[4]; static int g_news = 0; static size_t g_size = 0; static bool g_full = false;
void* __cdecl operator new(size_t size) { ++g_news; g_size = size; std::memset(g_block, 0xCD, sizeof(g_block)); return g_full ? 0 : g_block; }
extern "C" void __fastcall GoneOfT(void*);                                            // DeleteData in the row's object
extern "C" Pointer* __fastcall Row(Pointer* self, int, void* object);
#pragma comment(linker, "/alternatename:@Row@12=??0?$CCountedPointer@VCParticleEmitter@NParticleEngine@@@@QAE@PAVCParticleEmitter@NParticleEngine@@@Z")
#pragma comment(linker, "/alternatename:@GoneOfT@4=?DeleteData@?$CCountedPointer@VCParticleEmitter@NParticleEngine@@@@SIXPAX@Z")
int main()
{
    int things[4]; Pointer p[3]; Count* made = (Count*)g_block; int i;
    for (i = 0; i < 3; ++i) { p[i].Object = (void*)0x5A5A5A5A; p[i].Info = (Count*)0x5A5A5A5A; }
    CHECK(Row(&p[1], 0, &things[2]) == &p[1]); CHECK(g_news == 1 && g_size == 12);
    CHECK(p[1].Object == &things[2] && p[1].Info == made && made->Refs == 1 && made->Gone == GoneOfT && made->Object == &things[2]);
    CHECK(((unsigned long*)g_block)[3] == 0xCDCDCDCD);
    p[1].Info = (Count*)0x5A5A5A5A; CHECK(Row(&p[1], 0, 0) == &p[1]); CHECK(g_news == 1 && p[1].Object == 0 && p[1].Info == 0);
    p[1].Info = (Count*)0x5A5A5A5A; g_full = true; CHECK(Row(&p[1], 0, things) == &p[1]); CHECK(g_news == 2 && p[1].Object == things && p[1].Info == 0);
    CHECK(p[0].Info == (Count*)0x5A5A5A5A && p[2].Object == (void*)0x5A5A5A5A);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00ae9450_TEST PASS\n");
    return 0;
}
