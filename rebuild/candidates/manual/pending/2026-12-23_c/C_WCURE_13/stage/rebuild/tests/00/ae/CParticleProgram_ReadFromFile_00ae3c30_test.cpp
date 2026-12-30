// Links the row's object: CParticleProgram::ReadFromFile(stream, pool). The parts of a particle program in their order in the file: a version, the constraints' block, the simulation, triangles, quads, vertices, the fixed positions, texture places,
// two index lists, a float, a flag, the exported particles (the list gets n empty places and then n pairs behind them, sorted once) and two lists of groups; it stops with false when the simulation or the arrays say so. Every read takes from the
// stream's buffer when enough is left there, else through ReadWithSrcChunkOverflow. The other units' functions are bound here.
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
struct Stream { void* const* Table; long Position; long A; unsigned char* At; long B; long Left; }; struct Array { char *first, *last, *end; }; struct Pair { unsigned long Name, Index; };
static unsigned char g_mem[0x150], g_want[0x150], g_data[2048], g_pool, g_positions[16], g_constraints[8]; static unsigned char* const g_self = g_mem + 8; static Stream g_stream; static int g_size = 0, g_chunk = 0, g_strings = 0, g_over = 0; static char g_log[32]; static int g_logs = 0; static bool g_sim = true, g_arrays = true;
static unsigned long g_copied = 0, g_names = 0, g_fixed = 0; static float g_last = 0;
static void Log(char c) { if (g_logs < 31) g_log[g_logs++] = c; g_log[g_logs] = 0; }
static void Refill() { g_stream.At = g_data + g_stream.Position; g_stream.Left = g_size - g_stream.Position < g_chunk ? g_size - g_stream.Position : g_chunk; }
extern "C" void __fastcall Overflow(Stream* self, int, unsigned char* to, long n) { ++g_over; CHECK(self == &g_stream && self->Left < n && self->Position + n <= g_size); if (self->Position + n > g_size) { std::printf("past the end\n"); std::exit(1); } std::memcpy(to, g_data + self->Position, n); self->Position += n; Refill(); }
extern "C" void __fastcall Clear(void* self, int) { CHECK(self == g_self + 0x114); Log('c'); }
extern "C" void __fastcall CopyTo(Stream* self, int, void* out, unsigned long n) { CHECK(self == &g_stream && out == g_self + 0x114); g_copied = n; Log('C'); }
extern "C" int __fastcall SimRead(void* self, int, Stream* stream, void* pool) { CHECK(self == g_self + 8 && stream == &g_stream && pool == &g_pool); Log('S'); return 0x4400 | (g_sim ? 1 : 0); }
static void Size(Array* self, int size, unsigned long n) { int had = (int)(self->last - self->first), all = size * (int)n; char* p = n ? (char*)malloc(all) : 0; std::memset(p, 0x44, all); std::memcpy(p, self->first, had < all ? had : all); free(self->first); self->first = p; self->last = self->end = p + all; }
extern "C" void __fastcall QuadsSize(Array* self, int, unsigned long n) { CHECK((void*)self == g_self + 0xA4); Log('q'); Size(self, 8, n); }
extern "C" void __fastcall TexSize(Array* self, int, unsigned long n) { CHECK((void*)self == g_self + 0xC4); Log('t'); Size(self, 8, n); }
extern "C" void __fastcall PairsSize(Array* self, int, unsigned long n) { CHECK((void*)self == g_self + 0x88); Log('p'); Size(self, 8, n); self->end = self->last; g_strings += n; }
extern "C" void __fastcall LongFill(Array* self, int, char* at, unsigned long n, const long* value) { CHECK(((void*)self == g_self + 0xDC || (void*)self == g_self + 0xE8) && at == self->last && *value == 0); Size(self, 4, (self->last - self->first) / 4 + n); }
extern "C" int __fastcall Allocate(void* self, int, unsigned long n, void* pool) { CHECK(self == g_self && n == g_fixed + 0x700 && pool == &g_pool); Log('A'); return 0x3300 | (g_arrays ? 1 : 0); }
extern "C" void __fastcall ReadVectors(void* to, unsigned long n, Stream* stream, float w) { CHECK(to == g_positions && n == g_fixed && stream == &g_stream && w == 0); Log('V'); }
extern "C" unsigned long* __fastcall StringCopy(unsigned long* self, int, const unsigned long* other) { ++g_strings; *self = *other; return self; }
extern "C" void __fastcall StringGone(unsigned long* self, int) { --g_strings; *self = 0xDEAD; }
extern "C" void __fastcall Sort(Pair* first, Pair* last, int down) { Array* a = (Array*)(g_self + 0x88); CHECK((char*)first == a->first && (char*)last == a->last && (down & 255) == 0x5A); Log('s'); }
extern "C" void __fastcall ReadGroups(Stream* stream, void* groups) { CHECK(stream == &g_stream && (groups == g_self + 0xFC || groups == g_self + 0x108)); Log(groups == g_self + 0xFC ? 'g' : 'G'); }
static void __fastcall Wrong(void*, int) { CHECK(!"table entry"); std::exit(1); } static unsigned long* __fastcall ReadName(Stream* self, int, unsigned long* result) { CHECK(self == &g_stream); ++g_strings; *result = 0x900 + g_names++; return result; }
static void* const g_table[8] = { (void*)Wrong, (void*)Wrong, (void*)Wrong, (void*)Wrong, (void*)Wrong, (void*)Wrong, (void*)ReadName, (void*)Wrong };
extern "C" int __fastcall Row(void* self, int, Stream* stream, void* pool);
#pragma comment(linker, "/alternatename:@Row@16=?ReadFromFile@CParticleProgram@@QAE_NAAVCDataInputStream@@AAVCMovableResourceMemoryPool@@@Z")
#pragma comment(linker, "/alternatename:?ReadWithSrcChunkOverflow@CDataInputStream@@AAEXPAEJ@Z=@Overflow@16")
#pragma comment(linker, "/alternatename:?Clear@CMemoryDataOutputStream@@QAEXXZ=@Clear@8")
#pragma comment(linker, "/alternatename:?CopyTo@CDataInputStream@@QAEXAAVCDataOutputStream@@K@Z=@CopyTo@16")
#pragma comment(linker, "/alternatename:?ReadFromFile@CParticleSimulation@@QAE_NAAVCDataInputStream@@AAVCMovableResourceMemoryPool@@@Z=@SimRead@16")
#pragma comment(linker, "/alternatename:?resize@?$vector@VC3DQuad2@@V?$allocator@VC3DQuad2@@@std@@@std@@QAEXI@Z=@QuadsSize@12")
#pragma comment(linker, "/alternatename:?resize@?$vector@VC2DVector@@V?$allocator@VC2DVector@@@std@@@std@@QAEXI@Z=@TexSize@12")
#pragma comment(linker, "/alternatename:?resize@?$vector@U?$pair@VCCharString@@K@std@@V?$allocator@U?$pair@VCCharString@@K@std@@@2@@std@@QAEXI@Z=@PairsSize@12")
#pragma comment(linker, "/alternatename:?_M_fill_insert@?$vector@JV?$allocator@J@std@@@std@@QAEXPAJIABJ@Z=@LongFill@20")
#pragma comment(linker, "/alternatename:?AllocateArrays@CParticleProgram@@AAE_NKAAVCMovableResourceMemoryPool@@@Z=@Allocate@16")
#pragma comment(linker, "/alternatename:?ReadVectorArray@CParticleSimulation@@KIXPAVC4DVector@@KAAVCDataInputStream@@M@Z=@ReadVectors@16")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@StringCopy@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringGone@8")
#pragma comment(linker, "/alternatename:?sort@std@@YIXPAU?$pair@VCCharString@@K@1@0V?$CKeyPairCompareLess@VCCharString@@K@@@Z=@Sort@12")
#pragma comment(linker, "/alternatename:?ReadGroups@CParticleProgram@@CIXAAVCDataInputStream@@AAV?$CArray@VC3DGroup2@@@@@Z=@ReadGroups@8")
static void Put(const void* p, int n) { std::memcpy(g_data + g_size, p, n); g_size += n; } static void PutLong(unsigned long v) { Put(&v, 4); } static int g_fill = 0; static void PutBytes(int n) { while (n--) g_data[g_size++] = (unsigned char)(++g_fill * 7 + (g_fill >> 5)); }
int main()
{
    static const int at[5] = { 0x98, 0xA4, 0xB0, 0xC4, 0xDC }, size[6] = { 6, 8, 4, 8, 4, 4 }, place[6] = { 0x98, 0xA4, 0xB0, 0xC4, 0xDC, 0xE8 }; int n, chunk, had, stop, i, k;
    CHECK((char*)&g_stream.At - (char*)&g_stream == 12 && (char*)&g_stream.Left - (char*)&g_stream == 20 && at[4] == place[4]);
    for (n = 0; n < 6; ++n) for (chunk = 0; chunk < 12; ++chunk) for (had = 0; had < 9; had += 4) for (stop = 0; stop < 3; ++stop) {      // stop 1: the simulation says no, 2: the arrays do
        NewHeap(); std::memset(g_mem, 0x5A, sizeof(g_mem)); g_size = g_fill = g_strings = g_over = g_logs = 0; g_names = 0; g_chunk = chunk < 9 ? chunk : chunk == 9 ? 30 : chunk == 10 ? 61 : 4000; g_sim = stop != 1; g_arrays = stop != 2; int counts[6], from[6]; g_fixed = 5000 + n;
        PutLong(0x77777777); PutLong(0x123456); for (i = 0; i < 6; ++i) { counts[i] = i == n % 6 ? 0 : (n + 2 * i) % 7; if (i == 3) PutLong(g_fixed); PutLong(counts[i]); from[i] = g_size; PutBytes(counts[i] * size[i]); } float average = n + 0.25f; Put(&average, 4); PutBytes(1); g_data[g_size - 1] = (unsigned char)(n % 3 == 0 ? 0 : n % 3 == 1 ? 1 : 0x80); int pairs = n; PutLong(pairs); for (i = 0; i < pairs; ++i) PutLong(0x5000 + i);
        g_stream.Table = g_table; g_stream.Position = 0; g_stream.A = g_stream.B = 0x5A5A; Refill();
        for (i = 0; i < 6; ++i) { Array* a = (Array*)(g_self + place[i]); a->first = had ? (char*)malloc(had * size[i]) : 0; a->last = a->end = a->first + had * size[i]; if (had) std::memset(a->first, 0x22, had * size[i]); } Array* e = (Array*)(g_self + 0x88); e->first = e->last = e->end = 0; g_self[0x95] = 0; *(void**)(g_self + 0xC0) = g_positions; *(long*)(g_self + 0x20) = 0x700; std::memcpy(g_want, g_mem, sizeof(g_mem));
        int said = Row(g_self, 0, &g_stream, &g_pool) & 255; CHECK(said == (stop == 0) && g_copied == 0x123456 && g_wrong == 0); g_log[g_logs] = 0; CHECK(std::strcmp(g_log, stop == 1 ? "cCS" : stop == 2 ? "cCSqA" : pairs ? "cCSqAVtpsgG" : "cCSqAVtpgG") == 0); int parts = stop == 1 ? 0 : stop == 2 ? 3 : 6, blocks = 0;
        for (i = 0; i < 6; ++i) { Array* a = (Array*)(g_self + place[i]); int c = i < parts ? counts[i] : had; CHECK(a->last - a->first == c * size[i] && a->end >= a->last); if (i < parts) CHECK(c == 0 || std::memcmp(a->first, g_data + from[i], c * size[i]) == 0); blocks += a->first != 0; std::memcpy(g_want + 8 + place[i], a, 12); }
        unsigned char* w = g_want + 8; if (stop != 1) *(unsigned long*)(w + 0xBC) = g_fixed; if (stop == 0) { *(float*)(w + 0xF8) = average; w[0xF4] = n % 3 != 0; CHECK(g_stream.Position == g_size); Pair* p = (Pair*)e->first; CHECK(e->last - e->first == 16 * pairs && g_strings == 2 * pairs); for (k = 0; k < pairs; ++k) CHECK(p[pairs + k].Name == 0x900u + k && p[pairs + k].Index == 0x5000u + k); blocks += e->first != 0; std::memcpy(w + 0x88, e, 12); } else CHECK(g_strings == 0);
        CHECK(std::memcmp(g_mem, g_want, sizeof(g_mem)) == 0 && Live() == blocks); if (chunk == 11) CHECK(g_over == 0 && g_stream.At == g_data + g_stream.Position && g_stream.Left == g_size - g_stream.Position); if (chunk == 0) CHECK(g_over > 0); CHECK(g_stream.Table == g_table && g_stream.A == 0x5A5A && g_stream.B == 0x5A5A);
    }
    {   // a stream at the end of what a long can count: nothing is read
        NewHeap(); std::memset(g_mem, 0x5A, sizeof(g_mem)); g_sim = false; g_stream.Position = 0x7FFFFFFC; g_stream.At = g_data; g_stream.Left = 100; g_over = 0; CHECK((Row(g_self, 0, &g_stream, &g_pool) & 255) == 0 && g_stream.Position == 0x7FFFFFFC && g_stream.At == g_data && g_stream.Left == 100 && g_over == 0);
        g_stream.Position = 0x7FFFFFFB; Row(g_self, 0, &g_stream, &g_pool); CHECK(g_stream.Position == 0x7FFFFFFF && g_stream.At == g_data + 4 && g_stream.Left == 96 && g_over == 0);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00ae3c30_TEST PASS\n");
    return 0;
}
