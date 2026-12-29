// Behaviour test for 0x005B43A2: CTCInventoryClothing::AddClothingToThing(long item, CThing* thing)
// It links the row's own object. Expected from the code of Fable.exe: a suit: worn pieces that can be removed go, the part of each other one is kept, and of the parts of the suit that are in the inventory those are put on whose place is not kept; one piece: every worn piece of the same part goes from the list (one that cannot be removed ends it all), then all are removed, the item is put on and the others again; for the own thing and an item that cannot be removed the menu entries of the same part go too.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[512];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static char g_object[0x400]; static bool g_on;                                             // the C library frees memory of its own before and after the test
static void Say(const char* what, void* p) { char b[32]; sprintf(b, "%s@%x ", what, (int)((char*)p - g_object)); strcat(g_log, b); }     // what happened, and the place in the object
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
#include <stdlib.h>
struct List { long* Header; };                                                               // node: next, previous, value
static long* Next(long* node) { return (long*)node[0]; }
static int g_nodes; static void Link(long* header, long value) { long* n = (long*)malloc(12); ++g_nodes; n[2] = value; n[0] = (long)header; n[1] = header[1]; ((long*)header[1])[0] = (long)n; header[1] = (long)n; }
struct Def { void** Table; long References; char Rest[0x50]; };                                // a definition: table, count, then the members
static void Log(const char* what, long value) { char b[32]; sprintf(b, "%s%ld ", what, value); strcat(g_log, b); }
static Def g_base, g_suit; static Def g_modifier[8]; static int g_worn[8], g_wornCount, g_asked, g_item, g_isSuit; static long g_counts[16];
static char g_clothing[0x200], g_thing[0x80], g_modifiers[4]; static long g_pair[2]; static bool g_present;
extern "C" bool __fastcall Test(void* bits, void*, unsigned int n) { CHECK(bits == g_thing + 0x20 && n == 0x5E); return g_present; }
extern "C" void* __fastcall Manager(void* p) { CHECK(p == g_clothing); return p; }
static long* g_header;                                                                       // the ring of the list that the function made
extern "C" void __fastcall GetList(void* p, void*, List* out, long type) { CHECK(p == g_modifiers && type == 2); g_header = out->Header; for (int i = 0; i < g_wornCount; ++i) Link(out->Header, g_worn[i]); }
extern "C" void __fastcall RemoveOne(void* p, void*, long def) { CHECK(p == g_modifiers); Log("-", def); }
extern "C" void __fastcall RemoveAll(void* p, void*, long type) { CHECK(p == g_modifiers); Log("all", type); }
extern "C" void __fastcall AddOne(void* p, void*, long def) { CHECK(p == g_modifiers); Log("+", def); }
extern "C" long __fastcall Number(void* p, void*, long item) { CHECK(p == g_clothing); return g_counts[item]; }
extern "C" long* __fastcall EraseNode(List* list, void*, long** result, long* node) { CHECK(list->Header == g_header); ((long*)node[1])[0] = node[0]; ((long*)node[0])[1] = node[1]; *result = Next(node); free(node); --g_nodes; return (long*)result; }
extern "C" void __fastcall DestroyList(List* list) { long* n = Next(list->Header); while (n != list->Header) { long* next = Next(n); free(n); --g_nodes; n = next; } free(list->Header); }
extern "C" void __fastcall PushBack(int** vector, void*, const int* value) { static int room[16]; if (!vector[0]) { CHECK(!vector[1] && !vector[2]); vector[0] = vector[1] = (int*)malloc(64); vector[2] = vector[0] + 16; } CHECK(vector[1] < vector[2]); *vector[1]++ = *value; }
// /alternatename does not take this name, so the test defines the function itself, as the template of that name
enum EClothingSuitPart { }; namespace std { template<class I, class T> I __fastcall find(I first, I last, const T& value) { while (first != last && *first != value) ++first; return first; } }
template EClothingSuitPart* __fastcall std::find(EClothingSuitPart*, EClothingSuitPart*, const EClothingSuitPart&);
struct Part { long Color; Part* Parent; Part* Left; Part* Right; long First, Second; }; static Part g_parts[8]; static int g_partCount;
// the definition manager: a thing has its own number, its suit number 100, its modifier 200 and more; the object asks for the item first, then for each thing that is worn
static int g_turn, g_destroyed[3];
static void __fastcall WrongSlot(void*) { CHECK(false); }
static void __fastcall Destroy(Def* d) { CHECK(d->References == 0); ++g_destroyed[d == &g_base ? 0 : d == &g_suit ? 1 : 2]; }
static void* g_table[15] = { (void*)WrongSlot, (void*)Destroy, (void*)WrongSlot };
extern "C" Def** __fastcall Look(void* manager, void*, Def** out, long index)
{
    CHECK(manager == g_clothing && index > 0); Def* d;
    if (index == 100) d = &g_suit; else if (index >= 200) d = &g_modifier[index - 200]; else { ++g_turn; CHECK(index == (g_turn == 1 ? g_item : g_worn[g_turn - 2])); d = &g_base; }
    ++d->References; *out = d; return out;
}
static bool g_plain;                                                                           // the item has no modifier of its own: it counts as part 0
static long* __fastcall FindInfo(Def* d, void*, const char** name)                             // slot 14: the number of the part of a definition
{
    static long info[2]; CHECK(d == &g_base); if (!strcmp(*name, "CHeroSuitDef")) { if (!g_isSuit) return 0; info[0] = 100; } else { CHECK(!strcmp(*name, "CAppearanceModifierDef")); if (g_plain && g_turn == 1) return 0; info[0] = 200 + (g_turn == 1 ? g_item : g_worn[g_turn - 2]); } return info;
}
extern "C" void __fastcall DropText(const char** p) { CHECK(!strcmp(*p, "CHeroSuitDef") || !strcmp(*p, "CAppearanceModifierDef")); }
#pragma comment(linker, "/alternatename:?test@?$bitset@$0BBC@@std@@QBE_NI@Z=@Test@12")
#pragma comment(linker, "/alternatename:?GetDefinitionManager@CTCBase@@IBEABVCGameDefinitionManager@@XZ=@Manager@4")
#pragma comment(linker, "/alternatename:?GetAppearanceModifierList@CTCHeroAttachableAppearanceModifiers@@QBEXAAV?$list@JV?$allocator@J@std@@@std@@W4EHeroAttachableAppearanceModifierType@@@Z=@GetList@16")
#pragma comment(linker, "/alternatename:?RemoveAppearanceModifier@CTCHeroAttachableAppearanceModifiers@@QAEXJ@Z=@RemoveOne@12")
#pragma comment(linker, "/alternatename:?RemoveAllAppearanceModifiers@CTCHeroAttachableAppearanceModifiers@@QAEXJ@Z=@RemoveAll@12")
#pragma comment(linker, "/alternatename:?AddAppearanceModifierWithReplace@CTCHeroAttachableAppearanceModifiers@@QAEXJ@Z=@AddOne@12")
#pragma comment(linker, "/alternatename:?GetNumberOfItemsOfTypeInInventory@CTCInventoryBase@NInventory@@QBEJJ@Z=@Number@12")
#pragma comment(linker, "/alternatename:?erase@?$list@JV?$allocator@J@std@@@std@@QAE?AU?$_List_iterator@JU?$_Nonconst_traits@J@std@@@2@U32@@Z=@EraseNode@16")
#pragma comment(linker, "/alternatename:??1?$_List_base@JV?$allocator@J@std@@@std@@QAE@XZ=@DestroyList@4")
#pragma comment(linker, "/alternatename:?push_back@?$vector@W4EClothingSuitPart@@V?$allocator@W4EClothingSuitPart@@@std@@@std@@QAEXABW4EClothingSuitPart@@@Z=@PushBack@12")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@J@Z=@Look@16")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=@Look@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@DropText@4")
// the menu entries (+134): part and component; a component has FindChild in slot 3, SetDeletion and MakeUnavailableDynamically in the slots below
struct Entry { long Part; void*** Component; }; static Entry g_entry[4]; static void** g_component[4]; static void** g_arrow; static int g_arrows, g_lists; static void* g_menuTable[94];
static void Log2(const char* what, void* p) { Log(what, (long)((void***)p - g_component)); }
extern "C" Entry* __fastcall EraseEntry(Entry** vector, void*, Entry* p) { CHECK(vector == (Entry**)(g_clothing + 0x134) && p >= vector[0] && p < vector[1]); Log("e", (long)(p - vector[0])); for (Entry* q = p; q + 1 < vector[1]; ++q) *q = q[1]; --vector[1]; return p; }
extern "C" void* __fastcall MakeDeletion(long* p) { p[0] = 0; p[1] = 0x77; ++g_lists; return p; }
extern "C" void* __fastcall CopyDeletion(long* p, void*, const long* from) { CHECK(from[1] == 0x77); p[0] = from[0]; p[1] = 0x78; ++g_lists; return p; }
extern "C" void __fastcall DestroyParents(long* list) { CHECK(*list == 0x77 || *list == 0x78); --g_lists; }
extern "C" void* __fastcall MakeText(const char** p, void*, const char* text, long length) { CHECK(length == -1); *p = text; return p; }
static void* __fastcall FindChild(void* p, void*, const char* name) { CHECK(!strcmp(name, "PC_MENU_ENTRY_ARROW")); Log2("find", p); return (g_arrows >> ((void***)p - g_component)) & 1 ? &g_arrow : 0; }
static void __fastcall SetDeletion(void* p, void*, long method, long parents) { CHECK(p == &g_arrow && method == 1 && parents == 0x78); --g_lists; strcat(g_log, "delete "); }
static void __fastcall MakeUnavailable(void* p) { Log2("unavailable", p); }
#pragma comment(linker, "/alternatename:?erase@CClothingEntryVector@@QAEPAUSClothingEntry@@PAU2@@Z=@EraseEntry@12")
#pragma comment(linker, "/alternatename:??0CDeletion@NUISystem@@QAE@XZ=@MakeDeletion@4")
#pragma comment(linker, "/alternatename:??0CDeletion@NUISystem@@QAE@ABV01@@Z=@CopyDeletion@12")
#pragma comment(linker, "/alternatename:??1?$_List_base@PAVCComponent@NUISystem@@V?$allocator@PAVCComponent@NUISystem@@@std@@@std@@QAE@XZ=@DestroyParents@4")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeText@16")
extern "C" void __fastcall Function(void* clothing, void*, long item, void* thing);
#pragma comment(linker, "/alternatename:@Function@16=?AddClothingToThing@CTCInventoryClothing@@QAEXJPAVCThing@@@Z")
static char FillStack() { char room[1024]; memset(room, 0x5A, sizeof room); return room[512]; }        // the function starts on a stack full of 0x5A: a start value that is lost shows
int main()
{
    g_on = true;
    int i; for (i = 3; i < 15; ++i) g_table[i] = (void*)WrongSlot; g_table[14] = (void*)FindInfo; At<void*>(&g_base, 0x1C) = g_clothing; g_base.Table = g_suit.Table = g_table; for (i = 0; i < 8; ++i) g_modifier[i].Table = g_table;
    g_pair[0] = 0x5E; g_pair[1] = (long)g_modifiers; At<void*>(g_thing, 0x44) = g_pair; At<void*>(g_thing, 0x48) = g_pair + 2; At<void*>(g_thing, 0x4C) = g_pair + 2; At<bool>(g_thing, 0x50) = true;
    // the five worn things and the item: definition i has part i / 2; bit i of `fixed` says that it cannot be removed; the suit has parts 0 to 3 with the items 10 to 13
    // `held`: with 0 the pointers of the function are the only ones, so the last of them gives the definition back (slot 1)
    for (int plain = 0; plain < 2; ++plain) for (int held = 0; held < 101; held += 100) for (int suit = 0; suit < 2; ++suit) for (g_wornCount = 0; g_wornCount < 6; ++g_wornCount) for (int fixed = 0; fixed < 64; ++fixed) for (g_item = 5; g_item < 8; ++g_item) for (int stock = 0; stock < 16; stock += 5) {
        g_isSuit = suit; g_plain = plain != 0; const int part = plain ? 0 : g_item / 2; for (i = 0; i < 8; ++i) { At<bool>(&g_modifier[i], 0x44) = !((fixed >> i) & 1); At<long>(&g_modifier[i], 0x4C) = i / 2; } for (i = 0; i < g_wornCount; ++i) g_worn[i] = (i * 3 + 1) % 6;
        g_partCount = 4; for (i = 0; i < 4; ++i) { g_parts[i].First = i; g_parts[i].Second = 10 + i; g_counts[10 + i] = (stock >> i) & 1; } for (i = 0; i < 4; ++i) { g_parts[i].Parent = i ? &g_parts[i - 1] : &g_parts[4]; g_parts[i].Left = 0; g_parts[i].Right = i < 3 ? &g_parts[i + 1] : 0; } g_parts[4].Left = g_parts[4].Parent = g_parts; g_parts[4].Right = &g_parts[3]; At<void*>(&g_suit, 0x28) = &g_parts[4];
        g_base.References = g_suit.References = held; for (i = 0; i < 8; ++i) g_modifier[i].References = held; g_destroyed[0] = g_destroyed[1] = g_destroyed[2] = 0; int stopped_at = g_wornCount;
        g_present = true; g_turn = 0; FillStack(); Function(g_clothing, 0, g_item, g_thing); char want[512]; want[0] = 0; char b[32];
        if (suit) {
            int kept = 0; for (i = 0; i < g_wornCount; ++i) if ((fixed >> g_worn[i]) & 1) kept |= 1 << (g_worn[i] / 2); else { sprintf(b, "-%d ", g_worn[i]); strcat(want, b); }
            for (i = 0; i < 4; ++i) if (((stock >> i) & 1) && !((kept >> i) & 1)) { sprintf(b, "+%d ", 10 + i); strcat(want, b); }
        } else {
            bool stopped = false; for (i = 0; i < g_wornCount; ++i) if (g_worn[i] / 2 == part && ((fixed >> g_worn[i]) & 1)) { stopped = true; stopped_at = i + 1; break; }
            if (!stopped) { sprintf(b, "all2 +%d ", g_item); strcat(want, b); for (i = 0; i < g_wornCount; ++i) if (g_worn[i] / 2 != part) { sprintf(b, "+%d ", g_worn[i]); strcat(want, b); } }
        }
        EXPECT(want); CHECK(!g_nodes && g_base.References == held && g_suit.References == held); for (i = 0; i < 8; ++i) CHECK(g_modifier[i].References == held);
        int pieces = suit || plain ? 0 : 1; for (i = 0; i < stopped_at; ++i) if (suit || plain || g_worn[i] != g_item) ++pieces;       // the definition of the item itself is held by `clothing`
        CHECK(g_destroyed[0] == !held && g_destroyed[1] == (suit && !held) && g_destroyed[2] == (held ? 0 : pieces));
    }
    // the menu: only for the thing that the inventory belongs to, and only if the item cannot be removed; every entry of the same part goes, and its arrow is told to delete itself
    for (i = 0; i <= 93; ++i) g_menuTable[i] = (void*)WrongSlot; g_menuTable[3] = (void*)FindChild; g_menuTable[62] = (void*)SetDeletion; g_menuTable[93] = (void*)MakeUnavailable; g_arrow = g_menuTable; for (i = 0; i < 4; ++i) g_component[i] = g_menuTable;
    g_isSuit = 0; g_plain = false; g_wornCount = 1; g_worn[0] = 1; g_item = 6; At<long>(&g_modifier[1], 0x4C) = 0; At<bool>(&g_modifier[1], 0x44) = true;      // one piece of part 0 is worn and comes back
    for (int parts = 0; parts < 16; ++parts) for (g_arrows = 0; g_arrows < 16; ++g_arrows) for (int removeable = 0; removeable < 2; ++removeable) for (int own = 0; own < 2; ++own) {
        for (i = 0; i < 4; ++i) { g_entry[i].Part = (parts >> i) & 1 ? 3 : 2; g_entry[i].Component = &g_component[i]; } At<Entry*>(g_clothing, 0x134) = g_entry; At<Entry*>(g_clothing, 0x138) = g_entry + 4; At<void*>(g_clothing, 4) = own ? (void*)g_thing : (void*)g_clothing;
        g_base.References = 0; g_modifier[1].References = g_modifier[6].References = 0; At<bool>(&g_modifier[6], 0x44) = removeable != 0; At<long>(&g_modifier[6], 0x4C) = 3; g_lists = 0; g_turn = 0; FillStack(); Function(g_clothing, 0, g_item, g_thing);
        char want[512], b[64]; strcpy(want, "all2 +6 "); int place = 0; if (own && !removeable) for (i = 0; i < 4; ++i) if ((parts >> i) & 1) { sprintf(b, "find%d %sunavailable%d e%d ", i, (g_arrows >> i) & 1 ? "delete " : "", i, place); strcat(want, b); } else ++place; strcat(want, "+1 ");
        EXPECT(want); CHECK(!g_lists && !g_nodes && At<Entry*>(g_clothing, 0x138) == g_entry + (own && !removeable ? place : 4));
    }
    At<void*>(g_clothing, 0x134) = At<void*>(g_clothing, 0x138) = 0;
    g_present = false; FillStack(); Function(g_clothing, 0, 5, g_thing); EXPECT("");
    g_on = false;
    printf(g_fails ? "005b43a2_TEST FAIL\n" : "005b43a2_TEST PASS\n");
    return g_fails ? 1 : 0;
}
