// Behaviour test for 0x004EBB1C the destructor of CHeroExperienceDef, linked with the row's object: the combo list (+0xa8), the seven maps from the last to the first, the three plain vectors
// (+0x40, +0x34, +0x28; an empty one is passed over), then the base table and the resource base.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static char g_words[2048];                                              // what the function did, in its order
static void Word(const char* s) { if (strlen(g_words) + strlen(s) < 2040) strcat(g_words, s); }
static void Number(long n) { char b[16]; sprintf(b, "%ld", n); Word(b); }
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s (%s)\n", __LINE__, #c, g_words); return 1; } } while (0)
template <class T> static void Put(void* object, int at, T value) { memcpy((char*)object + at, &value, sizeof value); }
template <class T> static T At(const void* object, int at, T*) { T value; memcpy(&value, (const char*)object + at, sizeof value); return value; }
#define AT(type, object, at) At((object), (at), (type*)0)
extern "C" void UnusedSlot() { printf("FAIL: a slot was called that the function does not use\n"); exit(3); }   // the other entries of the class tables
#pragma comment(linker, "/alternatename:?ResetDebugMemoryInUse@CResource@@UAEXXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetDebugMemoryInUse@CResource@@UBEKXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?OnResourceLoadAborted@CResource@@UAEXXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?CanAbortResourceLoad@CResource@@UBE_NJ@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?OnResourceLoaded@CResource@@UAEXXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?IsResourceLoaded@CResource@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetUnloadableMemory@CResource@@UBEKXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?UnloadResource@CResource@@UAE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?Delete@CIVCountedPointeeBase@@UBEXXZ=_UnusedSlot")
static int g_sink = 0, g_turn = 0;
static void Dirty() { char room[6000]; memset(room, ++g_turn % 3 ? 0xa5 : 0x5a, sizeof room); g_sink += room[g_sink & 7]; }      // the stack below holds a pattern, another one each time, so that a missing start value is seen
static char g_object[0xc0]; static char g_nodes[7][0x20], g_vectors[3][4];
extern "C" void __cdecl free(void* p)                                                                      // records only: nothing is given back
{
    if (!p) return; char* at = (char*)p;
    if (at >= g_nodes[0] && at < g_nodes[7]) { Word("node "); Number((at - g_nodes[0]) / 0x20); } else if (at >= g_vectors[0] && at < g_vectors[3]) { Word("vector "); Number((at - g_vectors[0]) / 4); } else Word("free?");
    Word("; ");
}
extern "C" void __fastcall ClearTree(void* self) { Word("clear +"); Number((char*)self - g_object); Word("; "); }
#pragma comment(linker, "/alternatename:?clear@?$_Rb_tree@JU?$pair@$$CBJVCDefString@@@std@@U?$_Select1st@U?$pair@$$CBJVCDefString@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCDefString@@@std@@@2@@std@@QAEXXZ=@ClearTree@4")
extern "C" void __fastcall ClearCombos(void* self) { Word("clear combos +"); Number((char*)self - g_object); Word("; "); }
#pragma comment(linker, "/alternatename:?clear@?$_Rb_tree@JU?$pair@$$CBJVCComboMultiplierData@@@std@@U?$_Select1st@U?$pair@$$CBJVCComboMultiplierData@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCComboMultiplierData@@@std@@@2@@std@@QAEXXZ=@ClearCombos@4")
extern "C" void __fastcall ClearDamage(void* self) { Word("clear damage +"); Number((char*)self - g_object); Word("; "); }
#pragma comment(linker, "/alternatename:?clear@?$_Rb_tree@W4EDamageAttribute@@U?$pair@$$CBW4EDamageAttribute@@VCHeroStatIncreaseData@@@std@@U?$_Select1st@U?$pair@$$CBW4EDamageAttribute@@VCHeroStatIncreaseData@@@std@@@3@U?$less@W4EDamageAttribute@@@3@V?$allocator@U?$pair@$$CBW4EDamageAttribute@@VCHeroStatIncreaseData@@@std@@@3@@std@@QAEXXZ=@ClearDamage@4")
extern "C" void __fastcall DropList(void* self) { Word("list +"); Number((char*)self - g_object); Word("; "); }
#pragma comment(linker, "/alternatename:??1?$vector@VCAttackHistoryCombo@@V?$allocator@VCAttackHistoryCombo@@@std@@@std@@QAE@XZ=@DropList@4")
extern "C" const void* g_base[];
#pragma comment(linker, "/alternatename:_g_base=??_7CDefPointeeBase@@6B@")
extern "C" void __fastcall DropBase(void* self) { Word(self == g_object && AT(const void*, self, 0) == (const void*)g_base ? "base; " : "base?; "); }
#pragma comment(linker, "/alternatename:??1CResource@@UAE@XZ=@DropBase@4")
extern "C" void __fastcall Destroy(void* self);
#pragma comment(linker, "/alternatename:@Destroy@4=??1CHeroExperienceDef@@UAE@XZ")

int main()
{
    static const int trees[7] = { 0x4c, 0x58, 0x6c, 0x78, 0x84, 0x90, 0x9c }, vectors[3] = { 0x28, 0x34, 0x40 };
    for (int round = 0; round < 2; ++round) {
        memset(g_object, 0x5a, sizeof g_object); g_words[0] = 0;
        for (int i = 0; i < 7; ++i) Put(g_object, trees[i], (void*)g_nodes[i]);
        for (int k = 0; k < 3; ++k) Put(g_object, vectors[k], round ? (void*)0 : (void*)g_vectors[k]);
        Dirty(); Destroy(g_object);
        static const char first[] = "list +168; clear damage +156; node 6; clear +144; node 5; clear +132; node 4; clear +120; node 3; clear +108; node 2; clear combos +88; node 1; clear +76; node 0; ";
        CHECK(strncmp(g_words, first, sizeof first - 1) == 0);
        CHECK(strcmp(strstr(g_words, "node 0; "), round ? "node 0; base; " : "node 0; vector 2; vector 1; vector 0; base; ") == 0);
    }
    puts("004ebb1c_TEST PASS");
    return 0;
}
