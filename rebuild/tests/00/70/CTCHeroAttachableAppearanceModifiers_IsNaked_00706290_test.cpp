// Links the row's object: CTCHeroAttachableAppearanceModifiers::IsNaked. False as soon as the definition of one entry of the list (CModifierEntry, 8 bytes) has an
// appearance modifier definition with something in its vector (+0x34, elements of 24 bytes); the references of all definitions are given back. GetDefinitionManager,
// the definition lookups and the string functions are bound here.
#include <cstdio>
#include <cstring>
#include <cstdlib>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
template <class T> static T& At(void* base, int offset) { return *(T*)((char*)base + offset); }
struct Def { void** Table; long References; long Fill[5]; void* Manager; long Rest[16]; };       // a definition: table, count, +0x1C the definition manager
static long g_deletes = 0; static const void* g_deletedDef = 0;
static int __fastcall WrongSlot(void*, int) { CHECK(!"slot"); return 0; }
static void __fastcall DeleteDef(Def* self, int) { CHECK(self->References == 0); ++g_deletes; g_deletedDef = self; }
static int g_strings = 0, g_stringsGone = 0; static const char* g_text;
extern "C" const char** __fastcall StringMake(const char** self, int, const char* text, long size) { CHECK(size == -1); ++g_strings; g_text = text; *self = text; return self; }
extern "C" void __fastcall StringGone(const char** self, int) { ++g_stringsGone; *self = 0; }
extern "C" bool __fastcall Row(void* self, int);                        // the row's function
#pragma comment(linker, "/alternatename:@Row@8=?IsNaked@CTCHeroAttachableAppearanceModifiers@@QBE_NXZ")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@StringMake@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringGone@8")
#pragma comment(linker, "/alternatename:?GetDefinitionManager@CTCBase@@IBEABVCGameDefinitionManager@@XZ=@ManagerOf@8")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@J@Z=@ThingDef@16")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=@ModifierDef@16")
static Def g_things[4], g_modifiers[4]; static long g_index[4] = { 100, 101, 102, 103 }; static char g_manager, g_self[0x40]; static bool g_has[4], g_thingThere[4]; static int g_asked;
static long* __fastcall FindSub(Def* self, int, const char** name) { int i = self - g_things; CHECK(i >= 0 && i < 4 && std::strcmp(*name, "CAppearanceModifierDef") == 0); return g_has[i] ? g_index + i : 0; }
extern "C" void* __fastcall ManagerOf(void* self, int) { CHECK(self == g_self); return &g_manager; }
extern "C" Def** __fastcall ThingDef(void* self, int, Def** result, long index) { int i = index - 20; CHECK(self == &g_manager && i >= 0 && i < 4); ++g_asked; *result = g_thingThere[i] ? g_things + i : 0; if (*result) ++g_things[i].References; return result; }
extern "C" Def** __fastcall ModifierDef(void* self, int, Def** result, long index) { int i = index - 100; CHECK(self == g_things[i].Manager && i >= 0 && i < 4); ++g_modifiers[i].References; *result = g_modifiers + i; return result; }
int main()
{
    void* table[24]; int code, i, n; for (i = 0; i < 24; ++i) table[i] = (void*)WrongSlot; table[1] = (void*)DeleteDef; table[0x38 / 4] = (void*)FindSub;
    for (n = 0; n <= 3; ++n) for (code = 0; code < (n == 0 ? 1 : n == 1 ? 6 : n == 2 ? 36 : 216); ++code) for (i = 0; i < 2; ++i) {
        // the state of an entry: 0 index 0, 1 no definition, 2 no modifier definition, 3 an empty vector, 4 one element, 5 five elements
        struct { long Index; long Other; } entries[3]; int k, rest = code, asked = 0; bool bare = true; static unsigned char list[0x30]; long expect = 0;
        std::memset(g_things, 0, sizeof(g_things)); std::memset(g_modifiers, 0, sizeof(g_modifiers));
        for (k = 0; k < n; ++k) {
            int state = rest % 6; rest /= 6; entries[k].Index = state ? 20 + k : 0; entries[k].Other = 20 + (k + 1) % 4; g_thingThere[k] = state >= 2; g_has[k] = state >= 3;
            g_things[k].Table = g_modifiers[k].Table = table; g_things[k].References = g_modifiers[k].References = i; g_things[k].Manager = g_things + k; At<char*>(g_modifiers + k, 0x34) = (char*)0x1000; At<char*>(g_modifiers + k, 0x38) = (char*)0x1000 + (state < 4 ? 0 : state == 4 ? 24 : 120);
            if (bare) { asked += state != 0; expect += (state >= 2) + (state >= 3); if (state >= 4) bare = false; }
        }
        std::memset(g_self, 0x5A, sizeof(g_self)); std::memset(list, 0x5A, sizeof(list)); At<void*>(g_self, 0x30) = list; At<void*>(list, 0x18) = entries; At<void*>(list, 0x1C) = entries + n; g_asked = 0; g_deletes = 0; g_strings = g_stringsGone = 0;
        CHECK(Row(g_self, 0) == bare); CHECK(g_asked == asked && g_strings == g_stringsGone && g_deletes == (i ? 0 : expect));
        for (k = 0; k < n; ++k) CHECK(g_things[k].References == i && g_modifiers[k].References == i);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00706290_TEST PASS\n");
    return 0;
}
