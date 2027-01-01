// Behaviour test for 0x007A3BC0 CHitParameters::CHitParameters: links the row's object. The flags start as the game wants them; the map of damage is empty with its own header node; the vectors, numbers and both pointers are empty.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@NewPointer@4")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=_Never")
#pragma comment(linker, "/alternatename:??_G?$CIntelligentPointer@VCThing@@@@UAEPAXI@Z=_Never")
#pragma comment(linker, "/alternatename:@Row@4=??0CHitParameters@@QAE@XZ")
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
static char g_self[0x70]; static int g_pointers; extern "C" void* __fastcall NewPointer(void* self) { WANT(self == g_self + 0x50 + 8 * g_pointers); ++g_pointers; At<long>(self, 0) = 0; At<long>(self, 4) = 0; return self; }
namespace std {
enum none { }; template<class A, class B> struct pair; template<class P> struct _Select1st; template<class T> struct less; template<class T> class allocator; template<class K, class V, class S, class C, class A> class _Rb_tree { public: ~_Rb_tree(); };
}
enum EDamageAttribute; typedef std::pair<const EDamageAttribute, float> Damage;
std::_Rb_tree<EDamageAttribute, Damage, std::_Select1st<Damage>, std::less<EDamageAttribute>, std::allocator<Damage> >::~_Rb_tree() { Never(); }
extern "C" void* __fastcall Row(void* self);
int main()
{
    static const char flags[15] = { 0, 0, 1, 0, 0, 0, 1, 0, 1, 1, 1, 0, 0, 0, 0 }; int i; NewHeap(); memset(g_self, 0x55, sizeof g_self); WANT(Row(g_self) == g_self); WANT(Live() == 1 && g_blocks[0].size == 0x18 && g_pointers == 2);
    WANT(g_self[0] == 0 && g_self[1] == 0 && g_self[2] == 0x55); for (i = 0; i < 15; ++i) WANT(g_self[0x1A + i] == flags[i]); WANT(At<float>(g_self, 0x2C) == 0);
    char* header = At<char*>(g_self, 0x30); WANT(header == g_blocks[0].at && header[0] == 0 && At<long>(header, 4) == 0 && At<char*>(header, 8) == header && At<char*>(header, 0xC) == header && At<long>(g_self, 0x34) == 0);
    for (i = 0x3C; i < 0x50; i += 4) WANT(At<long>(g_self, i) == 0); WANT(At<long>(g_self, 0x50) != 0 && At<long>(g_self, 0x50) == At<long>(g_self, 0x58) && At<long>(g_self, 0x54) == 0 && At<long>(g_self, 0x5C) == 0 && At<long>(g_self, 0x60) == 0x55555555);
    printf(g_bad ? "007a3bc0_TEST FAIL\n" : "007a3bc0_TEST PASS\n");
    return g_bad ? 1 : 0;
}
