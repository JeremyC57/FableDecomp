// Behaviour test for 0x005850FD: CTCInventory::GetStyleCardsListUIComponent -- sorts the style cards of the inventory into haircuts, facial hair and tattoos and fills the three entries of the menu
// Cards of every category and kind, with and without a definition and an appearance part, with each flag of the covered body area; books and expressions between them; entries with and without a sub title; definitions that others still hold and definitions that only the function holds.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static void* g_baseTable[32]; static void* g_defTable[8]; static void* g_manager[2]; static long g_info[2][2] = { { 0x1234, -1 }, { 0x1235, -1 } };
static char g_base[2][0x40], g_def[2][0x120]; static bool g_has[2]; static int g_strings, g_looked;
struct Text { const char* Chars; unsigned long Length; };
extern "C" void* __fastcall MakeString(Text** self, void*, const char* text, long length) { CHECK(length == -1); Text* t = new Text; t->Chars = text; t->Length = strlen(text); *self = t; ++g_strings; return self; }
extern "C" void __fastcall FreeString(Text** self) { CHECK(*self != 0 && (*self)->Length == strlen((*self)->Chars)); (*self)->Length = ~0UL; delete *self; *self = 0; --g_strings; }
static void* __fastcall GetInfo(void* base, void*, Text** name) { int k = base == g_base[1]; CHECK(base == g_base[k] && !strcmp((*name)->Chars, "CAppearanceModifierDef")); ++g_looked; return g_has[k] ? g_info[k] : 0; }
extern "C" void** __fastcall GetDefinition(void* manager, void*, void** result, long index) { int k = index - 0x1234; CHECK(manager == g_manager && (k == 0 || k == 1)); *result = g_def[k]; ++At<long>(g_def[k], 4); return result; }
static void __fastcall DeleteDefinition(void* d) { Log(d == g_def[0] ? "def-gone" : d == g_def[1] ? "def2-gone" : "base-gone"); }
static void __fastcall Wrong(void*) { ++g_fails; printf("unexpected virtual call\n"); exit(1); }
static void SetLookup(bool has, long count)            // count: what others hold of the wanted definition; 0 = the row's own handle is the last
{
    int i; for (i = 0; i < 32; ++i) g_baseTable[i] = (void*)Wrong; for (i = 0; i < 8; ++i) g_defTable[i] = (void*)Wrong;
    g_baseTable[1] = g_defTable[1] = (void*)DeleteDefinition; g_baseTable[14] = (void*)GetInfo; memset(g_base, 0, sizeof g_base); memset(g_def, 0, sizeof g_def); g_looked = 0;
    for (i = 0; i < 2; ++i) { At<void*>(g_base[i], 0) = g_baseTable; At<long>(g_base[i], 4) = 3; At<void*>(g_base[i], 0x1C) = g_manager; At<void*>(g_def[i], 0) = g_defTable; At<long>(g_def[i], 4) = count; g_has[i] = has; }
}
#define LOOKED(times, count) CHECK(g_looked == (times) && g_strings == 0 && At<long>(g_def[0], 4) == (count) && At<long>(g_base[0], 4) == 3 && At<long>(g_base[1], 4) == 3)
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeString@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@FreeString@4")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=@GetDefinition@16")

