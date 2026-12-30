// Links the row's object: N3DPrimitive::CDeviceIndependent::AddTriangleList(chunk). A new triangle list (0x20 bytes) takes the chunk's triangles and, when the chunk holds a part "XTST", that part's strip indices; it becomes the last of the lists at
// +0x10 (a full vector grows to twice its size) with that one user; the found part's count block is given up again. The chunk's three functions are bound here.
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
struct Triangle { unsigned short V[3]; }; struct Shorts { unsigned short *first, *last, *end; }; struct Triangles { Triangle *first, *last, *end; };
struct List { const void* Table; long Refs; Triangles Faces; Shorts Strip; }; struct Device { unsigned char A[0x10]; List **first, **last, **end; unsigned long After; };
struct Count { long Refs; void (__fastcall* Gone)(void*); void* Object; }; struct Pointer { void* Object; Count* Info; }; struct Strip { unsigned char A[0x10]; unsigned short *first, *last; };
extern "C" void* const OwnTable[]; void* __cdecl operator new(size_t size) { return malloc(size); } void __cdecl operator delete(void* p) { free(p); }
static Triangle g_triangles[8]; static unsigned long g_n = 0; static char g_chunk; static int g_found = 0, g_gone = 0; static Pointer g_part; static void __fastcall Gone(void* object) { ++g_gone; CHECK(object == g_part.Object); }
extern "C" const Triangle* __fastcall GetList(const void* self, int) { CHECK(self == &g_chunk); return g_triangles; }
extern "C" unsigned long __fastcall GetCount(const void* self, int) { CHECK(self == &g_chunk); return g_n; }
extern "C" Pointer* __fastcall FindPart(const void* self, int, Pointer* result, const char* type) { ++g_found; CHECK(self == &g_chunk && std::strcmp(type, "XTST") == 0); *result = g_part; if (g_part.Info) ++g_part.Info->Refs; return result; }
extern "C" void __fastcall Row(Device* self, int, const void* chunk);
#pragma comment(linker, "/alternatename:@Row@12=?AddTriangleList@CDeviceIndependent@N3DPrimitive@@AAEXABVC3DMeshFileTrianglesChunk@@@Z")
#pragma comment(linker, "/alternatename:_OwnTable=??_7CTriangleList@N3DPrimitive@@6B@")
#pragma comment(linker, "/alternatename:?GetList@C3DMeshFileTrianglesChunk@@QBEPBVC3DTriangle2@@XZ=@GetList@8")
#pragma comment(linker, "/alternatename:?GetCount@C3DMeshFileTrianglesChunk@@QBEKXZ=@GetCount@8")
#pragma comment(linker, "/alternatename:?FindFirstSubChunkOfType@CChunkedFileSuperChunk@@QBE?BV?$CCountedPointer@VCChunkedFileChunk@@@@PBD@Z=@FindPart@16")
// what the object names beside, for other functions and copies in it; the row does not get there
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }
#pragma comment(linker, "/alternatename:?Delete@CIVCountedPointeeBase@@UBEXXZ=_Never")
#pragma comment(linker, "/alternatename:??_GCIVCountedPointeeBase@@UAEPAXI@Z=_Never")
#pragma comment(linker, "/alternatename:??_GCTriangleList@N3DPrimitive@@UAEPAXI@Z=_Never")
#pragma comment(linker, "/alternatename:??1CTriangleList@N3DPrimitive@@UAE@XZ=_Never")
int main()
{
    int have, room, part, users, i, k; unsigned long n; static unsigned short strip[9]; for (i = 0; i < 9; ++i) strip[i] = (unsigned short)(0xF000 + i); for (i = 0; i < 8; ++i) for (k = 0; k < 3; ++k) g_triangles[i].V[k] = (unsigned short)(i * 100 + k);
    for (have = 0; have < 4; ++have) for (room = 0; room < 2; ++room) for (n = 0; n < 7; n += 1 + n / 3) for (part = -1; part < 9; part += 1 + part / 2) for (users = 0; users < 2; ++users) {      // part -1: no strip in the chunk; users 0: the chunk's pointer is the only user
        NewHeap(); Device d; std::memset(&d, 0x5A, sizeof(d)); List old[4]; Strip s; s.first = strip; s.last = strip + (part < 0 ? 0 : part); g_n = n; g_found = g_gone = 0; g_part.Object = part < 0 ? 0 : &s; g_part.Info = 0; Count* c = 0;
        if (part >= 0) { c = (Count*)malloc(12); c->Refs = users; c->Gone = Gone; c->Object = &s; g_part.Info = c; } d.first = have + room ? (List**)malloc((have + room) * 4) : 0; d.last = d.first + have; d.end = d.last + room; for (i = 0; i < have; ++i) { d.first[i] = &old[i]; old[i].Refs = 5; } Device was = d;
        Row(&d, 0, &g_chunk); CHECK(d.last - d.first == have + 1 && g_found == 1); for (i = 0; i < have; ++i) CHECK(d.first[i] == &old[i] && old[i].Refs == 5); if (room) CHECK(d.first == was.first && d.end == was.end); else CHECK(d.end - d.first == (have ? 2 * have : 1) && SizeOf(was.first) == 0);
        List* l = d.first[have]; CHECK(SizeOf(l) == 0x20 && l->Table == OwnTable && l->Refs == 1 && l->Faces.last - l->Faces.first == (int)n && l->Strip.last - l->Strip.first == (part < 0 ? 0 : part)); CHECK(n == 0 || std::memcmp(l->Faces.first, g_triangles, n * 6) == 0); CHECK(part <= 0 || std::memcmp(l->Strip.first, strip, part * 2) == 0);
        CHECK(l->Faces.end >= l->Faces.last && l->Strip.end >= l->Strip.last); if (n == 0) CHECK(l->Faces.first == 0 && l->Faces.end == 0); if (part <= 0) CHECK(l->Strip.first == 0 && l->Strip.end == 0);
        if (part >= 0) { CHECK(users ? c->Refs == 1 && g_gone == 0 : g_gone == 1 && SizeOf(c) == 0); } CHECK(g_wrong == 0 && Live() == 2 + (l->Faces.first != 0) + (l->Strip.first != 0) + (part >= 0 && users)); for (i = 0; i < 0x10; ++i) CHECK(d.A[i] == 0x5A); CHECK(d.After == 0x5A5A5A5A);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00a90900_TEST PASS\n");
    return 0;
}
