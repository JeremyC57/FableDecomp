// Behaviour test for 0x007FBA20 CTCKraken::AddStrikeExplosion: links the row's object. The explosion goes to the end of the list at +0x30; its driver then hears of the kraken and of every living tentacle (+0x44), in this order.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@NewPointer@4")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@EndPointer@4")
#pragma comment(linker, "/alternatename:??_G?$CIntelligentPointer@VCThing@@@@UAEPAXI@Z=_Never")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@Get@4")
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@Set@12")
#pragma comment(linker, "/alternatename:?SetThingAsImmune@CTCDExplosion@@QAEXAAVCThing@@@Z=@Immune@12")
#pragma comment(linker, "/alternatename:@Row@12=?AddStrikeExplosion@CTCKraken@@QAEXPAVCThing@@@Z")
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
struct Pointer { const void* Table; void* Item; }; static int g_pointers;
extern "C" void* __fastcall NewPointer(Pointer* self) { self->Table = 0; self->Item = 0; ++g_pointers; return self; }
extern "C" void __fastcall EndPointer(Pointer* self) { WANT(self->Table != 0); self->Item = 0; --g_pointers; }
struct Node { Node *Next, *Previous; Pointer Thing; };
extern "C" void* __fastcall Get(const Pointer* self) { return self->Item; }
extern "C" void __fastcall Set(Pointer* self, int, void* item) { WANT(self->Table != 0); self->Item = item; }
static char g_driver[4], g_kraken[0x60], g_owner[0x100], g_explosion[0x100], g_things[5][0x100]; static const void* g_immune[8]; static int g_count2;
extern "C" void __fastcall Immune(void* self, int, void* thing) { WANT(self == g_driver && g_count2 < 8); g_immune[g_count2++] = thing; }
extern "C" void __fastcall Row(void* self, int, void* explosion);
int main()
{
    for (int tentacles = 0; tentacles < 6; ++tentacles) for (int mask = 0; mask < 1 << 2 * tentacles; mask += tentacles > 3 ? 7 : 1) for (int before = 0; before < 2; ++before) {       // per tentacle: 0 living, 1 dead, 2 and 3 no thing
        NewHeap(); Node list, limbs, old, limb[5]; int i, n = 1; const void* want[8] = { g_owner }; memset(g_kraken, 0x33, sizeof g_kraken); At<void*>(g_kraken, 4) = g_owner; At<Node*>(g_kraken, 0x30) = &list; At<Node*>(g_kraken, 0x44) = &limbs;
        list.Next = list.Previous = before ? &old : &list; old.Next = old.Previous = &list; limbs.Next = limbs.Previous = &limbs; memset(g_explosion, 0, 0x100); g_explosion[0x28] = 2; At<void*>(g_explosion, 0x5C) = g_driver;
        for (i = 0; i < tentacles; ++i) { int kind = mask >> 2 * i & 3; g_things[i][0x91] = (char)(kind == 1 ? 0xFF : 0xFE); limb[i].Thing.Table = &limb; limb[i].Thing.Item = kind < 2 ? g_things[i] : 0; limb[i].Previous = limbs.Previous; limb[i].Next = &limbs; limbs.Previous->Next = limb + i; limbs.Previous = limb + i; if (!kind) want[n++] = g_things[i]; }
        g_pointers = g_count2 = 0; Row(g_kraken, 0, g_explosion); Node* node = list.Previous;
        WANT(node != &old && node != &list && node->Next == &list && node->Previous == (before ? &old : &list) && node->Previous->Next == node && node->Thing.Item == g_explosion && node->Thing.Table != 0);
        WANT(Live() == 1 && g_blocks[0].size == 16 && g_pointers == 1 && g_count2 == n && memcmp(g_immune, want, n * sizeof want[0]) == 0);
    }
    printf(g_bad ? "007fba20_TEST FAIL\n" : "007fba20_TEST PASS\n");
    return g_bad ? 1 : 0;
}