extern "C" void __fastcall Function(void* self, void* edx, long haircuts, long facialHair, long tattoos, void* parentList);
#pragma comment(linker, "/alternatename:@Function@24=?GetStyleCardsListUIComponent@CTCInventory@@QAEXJJJPAVCComponent@NUISystem@@@Z")
static char FillStack() { char room[1024]; memset(room, 0x5A, sizeof room); return room[512]; }        // the function starts on a stack full of 0x5A: a start value that is lost shows
static void LogF(const char* f, const char* a, const char* b) { char t[256]; sprintf(t, f, a, b); Log(t); }
struct Pair { long Index; long Count; }; struct Vector { Pair* First; Pair* Last; Pair* End; };
struct Component { void** Table; const char* Name; const char* Parent; }; struct Wide { char Text[64]; int Made; };
extern "C" { char g_self[0x100]; }
static long g_category, g_expression; static bool g_books, g_hairCard, g_tattooCard, g_noDef, g_noSub; static int g_wide; static char g_hair[2][0x40], g_tattoo[0x40]; static void* g_cardTable[8]; static Vector g_given[3];
static void* g_plainTable[160]; static void* g_textTable[160]; static void* g_viewTable[160];
enum { BOOK = 100, CARD = 101, HAIRCUT = 102 };                                                               // the items: a book, the card under test, a card that is a haircut
extern "C" void* __fastcall Instance() { return 0; }
extern "C" void __fastcall AllItems(void* self, void*, Vector* v) { CHECK(self == g_self && !v->First && !v->Last && !v->End); static const long n[] = { BOOK, CARD, BOOK, BOOK, HAIRCUT }; v->First = (Pair*)malloc(7 * sizeof(Pair)); v->Last = v->First + (g_books ? 1 : 5); v->End = v->First + 7; for (int i = 0; i < 5; ++i) { v->First[i].Index = n[i]; v->First[i].Count = 7 + i; } }
extern "C" int __fastcall IsBook(long index) { CHECK(index >= BOOK && index <= HAIRCUT); return index == BOOK; }
extern "C" Pair* __fastcall Erase(Vector* v, void*, Pair* at) { CHECK(at->Index == BOOK); for (Pair* p = at; p + 1 != v->Last; ++p) *p = p[1]; --v->Last; return at; }
extern "C" int __fastcall IsExpression(long index) { return index == CARD && g_expression; }
extern "C" long __fastcall Category(long index) { CHECK(index != BOOK); return index == CARD ? g_category : 4; }
extern "C" void** __fastcall HairCard(void** result, long index) { *result = index == HAIRCUT ? g_hair[1] : g_hairCard ? g_hair[0] : 0; if (*result) ++At<long>(*result, 4); return result; }
extern "C" void** __fastcall TattooCard(void** result, long index) { *result = index == CARD && g_tattooCard ? g_tattoo : 0; if (*result) ++At<long>(*result, 4); return result; }
extern "C" void* __fastcall Definitions(void* self) { CHECK(self == g_self); return g_manager; }
extern "C" void** __fastcall GetConstDefinition(void* manager, void*, void** result, long index) { CHECK(manager == g_manager && (index == 0x51 || index == 0x52)); *result = index == 0x51 && g_noDef ? 0 : g_base[index - 0x51]; if (*result) ++At<long>(*result, 4); return result; }
extern "C" void __fastcall PushBack(Vector* v, void*, const Pair* p) { int n = v->Last - v->First; CHECK(v->End == v->Last); v->First = (Pair*)realloc(v->First, (n + 1) * sizeof(Pair)); v->First[n] = *p; v->Last = v->End = v->First + n + 1; }
static void __fastcall DeleteCard(void* c) { Log(c == g_hair[0] ? "hair-gone" : c == g_hair[1] ? "hair2-gone" : "tattoo-gone"); }
extern "C" void* __fastcall WideEmpty(Wide** self) { *self = new Wide; (*self)->Text[0] = 0; (*self)->Made = 0x5749; ++g_wide; return self; }
extern "C" void __fastcall WideFree(Wide** self) { CHECK(*self != 0 && (*self)->Made == 0x5749); (*self)->Made = 0; delete *self; *self = 0; --g_wide; }
extern "C" void* __fastcall WideAssign(Wide** self, void*, Wide** from) { strcpy((*self)->Text, (*from)->Text); return self; }
extern "C" void* __fastcall WideAdd(Wide** self, void*, Wide** from) { strcat((*self)->Text, (*from)->Text); return self; }
extern "C" void* __fastcall WideX(Wide** result) { WideEmpty(result); strcpy((*result)->Text, "_x"); return result; }
extern "C" void* __fastcall WideNumber(Wide** result, long n) { WideEmpty(result); sprintf((*result)->Text, "%ld", n); return result; }
static Component g_parts[] = { { g_plainTable, "ROOT", "" }, { g_viewTable, "UI_SCROLLING_VIEWPORT_TEXT_AREA", "ROOT" },
    { g_plainTable, "UI_MENU_ENTRY_HAIRCUTS", "ROOT" }, { g_plainTable, "UI_HAIRCUTS_DESC", "UI_MENU_ENTRY_HAIRCUTS" }, { g_plainTable, "UI_HAIRCUTS_BUTTON", "UI_MENU_ENTRY_HAIRCUTS" }, { g_textTable, "UI_TEXT_HAIRCUTS", "UI_HAIRCUTS_BUTTON" }, { g_textTable, "UI_HAIRCUTS_SUB_TITLE", "UI_MENU_ENTRY_HAIRCUTS" },
    { g_plainTable, "UI_MENU_ENTRY_FACIAL_HAIR", "ROOT" }, { g_plainTable, "UI_FACIAL_HAIR_DESC", "UI_MENU_ENTRY_FACIAL_HAIR" }, { g_plainTable, "UI_FACIAL_HAIR_BUTTON", "UI_MENU_ENTRY_FACIAL_HAIR" }, { g_textTable, "UI_TEXT_FACIAL_HAIR", "UI_FACIAL_HAIR_BUTTON" }, { g_textTable, "UI_FACIAL_HAIR_SUB_TITLE", "UI_MENU_ENTRY_FACIAL_HAIR" },
    { g_plainTable, "UI_MENU_ENTRY_TATTOOS", "ROOT" }, { g_plainTable, "UI_TATTOOS_DESC", "UI_MENU_ENTRY_TATTOOS" }, { g_plainTable, "UI_TATTOOS_BUTTON", "UI_MENU_ENTRY_TATTOOS" }, { g_textTable, "UI_TEXT_TATTOOS", "UI_TATTOOS_BUTTON" }, { g_textTable, "UI_TATTOOS_SUB_TITLE", "UI_MENU_ENTRY_TATTOOS" } };
