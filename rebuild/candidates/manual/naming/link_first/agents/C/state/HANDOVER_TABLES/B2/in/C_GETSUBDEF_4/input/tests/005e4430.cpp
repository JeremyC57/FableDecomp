// Behaviour test for 0x005E4430: CTCQuestCompletionUI::Activate -- opens the screen that says how a quest ended
// With every kind of end, with a quest card and without; things to show and others; rewards with and without a trophy, also one without a definition; boasts of this quest and of others; an old card that is the same, another one or none; definitions that others still hold and definitions whose last holder is the function.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
// Memory of the function: every block once, with its size; the C library's own calls get other memory.
struct Block { char* At; unsigned Size; bool Live; }; static Block g_blocks[64]; static int g_block; static char g_room[4096], g_library[60000]; static bool g_inside;
extern "C" void* __cdecl malloc(size_t size) { static unsigned at; if (!g_inside) { void* p = g_library + at; at += (size + 15) & ~15u; return at < sizeof g_library ? p : 0; } Block& b = g_blocks[g_block]; b.At = g_room + 64 * g_block++; b.Size = size; b.Live = true; CHECK(size <= 64 && g_block < 64); memset(b.At, 0x5A, 64); return b.At; }
extern "C" void __cdecl free(void* p) { if (!g_inside || !p) return; int k = (int)((char*)p - g_room) / 64; CHECK(k >= 0 && k < g_block && g_blocks[k].At == p && g_blocks[k].Live); g_blocks[k].Live = false; }
static int Live() { int n = 0; for (int i = 0; i < g_block; ++i) n += g_blocks[i].Live; return n; }
static char FillStack() { char room[1024]; memset(room, 0x5A, sizeof room); return room[512]; }        // the function starts on a stack full of 0x5A: a start value that is lost shows
static void __fastcall Wrong(void*) { printf("unexpected virtual call\n"); exit(1); }

