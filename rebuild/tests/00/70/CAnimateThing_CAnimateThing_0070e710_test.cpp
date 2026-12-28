// Behaviour test for 0x0070E710: CAnimateThing::CAnimateThing(CThing& parent)
// It links the row's own object. Expected from the code of Fable.exe: the constructor of the current animation, then the queue (+60h) and the delayed animation (+64h) with a header node each, four blend states (+68h to +87h: base class, class table, no data), the plain members, the path (an empty wide string) and at last three elements with an empty list each in the queue. Scale (+88h) and the key frame count (+B8h) are not set.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[4096]; static bool g_on;                             // the C library frees memory of its own before and after the test
#define CHECK(c) do { if (!(c)) { ++g_fails; if (g_fails < 20) printf("line %d: %s\n", __LINE__, #c); } } while (0)
static void Expect(const char* want, int line) { if (strcmp(g_log, want)) { ++g_fails; if (g_fails < 20) printf("line %d: ran      %s\n   expected %s\n", line, g_log, want); } g_log[0] = 0; }
struct Block { char name[8]; int data[0x18]; bool gone; };
static Block g_block[200]; static int g_blocks;
static int* New(const char* name) { Block* b = &g_block[g_blocks++]; strcpy(b->name, name); memset(b->data, 0xAB, sizeof b->data); b->gone = false; return b->data; }
extern "C" void __cdecl free(void* p)
{
    if (!g_on) return;
    for (int i = 0; i < g_blocks; ++i) if (p == g_block[i].data) { CHECK(!g_block[i].gone); g_block[i].gone = true; memset(p, 0xDD, sizeof g_block[i].data); strcat(g_log, g_block[i].name); strcat(g_log, " "); return; }
    CHECK(!"memory that nobody gave");
}
static int g_object[0x40]; static bool g_delete;
void __cdecl operator delete(void* p) { CHECK(g_delete && p == g_object); strcat(g_log, "delete "); }
static int g_made;
static double g_library[0x2000]; static unsigned int g_used;                               // the C library asks for memory of its own before and after the test
extern "C" void* __cdecl malloc(unsigned int size) { if (!g_on) { void* p = g_library + g_used; g_used += (size + 7) / 8 + 1; CHECK(g_used < 0x2000); return p; } char name[8]; sprintf(name, "new%d", g_made++); CHECK(size == 12 || size == 0x5C); return New(name); }
static int g_step;                                                                         // which part is made now
extern "C" void __fastcall Current(void* p) { CHECK(p == g_object && g_step++ == 0 && !g_made); }
#pragma comment(linker, "/alternatename:??0CCompleteAnimation@CAnimateThing@@QAE@XZ=@Current@4")
extern "C" void __fastcall Base(void* p) { CHECK(g_step >= 1 && g_step < 5 && p == g_object + 0x18 + 2 * g_step && g_made == 2); ++g_step; }
#pragma comment(linker, "/alternatename:??0CBaseClass@@QAE@XZ=@Base@4")
extern "C" void __fastcall Path(void* p, void*, const wchar_t* text) { CHECK(p == g_object + 0x2A && g_step++ == 5 && !*text); }
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@PBG@Z=@Path@12")
extern "C" void __cdecl Unused() { CHECK(false); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??0CAnimSet@@QAE@ABV0@@Z=_Unused")
extern "C" void* __fastcall Function(void* object, void*, void* parent);
#pragma comment(linker, "/alternatename:@Function@12=??0CAnimateThing@@QAE@AAVCThing@@@Z")
int main()
{
    g_on = true;
    for (int old = 0; old < 2; ++old) {
        g_blocks = 0; g_made = 0; g_step = 0; memset(g_object, old ? 0x5A : 0xA5, sizeof g_object); int was = g_object[0x30], parent; CHECK(Function(g_object, 0, &parent) == g_object); g_log[0] = 0;
        CHECK(g_step == 6 && g_object[0x22] == was && g_object[0x2E] == was && g_object[0x2F] == was);
        int i; for (i = 0; i < 4; ++i) CHECK(g_object[0x1A + 2 * i] == g_object[0x1A] && g_object[0x1A] != was && g_object[0x1B + 2 * i] == 0);
        CHECK(*(float*)(g_object + 0x23) == 1.0f && g_object[0x24] == 2 && *((unsigned char*)g_object + 0x94) == ((was & 0xFF) | 1) && g_object[0x26] == 1 && g_object[0x27] == 0 && g_object[0x28] == (int)&parent);
        CHECK(*((unsigned char*)g_object + 0xA4) == 0 && g_object[0x2B] == 0 && g_object[0x2C] == 0 && g_object[0x2D] == 0);
        int* own = (int*)g_object[0x19]; CHECK(own[0] == (int)own && own[1] == (int)own); int* queue = (int*)g_object[0x18]; int* last = queue; int n = 0;
        for (int* p = (int*)queue[0]; p != queue && n < 9; last = p, p = (int*)p[0], ++n) { int* inner = (int*)p[2]; CHECK(p[1] == (int)last && inner != own && inner[0] == (int)inner && inner[1] == (int)inner); } CHECK(n == 3 && queue[1] == (int)last);
        int live = 0; for (i = 0; i < g_blocks; ++i) live += !g_block[i].gone; CHECK(live == 2 + 6 && g_made == 2 + 9);
    }
    g_on = false;
    printf(g_fails ? "0070e710_TEST FAIL\n" : "0070e710_TEST PASS\n");
    return g_fails ? 1 : 0;
}
