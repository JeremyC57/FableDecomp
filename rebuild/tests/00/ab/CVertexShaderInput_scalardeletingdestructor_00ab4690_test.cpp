// Behaviour test for 0x00AB4690 CVertexShaderInput's deleting destructor: links the row's object. The destructor of this class frees the Direct3D declaration, every stream and the block of the streams, then ends the base class; the object itself is freed only with the flag.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:??0CBaseClass@@QAE@XZ=_Never")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=@EndBase@4")
#pragma comment(linker, "/alternatename:@Row@12=??_GCVertexShaderInput@@UAEPAXI@Z")
#define WANT(x) do { if (!(x)) { if (++g_bad < 20) printf("line %d: %s\n", __LINE__, #x); } } while (0)
static int g_bad;
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Never() { printf("a function that this row does not call\n"); exit(1); }
struct Block { char* at; size_t size; bool live; };                   // malloc and free of this program: every block is written down, a wrong free is counted
static Block g_blocks[4096]; static int g_count, g_wrong; static double g_room[32768], g_first[65536]; static size_t g_used, g_firstUsed; static bool g_on;
extern "C" void* __cdecl malloc(size_t size)
{
    if (!g_on) { char* p = (char*)g_first + g_firstUsed; g_firstUsed += (size + 15) & ~15u; return p; }   // the C library's own, before the first NewHeap
    char* at = (char*)g_room + g_used; g_used += (size + 31) & ~15u; memset(at, 0xCD, size);
    Block b = { at, size, true }; g_blocks[g_count++] = b; return at;
}
extern "C" void __cdecl free(void* p)
{
    if (!p || !g_on) return;
    for (int i = 0; i < g_count; ++i) if (g_blocks[i].at == p && g_blocks[i].live) { g_blocks[i].live = false; memset(p, 0xDD, g_blocks[i].size); return; }
    ++g_wrong;
}
static int Live() { int n = 0; for (int i = 0; i < g_count; ++i) n += g_blocks[i].live; return n; }
static void NewHeap() { if (!g_on) setvbuf(stdout, 0, _IONBF, 0); g_on = true; g_count = g_wrong = 0; g_used = 0; }
static int g_deleted, g_bases; static void *g_self, *g_bases_[8];
void __cdecl operator delete(void* p) { WANT(p == g_self); ++g_deleted; }
extern "C" void __fastcall EndBase(void* self) { if (g_bases < 8) g_bases_[g_bases] = self; ++g_bases; }
struct Stream { long Index; void* Table; long *First, *Last, *End; }; struct Input { void* Table; Stream *Streams, *StreamsLast, *StreamsEnd; long *Declaration, *DeclarationLast, *DeclarationEnd; long After; };
extern "C" void* __fastcall Row(void* self, int, unsigned int flags);
int main()
{
    for (int streams = 0; streams < 4; ++streams) for (int declaration = 0; declaration < 2; ++declaration) for (unsigned int flags = 0; flags < 4; ++flags) {
        NewHeap(); Input input; memset(&input, 0x44, sizeof input); g_self = &input; int i; input.Streams = streams ? (Stream*)malloc(20 * streams) : 0; input.StreamsLast = input.StreamsEnd = input.Streams + streams; input.Declaration = declaration ? (long*)malloc(8) : 0;
        Stream* first = input.Streams; for (i = 0; i < streams; ++i) { first[i].Index = i; first[i].First = i == 1 ? 0 : (long*)malloc(12); first[i].Last = first[i].End = first[i].First; }
        g_deleted = g_bases = 0; WANT(Row(&input, 0, flags) == &input); WANT(Live() == 0 && !g_wrong && g_deleted == (int)(flags & 1) && g_bases == streams + 1 && g_bases_[streams] == &input && input.After == 0x44444444); for (i = 0; i < streams; ++i) WANT(g_bases_[i] == &first[i].Table);
    }
    printf(g_bad ? "00ab4690_TEST FAIL\n" : "PASS_00ab4690\n");
    return g_bad ? 1 : 0;
}
