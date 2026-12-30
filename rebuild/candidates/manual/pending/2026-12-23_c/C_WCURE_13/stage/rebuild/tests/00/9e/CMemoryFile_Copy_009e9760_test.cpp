// Links the row's object: CMemoryFile::Copy(other). Three words, the flag at +0x1C and the wide name at +0x20 (its assignment is bound here) are taken over; the other file's bytes are put behind the ones that are there, one by one
// (a full array asks _M_insert_overflow, bound here, for one byte more at its end); nothing else is written, the other file stays as it is.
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
struct Bytes { unsigned char *first, *last, *end; };
struct File { unsigned long Table, A, B, C; Bytes Data; unsigned char Flag, Rest[3]; unsigned long Name, After; };
static int g_names = 0; static void *g_to = 0; static const void* g_from = 0; static Bytes* g_data = 0; static int g_grown = 0;
extern "C" void* __fastcall NameAssign(unsigned long* self, int, const unsigned long* other) { ++g_names; g_to = self; g_from = other; *self = *other; return self; }
extern "C" void __fastcall Overflow(Bytes* self, int, unsigned char* place, const unsigned char* value, const void*, unsigned int n, int at_end)
{
    ++g_grown; CHECK(self == g_data && place == self->last && self->last == self->end && n == 1 && (at_end & 255) == 1); int size = (int)(self->last - self->first), room = size ? 2 * size : 1;
    unsigned char* p = (unsigned char*)malloc(room); if (size) std::memcpy(p, self->first, size); p[size] = *value; free(self->first); self->first = p; self->last = p + size + 1; self->end = p + room;
}
extern "C" void __fastcall Row(File* self, int, const File* other);
#pragma comment(linker, "/alternatename:@Row@12=?Copy@CMemoryFile@@AAEXABV1@@Z")
#pragma comment(linker, "/alternatename:??4CWideString@@QAEABV0@ABV0@@Z=@NameAssign@12")
#pragma comment(linker, "/alternatename:?_M_insert_overflow@?$vector@EV?$allocator@E@std@@@std@@IAEXPAEABEABU__true_type@2@I_N@Z=@Overflow@28")
int main()
{
    int have, room, n, i;
    for (have = 0; have < 4; ++have) for (room = 0; room < 3; ++room) for (n = 0; n < 9; ++n) {
        NewHeap(); File f, o, want; std::memset(&f, 0x5A, sizeof(f)); std::memset(&o, 0x3C, sizeof(o)); o.A = 1; o.B = 0x80000002; o.C = 3; o.Flag = (unsigned char)(n & 1); o.Name = 0x77; g_names = g_grown = 0; g_data = &f.Data;
        f.Data.first = have + room ? (unsigned char*)malloc(have + room) : 0; f.Data.last = f.Data.first + have; f.Data.end = f.Data.last + room; for (i = 0; i < have; ++i) f.Data.first[i] = (unsigned char)(200 + i);
        o.Data.first = (unsigned char*)malloc(n + 1); o.Data.last = o.Data.first + n; o.Data.end = o.Data.last + 1; for (i = 0; i <= n; ++i) o.Data.first[i] = (unsigned char)(17 * i + 3);
        File was = o; want = f; Row(&f, 0, &o); want.A = 1; want.B = 0x80000002; want.C = 3; want.Flag = o.Flag; want.Name = 0x77;
        CHECK(f.Data.last - f.Data.first == have + n && f.Data.last <= f.Data.end); for (i = 0; i < have; ++i) CHECK(f.Data.first[i] == 200 + i); for (i = 0; i < n; ++i) CHECK(f.Data.first[have + i] == (unsigned char)(17 * i + 3));
        CHECK((g_grown == 0) == (n <= room)); want.Data = f.Data; CHECK(std::memcmp(&f, &want, sizeof(f)) == 0 && std::memcmp(&o, &was, sizeof(o)) == 0); CHECK(g_names == 1 && g_to == &f.Name && g_from == &o.Name && g_wrong == 0 && Live() == 1 + (f.Data.first != 0));
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("009e9760_TEST PASS\n");
    return 0;
}
