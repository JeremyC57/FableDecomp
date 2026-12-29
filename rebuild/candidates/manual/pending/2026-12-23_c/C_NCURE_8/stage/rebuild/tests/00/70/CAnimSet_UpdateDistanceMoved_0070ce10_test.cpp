// Links the row's object: CAnimSet::UpdateDistanceMoved. The speed of every animation is the length of its movement vector in the data bank (bound here) times 0.01;
// the step is distance / (sum of alpha * speed * the scale of the thing), 0 when that sum is not above DELTA_NOTIONAL_ZERO, 0.1 when nothing moves. A looping set
// wraps round at 1 and 0 when the percentage before the step lies outside; another one is held in 0 .. 1 and finishes at 1.
#include <cstdio>
#include <cstring>
#include <cstdlib>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
// malloc and free of this program: every block is written down, a wrong free is counted
struct Block { char* at; size_t size; bool live; };
static Block g_blocks[4096]; static int g_count = 0, g_wrong = 0; static double g_room[65536]; static size_t g_used = 0;
extern "C" void* __cdecl malloc(size_t size)
{
    char* at = (char*)g_room + g_used; g_used += (size + 31) & ~15u; std::memset(at, 0xCD, size);
    Block b = { at, size, true }; g_blocks[g_count++] = b; return at;
}
extern "C" void __cdecl free(void* p)
{
    int i; for (i = 0; i < g_count; ++i) if (g_blocks[i].at == p && g_blocks[i].live) { g_blocks[i].live = false; return; }
    ++g_wrong;
}
static int Live() { int i, n = 0; for (i = 0; i < g_count; ++i) n += g_blocks[i].live; return n; }
static bool IsBlock(const void* p, size_t size) { int i; for (i = 0; i < g_count; ++i) if (g_blocks[i].at == p && g_blocks[i].live) return g_blocks[i].size == size; return false; }
struct Alpha { float Current, Last; };
template <class T> static T& At(void* base, int offset) { return *(T*)((char*)base + offset); }
extern "C" void __fastcall Row(void* self, int, float distance);                        // the row's function
#pragma comment(linker, "/alternatename:@Row@12=?UpdateDistanceMoved@CAnimSet@@AAEXM@Z")
#pragma comment(linker, "/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_Component")
#pragma comment(linker, "/alternatename:?PeekAnimation@CMeshDataBank@@QBEPBVC3DAnimationInfo@@K@Z=@Peek@12")
#pragma comment(linker, "/alternatename:?DELTA_NOTIONAL_ZERO@@3MB=_Zero")
extern "C" { extern const float Zero = 0.001f; void* Component; }
struct Info { unsigned char Before[0x18]; float Move[3]; long Behind; };
static Info g_infos[4]; static void* g_bank = (void*)0x7700; static int g_peeks = 0;
extern "C" const Info* __fastcall Peek(void* self, int, unsigned long index) { CHECK(self == g_bank && index >= 1 && index <= 4); ++g_peeks; return g_infos + index - 1; }
static bool Near(double a, double b) { double d = a - b, e = 0.00005 * (1 + (b < 0 ? -b : b)); return d < e && d > -e; }
int main()
{
    static const float moves[4][3] = { { 30, 40, 0 }, { 0, 0, 0 }, { 0, -60, 80 }, { 20, 20, -10 } }, lengths[5] = { 0, 50, 0, 100, 30 };
    static const short sets[7][3] = { { 1, 0, 3 }, { 1, 3, 4 }, { 0, 0, 0 }, { 2, 2, 0 }, { 4, 2, 1 }, { 3, 0, 0 }, { 0, 0, 4 } }; static const float alphas[4][3] = { { 1, 0.5f, 0.25f }, { 0, 0, 0 }, { 0.004f, 0.001f, 0 }, { 0.0015f, 0.0001f, 0 } };
    static const float starts[9] = { -0.7f, -0.0625f, 0, 0.3f, 0.95f, 0.9995f, 1, 1.4f, 2.5f }, steps[4] = { 0, 0.5f, -0.4f, 3 };
    static unsigned long game[32], world[32], animator[64]; static unsigned char self[0x60]; int s, a, p, d, n, i, loop, before = Live();
    Component = game; game[0x24 / 4] = (unsigned long)world; world[0x3C / 4] = (unsigned long)g_bank; At<float>(animator, 0x88) = 1.5f; At<float>(animator, 0x84) = 7; At<float>(animator, 0x8C) = 9;
    for (i = 0; i < 4; ++i) { std::memset(g_infos + i, 0x43, sizeof(Info)); std::memcpy(g_infos[i].Move, moves[i], 12); }
    for (s = 0; s < 7; ++s) for (a = 0; a < 4; ++a) for (p = 0; p < 9; ++p) for (d = 0; d < 4; ++d) for (n = 0; n <= 3; n += 3 - (s == 1)) for (loop = 0; loop < 2; ++loop) {
        short anims[3]; Alpha alpha[3]; double total = 0, step, last = starts[p], now; bool moves_ = false, done = false; int peeks = 0; int room = g_count; size_t used = g_used;
        for (i = 0; i < 3; ++i) { anims[i] = sets[s][i]; alpha[i].Current = alphas[a][i]; alpha[i].Last = 5; }
        for (i = 0; i < n; ++i) { total += alphas[a][i] * lengths[anims[i]] * 0.01; moves_ = moves_ || lengths[anims[i]] > 0; peeks += anims[i] != 0; }
        step = !moves_ ? 0.1 : total > 0.001 ? steps[d] / (total * 1.5) : 0; now = last + step;
        std::memset(self, 0x5A, sizeof(self)); At<short*>(self, 4) = anims; At<short*>(self, 8) = anims + n; At<short*>(self, 0xC) = anims + 3; At<Alpha*>(self, 0x10) = alpha; At<Alpha*>(self, 0x14) = alpha + n; At<Alpha*>(self, 0x18) = alpha + 3;
        At<float>(self, 0x1C) = starts[p]; At<void*>(self, 0x3C) = animator; self[0x51] = (unsigned char)(0x50 | loop); g_peeks = 0;
        Row(self, 0, steps[d]);
        CHECK(g_peeks == peeks && Live() == before && g_wrong == 0); CHECK(Near(At<float>(self, 0x34), step));
        if (loop) { if (last > 1) { last -= 1; now -= 1; } else if (last < 0) { last += 1; now += 1; } } else { if (now < 0) now = 0; else if (now > 1) now = 1; done = At<float>(self, 0x1C) >= 1.0f - 0.001f; }
        CHECK(Near(At<float>(self, 0x1C), now)); CHECK(Near(At<float>(self, 0x20), last)); CHECK(self[0x51] == (0x50 | loop | (done ? 2 : 0)));
        for (i = 0; i < 0x60; ++i) if (!(i >= 4 && i < 0x24) && !(i >= 0x34 && i < 0x38) && !(i >= 0x3C && i < 0x40) && i != 0x51) CHECK(self[i] == 0x5A);
        g_count = room; g_used = used;
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("0070ce10_TEST PASS\n");
    return 0;
}
