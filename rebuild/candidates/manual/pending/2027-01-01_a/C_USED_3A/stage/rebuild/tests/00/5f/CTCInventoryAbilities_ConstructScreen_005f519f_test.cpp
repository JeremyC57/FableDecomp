// Behaviour test for 0x005F519F, CTCInventoryAbilities::ConstructScreen makes its list of expressions with GetExpressionsListUIComponent: the expressions the hero carries, counted and sorted into four lists, each with its entry, texts and headers; the sorted list of interfaces and the lists of numbers by themselves. Runs the text of the row's file: it stands in this file, because it uses names of an unnamed namespace, which no other file can define.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include "../src/compiled/00/5f/CTCInventoryAbilities_ConstructScreen_005f519f.cpp"
void* __cdecl operator new(unsigned int size) { return malloc(size); }
void __cdecl operator delete(void* p) { free(p); }
extern "C" void* __fastcall EmptyText(void* s) { *(void**)s = 0; return s; }       // only for the constants of the unnamed namespace
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=@EmptyText@4")
namespace { CCharString TITLE_NAME; }
namespace BehaviourTest {
static int g_fails;
#define CHECK(c) do { if (!(c)) { if (++g_fails < 20) printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(const void* object, int offset) { return *(T*)((char*)object + offset); }
static unsigned int g_random = 1;
static int Random(int n) { g_random = g_random * 1103515245u + 12345u; return (int)((g_random >> 12) % (unsigned int)n); }
static char g_heap[0x40000]; static unsigned int g_top; static int g_on, g_mallocs, g_frees, g_refuse;      // the heap of the function: every block filled, every block given back once; g_refuse: how many requests go through before one is refused (-1: none)
extern "C" void* __cdecl malloc(unsigned int size) { if (g_on && g_refuse >= 0 && g_refuse-- == 0) return 0; char* p = g_heap + g_top + 8; g_top += (size + 23) & ~7u; if (g_top > sizeof g_heap) exit(3); *(unsigned int*)(p - 8) = 0x600D; *(unsigned int*)(p - 4) = size; memset(p, 0x5B, size + 8); if (g_on) ++g_mallocs; return p; }
extern "C" void __cdecl free(void* p) { if (!g_on || !p) return; CHECK(((unsigned int*)p)[-2] == 0x600D); ((unsigned int*)p)[-2] = 0xDEAD; ++g_frees; }
static unsigned int SizeOf(const void* p) { return p && ((unsigned int*)p)[-2] == 0x600D ? ((unsigned int*)p)[-1] : 0; }      // the size of a block that is in use
static bool EndIsClean(const void* p) { return At<unsigned int>(p, SizeOf(p)) == 0x5B5B5B5B; }
static unsigned int g_bottom; static void FreshHeap() { if (!g_bottom) g_bottom = g_top + 0x4000; g_top = g_bottom; g_mallocs = g_frees = 0; g_refuse = -1; g_on = 1; }
static void HeapIsEmpty() { g_on = 0; CHECK(g_mallocs == g_frees); }
struct Vec { char* First; char* Last; char* End; };
extern "C" void __cdecl NeverCalled() { printf("a function ran that no path of this test reaches\n"); exit(2); }       // class table entries and the like: the names only have to exist
#pragma comment(linker, "/alternatename:??0?$CCountedPointer@VCAction@NUISystem@@@@QAE@PAVCAction@NUISystem@@@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:??0CAction@NUISystem@@QAE@XZ=_NeverCalled")
#pragma comment(linker, "/alternatename:??0CDeletion@NUISystem@@QAE@ABV01@@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:??0CDeletion@NUISystem@@QAE@XZ=_NeverCalled")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@PBG@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:??A?$map@W4EHeroAbility@@PAVCComponent@NUISystem@@U?$less@W4EHeroAbility@@@std@@V?$allocator@U?$pair@$$CBW4EHeroAbility@@PAVCComponent@NUISystem@@@std@@@5@@std@@QAEAAPAVCComponent@NUISystem@@ABW4EHeroAbility@@@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:??A?$map@W4EUISpellCategory@CTCInventoryAbilities@@PAVCComponent@NUISystem@@U?$less@W4EUISpellCategory@CTCInventoryAbilities@@@std@@V?$allocator@U?$pair@$$CBW4EUISpellCategory@CTCInventoryAbilities@@PAVCComponent@NUISystem@@@std@@@6@@std@@QAEAAPAVCComponent@NUISystem@@ABW4EUISpellCategory@CTCInventoryAbilities@@@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:??H@YI?AVCWideString@@ABV0@0@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?Get@CGameDefinitionManager@@SIAAV1@XZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?GetDefGlobalIndexFromName@CDefinitionManager@@QBEJABVCCharString@@@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?GetExperienceAbilityName@CTCInventoryExperience@@QAE?AVCWideString@@J@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?GetGlobalIndexFromClassIndex@CDefinitionManager@@QBEJABVCCharString@@J@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?GetMenuEntryFromCategory@CTCInventoryAbilities@@QAEPAVCComponent@NUISystem@@W4EUISpellCategory@1@PAV23@@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?clear@?$_Rb_tree@W4EHeroAbility@@U?$pair@$$CBW4EHeroAbility@@PAVCComponent@NUISystem@@@std@@U?$_Select1st@U?$pair@$$CBW4EHeroAbility@@PAVCComponent@NUISystem@@@std@@@3@U?$less@W4EHeroAbility@@@3@V?$allocator@U?$pair@$$CBW4EHeroAbility@@PAVCComponent@NUISystem@@@std@@@3@@std@@QAEXXZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?clear@?$_Rb_tree@W4EUISpellCategory@CTCInventoryAbilities@@U?$pair@$$CBW4EUISpellCategory@CTCInventoryAbilities@@PAVCComponent@NUISystem@@@std@@U?$_Select1st@U?$pair@$$CBW4EUISpellCategory@CTCInventoryAbilities@@PAVCComponent@NUISystem@@@std@@@4@U?$less@W4EUISpellCategory@CTCInventoryAbilities@@@4@V?$allocator@U?$pair@$$CBW4EUISpellCategory@CTCInventoryAbilities@@PAVCComponent@NUISystem@@@std@@@4@@std@@QAEXXZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?erase@?$vector@W4EHeroAbility@@V?$allocator@W4EHeroAbility@@@std@@@std@@QAEPAW4EHeroAbility@@PAW43@0@Z=_NeverCalled")
// Every call to the menus is written down as text (0) and compared with what has to be done (1). Thing n has the definition n, its expression part 100 + n, the expression 200 + n.
static char g_text[2][0x10000]; static int g_at[2]; static void Say(int which, const char* form, ...) { va_list list; va_start(list, form); g_at[which] += vsprintf(g_text[which] + g_at[which], form, list); va_end(list); }
struct Str { const char* Text; }; struct Wide { char* Text; }; struct Pair { int Key, Value; }; struct Share { int Uses; void (__fastcall *End)(void*); void* Of; }; struct Counted { long* Data; Share* Info; }; static Str& g_title = *(Str*)&::TITLE_NAME; static int g_strings, g_wides, g_defs, g_makes, g_cleared, g_count, g_kind[10], g_bank[1]; static Pair g_items[16];
static struct { long Object[0x12]; char Text[24]; Wide Value; } g_made[120]; static void *g_menu[0xa0], *g_view[0xa0], *g_of_def[0x10]; static long *g_owner, *g_viewport, g_self[4], g_thing[0x14], g_inventory[0x90]; static char g_def[256][0x90]; static void None() { printf("an entry of a class table that is not expected\n"); exit(5); }
static long* Make(const char* name, void** table) { if (g_makes == 120) exit(4); long* o = g_made[g_makes].Object; memset(o, 0, sizeof g_made[0]); o[0] = (long)table; sprintf(g_made[g_makes].Text, "%.14s%d", name, g_makes); g_made[g_makes].Value.Text = "was"; ++g_makes; return o; } static int Which(const void* o) { for (int i = 0; i < g_makes; ++i) if (g_made[i].Object == o) return i; printf("an unknown object\n"); exit(6); return 0; }
extern "C" Str* __fastcall NewStr(Str* s, void*, const char* t, long n) { CHECK(n == -1); s->Text = t; ++g_strings; return s; } extern "C" void __fastcall EndStr(Str* s) { CHECK(s->Text); s->Text = 0; --g_strings; } extern "C" bool __fastcall Differs(const Str* s, void*, const char* t) { return strcmp(s->Text, t) != 0; } extern "C" Str* __fastcall Add(Str* r, const Str* a, const char* b) { static char t[8][64]; static int n; sprintf(t[++n & 7], "%s%s", a->Text, b); return NewStr(r, 0, t[n & 7], -1); }
static Wide* WideOf(Wide* w, const char* t) { w->Text = (char*)malloc(200); strcpy(w->Text, t); ++g_wides; return w; } extern "C" Wide* __fastcall NewWide(Wide* w) { return WideOf(w, ""); } extern "C" Wide* __fastcall CopyWide(Wide* w, void*, const Wide* o) { return WideOf(w, o->Text); } extern "C" void __fastcall EndWide(Wide* w) { free(w->Text); w->Text = 0; --g_wides; }
extern "C" Wide* __fastcall SetWide(Wide* w, void*, const Wide* o) { strcpy(w->Text, o->Text); return w; } extern "C" Wide* __fastcall AddWide(Wide* w, void*, const Wide* o) { strcat(w->Text, o->Text); return w; } extern "C" Wide* __fastcall AddText(Wide* w, void*, const unsigned short* t) { char* p = w->Text + strlen(w->Text); while ((*p++ = (char)*t++) != 0) ; return w; }
extern "C" Wide* __fastcall Times(Wide* r) { return WideOf(r, " x "); } extern "C" Wide* __fastcall Number(Wide* r, long n) { char t[16]; sprintf(t, "%ld", n); return WideOf(r, t); } extern "C" Wide* __fastcall TextOf(const void* bank, void*, Wide* r, const Str* symbol) { CHECK(bank == g_bank); return WideOf(r, symbol->Text); } extern "C" void* __fastcall Component(const void* self) { static void* component[6]; CHECK(self == g_self); component[5] = g_bank; return component; }
extern "C" void* __fastcall Menus() { return (void*)0x640; } extern "C" long* __fastcall NewPart(void* self, void*, const Str* name, int copy) { CHECK(self == (void*)0x640 && !(copy & 0xFF)); Say(0, "make %d %s\n", g_makes, name->Text); return Make(name->Text, g_menu); }
extern "C" long* __fastcall NewEntry(void* self, void*, const Wide* text, float a, float b, const Str* form, float c, Str d, float e, Str f) { CHECK(self == (void*)0x640 && a == 0 && b == 1 && c == 0 && e == 0 && !*d.Text && !strcmp(f.Text, "PC_BUTTON_BASTARD") && !strcmp(form->Text, "UI_WEAPON_MENU_ENTRY_BRANCH_TEMPLATE_NEW")); Say(0, "entry %d \"%s\"\n", g_makes, text->Text); EndStr(&d); EndStr(&f); return Make("entry", g_menu); }
static void __fastcall EndMenu(void* of) { Say(0, "end %d\n", Which(of)); } extern "C" Counted* __fastcall Hold(Counted* c, void*, long* of) { c->Data = of; c->Info = (Share*)malloc(12); c->Info->Uses = 1; c->Info->End = EndMenu; c->Info->Of = of; return c; }
static void __fastcall Named(void* s, int, const Str* n) { CHECK(n == &g_title); Say(0, "title %d\n", Which(s)); } static void __fastcall Child(void* s, int, Counted* c) { CHECK(c->Info->Uses == 1); Say(0, "child %d %d\n", Which(s), Which(c->Data)); } static void __fastcall Fixed(void* s, int, Counted* c) { CHECK(c->Info->Uses == 1); Say(0, "fixed %d %d\n", Which(s), Which(c->Data)); } static void __fastcall Scroll(void* s, int, Counted* c) { CHECK(c->Info->Uses == 1); Say(0, "scroll %d %d\n", Which(s), Which(c->Data)); }
static void __fastcall Fake(void* s, int, long* o) { CHECK(s == g_viewport); Say(0, "fake %d\n", Which(o)); } static const Wide* __fastcall Value(void* s) { return &g_made[Which(s)].Value; } static void __fastcall SetValue(void* s, int, const Wide* w, int a, int b) { CHECK(a & 0xFF && b & 0xFF); Say(0, "value %d \"%s\"\n", Which(s), w->Text); } static void __fastcall Offsets(void* s, int, long n) { Say(0, "offsets %d %ld\n", Which(s), n); } static void __fastcall Default(void* s, int, long n) { Say(0, "default %d %ld\n", Which(s), n); } static void __fastcall Gone(void* s) { Say(0, "off %d\n", Which(s)); }
static void* __fastcall Find(void* s, int, Str name) { bool owner = s == g_owner; CHECK(!strcmp(name.Text, owner ? "UI_SCROLLING_VIEWPORT_TEXT_AREA" : "UI_SELECTION_ARROW_RIGHT")); EndStr(&name); return owner ? g_viewport : 0; }
extern "C" void __fastcall Rows(void* self, void*, const Vec* v, void* list, void* owner, const Counted* actions) { CHECK(self == g_self && owner == g_owner); Say(0, "rows %d %d:", Which(list), Which(actions->Data)); for (Pair* p = (Pair*)v->First; p != (Pair*)v->Last; ++p) Say(0, " %d/%d", p->Key, p->Value); Say(0, "\n"); }
static void __fastcall EndDef(char* d) { CHECK(At<int>(d, 4) == 0); --g_defs; } static int* __fastcall PartOf(char* d, int, const Str* name) { CHECK(!strcmp(name->Text, "CExpressionSubDef") && At<int>(d, 8) < 100); return g_kind[At<int>(d, 8)] == 9 ? 0 : &At<int>(d, 0x20); } extern "C" void* __fastcall Manager(void* self) { CHECK(self == g_self); return (void*)0x880; }
extern "C" void** __fastcall DefOf(void* self, void*, void** r, long n) { CHECK(self == (void*)0x880 && n % 100 > 0 && n % 100 < 10 && n < 210); *r = 0; int kind = g_kind[n % 100]; if (n > 200 && kind == 8) return r; static int k; char* d = g_def[++k & 255]; ++g_defs; memset(d, 0, 0x90); At<void*>(d, 0) = g_of_def; At<int>(d, 4) = 1; At<int>(d, 8) = n; At<int>(d, 0x1C) = 0x880; if (n < 100) At<int>(d, 0x20) = 100 + n; else if (n < 200) At<int>(d, 0x28) = 100 + n; else At<int>(d, 0x8C) = kind; *r = d; return r; }
extern "C" int __fastcall HasKind(const long* bits, void*, unsigned int bit) { CHECK(bits == g_thing + 8 && bit == 0x11); return (g_thing[0x12] != g_thing[0x11]) | 0x3300; } extern "C" void __fastcall Clear(char* map) { CHECK(map == (char*)g_inventory + 0x1FC || map == (char*)g_inventory + 0x208); g_cleared += map == (char*)g_inventory + 0x1FC ? 1 : 16; } extern "C" void __fastcall AllItems(const void* self, void*, Vec* v) { CHECK(self == g_inventory && !v->First && !v->Last); if (g_count) { v->First = (char*)malloc(8 * g_count); memcpy(v->First, g_items, 8 * g_count); v->Last = v->End = v->First + 8 * g_count; } }
extern "C" void __fastcall Overflow(Vec* v, void*, Pair* place, const Pair* x, const void* tag, unsigned int n, bool end) { CHECK((char*)place == v->Last && v->Last == v->End && n == 1 && end); int size = (v->Last - v->First) / 8; Pair* d = (Pair*)malloc(8 * (size ? 2 * size : 1)); if (size) memcpy(d, v->First, 8 * size); d[size] = *x; free(v->First); v->First = (char*)d; v->Last = (char*)(d + size + 1); v->End = (char*)(d + (size ? 2 * size : 1)); }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@NewStr@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@EndStr@4")
#pragma comment(linker, "/alternatename:??9CCharString@@QBE_NPBD@Z=@Differs@12")
#pragma comment(linker, "/alternatename:??H@YI?AVCCharString@@ABV0@PBD@Z=@Add@12")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@XZ=@NewWide@4")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@ABV0@@Z=@CopyWide@12")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=@EndWide@4")
#pragma comment(linker, "/alternatename:??4CWideString@@QAEABV0@ABV0@@Z=@SetWide@12")
#pragma comment(linker, "/alternatename:??YCWideString@@QAEABV0@ABV0@@Z=@AddWide@12")
#pragma comment(linker, "/alternatename:??YCWideString@@QAEABV0@PBG@Z=@AddText@12")
#pragma comment(linker, "/alternatename:?GetXString@CTCInventoryStats@@SI?AVCWideString@@XZ=@Times@4")
#pragma comment(linker, "/alternatename:?GFIntToWideString@@YI?AVCWideString@@J@Z=@Number@8")
#pragma comment(linker, "/alternatename:?GetTextBySymbol@CDataBank@NGameText@@QBE?BVCWideString@@ABVCCharString@@@Z=@TextOf@16")
#pragma comment(linker, "/alternatename:?PeekComponent@CTCBase@@IBEABVCMainGameComponent@@XZ=@Component@4")
#pragma comment(linker, "/alternatename:?GetInstance@CManager@NUISystem@@SIPAV12@XZ=@Menus@0")
#pragma comment(linker, "/alternatename:?CreateComponent@CManager@NUISystem@@QAEPAVCComponent@2@ABVCCharString@@_N@Z=@NewPart@16")
#pragma comment(linker, "/alternatename:?CreateMenuEntryComponent@CManager@NUISystem@@QAEPAVCComponent@2@ABVCWideString@@MMABVCCharString@@MV5@MV5@@Z=@NewEntry@40")
#pragma comment(linker, "/alternatename:??0?$CCountedPointer@VCComponent@NUISystem@@@@QAE@PAVCComponent@NUISystem@@@Z=@Hold@12")
#pragma comment(linker, "/alternatename:?ContructItemLists@CTCInventoryAbilities@@AAEXAAV?$vector@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@std@@PAVCList@NUISystem@@PAVCComponent@5@AAV?$CCountedPointer@VCComponent@NUISystem@@@@@Z=@Rows@24")
#pragma comment(linker, "/alternatename:?GetDefinitionManager@CTCBase@@IBEABVCGameDefinitionManager@@XZ=@Manager@4")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@J@Z=@DefOf@16")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=@DefOf@16")
#pragma comment(linker, "/alternatename:?test@?$bitset@$0BBC@@std@@QBE_NI@Z=@HasKind@12")
#pragma comment(linker, "/alternatename:?clear@?$_Rb_tree@JU?$pair@$$CBJPAVCComponent@NUISystem@@@std@@U?$_Select1st@U?$pair@$$CBJPAVCComponent@NUISystem@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJPAVCComponent@NUISystem@@@std@@@2@@std@@QAEXXZ=@Clear@4")
#pragma comment(linker, "/alternatename:?GetAllItems@CTCInventoryBase@NInventory@@QBEXAAV?$vector@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@std@@@Z=@AllItems@12")
#pragma comment(linker, "/alternatename:?_M_insert_overflow@?$vector@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@std@@IAEXPAU?$pair@JJ@2@ABU32@ABU__false_type@2@I_N@Z=@Overflow@28")
extern "C" long* __fastcall Expressions(void* self, void*, long* count, void* owner); extern "C" Pair* __fastcall Place(const Vec* self, void*, const int* key); extern "C" void __fastcall PushBack(Vec* self, void*, const Pair* x);
#pragma comment(linker, "/alternatename:@Expressions@16=?GetExpressionsListUIComponent@CTCInventoryAbilities@@QAEPAVCComponent@NUISystem@@AAJPAV23@@Z")
#pragma comment(linker, "/alternatename:@Place@12=?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QAEPAU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z")
#pragma comment(linker, "/alternatename:@PushBack@12=?push_back@?$vector@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@std@@QAEXABU?$pair@JJ@2@@Z")
static void Category(int list, const char* name, int kind)        // one of the four lists: its entry in the menu, and, if anything is in it, the list that opens
{
    char caption[64], of[64]; int i, n = 0, e; for (i = 0; i < g_count; ++i) { int k = g_kind[g_items[i].Key]; n += (k < 4 ? k : k < 8 ? 0 : 9) == kind; } sprintf(of, "TEXT_GUI_MENU_%s", name); if (n) sprintf(caption, "%s x %d", of, n); else strcpy(caption, of); static int at; if (!list) at = 6; e = at; const char* d = "UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW_ONE_OFF"; const char *back = "UI_BACK_FOR_LIST", *select = "UI_SELECT_FOR_LIST";
    Say(1, "entry %d \"%s\"\nscroll %d %d\nmake %d %s\nvalue %d \"TEXT_GUI_MENUGUIDE_SKILLS_EXPRESSIONS_%s\"\nchild %d %d\nfake %d\nmake %d UI_ONE_OFF_SUBTITLE\nvalue %d \"%s\"\nchild %d %d\nmake %d UI_RING_PIC_EXPR_%s\nchild %d %d\nend %d\n", e, caption, 2, e, e + 1, d, e + 1, name, e, e + 1, e + 1, e + 2, e + 2, caption, e, e + 2, e + 3, name, e, e + 3, e + 3);
    int s = e + 4; Say(1, "make %d UI_SUB_LIST\nmake %d %s\nmake %d %s\nfixed %d %d\nfixed %d %d\nmake %d UI_RING_PIC_EXPR_%s_FOR_LIST\nfixed %d %d\nend %d\n", s, s + 1, back, s + 2, select, s, s + 1, s, s + 2, s + 3, name, s, s + 3, s + 3);
    if (!n) { Say(1, "off %d\n", e); at = s + 4; } else {
        int t = s + 4; Say(1, "child %d %d\noffsets %d %d\nmake %d UI_EXPRESSIONS_TITLE\nvalue %d \"was: %s\"\ntitle %d\nfixed %d %d\nmake %d UI_LIST_ITEMS_ACTIONS\ndefault %d 0\nmake %d %s\nmake %d %s\nfixed %d %d\nfixed %d %d\nmake %d UI_EXPRESSIONS_TITLE\nvalue %d \"was: %s\"\ntitle %d\nfixed %d %d\nrows %d %d:", e, s, s, n, t, t, of, t, s, t, t + 1, t + 1, t + 2, back, t + 3, select, t + 1, t + 2, t + 1, t + 3, t + 4, t + 4, of, t + 4, t + 1, t + 4, s, t + 1);
        for (i = 0; i < g_count; ++i) { int k = g_kind[g_items[i].Key]; if ((k < 4 ? k : k < 8 ? 0 : 9) == kind) Say(1, " %d/%d", g_items[i].Key, g_items[i].Value); } Say(1, "\nend %d\nend %d\nend %d\nend %d\nend %d\n", t + 4, t + 3, t + 2, t + 1, t); at = t + 5; }
    Say(1, "end %d\nend %d\nend %d\nend %d\nend %d\nend %d\n", s + 2, s + 1, s, e + 2, e + 1, e);
}
int Run()
{
    int i; for (i = 0; i < 0xa0; ++i) g_menu[i] = g_view[i] = (void*)None; for (i = 0; i < 0x10; ++i) g_of_def[i] = (void*)None; g_menu[3] = (void*)Find; g_menu[83] = (void*)Named; g_menu[59] = (void*)Child; g_menu[145] = (void*)Fixed; g_menu[152] = (void*)Scroll; g_menu[142] = (void*)Value; g_menu[144] = (void*)SetValue; g_menu[156] = (void*)Offsets; g_menu[158] = (void*)Default; g_menu[92] = (void*)Gone; g_view[142] = (void*)Fake; g_of_def[1] = (void*)EndDef; g_of_def[14] = (void*)PartOf;
    for (int round = 0; round < 3000; ++round) { Pair p[12]; int n = Random(12), k = 0, want = 0; for (i = 0; i < n; ++i) { k += 1 + Random(3); p[i].Key = k; p[i].Value = 0; } int key = Random(40) - 2; while (want < n && p[want].Key < key) ++want; Vec v = { (char*)p, (char*)(p + n), (char*)(p + 12) }; CHECK(Place(&v, 0, &key) == p + want);
        FreshHeap(); Vec w = { 0, 0, 0 }; for (i = 0; i < n; ++i) PushBack(&w, 0, &p[i]); CHECK(w.Last - w.First == 8 * n && (!n || !memcmp(w.First, p, 8 * n))); free(w.First); HeapIsEmpty(); }
    int carried = 0, empty = 0; for (int turn = 0; turn < 3000; ++turn) {
        g_makes = g_strings = g_wides = g_defs = g_cleared = g_at[0] = g_at[1] = 0; g_text[0][0] = g_text[1][0] = 0; for (i = 1; i < 10; ++i) g_kind[i] = Random(4) ? Random(4) : 4 + Random(6); g_count = Random(9); for (i = 0; i < g_count; ++i) { g_items[i].Key = 1 + Random(9); g_items[i].Value = Random(90); } bool hero = Random(8) != 0; long part[2] = { 0x11, (long)g_inventory }; g_self[1] = (long)g_thing; g_thing[0x11] = (long)part; g_thing[0x12] = (long)(part + 2 * hero);
        g_owner = Make("owner", g_menu); g_viewport = Make("view", g_view); g_makes = 2; FreshHeap(); long count = 77, want = 0; for (i = 0; i < g_count; ++i) want += g_kind[g_items[i].Key] < 8; long* got = Expressions(g_self, 0, &count, g_owner);
        if (!hero) { CHECK(!got && count == 77 && !g_cleared && g_makes == 2 && !g_at[0]); ++empty; } else {
            CHECK(got == g_made[2].Object && count == want && g_cleared == 17); Say(1, "make 2 UI_SUB_LIST\nmake 3 UI_BACK_FOR_LIST\nmake 4 UI_SELECT_FOR_LIST\nfixed 2 3\nfixed 2 4\nmake 5 UI_EXPRESSIONS_TITLE\ntitle 5\nfixed 2 5\noffsets 2 4\n"); Category(0, "SOCIAL", 0); Category(1, "RENOWN", 1); Category(1, "ALIGNMENT", 2); Category(1, "STEALTH", 3); Say(1, "end 5\nend 4\nend 3\n"); carried += want; }
        if (strcmp(g_text[0], g_text[1])) { const char *a = g_text[0], *b = g_text[1]; while (*a == *b) { ++a; ++b; } while (a > g_text[0] && a[-1] != '\n') { --a; --b; } printf("turn %d: %.*s, not %.*s\n", turn, (int)strcspn(a, "\n"), a, (int)strcspn(b, "\n"), b); ++g_fails; } CHECK(!g_strings && !g_wides && !g_defs); HeapIsEmpty(); if (g_fails) break;
    }
    CHECK(carried > 3000 && empty > 100);
    printf(g_fails ? "005f519f_TEST FAIL\n" : "005f519f_TEST PASS\n");
    return g_fails ? 1 : 0;
}
}
#include <process.h>
int main() { int result = BehaviourTest::Run(); fflush(stdout); _exit(result); }       // without the destructors of the constants: they have no text
