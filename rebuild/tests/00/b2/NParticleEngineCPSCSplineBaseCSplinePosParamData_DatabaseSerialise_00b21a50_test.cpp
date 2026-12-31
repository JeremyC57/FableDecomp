// Links the row's object: CPSCSplineBase::CSplinePosParamData::DatabaseSerialise(context, info). Transfers "MaintainSplineShape"; when reading, also the number "SplinePosParamSize" and that many names "SplinePosParamSize_0" ... Their check sums (0 for no
// name) fill the list, which is at least as long as the spline has points; if all are 0 it is emptied. The game interface, the things, the strings and the
// thread's end question are the test's: every call is written down as text and answered by chance, the thread ends at each question in turn. The same story told by the test (Told) must give the same text, and no string or thing may be
// left over.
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
struct Text { struct Rep { const char* At; unsigned long Length; }* Data; }; static int g_texts = 0; static Text::Rep g_reps[512]; static char g_chars[512][64]; static int g_used_texts = 0;
static Text* Put(Text* self, const char* s) { ++g_texts; if (!*s) { self->Data = 0; return self; } Text::Rep* r = &g_reps[g_used_texts]; std::strcpy(g_chars[g_used_texts], s); r->At = g_chars[g_used_texts++]; r->Length = std::strlen(s); self->Data = r; return self; }
static const char* Chars(const Text* t) { return t->Data ? t->Data->At : ""; }
extern "C" Text* __fastcall TextEmpty(Text* self, int) { return Put(self, ""); } extern "C" Text* __fastcall TextCopy(Text* self, int, const Text* from) { return Put(self, Chars(from)); } extern "C" Text* __fastcall TextFrom(Text* self, int, const char* s, long n) { CHECK(n == -1); return Put(self, s); }
extern "C" void __fastcall TextGone(Text* self, int) { --g_texts; self->Data = (Text::Rep*)0xDDDDDDDD; } extern "C" const char* __fastcall TextChars(const Text* self, int) { return Chars(self); }
extern "C" Text* __fastcall Number(Text* to, long value) { char t[16]; std::sprintf(t, "%ld", value); return Put(to, t); } extern "C" Text* __fastcall Plus(Text* to, const Text* a, const Text* b) { char t[128]; std::sprintf(t, "%s%s", Chars(a), Chars(b)); return Put(to, t); }
extern "C" const char NoText = 0; extern "C" unsigned long Crc[256] = { 0 };
struct Context { unsigned long a[6]; int Mode; }; static Context g_context; static char g_names[16][16]; static long g_count_in = 0; static bool g_flag = false; static int g_asked = 0;
struct Points { void *first, *last, *end; }; struct Spline { Points Control; float Tension; bool Connected; }; struct Longs { unsigned long *first, *last, *end; }; struct Data { void* Parent; Spline* Curve; bool Keep; unsigned char a[3]; Longs Params; unsigned long After; }; static Data g_data;
extern "C" void __fastcall MoveBool(Context* self, int, const char* key, bool* value, const bool* usual) { CHECK(self == &g_context && std::strcmp(key, "MaintainSplineShape") == 0 && value == &g_data.Keep && *usual == false && g_asked == 0); g_asked = 1; *value = g_flag; }
extern "C" void __fastcall MoveLong(Context* self, int, const char* key, long* value, const long* usual) { CHECK(self == &g_context && std::strcmp(key, "SplinePosParamSize") == 0 && *usual == 0 && g_asked == 1); g_asked = 2; *value = g_count_in; }
extern "C" void __fastcall MoveText(Context* self, int, const char* key, Text* value, const Text* usual) { char t[64]; std::sprintf(t, "SplinePosParamSize_%d", g_asked - 2); CHECK(self == &g_context && std::strcmp(key, t) == 0 && value->Data == 0 && usual->Data == 0); --g_texts; Put(value, g_names[g_asked++ - 2]); }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=@TextEmpty@8")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@TextCopy@12")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@TextFrom@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@TextGone@8")
#pragma comment(linker, "/alternatename:??BCCharString@@QBEPBDXZ=@TextChars@8")
#pragma comment(linker, "/alternatename:?GFIntToCharString@@YI?AVCCharString@@J@Z=@Number@8")
#pragma comment(linker, "/alternatename:??H@YI?AVCCharString@@ABV0@0@Z=@Plus@12")
#pragma comment(linker, "/alternatename:?NullChar@CCharString@@1DB=_NoText")
#pragma comment(linker, "/alternatename:?CRC32TAB@@3QBKB=_Crc")
#pragma comment(linker, "/alternatename:?Transfer@CPersistContext@@QAEXPBDAA_NAB_N@Z=@MoveBool@20")
#pragma comment(linker, "/alternatename:?Transfer@CPersistContext@@QAEXPBDAAJABJ@Z=@MoveLong@20")
#pragma comment(linker, "/alternatename:?Transfer@CPersistContext@@QAEXPBDAAVCCharString@@ABV2@@Z=@MoveText@20")
extern "C" void __fastcall Row(Data* self, int, Context* context, const void* info);
#pragma comment(linker, "/alternatename:@Row@16=?DatabaseSerialise@CSplinePosParamData@CPSCSplineBase@NParticleEngine@@QAEXAAVCPersistContext@@ABVCEmitterDatabaseSerialiseInfo@3@@Z")
static unsigned long Sum(const char* s) { unsigned long c = 0; int k; for (; *s; ++s) { c ^= (unsigned char)*s; for (k = 0; k < 8; ++k) c = c & 1 ? 0xEDB88320 ^ c >> 1 : c >> 1; } return c; }
static void Run(int mode, int points, int count, int named, int old, int room)
{
    int i, n; NewHeap(); g_texts = g_used_texts = g_asked = 0; static char p[256]; Spline curve; curve.Control.first = p; curve.Control.last = p + 12 * points; curve.Control.end = p + 240; g_context.Mode = mode; g_count_in = count; g_flag = points % 2 != 0; bool any = false; for (i = 0; i < count; ++i) { if (named >> i & 1) { std::sprintf(g_names[i], "name%d%c", i * 7, 200 + i); any = true; } else g_names[i][0] = 0; }
    std::memset(&g_data, 0x5A, sizeof(g_data)); g_data.Curve = &curve; g_data.Params.first = room ? (unsigned long*)malloc(room * 4) : 0; g_data.Params.last = g_data.Params.first + old; g_data.Params.end = g_data.Params.first + room; for (i = 0; i < old; ++i) g_data.Params.first[i] = 1000 + i; Row(&g_data, 0, &g_context, 0);
    bool saving = mode == 1 || mode == 3; CHECK(g_asked == (saving ? 1 : 2 + count) && g_texts == 0 && g_wrong == 0 && g_data.Keep == g_flag && g_data.After == 0x5A5A5A5A && g_data.a[0] == 0x5A && Live() == (g_data.Params.first != 0)); n = saving ? old : !any ? 0 : count > points ? count : points; CHECK(g_data.Params.last - g_data.Params.first == n && g_data.Params.end >= g_data.Params.last);
    for (i = 0; i < n; ++i) CHECK(g_data.Params.first[i] == (saving || i >= count && i < old ? 1000 + i : i < count ? Sum(g_names[i]) : 0));
}
int main()
{
    int i, k, mode, points, count, named, old; for (i = 0; i < 256; ++i) { unsigned long c = i; for (k = 0; k < 8; ++k) c = c & 1 ? 0xEDB88320 ^ c >> 1 : c >> 1; Crc[i] = c; }
    for (mode = 0; mode < 5; ++mode) for (points = 0; points < 7; points += 2) for (count = 0; count < 6; ++count) for (named = 0; named < 1 << count; named += 1 + count / 3) for (old = 0; old < 9; old += 4) { Run(mode, points, count, named, old, old); Run(mode, points + 1, count, named, old, old + 3); }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00b21a50_TEST PASS\n");
    return 0;
}
