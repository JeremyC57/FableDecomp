// Links the row's object: CTCWife::CheckAppearanceChanges. Clothing, hair and tattoos never seen before (the set at +0x98) are noticed: the frame goes to
// FrameNoticedChangeInAppearance (+0xA4) of the suit part, of 8 / 7 / 6 by the area flags of the hair, or of 9 for a tattoo that no clothing covers; 13 .. 15 are
// the three states (+0xE9 .. +0xEB), 10 / 11 fatter and thinner. The engine is bound here; the test compares with a plain model.
#include <cstdio>
#include <cstring>
#include <cstdlib>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
// malloc and free of this program: every block is written down, a wrong free is counted
struct Block { char* at; size_t size; bool live; };
static Block g_blocks[4096]; static int g_count = 0, g_wrong = 0; static double g_room[65536]; static size_t g_used = 0;
extern "C" void* __cdecl malloc(size_t size)
{
    char* at = (char*)g_room + g_used; g_used += (size + 31) & ~15u; std::memset(at, 0xCD, size);
    Block b = { at, size, true }; g_blocks[g_count++] = b; return at;
}
extern "C" void __cdecl free(void* p)
{
    int i; for (i = 0; i < g_count; ++i) if (g_blocks[i].at == p && g_blocks[i].live) { g_blocks[i].live = false; return; }
    ++g_wrong;
}
static int Live() { int i, n = 0; for (i = 0; i < g_count; ++i) n += g_blocks[i].live; return n; }
static bool IsBlock(const void* p, size_t size) { int i; for (i = 0; i < g_count; ++i) if (g_blocks[i].at == p && g_blocks[i].live) return g_blocks[i].size == size; return false; }
template <class T> static T& At(void* base, int offset) { return *(T*)((char*)base + offset); }
struct Def { void** Table; long References; long Fill[5]; void* Manager; long Rest[16]; };       // a definition: table, count, +0x1C the definition manager
static long g_deletes = 0; static const void* g_deletedDef = 0;
static int __fastcall WrongSlot(void*, int) { CHECK(!"slot"); return 0; }
static void __fastcall DeleteDef(Def* self, int) { CHECK(self->References == 0); ++g_deletes; g_deletedDef = self; }
static int g_strings = 0, g_stringsGone = 0; static const char* g_text;
extern "C" const char** __fastcall StringMake(const char** self, int, const char* text, long size) { CHECK(size == -1); ++g_strings; g_text = text; *self = text; return self; }
extern "C" void __fastcall StringGone(const char** self, int) { ++g_stringsGone; *self = 0; }
static long g_ifaces[8][2]; static int g_ifaceCount;
static void Interface(unsigned char* thing, long (*map)[2], int n, const long* types, void* const* components)      // the interface map (+0x44) of a thing and its bits (+0x20)
{
    int i; std::memset(thing + 0x20, 0, 0x24); At<void*>(thing, 0x44) = map; At<void*>(thing, 0x48) = map + n;
    for (i = 0; i < n; ++i) { map[i][0] = types[i]; map[i][1] = (long)components[i]; thing[0x20 + types[i] / 8] |= 1 << (types[i] % 8); }
}
struct Node { long Colour; Node *Up, *Left, *Right; long Key; };
struct Link { Link *Next, *Previous; long Value; };
struct Refs { Def **First, **Last, **End; };
extern "C" void __fastcall Row(void* self, int, void* hero);                        // the row's function
#pragma comment(linker, "/alternatename:@Row@12=?CheckAppearanceChanges@CTCWife@@AAEXAAVCThingPlayerCreature@@@Z")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@StringMake@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringGone@8")
#pragma comment(linker, "/alternatename:?GetString@CDefStringTable@@QBE?AVCCharString@@J@Z=@StringOf@16")
#pragma comment(linker, "/alternatename:?GDefStringTable@@3VCDefStringTable@@A=_StringTable")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=@SubDef@16")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@J@Z=@ItemDef@16")
#pragma comment(linker, "/alternatename:?GetDefinitionManager@CTCBase@@IBEABVCGameDefinitionManager@@XZ=@ManagerOf@8")
#pragma comment(linker, "/alternatename:?_Rebalance@?$_Rb_global@_N@std@@SAXPAU_Rb_tree_node_base@2@AAPAU32@@Z=@Rebalance@8")
#pragma comment(linker, "/alternatename:?GetDefGlobalIndexFromName@CDefinitionManager@@QBEJABVCCharString@@@Z=@IndexOf@12")
#pragma comment(linker, "/alternatename:?GetWorld@CTCBase@@IBEAAVCWorld@@XZ=@WorldOf@8")
#pragma comment(linker, "/alternatename:?GetTattooThings@CTCHeroMorph@@QBEXAAV?$vector@V?$CDefPointer@$$CBVCThingBaseDef@@@@V?$allocator@V?$CDefPointer@$$CBVCThingBaseDef@@@@@std@@@std@@@Z=@TattoosOf@12")
#pragma comment(linker, "/alternatename:?GetFrame@CWorld@@SIJXZ=@Frame@0")
#pragma comment(linker, "/alternatename:?GetAppearanceModifierList@CTCHeroAttachableAppearanceModifiers@@QBEXAAV?$list@JV?$allocator@J@std@@@std@@W4EHeroAttachableAppearanceModifierType@@@Z=@ListOf@16")
enum { WEAR = 10, TATTOOS = 6 };                                      // global indices: wearables 1 .. 10, tattoos 21 .. 26
static Def g_items[WEAR], g_modifiers[WEAR], g_tattoos[TATTOOS], g_marks[TATTOOS]; static bool g_there[WEAR], g_isWear[WEAR]; static long g_index[WEAR + TATTOOS]; static unsigned char g_self[0x100], g_hero[0x100], g_stats[0x40]; static char g_manager, g_modifierList, g_morph;
static long g_frame, g_lists[3][8]; static int g_counts[3]; static bool g_named[TATTOOS]; static void* g_world[6]; extern "C" { long StringTable[4]; }
extern "C" long __fastcall Frame() { return g_frame++; }
static long* __fastcall FindSub(Def* self, int, const char** name)
{
    int i = self - g_items, k = self - g_tattoos; if (std::strcmp(*name, "CTattooDef") == 0) { CHECK(k >= 0 && k < TATTOOS); return g_index + WEAR + k; }
    CHECK(i >= 0 && i < WEAR && std::strcmp(*name, "CAppearanceModifierDef") == 0); return g_isWear[i] ? g_index + i : 0;
}
static long* __fastcall NameOf(Def* self, int, long* result) { *result = 900 + (self - g_tattoos); return result; }
extern "C" long* __fastcall StringOf(void* self, int, long* result, long name) { CHECK(self == StringTable && name >= 900 && name < 900 + TATTOOS); ++g_strings; *result = name + 1000; return result; }
extern "C" long __fastcall IndexOf(void* self, int, const long* name) { int i = *name - 1900; CHECK(self == &g_manager && i >= 0 && i < TATTOOS && g_strings == g_stringsGone + 1); return g_named[i] ? 21 + i : 0; }
extern "C" void* __fastcall WorldOf(void* self, int) { CHECK(self == g_self); return g_world; }
extern "C" void* __fastcall ManagerOf(void* self, int) { CHECK(self == g_self); return &g_manager; }
extern "C" Def** __fastcall ItemDef(void* self, int, Def** result, long index) { CHECK(self == &g_manager && index >= 1 && index <= WEAR); *result = g_there[index - 1] ? g_items + index - 1 : 0; if (*result) ++(*result)->References; return result; }
extern "C" Def** __fastcall SubDef(void* self, int, Def** result, long index) { index -= 100; CHECK(self == (index < WEAR ? g_items + index : g_tattoos + index - WEAR)); *result = index < WEAR ? g_modifiers + index : g_marks + index - WEAR; ++(*result)->References; return result; }
extern "C" void __fastcall ListOf(void* self, int, Link** list, long type)
{
    int i, t = type == 2 ? 0 : 1; Link* h = *list; CHECK(self == &g_modifierList && (type == 2 || type == 0)); CHECK(IsBlock(h, 12) && h->Next == h && h->Previous == h);
    for (i = 0; i < g_counts[t]; ++i) { Link* l = (Link*)malloc(12); l->Value = g_lists[t][i]; l->Next = h; l->Previous = h->Previous; h->Previous->Next = l; h->Previous = l; }
}
extern "C" void __fastcall TattoosOf(void* self, int, Refs* refs)
{
    int i, n = g_counts[2]; CHECK(self == &g_morph && refs->First == 0 && refs->Last == 0 && refs->End == 0); if (n == 0) return;
    refs->First = (Def**)malloc(n * 4); refs->Last = refs->End = refs->First + n; for (i = 0; i < n; ++i) { refs->First[i] = g_tattoos + g_lists[2][i]; ++refs->First[i]->References; }
}
extern "C" void __fastcall Rebalance(Node* node, Node** root) { node->Colour = node == *root; }      // the root black, the others red: a search tree that is not balanced
static Node g_header; static bool g_seen[32];
static int Read(Node* n, Node* up, long low, long high) { if (!n) return 0; CHECK(n->Up == up && n->Key > low && n->Key < high && g_seen[n->Key]); return 1 + Read(n->Left, n, low, n->Key) + Read(n->Right, n, n->Key, high); }
static void Free(Node* n) { if (n) { Free(n->Left); Free(n->Right); free(n); } }
static void Seed(int count)                                           // things seen before, put in as a chain to the right
{
    int i, last = 0; Node* at = &g_header; g_header.Colour = 0; g_header.Up = 0; g_header.Left = g_header.Right = &g_header;
    for (i = 1; i < 32 && count > 0; ++i) if (g_seen[i]) { Node* n = (Node*)malloc(20); n->Key = i; n->Left = n->Right = 0; n->Up = at; n->Colour = at == &g_header; if (at == &g_header) g_header.Up = g_header.Left = n; else at->Right = n; g_header.Right = at = n; ++last; }
}
static unsigned long g_dice = 777; static int Dice(int n) { g_dice = g_dice * 1664525 + 1013904223; return (int)((g_dice >> 8) % n); }
int main()
{
    static const long areas[10] = { 0, 1, 2, 4, 8, 0x10, 0x80, 0x100, 0x190, 0x18 }, types[3] = { 3, 4, 0x5E }; static const float fat[7] = { 10, 11, 11.5f, 11.75f, 8.75f, 8.5f, 7 };
    void *table[24], *parts[3]; int c, i, k, room = Live(), noticed = 0; size_t used = g_used; static long marriage[0x20], map[3][2]; for (i = 0; i < 24; ++i) table[i] = (void*)WrongSlot; table[1] = (void*)DeleteDef; table[0x38 / 4] = (void*)FindSub; table[0x28 / 4] = (void*)NameOf;
    for (i = 0; i < WEAR + TATTOOS; ++i) g_index[i] = 100 + i; for (i = 0; i < 6; ++i) g_world[i] = 0; g_world[4] = &g_manager; g_modifierList = 1; At<float>(marriage, 0x44) = 1.5f; At<float>(marriage, 0x40) = At<float>(marriage, 0x48) = 100;
    for (c = 0; c < 6000; ++c) {
        long frames[17], frame, covered = 0, before; bool state[3], hair = true, has[3]; float last = 10, now = fat[Dice(7)]; int seen = 0, kept;
        std::memset(g_self, 0x5A, sizeof(g_self)); for (i = 1; i < 32; ++i) { g_seen[i] = (i <= WEAR || (i > 20 && i <= 20 + TATTOOS)) && Dice(4) == 0; seen += g_seen[i]; } kept = g_count; Seed(seen);
        At<void*>(g_self, 0x98) = &g_header; At<long>(g_self, 0x9C) = seen; At<void*>(g_self, 0xC) = marriage; for (i = 0; i < 16; ++i) At<long>(g_self, 0xA4 + 4 * i) = frames[i] = -1 - i; for (i = 0; i < 3; ++i) g_self[0xE9 + i] = state[i] = Dice(2) != 0; At<float>(g_self, 0xE4) = last;
        for (i = 0; i < 3; ++i) { has[i] = Dice(5) != 0; g_counts[i] = Dice(4); for (k = 0; k < g_counts[i]; ++k) g_lists[i][k] = i == 2 ? Dice(TATTOOS) : Dice(WEAR + 1); }
        parts[0] = &g_morph; parts[1] = g_stats; parts[2] = &g_modifierList; Interface(g_hero, map, 3, types, parts); for (i = 0; i < 3; ++i) if (!has[i]) g_hero[0x20 + types[i] / 8] &= ~(1 << types[i] % 8); std::memset(g_stats, 0x5A, sizeof(g_stats)); At<float>(g_stats, 0x38) = now;
        for (i = 0; i < WEAR; ++i) {
            std::memset(g_items + i, 0, sizeof(Def)); std::memset(g_modifiers + i, 0, sizeof(Def)); g_items[i].Table = g_modifiers[i].Table = table; g_items[i].References = g_modifiers[i].References = 1; g_items[i].Manager = g_items + i; g_there[i] = Dice(6) != 0; g_isWear[i] = Dice(6) != 0;
            At<long>(g_modifiers + i, 0x40) = areas[Dice(10)]; At<long>(g_modifiers + i, 0x4C) = Dice(6);
        }
        for (i = 0; i < TATTOOS; ++i) { std::memset(g_tattoos + i, 0, sizeof(Def)); std::memset(g_marks + i, 0, sizeof(Def)); g_tattoos[i].Table = g_marks[i].Table = table; g_tattoos[i].References = g_marks[i].References = 1; g_tattoos[i].Manager = g_tattoos + i; At<long>(g_marks + i, 0x40) = 1 << Dice(5); g_named[i] = Dice(4) != 0; }
        before = Live(); g_frame = 1000; g_deletes = 0; g_strings = g_stringsGone = 0;
        Row(g_self, 0, g_hero);
        // the model
        frame = 1000;
        if (has[2]) {
            for (k = 0; k < 2; ++k) for (i = 0; i < g_counts[k]; ++i) {
                long w = g_lists[k][i], flags; if (w == 0 || !g_there[w - 1] || !g_isWear[w - 1]) continue; flags = At<long>(g_modifiers + w - 1, 0x40);
                if (k == 0) covered |= flags; else if (flags & 0x10) hair = false;
                if (!g_seen[w] && (k == 0 ? flags != 0 : (flags & ~covered) != 0)) { frames[k == 0 ? At<long>(g_modifiers + w - 1, 0x4C) : flags & 0x100 ? 8 : flags & 0x80 ? 7 : 6] = frame++; g_seen[w] = true; ++seen; ++noticed; }
            }
            if (state[1] != ((covered & 0xE) == 0)) { state[1] = !state[1]; frames[14] = state[1] ? frame++ : 0; }
            if (state[2] != ((covered & 8) == 0)) { state[2] = !state[2]; frames[15] = state[2] ? frame++ : 0; }
            if (state[1]) frames[15] = 0;
        }
        if (state[0] != hair) { state[0] = hair; frames[13] = hair ? frame++ : 0; }
        if (has[0]) for (i = 0; i < g_counts[2]; ++i) { long t = g_lists[2][i]; if ((At<long>(g_marks + t, 0x40) & covered) == 0 && g_named[t] && !g_seen[21 + t]) { frames[9] = frame++; g_seen[21 + t] = true; ++seen; ++noticed; } }
        if (has[1]) { float change = now - last; if (change > 1.5f || change < -1.5f) { last = now; frames[change > 0 ? 10 : 11] = frame++; frames[change > 0 ? 11 : 10] = 0; } }
        CHECK(std::memcmp(frames, g_self + 0xA4, 64) == 0 && g_frame == frame); CHECK(At<float>(g_self, 0xE4) == last && (g_self[0xE9] != 0) == state[0] && (g_self[0xEA] != 0) == state[1] && (g_self[0xEB] != 0) == state[2]);
        CHECK(At<void*>(g_self, 0x98) == &g_header && At<long>(g_self, 0x9C) == seen && Read(g_header.Up, &g_header, 0, 32) == seen); for (i = 0; i < 0x100; ++i) if (i < 0x98 || i >= 0xEC || i == 0xE8) CHECK((i >= 0xC && i < 0x10) || g_self[i] == 0x5A);
        for (i = 0; i < WEAR; ++i) CHECK(g_items[i].References == 1 && g_modifiers[i].References == 1); for (i = 0; i < TATTOOS; ++i) CHECK(g_tattoos[i].References == 1 && g_marks[i].References == 1);
        Free(g_header.Up); CHECK(Live() == room && g_wrong == 0 && g_deletes == 0 && g_strings == g_stringsGone);
        g_count = kept; g_used = used; if (g_bad > 20) break;
    }
    CHECK(noticed > 3000);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("006d1250_TEST PASS\n");
    return 0;
}