static int g_noSubTitle;                                                                                       // bit i: entry i has none
static void* __fastcall FindChild(Component* c, void*, Text* name)
{
    void* found = 0; int i; for (i = 0; i < sizeof g_parts / sizeof g_parts[0]; ++i) if (!strcmp(g_parts[i].Name, name->Chars) && !strcmp(g_parts[i].Parent, c->Name)) { found = &g_parts[i]; break; }
    CHECK(found != 0); if (i % 5 == 1 && i > 1 && g_noSubTitle >> (i / 5 - 1) & 1) found = 0; FreeString(&name); return found;
}
static void __fastcall AddFakeChild(Component* c, void*, Component* child) { LogF("fake:%s", child->Name, c->Name); }
static Wide g_old, *g_oldValue = &g_old;
static void* __fastcall GetValue(Component* c) { sprintf(g_old.Text, "%s:", c->Name + 8); return &g_oldValue; }
static void __fastcall SetValue(Component* c, void*, Wide** text, int update, int propagate) { CHECK((update & 0xFF) == 1 && (propagate & 0xFF) == 1); LogF("%s=%s", c->Name, (*text)->Text); }
extern "C" void __fastcall StyleEntry(void* self, void*, Component* entry, Vector* cards, Text** title, Component* parent)
{
    CHECK(self == g_self && parent == g_parts); LogF("entry:%s,%s", entry->Name, (*title)->Chars); int which = (entry - g_parts) / 5; int n = cards->Last - cards->First; Vector* v = &g_given[which];
    v->First = (Pair*)malloc((n + 1) * sizeof(Pair)); memcpy(v->First, cards->First, n * sizeof(Pair)); v->Last = v->First + n;
}
#pragma comment(linker, "/alternatename:?GetInstance@CManager@NUISystem@@SIPAV12@XZ=@Instance@0")
#pragma comment(linker, "/alternatename:?GetAllItems@CTCInventoryBase@NInventory@@QBEXAAV?$vector@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@std@@@Z=@AllItems@12")
#pragma comment(linker, "/alternatename:?IsBook@CTCInventoryItem@@SI_NJ@Z=@IsBook@4")
#pragma comment(linker, "/alternatename:?erase@?$vector@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@std@@QAEPAU?$pair@JJ@2@PAU32@@Z=@Erase@12")
#pragma comment(linker, "/alternatename:?IsExpression@CTCInventoryItem@@SI_NJ@Z=@IsExpression@4")
#pragma comment(linker, "/alternatename:?GetUIInventoryCategory@CTCInventoryItem@@SI?AW4EUIInventoryCategory@@J@Z=@Category@4")
#pragma comment(linker, "/alternatename:?GetHairCardDef@CTCInventoryItem@@SI?AV?$CDefPointer@$$CBVCHairCardDef@@@@J@Z=@HairCard@8")
#pragma comment(linker, "/alternatename:?GetTattooCardDef@CTCInventoryItem@@SI?AV?$CDefPointer@$$CBVCTattooDef@@@@J@Z=@TattooCard@8")
#pragma comment(linker, "/alternatename:?GetDefinitionManager@CTCBase@@IBEABVCGameDefinitionManager@@XZ=@Definitions@4")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@J@Z=@GetConstDefinition@16")
#pragma comment(linker, "/alternatename:?push_back@?$vector@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@std@@QAEXABU?$pair@JJ@2@@Z=@PushBack@12")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@XZ=@WideEmpty@4")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=@WideFree@4")
#pragma comment(linker, "/alternatename:??4CWideString@@QAEABV0@ABV0@@Z=@WideAssign@12")
#pragma comment(linker, "/alternatename:??YCWideString@@QAEABV0@ABV0@@Z=@WideAdd@12")
#pragma comment(linker, "/alternatename:?GetXString@CTCInventoryStats@@SI?AVCWideString@@XZ=@WideX@4")
#pragma comment(linker, "/alternatename:?GFIntToWideString@@YI?AVCWideString@@J@Z=@WideNumber@8")
#pragma comment(linker, "/alternatename:?ConstructStyleEntry@CTCInventory@@QAEXPAVCComponent@NUISystem@@AAV?$vector@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@std@@ABVCCharString@@0@Z=@StyleEntry@24")
static void One(long flags, long held)
{
    static const char* const lower[3][5] = { { "HAIRCUTS", "UI_HAIRCUTS_TITLE", "UI_HAIRCUTS_DESC", "UI_TEXT_HAIRCUTS=HAIRCUTS:_x12", "UI_HAIRCUTS_SUB_TITLE=HAIRCUTS:_x12" }, { "FACIAL_HAIR", "UI_FACIAL_HAIR_TITLE", "UI_FACIAL_HAIR_DESC", "UI_TEXT_FACIAL_HAIR=FACIAL_HAIR:_x34", "UI_FACIAL_HAIR_SUB_TITLE=FACIAL_HAIR:_x34" },
        { "TATTOOS", "UI_TATTOOS_TITLE", "UI_TATTOOS_DESC", "UI_TEXT_TATTOOS=TATTOOS:_x56", "UI_TATTOOS_SUB_TITLE=TATTOOS:_x56" } };
    int i; SetLookup(true, held); g_has[0] = !g_noSub; At<long>(g_base[0], 4) = At<long>(g_base[1], 4) = held; At<long>(g_def[0], 0x40) = flags; At<long>(g_def[1], 0x40) = 0x10;
    for (i = 0; i < 8; ++i) g_cardTable[i] = (void*)Wrong; g_cardTable[1] = (void*)DeleteCard; memset(g_hair, 0, sizeof g_hair); memset(g_tattoo, 0, sizeof g_tattoo);
    At<void*>(g_hair[0], 0) = At<void*>(g_hair[1], 0) = At<void*>(g_tattoo, 0) = g_cardTable; At<long>(g_hair[0], 4) = At<long>(g_hair[1], 4) = At<long>(g_tattoo, 4) = held; At<long>(g_hair[0], 0x28) = 0x51; At<long>(g_hair[1], 0x28) = 0x52;
    for (i = 0; i < 160; ++i) g_plainTable[i] = g_textTable[i] = g_viewTable[i] = (void*)Wrong; g_plainTable[3] = (void*)FindChild; g_textTable[0x238 / 4] = (void*)GetValue; g_textTable[0x240 / 4] = (void*)SetValue; g_viewTable[0x238 / 4] = (void*)AddFakeChild;
    FillStack(); Function(g_self, 0, 12, 34, 56, g_parts);

    bool seen = !g_books && !g_expression && (g_category < 0 || g_category > 3), hair = seen && g_hairCard, def = hair && !g_noDef, part = def && !g_noSub, tattoo = seen && g_tattooCard;      // what must have happened
    int to = part ? flags & 0x180 ? 1 : flags & 0x10 ? 0 : -1 : tattoo && !hair ? 2 : -1; char expected[2048]; expected[0] = 0;
    if (!held) { if (part) strcat(expected, "def-gone "); if (def) strcat(expected, "base-gone "); if (tattoo) strcat(expected, "tattoo-gone "); if (hair) strcat(expected, "hair-gone "); if (!g_books) strcat(expected, "def2-gone base-gone hair2-gone "); }
    for (i = 0; i < 3; ++i) { char t[256]; sprintf(t, "entry:UI_MENU_ENTRY_%s,%s fake:%s %s ", lower[i][0], lower[i][1], lower[i][2], lower[i][3]); strcat(expected, t); if (!(g_noSubTitle >> i & 1)) { strcat(expected, lower[i][4]); strcat(expected, " "); } }
    EXPECT(expected);
    for (i = 0; i < 3; ++i) {
        Pair want[2]; int n = 0; if (to == i) { want[n].Index = CARD; want[n++].Count = 8; } if (i == 0 && !g_books) { want[n].Index = HAIRCUT; want[n++].Count = 11; }
        CHECK(g_given[i].Last - g_given[i].First == n && !memcmp(g_given[i].First, want, n * sizeof(Pair))); free(g_given[i].First);
    }
    CHECK(g_looked == !g_books + def && g_strings == 0 && g_wide == 0); CHECK(At<long>(g_hair[0], 4) == held && At<long>(g_hair[1], 4) == held && At<long>(g_tattoo, 4) == held);
    for (i = 0; i < 2; ++i) CHECK(At<long>(g_base[i], 4) == held && At<long>(g_def[i], 4) == held);
}
int main()
{
    static const long category[] = { -1, 0, 3, 4, 5 }, flags[] = { 0, 0x10, 0x80, 0x100, 0x190, 0xFE6F };
    for (int k = 0; k < 720; ++k) {
        g_category = category[k % 5]; g_hairCard = k / 5 & 1; g_tattooCard = k / 10 & 1; g_noDef = k / 20 % 3 == 1; g_noSub = k / 20 % 3 == 2; g_expression = k % 7 == 3; g_noSubTitle = k % 8;
        One(flags[k / 60 % 6], k / 360);
    }
    g_books = true; One(0x10, 1); One(0x10, 0);                                                                // nothing but a book
    printf(g_fails ? "005850fd_TEST FAIL\n" : "005850fd_TEST PASS\n");
    return g_fails ? 1 : 0;
}