extern "C" void __fastcall Function(void* self, void* edx, long type, void* card, int arg);
#pragma comment(linker, "/alternatename:@Function@20=?Activate@CTCQuestCompletionUI@@QAEXW4CompletionType@1@PAVCTCQuestCard@@_N@Z")
struct Def { void** Table; long References; char Rest[0x90]; }; struct Boast { Boast* Next; Boast* Prev; long Data[3]; const char* Script; const char* Text0; const char* Text1; };
static void LogN(const char* f, long n) { char t[64]; sprintf(t, f, n); Log(t); }
static double g_screen[0x20], g_expected[0x20]; static char g_card[0x40], g_owner[0x100], g_gui[8], g_manager[8], g_quests[0x100]; static void* g_table[32]; static void* g_viewTable[60];   // the screen is 0x100 bytes
static Def g_things[8], g_cards[2]; static int g_texts, g_trophies; static void** g_filter = g_viewTable; static Boast g_all, g_mine; static Boast* g_allList = &g_all;
extern "C" { void* g_questsPointer[2] = { g_quests, 0 }; void* g_guiPointer[2] = { g_gui, 0 }; }
enum { THING = 2 };                                                                                         // the owner of the card
extern "C" const char** __fastcall Copy(const char** self, void*, const char** from) { CHECK(from == (const char**)(g_card + 0x28) && self == &At<const char*>(g_screen, 0x50)); *self = *from; Log("name"); return self; }
extern "C" const char** __fastcall CopyChars(const char** self, void*, const char* text) { CHECK(self == &At<const char*>(g_screen, 0x50) && !*text); *self = text; Log("no-name"); return self; }
extern "C" bool __fastcall Differs(const char** self, void*, const char** other) { CHECK(self == &At<const char*>(g_screen, 0x50)); return strcmp(*self, *other) != 0; }
extern "C" void* __fastcall MakeText(const char** self, void*, const char* text, long length) { CHECK(length == -1); *self = text; ++g_texts; return self; }
extern "C" void __fastcall DropText(const char** self) { CHECK(*self != 0); *self = 0; --g_texts; }
extern "C" void __fastcall DropWide(const char** self) { CHECK(*self != 0); *self = 0; --g_texts; }
extern "C" const char** __fastcall CopyWide(const char** self, void*, const char** from) { *self = *from; return self; }
extern "C" const char** __fastcall Summary(void* card, void*, const char** result) { CHECK(card == g_card); *result = "summary"; ++g_texts; Log("summary"); return result; }
extern "C" const char** __fastcall Success(void* card, void*, const char** result) { CHECK(card == g_card); *result = "success"; ++g_texts; Log("success"); return result; }
extern "C" const char** __fastcall Objective(void* card, void*, const char** result) { CHECK(card == g_card); *result = "objective"; ++g_texts; Log("objective"); return result; }
extern "C" Boast** __fastcall CopyBoasts(Boast** self, void*, Boast** from)
{
    CHECK(from == (Boast**)(g_quests + 0x6C) && *self == &g_mine); g_mine.Next = g_mine.Prev = &g_mine; Log("boasts");
    for (Boast* b = g_all.Next; b != &g_all; b = b->Next) { Boast* n = (Boast*)malloc(sizeof(Boast)); *n = *b; n->Next = &g_mine; n->Prev = g_mine.Prev; g_mine.Prev->Next = n; g_mine.Prev = n; g_texts += 3; } return self;
}
extern "C" void __fastcall ClearBoasts(Boast** self) { CHECK(self == &At<Boast*>(g_screen, 0x30)); Log("no-boasts"); }
extern "C" void* __fastcall Definitions() { return g_manager; }
extern "C" Def** __fastcall GetThing(void* manager, void*, Def** result, long index) { CHECK(manager == g_manager && index > 0 && index < 8); LogN("thing%ld", index); *result = index == 7 ? 0 : &g_things[index]; if (*result) ++(*result)->References; return result; }
static void __fastcall End(Def* d) { CHECK(d->References == 0); if (d >= g_things && d < g_things + 8) LogN("thing%ld-gone", d - g_things); else LogN("card%ld-gone", d - g_cards); }
extern "C" bool __fastcall IsTrophy(long index) { LogN("trophy%ld", index); return (g_trophies >> index) & 1; }
extern "C" void* __fastcall Manager() { return g_manager + 4; }
extern "C" void* __fastcall Create(void* manager, void*, const char** name, int flag) { CHECK(manager == g_manager + 4 && !strcmp(*name, "PC_SCREEN_FILTER") && (flag & 0xFF) == 0); Log("filter"); return &g_filter; }
static void __fastcall Show(void* p) { CHECK(p == &g_filter); Log("show"); }
static void __fastcall SetFocus(void* p, void*, int on) { CHECK(p == &g_filter && (on & 0xFF) == 1); Log("focus"); }
extern "C" void __fastcall CloseGui(void* gui, void*, int on) { CHECK(gui == g_gui && (on & 0xFF) == 1); Log("close"); }
extern "C" double __fastcall Time() { Log("time"); return 1234.5678; }
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=@Copy@12")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@PBD@Z=@CopyChars@12")
#pragma comment(linker, "/alternatename:??9CCharString@@QBE_NABV0@@Z=@Differs@12")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeText@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@DropText@4")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=@DropWide@4")
#pragma comment(linker, "/alternatename:??4CWideString@@QAEABV0@ABV0@@Z=@CopyWide@12")
#pragma comment(linker, "/alternatename:?GetQuestSummary@CTCQuestCard@@QBE?AVCWideString@@XZ=@Summary@12")
#pragma comment(linker, "/alternatename:?GetSuccessSummary@CTCQuestCard@@QBE?AVCWideString@@XZ=@Success@12")
#pragma comment(linker, "/alternatename:?GetQuestObjective@CTCQuestCard@@QBE?AVCWideString@@XZ=@Objective@12")
#pragma comment(linker, "/alternatename:??4CBoastList@@QAEAAU0@ABU0@@Z=@CopyBoasts@12")
#pragma comment(linker, "/alternatename:?clear@CBoastList@@QAEXXZ=@ClearBoasts@4")
#pragma comment(linker, "/alternatename:?Get@CGameDefinitionManager@@SIAAV1@XZ=@Definitions@0")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@J@Z=@GetThing@16")
#pragma comment(linker, "/alternatename:?IsTrophy@CTCInventoryItem@@SI_NJ@Z=@IsTrophy@4")
#pragma comment(linker, "/alternatename:?GetInstance@CManager@NUISystem@@SIPAV12@XZ=@Manager@0")
#pragma comment(linker, "/alternatename:?CreateComponent@CManager@NUISystem@@QAEPAVCComponent@2@ABVCCharString@@_N@Z=@Create@16")
#pragma comment(linker, "/alternatename:?Close@CPlayerGui@@QAEX_N@Z=@CloseGui@12")
#pragma comment(linker, "/alternatename:?GFGetTime@@YINXZ=@Time@0")
#pragma comment(linker, "/alternatename:?PClass@?$CTBaseSingletonNoDefaultAlloc@VCQuestManager@@@@0V?$CCountedPointer@VCQuestManager@@@@A=_g_questsPointer")
#pragma comment(linker, "/alternatename:?PClass@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@0V?$CCountedPointer@VCPlayerGui@@@@A=_g_guiPointer")
static bool g_noDefinition;                                                                                   // the card has no definition
// type: the end; old: the card that the screen had, 0 none, 1 the new one, 2 another; boasts: bit i: boast i belongs to another quest; rewards: how many of the five
static void One(int active, long type, int arg, bool with, int old, int kind, int rewards, int trophies, int boasts, int count, long held)
{
    static const long reward[5] = { 3, 5, 0, 7, 4 }; static Boast all[3]; int i; char* s = (char*)g_screen; char* e = (char*)g_expected; char t[64];
    for (i = 0; i < 32; ++i) g_table[i] = (void*)Wrong; g_table[1] = (void*)End; for (i = 0; i < 60; ++i) g_viewTable[i] = (void*)Wrong; g_viewTable[0xAC / 4] = (void*)Show; g_viewTable[0xC0 / 4] = (void*)SetFocus;
    memset(g_things, 0, sizeof g_things); memset(g_cards, 0, sizeof g_cards); for (i = 0; i < 8; ++i) { g_things[i].Table = g_table; g_things[i].References = held; At<unsigned char>(&g_things[i], 0x7D) = 5; } At<unsigned char>(&g_things[THING], 0x7D) = (unsigned char)kind;
    for (i = 0; i < 2; ++i) { g_cards[i].Table = g_table; g_cards[i].References = held; } At<const long*>(&g_cards[0], 0x4C) = reward; At<const long*>(&g_cards[0], 0x50) = reward + rewards; At<const long*>(&g_cards[0], 0x54) = reward + 5;
    memset(g_card, 0x5A, sizeof g_card); memset(g_owner, 0x5A, sizeof g_owner); At<void*>(g_card, 4) = g_owner; At<unsigned short>(g_owner, 0x8C) = THING; At<Def*>(g_card, 0xC) = g_noDefinition ? 0 : &g_cards[0]; g_cards[0].References += !g_noDefinition; At<const char*>(g_card, 0x28) = "Q_HERE"; At<long>(g_card, 0x2C) = 700; At<long>(g_card, 0x30) = 55; char card[sizeof g_card]; memcpy(card, g_card, sizeof card);
    g_all.Next = g_all.Prev = &g_all; for (i = 0; i < count; ++i) { Boast& b = all[i]; b.Data[0] = i; b.Script = boasts >> i & 1 ? "Q_THERE" : "Q_HERE"; b.Text0 = "a"; b.Text1 = "b"; b.Next = &g_all; b.Prev = g_all.Prev; g_all.Prev->Next = &b; g_all.Prev = &b; } At<Boast*>(g_quests, 0x6C) = g_allList;
    g_trophies = trophies; g_block = 0; g_texts = 0; memset(s, 0x5A, sizeof g_screen); s[0xC] = (char)active; At<Def*>(s, 0x2C) = old ? &g_cards[old - 1] : 0; if (old) ++g_cards[old - 1].References; At<Boast*>(s, 0x30) = &g_mine; g_mine.Next = g_mine.Prev = &g_mine; memcpy(e, s, sizeof g_screen);

    FillStack(); g_inside = true; Function(g_screen, 0, type, with ? g_card : 0, 0x5500 + arg); g_inside = false; CHECK(!memcmp(card, g_card, sizeof card));

    char want[1024]; want[0] = 0; int kept = 0;                                                              // what must have happened
    if (!active) {
        e[0xC] = 1; e[0x1D] = !arg; e[0x1E] = 0; e[0x1F] = type == 1 || type == 2; At<long>(e, 0x20) = type; At<long>(e, 0x24) = 0; At<long>(e, 0x28) = -1; At<void*>(e, 0xBC) = &g_filter; At<double>(e, 0x48) = 1234.5678;
        if (with) {
            strcat(want, "name "); if (old == 2 && !held) strcat(want, "card1-gone "); sprintf(t, "boasts thing%d ", THING); strcat(want, t); for (i = 0; i < count; ++i) kept += !(boasts >> i & 1);
            At<const char*>(e, 0x50) = "Q_HERE"; At<Def*>(e, 0x2C) = g_noDefinition ? 0 : &g_cards[0]; At<long>(e, 0xC4) = THING; At<long>(e, 0x58) = 700; At<long>(e, 0x5C) = 55; At<long>(e, 0x34) = kind == 5 ? THING : 0;
            if (kind == 5 && type == 1 && !g_noDefinition) for (i = 0; i < rewards; ++i) { long k = reward[i]; sprintf(t, "trophy%ld ", k); strcat(want, t); if (!(trophies >> k & 1)) continue; At<long>(e, 0x34) = k; if (k) { sprintf(t, "thing%ld ", k); strcat(want, t); } if (k && k != 7 && !held) { sprintf(t, "thing%ld-gone ", k); strcat(want, t); } break; }
            strcat(want, "summary success objective "); if (!held) { sprintf(t, "thing%d-gone ", THING); strcat(want, t); } At<const char*>(e, 0x38) = "summary"; At<const char*>(e, 0x3C) = "success"; At<const char*>(e, 0x40) = "objective";
        } else { strcat(want, "no-name "); if (old == 2 && !held) strcat(want, "card1-gone "); strcat(want, "no-boasts "); At<const char*>(e, 0x50) = ""; At<Def*>(e, 0x2C) = 0; At<long>(e, 0x34) = 0; At<long>(e, 0xC4) = 0; }
        strcat(want, "filter show focus close time ");
    }
    EXPECT(want); for (i = 0; i < sizeof g_screen; i += 4) if (At<long>(s, i) != At<long>(e, i) && !((i >= 0x38 && i < 0x44 || i == 0x50) && !strcmp(At<const char*>(s, i), At<const char*>(e, i)))) { ++g_fails; printf("the screen at +%x\n", i); }
    CHECK(Live() == kept && g_texts == 3 * kept); Boast* n = g_mine.Next; Boast* before = &g_mine; if (!active && with) for (i = 0; i < count; ++i) if (!(boasts >> i & 1)) { CHECK(n != &g_mine && n->Data[0] == i && n->Prev == before && !strcmp(n->Script, "Q_HERE") && *n->Text0 == 'a' && *n->Text1 == 'b'); before = n; n = n->Next; } CHECK(n == &g_mine && g_mine.Prev == before);
    for (i = 0; i < 8; ++i) CHECK(g_things[i].References == held); Def* now = active ? old ? &g_cards[old - 1] : 0 : with && !g_noDefinition ? &g_cards[0] : 0; CHECK(g_cards[0].References == held + !g_noDefinition + (now == &g_cards[0]) && g_cards[1].References == held + (now == &g_cards[1]));
}
int main()
{
    int held, type, k; One(1, 1, 1, true, 2, 5, 5, 0xFF, 5, 3, 0); One(1, 0, 0, false, 0, 5, 0, 0, 0, 0, 3);     // the screen is open: nothing happens
    for (held = 0; held < 4; held += 3) for (type = 0; type < 6; ++type) {
        for (k = 0; k < 12; ++k) One(0, type, k & 1, k >= 6, k / 2 % 3, 5, 5, 1 << 4, 2, 3, held);              // the flags and the old card
        for (k = 0; k < 8; ++k) One(0, type, 1, true, 0, 5, 5, k == 6 ? 0 : 1 << k, 0, 1, held);                // which reward is a trophy, or none
        for (k = 0; k < 24; ++k) One(0, type, 1, true, 1, k & 1 ? 5 : 1, k / 4, k & 2 ? 0xFF : 0, 0, 0, held);  // how many rewards; things that are shown and others
        g_noDefinition = true; One(0, type, 1, true, 0, 5, 5, 0xFF, 0, 0, held); One(0, type, 1, true, 2, 5, 5, 0xFF, 1, 2, held); g_noDefinition = false;
        for (k = 0; k < 15; ++k) One(0, type, 0, true, 2, 4, 0, 0, k & 7, k < 8 ? 3 : k < 12 ? 2 : k < 14 ? 1 : 0, held);   // whose boasts
    }
    printf(g_fails ? "005e4430_TEST FAIL\n" : "005e4430_TEST PASS\n");
    return g_fails ? 1 : 0;
}
