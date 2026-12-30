// Links the row's object: CParticleSimulation::WriteVectorArray(vectors, count, out). The first three floats of every vector go one behind the other to the stream in one Write (table entry 4) of count * 12 bytes; the temporary block is freed.
// malloc and free of this program: every block is written down, a wrong free is counted
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct Block { char* at; size_t size; bool live; };
static Block g_blocks[8192]; static int g_count = 0, g_wrong = 0; static double g_room[65536], g_first[65536]; static size_t g_used = 0, g_first_used = 0; static bool g_on = false;
extern "C" void* __cdecl malloc(size_t size)
{
    if (!g_on) { char* p = (char*)g_first + g_first_used; g_first_used += (size + 15) & ~15u; return p; }   // the C library's own, before the first NewHeap
    char* at = (char*)g_room + g_used; g_used += (size + 31) & ~15u; std::memset(at, 0xCD, size);
    Block b = { at, size, true }; g_blocks[g_count++] = b; return at;
}
extern "C" void __cdecl free(void* p)
{
    int i; if (!p || !g_on) return; for (i = 0; i < g_count; ++i) if (g_blocks[i].at == p && g_blocks[i].live) { g_blocks[i].live = false; std::memset(p, 0xDD, g_blocks[i].size); return; }
    ++g_wrong;
}
static int Live() { int i, n = 0; for (i = 0; i < g_count; ++i) n += g_blocks[i].live; return n; }
static size_t SizeOf(const void* p) { int i; for (i = 0; i < g_count; ++i) if (g_blocks[i].at == p && g_blocks[i].live) return g_blocks[i].size; return 0; }
static void NewHeap() { if (!g_on) std::setvbuf(stdout, 0, _IONBF, 0); g_on = true; g_count = g_wrong = 0; g_used = 0; }
struct Vector4 { float X, Y, Z, W; }; struct Stream { void* const* Table; int Writes; const Vector4* From; unsigned long Count; };
static void __fastcall Wrong(Stream*, int) { CHECK(!"table entry"); }
static void __fastcall Write(Stream* self, int, const float* data, long size) { unsigned long i; ++self->Writes; CHECK(size == (long)self->Count * 12); for (i = 0; i < self->Count; ++i) CHECK(data[3 * i] == self->From[i].X && data[3 * i + 1] == self->From[i].Y && data[3 * i + 2] == self->From[i].Z); CHECK(Live() == (self->Count ? 1 : 0)); }
static void* const g_table[6] = { (void*)Wrong, (void*)Wrong, (void*)Wrong, (void*)Wrong, (void*)Write, (void*)Wrong };
extern "C" void __fastcall Row(const Vector4* vectors, unsigned long count, Stream* out);
#pragma comment(linker, "/alternatename:@Row@12=?WriteVectorArray@CParticleSimulation@@KIXPBVC4DVector@@KAAVCDataOutputStream@@@Z")
int main()
{
    unsigned long n, i; static Vector4 from[14], was[14];
    for (i = 0; i < 14; ++i) { from[i].X = i + 0.5f; from[i].Y = -3.0f * i; from[i].Z = 1000.0f + i; from[i].W = 77.0f; } std::memcpy(was, from, sizeof(was));
    for (n = 0; n < 14; ++n) { NewHeap(); Stream s = { g_table, 0, from, n }; Row(from, n, &s); CHECK(s.Writes == 1 && s.Table == g_table && g_wrong == 0 && Live() == 0 && std::memcmp(was, from, sizeof(was)) == 0); }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00ae18c0_TEST PASS\n");
    return 0;
}
