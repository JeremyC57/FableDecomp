// Links the row's object: CAnimSet::AddAnim. The animation goes to the end of Anims (+4), the alpha as current and last one to the end of InternalAlphas (+0x10);
// FrameInternalAlphasUpdated (+0x28) becomes the frame of the world (CWorld::GetFrame, bound here). Both blocks grow to twice their size.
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
struct Set { long UpdateMode; short *Anims, *AnimsLast, *AnimsEnd; Alpha *Alphas, *AlphasLast, *AlphasEnd; float Current, Last, Speed; unsigned long Frame; long Behind; };
extern "C" void __fastcall Row(Set* self, int, short anim, float alpha);                        // the row's function
#pragma comment(linker, "/alternatename:@Row@16=?AddAnim@CAnimSet@@QAEXFM@Z")
#pragma comment(linker, "/alternatename:?GetFrame@CWorld@@SIJXZ=@Frame@0")
static int g_frames = 0;
extern "C" long __fastcall Frame() { return 700 + ++g_frames; }
int main()
{
    static const int rooms[9] = { 1, 2, 4, 4, 8, 8, 8, 8, 16 }; int i, j, before = Live(); Set s; std::memset(&s, 0, sizeof(s)); s.UpdateMode = 5; s.Current = 1; s.Last = 2; s.Speed = 3; s.Behind = 77;
    for (i = 0; i < 9; ++i) {
        Row(&s, 0, (short)(-300 + i * 100), 0.25f * i);
        CHECK(s.AnimsLast == s.Anims + i + 1 && s.AnimsEnd == s.Anims + rooms[i] && IsBlock(s.Anims, rooms[i] * 2)); CHECK(s.AlphasLast == s.Alphas + i + 1 && s.AlphasEnd == s.Alphas + rooms[i] && IsBlock(s.Alphas, rooms[i] * 8));
        for (j = 0; j <= i; ++j) CHECK(s.Anims[j] == -300 + j * 100 && s.Alphas[j].Current == 0.25f * j && s.Alphas[j].Last == 0.25f * j);
        CHECK(s.Frame == 701 + i && g_frames == i + 1 && Live() == before + 2 && g_wrong == 0); CHECK(s.UpdateMode == 5 && s.Current == 1 && s.Last == 2 && s.Speed == 3 && s.Behind == 77);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("0070d2f0_TEST PASS\n");
    return 0;
}
