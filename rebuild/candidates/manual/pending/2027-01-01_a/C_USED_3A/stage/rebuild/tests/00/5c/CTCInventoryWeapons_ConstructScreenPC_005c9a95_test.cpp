// Behaviour test for 0x005C9A95, CTCInventoryWeapons::ConstructScreenPC makes its weapon lists with ConstructWeaponItemEntriesPC: two groups, each weapon gets its entry with the icon, the default place and the five actions; the lists of numbers grow; the place of an interface in the sorted list. Runs the text of the row's file: it stands in this file, because it uses names of an unnamed namespace, which no other file can define.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include "../src/compiled/00/5c/CTCInventoryWeapons_ConstructScreenPC_005c9a95.cpp"
void* __cdecl operator new(unsigned int size) { return malloc(size); }
void __cdecl operator delete(void* p) { free(p); }
extern "C" void* __fastcall EmptyText(void* s) { *(void**)s = 0; return s; }       // only for the constants of the unnamed namespace
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=@EmptyText@4")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@XZ=@EmptyText@4")
namespace { const CWideString NEWLINE; const CCharString AUGMENTATIONS_LEFT_DESCRIPTION_STRING_M, AUGMENTATIONS_LEFT_DESCRIPTION_STRING_R, AUGMENTATIONS_MENU_ENTRY_NAME, AUG_DESCRIPTION_STRING; }
extern "C" bool __fastcall Alive(const void* p); template<class T> bool __fastcall IS_THING_ALIVE(const T& p) { return Alive(&p); }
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
// the growth of a vector of eight-byte pairs, called by itself: room for twice the size (or size + n), the old block freed once, the order kept; n values, the value may stand in the old block; without memory nothing is written to address 0
struct Pair8 { int Key, Value; }; extern "C" void __fastcall Grow(Vec* self, void*, Pair8* place, const Pair8* x, const void* tag, unsigned int n, bool end);
static Pair8 NewPair() { Pair8 p; p.Key = Random(100000); p.Value = Random(2); return p; } static bool Same(const Pair8& a, const Pair8& b) { return a.Key == b.Key && a.Value == b.Value; }
static int Length(const Vec* v) { return (v->Last - v->First) / 8; }
static void GrowthTest()
{
    for (int turn = 0; turn < 3000; ++turn) {
        int size = Random(9), at = Random(size + 1), n = Random(5), i, len = size + (size > n ? size : n); Pair8 key[16]; bool end = at == size && Random(2); FreshHeap();
        Pair8 *c = size || Random(2) ? (Pair8*)malloc(8 * size + 8 * Random(2)) : 0, other = NewPair(); for (i = 0; i < size; ++i) c[i] = key[i] = NewPair();
        const Pair8* x = &other; if (size && Random(3) == 0) x = c + Random(size); Pair8 k = *x; Vec v = { (char*)c, (char*)(c + size), (char*)(c + size) }; int before = g_frees;
        Grow(&v, 0, c + at, x, 0, n, end); Pair8* d = (Pair8*)v.First; for (i = size - 1; i >= at; --i) key[i + n] = key[i]; for (i = at; i < at + n; ++i) key[i] = k; size += n;
        CHECK(g_frees == before + (c != 0) && (!c || d != c) && v.Last == (char*)(d + size) && v.End == (char*)(d + len) && SizeOf(d) == 8 * (unsigned)len && (!d || EndIsClean(d)));
        if (v.Last == (char*)(d + size) && d) for (i = 0; i < size; ++i) CHECK(Same(d[i], key[i])); free(d); HeapIsEmpty();
    }
    Pair8 x = NewPair(); FreshHeap(); Vec v = { 0, 0, 0 }; g_refuse = 0; Grow(&v, 0, 0, &x, 0, 1, true); CHECK(v.First == 0 && v.Last == (char*)8 && v.End == (char*)8); HeapIsEmpty();
}
// CTCInventoryWeapons::ConstructWeaponItemEntries[PC] over small menus and definitions: every call to the menus is written down as text (0) and compared with what has to be done (1). Weapons are numbered 1..8; the definition of weapon n is n, that of its CWeaponDef 100 + n
static char g_text[2][0x10000]; static int g_at[2]; static void Say(int which, const char* form, ...) { va_list list; va_start(list, form); g_at[which] += vsprintf(g_text[which] + g_at[which], form, list); va_end(list); }
struct Str { const char* Text; }; struct Wide { const unsigned short* Text; }; struct Share { int Uses; void (__fastcall *End)(void*); void* Of; }; struct Counted { long* Data; Share* Info; }; struct Link { Link *Next, *Previous; long* Value; }; struct Action { long Type; Link *Params, *Things; long More; };
static struct { long Object[0x12]; char Text[16]; } g_made[64]; static int g_makes, g_id, g_strings, g_defs, g_actions, g_wields; static void *g_menu[0x9c], *g_list[0xa0], *g_parent[4], *g_of_def[0x10]; static long g_raw[0x80], g_thing[0x40], *g_frame; static int g_melee, g_ranged, g_class[9], g_type[9]; static bool g_pictures, g_hero;
static long* Make(const char* name, int id, void** table) { if (g_makes == 64) exit(4); long* o = g_made[g_makes].Object; memset(o, 0, sizeof g_made[0]); o[0] = (long)table; sprintf(g_made[g_makes++].Text, id ? "%s%d" : "%s", name, id); return o; }
static const char* Name(const void* o) { if (!o) return "none"; for (int i = 0; i < g_makes; ++i) if (g_made[i].Object == o) return g_made[i].Text; return "?"; } static long* Named(const char* name, int id) { char t[16]; sprintf(t, "%s%d", name, id); for (int i = g_makes; i--;) if (!strcmp(t, g_made[i].Text)) return g_made[i].Object; return 0; }
static bool Same(const Wide& w, const char* t) { const unsigned short* p = w.Text; while (*t && *p == (unsigned char)*t) { ++p; ++t; } return !*t && !*p; }
static void None() { printf("an entry of a class table that is not expected\n"); exit(5); }
static void __fastcall EndMenu(void* self, int, int flags) { CHECK(flags == 1); Say(0, "end %s\n", Name(self)); }
extern "C" Str* __fastcall NewStr(Str* s, void*, const char* t, long n) { CHECK(n == -1); s->Text = t; ++g_strings; return s; } extern "C" void __fastcall EndStr(Str* s) { CHECK(s->Text); s->Text = 0; --g_strings; } extern "C" Wide* __fastcall NewWide(Wide* s, void*, const unsigned short* t) { s->Text = t; ++g_strings; return s; } extern "C" void __fastcall EndWide(Wide* s) { CHECK(s->Text); s->Text = 0; --g_strings; }
static Link* Ring() { Link* n = (Link*)malloc(12); n->Next = n->Previous = n; n->Value = 0; return n; }
extern "C" Action* __fastcall NewAction(Action* a) { a->Type = a->More = 0; a->Params = Ring(); a->Things = Ring(); ++g_actions; return a; }
extern "C" void __fastcall AddParam(Action* a, void*, long* param, Action** self) { CHECK(*self == a); Link* n = (Link*)malloc(12); n->Value = param; n->Next = a->Params; n->Previous = a->Params->Previous; a->Params->Previous->Next = n; a->Params->Previous = n; }
extern "C" long* __fastcall NewText(long* p, void*, Wide* text) { p[0] = 0; p[1] = 100; p[2] = Same(*text, "PC_MODEL") ? 1 : Same(*text, "UI_WEAPON_MODEL_NEW") ? 2 : 3; return p; }
extern "C" void __fastcall EndAction(Action* a) { CHECK(a->Things->Next == a->Things && !a->More); for (Link* n = a->Params->Next; n != a->Params;) { long* p = n->Value; if (p && p[1] == 100) free(p); else if (p && (p[1] == 3 || p[1] == 8 || p[1] == 9)) (*(void (__fastcall**)(void*, int, int))p[0])(p, 0, 1); Link* old = n; n = n->Next; free(old); } free(a->Params); free(a->Things); Say(0, "action %ld ends\n", a->Type); --g_actions; }
static void Put(const char* what, void* self, Action* a) { Say(0, "%s %s %ld (", what, Name(self), a->Type); for (Link* n = a->Params->Next; n != a->Params; n = n->Next) { long* p = n->Value; if (n != a->Params->Next) Say(0, ", "); if (!p) Say(0, "none"); else if (p[1] == 3) Say(0, "long %ld", p[2]); else if (p[1] == 8) Say(0, "bool %d", *(unsigned char*)(p + 2)); else if (p[1] == 100) Say(0, "text %ld", p[2]); else if (p[1] == 9) { CHECK(((Share*)p[3])->Uses > 1 && ((Share*)p[3])->Of == (void*)p[2]); Say(0, "counted %s", Name((void*)p[2])); } else Say(0, "%s", Name(p - 6)); } Say(0, ")\n"); }
static void __fastcall Selected(void* self, int, Action** a) { Put("selected", self, *a); } static void __fastcall Unselected(void* self, int, Action** a) { Put("unselected", self, *a); } static void __fastcall Visible(void* self, int, Action** a) { Put("visible", self, *a); }
static void __fastcall ThingParam(void* self, int, long value) { Say(0, "thing %s %ld\n", Name(self), value); } static void __fastcall UIParam(void* self, int, long* p) { Say(0, "ui %s %s\n", Name(self), Name(p - 6)); } static void __fastcall Child(void* self, int, Counted* c) { CHECK(c->Info->Uses == 1); Say(0, "child %s %s\n", Name(self), Name(c->Data)); } static void __fastcall Picture(void* self, int, long n) { Say(0, "picture %s %ld\n", Name(self), n); }
static void __fastcall Default(void* self, int, long n) { Say(0, "default %s %ld\n", Name(self), n); } static void __fastcall Scroll(void* self, int, Counted* c) { CHECK(c->Info->Uses == 1); Say(0, "scroll %s %s\n", Name(self), Name(c->Data)); }
static void* __fastcall Find(void* self, int, Str name) { CHECK(!strcmp(name.Text, "PC_UI_FRAME")); Say(0, "find %s\n", Name(self)); EndStr(&name); return g_frame; }
struct Def { void** Table; int Uses, Index, Gap[4]; int Manager, SubIndex, Gap2, Type, Class; }; static Def g_def[256]; static void __fastcall EndDef(Def* d) { CHECK(d->Uses == 0); --g_defs; }
static int* __fastcall SubInfo(Def* d, int, const Str* name) { CHECK(!strcmp(name->Text, "CWeaponDef") && d->Index < 100); return &d->SubIndex; }
extern "C" void* __fastcall Manager(void* self) { CHECK(self == g_raw); return (void*)0x880; }
extern "C" Def** __fastcall DefOf(void* self, void*, Def** result, long n) { CHECK(self == (void*)0x880 && n % 100 > 0 && n % 100 < 9 && n < 109); Say(0, "def %ld\n", n); Def* d = &g_def[g_defs++ & 255]; memset(d, 0, sizeof *d); d->Table = g_of_def; d->Uses = 1; d->Index = n; d->Manager = 0x880; d->SubIndex = 100 + n; d->Type = g_type[n % 100]; d->Class = g_class[n % 100]; if (n > 100) d->SubIndex = -1; *result = d; return result; }
extern "C" int __fastcall IsMelee(int kind) { return (kind < 3) | 0x3300; } extern "C" int __fastcall HasKind(const long* bits, void*, unsigned int bit) { CHECK(bits == g_thing + 8 && bit == 0x29); return g_hero | 0x3300; }
extern "C" bool __fastcall Alive(const void* p) { int at = (char*)p - (char*)g_raw; CHECK(at == 0x134 || at == 0x141); return (at == 0x134 ? g_melee : g_ranged) != 0; }
//D ??$IS_THING_ALIVE@V?$CIntelligentPointer@VCThing@@@@@@YI_NABV?$CIntelligentPointer@VCThing@@@@@Z
extern "C" void* __fastcall ItemOf(const void* p) { int at = (char*)p - (char*)g_raw; CHECK(at == 0x134 || at == 0x141); static unsigned short thing[0x50]; thing[0x46] = (unsigned short)(at == 0x134 ? g_melee : g_ranged); thing[0x47] = 0x7777; return thing; }
extern "C" long* __fastcall GraphicOf(long* result, long n) { *result = g_pictures ? 11 * n : 0; return result; } extern "C" void __fastcall Refresh(const void* self) { CHECK(self == g_raw); Say(0, "refresh\n"); }
extern "C" long* __fastcall NewPart(void* self, void*, const Str* name, int copy) { CHECK(self == (void*)0x640 && !strcmp(name->Text, "UI_ASSIGNED_WEAPON_ICON") && !(copy & 0xFF)); Say(0, "icon\n"); return Make("icon", g_id, g_menu); }
extern "C" long* __fastcall NewEntry(void* self, void*, const Wide* text, float a, float b, const Str* form, float c, Str d, float e, Str f) { CHECK(self == (void*)0x640 && Same(*text, "INVALID NAME") && a == 0 && b == 1 && c == 0 && e == 0 && !*d.Text && !strcmp(f.Text, "PC_BUTTON_BASTARD")); Say(0, "entry %s\n", form->Text); EndStr(&d); EndStr(&f); return Make("entry", ++g_id, g_menu); }
static void __fastcall EndCounted(void* of) { Say(0, "end %s\n", Name(of)); --g_wields; } static Counted Hold(long* of, int uses) { Counted c; c.Data = of; c.Info = (Share*)malloc(12); c.Info->Uses = uses; c.Info->End = EndCounted; c.Info->Of = of; return c; }
extern "C" Counted* __fastcall Wield(void* self, void*, Counted* result, int melee, void* view) { CHECK(self == g_raw); Say(0, "wield %d %s\n", melee & 0xFF, Name(view)); ++g_wields; *result = Hold(Make("wield", 0, g_menu), 1); return result; }
extern "C" Counted* __fastcall WieldPC(void* self, void*, Counted* result, int melee, void* view, void* frame, long n) { CHECK(self == g_raw && frame == g_frame); Say(0, "wield %d %s %ld\n", melee & 0xFF, Name(view), n); ++g_wields; *result = Hold(Make("wield", 1 + g_id, g_menu), 1); return result; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@NewStr@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@EndStr@4")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@PBG@Z=@NewWide@12")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=@EndWide@4")
#pragma comment(linker, "/alternatename:??0CAction@NUISystem@@QAE@XZ=@NewAction@4")
#pragma comment(linker, "/alternatename:??1CAction@NUISystem@@QAE@XZ=@EndAction@4")
#pragma comment(linker, "/alternatename:?AddParam@CAction@NUISystem@@QAEXPAVCActionParam@2@AAV?$CCountedPointer@VCAction@NUISystem@@@@@Z=@AddParam@16")
#pragma comment(linker, "/alternatename:??0CActionParamString@NUISystem@@QAE@AAVCWideString@@@Z=@NewText@12")
#pragma comment(linker, "/alternatename:?GetDefinitionManager@CTCBase@@IBEABVCGameDefinitionManager@@XZ=@Manager@4")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@J@Z=@DefOf@16")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=@DefOf@16")
#pragma comment(linker, "/alternatename:?IsMeleeWeaponClass@CTCWeapon@@SI_NW4EWeaponClass@@@Z=@IsMelee@4")
#pragma comment(linker, "/alternatename:?test@?$bitset@$0BBC@@std@@QBE_NI@Z=@HasKind@12")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@ItemOf@4")
#pragma comment(linker, "/alternatename:?GetEngineGraphic@CTCInventoryItem@@SI?AVCEngineGraphic@@J@Z=@GraphicOf@8")
#pragma comment(linker, "/alternatename:?RefreshActiveWeaponData@CTCInventoryWeapons@@QBEXXZ=@Refresh@4")
#pragma comment(linker, "/alternatename:?CreateComponent@CManager@NUISystem@@QAEPAVCComponent@2@ABVCCharString@@_N@Z=@NewPart@16")
#pragma comment(linker, "/alternatename:?CreateMenuEntryComponent@CManager@NUISystem@@QAEPAVCComponent@2@ABVCWideString@@MMABVCCharString@@MV5@MV5@@Z=@NewEntry@40")
#pragma comment(linker, "/alternatename:?ConstructWieldEntry@CTCInventoryWeapons@@QAE?AV?$CCountedPointer@VCComponent@NUISystem@@@@_NPAVCViewport@NUISystem@@@Z=@Wield@20")
#pragma comment(linker, "/alternatename:?ConstructWieldEntryPC@CTCInventoryWeapons@@QAE?AV?$CCountedPointer@VCComponent@NUISystem@@@@_NPAVCViewport@NUISystem@@PAVCComponent@4@J@Z=@WieldPC@28")
typedef void __fastcall Construct(void* self, void*, Vec* items, void* list, Counted* augment, void* parent, void* manager, void* view, void** misc, float damage, Counted* title);
static int g_entry; static long *g_last[2], *g_icon[2];
static void Group(bool pc, const long (*items)[2], int count, int offset, const char* view, bool usable, bool melee)        // what FinalConstructWeaponItemEntries[PC] has to do
{
    Say(1, pc ? "refresh\nfind parent\n" : "refresh\n"); for (int i = 0; i < count; ++i) { int n = items[i][0], e = ++g_entry; char frame[8]; strcpy(frame, pc ? ", frame" : ""); char wield[12]; strcpy(wield, "wield"); if (pc) { Say(1, "def %d\ndef %d\nwield %d %s %d\n", n, 100 + n, g_class[n] < 3, view, n); if (e > 1) Say(1, "end wield%d\n", e - 1); sprintf(wield, "wield%d", e); }
        Say(1, "entry %s\n", pc ? "PC_MENU_ENTRY_BRANCH_TEMPLATE" : "UI_WEAPON_MENU_ENTRY_BRANCH_TEMPLATE_NEW"); int used = n == g_melee ? 1 : n == g_ranged ? 2 : 0; if (used) { Say(1, "default list %d\n", offset + i); g_last[used - 1] = (long*)e; if (g_pictures) { Say(1, "icon\npicture icon%d %d\nchild entry%d icon%d\nend icon%d\n", e, 11 * n, e, e, e); g_icon[used - 1] = (long*)e; } }
        if (pc) Say(1, "find parent\n"); Say(1, "selected entry%d 2000 (long %d, entry%d, text %d%s)\nunselected entry%d 2015 (entry%d)\nselected entry%d 2001 (long %d, %s, entry%d%s)\nunselected entry%d 2016 (entry%d)\n", e, n, e, pc ? 1 : 2, frame, e, e, e, n, view, e, frame, e, e);
        Say(1, "visible entry%d 2004 (long %d, entry%d, counted title, counted augment, bool %d, counted %s%s)\nscroll list entry%d\nthing entry%d %d\nui entry%d entry%d\n", e, n, e, usable, wield, frame, e, e, n, e, e); Say(1, "action 2004 ends\naction 2016 ends\naction 2001 ends\naction 2015 ends\naction 2000 ends\nend entry%d\n", e); }
}
static void WeaponTest(Construct* construct, bool pc, int turns)
{
    int i; for (i = 0; i < 0x9c; ++i) g_menu[i] = (void*)None; for (i = 0; i < 0xa0; ++i) g_list[i] = (void*)None; for (i = 0; i < 0x10; ++i) g_of_def[i] = (void*)None; g_menu[0] = (void*)EndMenu; g_menu[67] = (void*)Selected; g_menu[152] = (void*)Unselected; g_menu[153] = (void*)Visible; g_menu[150] = (void*)ThingParam; g_menu[151] = (void*)UIParam; g_menu[59] = (void*)Child; g_menu[145] = (void*)Picture; g_list[158] = (void*)Default; g_list[152] = (void*)Scroll; g_parent[3] = (void*)Find; g_of_def[1] = (void*)EndDef; g_of_def[14] = (void*)SubInfo; int entries = 0, used = 0;
    for (int turn = 0; turn < turns; ++turn) {
        int n = Random(7), m[2] = { 0, 0 }; long items[7][2], group[2][7][2]; for (i = 1; i < 9; ++i) { g_class[i] = Random(4); g_type[i] = 2 + Random(3); } for (i = 0; i < n; ++i) { items[i][0] = 1 + Random(8); items[i][1] = Random(99); } bool melee = n && g_class[items[0][0]] < 3; for (i = 0; i < n; ++i) { int k = !(melee ? g_class[items[i][0]] == 1 : g_type[items[i][0]] == 3); memcpy(group[k][m[k]++], items[i], 8); }
        g_makes = g_id = g_strings = g_defs = g_actions = g_wields = g_at[0] = g_at[1] = g_entry = 0; g_text[0][0] = g_text[1][0] = 0; g_last[0] = g_last[1] = g_icon[0] = g_icon[1] = 0; g_melee = Random(6) ? 1 + Random(8) : 0; g_ranged = Random(6) ? 1 + Random(8) : 0; g_pictures = Random(4) != 0; g_hero = Random(3) != 0; static long hero[4], part[4]; bool may = Random(2) != 0; hero[3] = may ? 0x7701 : 0x7700; part[0] = 0x29; part[1] = (long)hero; for (i = 2; i < 0x80; ++i) g_raw[i] = 0x55555555; g_raw[1] = (long)g_thing; g_thing[0x11] = (long)part; g_thing[0x12] = (long)(part + (g_hero ? 2 : 0));
        long *parent = Make("parent", 0, g_parent), *list = Make("list", 0, g_list), *view = Random(4) ? Make("view", 0, g_menu) : 0; g_frame = Make("frame", 0, g_menu); FreshHeap(); Counted title = Hold(Make("title", 0, g_menu), 5), augment = Hold(Make("augment", 0, g_menu), 7); Vec v = { (char*)items, (char*)(items + n), (char*)(items + n) };
        construct(g_raw, 0, &v, list, &augment, parent, (void*)0x640, view, 0, 0, &title); const char* vw = view ? "view" : "none";
        if (n) { Say(1, "def %ld\ndef %ld\n", items[0][0], 100 + items[0][0]); for (i = 0; i < n; ++i) Say(1, "def %ld\ndef %ld\n", items[i][0], 100 + items[i][0]); if (!pc) Say(1, "wield %d %s\n", melee, vw); bool usable = !(g_hero && !may); Group(pc, group[0], m[0], 0, vw, usable, melee); Group(pc, group[1], m[1], melee ? m[0] : m[1], vw, usable, melee); if (pc) Say(1, "end wield%d\n", n); else Say(1, "end wield\n"); }
        if (strcmp(g_text[0], g_text[1])) { const char *a = g_text[0], *b = g_text[1]; while (*a == *b) { ++a; ++b; } while (a > g_text[0] && a[-1] != '\n') { --a; --b; } printf("turn %d: %.*s, not %.*s\n", turn, (int)strcspn(a, "\n"), a, (int)strcspn(b, "\n"), b); ++g_fails; }
        CHECK(!g_strings && !g_defs && !g_actions && !g_wields && title.Info->Uses == 5 && augment.Info->Uses == 7); free(title.Info); free(augment.Info); HeapIsEmpty(); long none = 0x55555555; for (i = 0; i < 2; ++i) { int at = 0x18c / 4 - i; CHECK(g_raw[at] == (g_last[i] ? (long)Named("entry", (int)g_last[i]) : none) && g_raw[at - 2] == (g_icon[i] ? (long)Named("icon", (int)g_icon[i]) : none) && g_raw[at + 2] == (g_last[i] ? (long)list : none)); used += g_last[i] != 0; } entries += n; if (g_fails) break;
    }
    CHECK(g_fails || (entries > 2 * turns && used > turns / 4));
}
extern "C" void __cdecl NeverCalled() { printf("a function ran that no path of this test reaches\n"); exit(2); }       // class table entries and the like: the names only have to exist
#pragma comment(linker, "/alternatename:??0CDeletion@NUISystem@@QAE@ABV01@@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:??0CDeletion@NUISystem@@QAE@XZ=_NeverCalled")
#pragma comment(linker, "/alternatename:??4CWideString@@QAEABV0@ABV0@@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:??H@YI?AVCWideString@@ABV0@0@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:??YCWideString@@QAEABV0@ABV0@@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?GFIntToWideString@@YI?AVCWideString@@J@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?Get@CGameDefinitionManager@@SIAAV1@XZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?GetAllItems@CTCInventoryBase@NInventory@@QBEXAAV?$vector@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@std@@@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?GetDamage@CTCWeapon@@QBEMXZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?GetDescription@CTCInventoryItem@@SI?AVCWideString@@J@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?GetDetails@CTCInventoryItem@@SI?AVCWideString@@J@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?GetGlobalIndexFromClassIndex@CDefinitionManager@@QBEJABVCCharString@@J@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?GetInstance@CManager@NUISystem@@SIPAV12@XZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?GetTextBySymbol@CDataBank@NGameText@@QBE?BVCWideString@@ABVCCharString@@@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?GetXString@CTCInventoryStats@@SI?AVCWideString@@XZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?IsAugmentation@CTCInventoryItem@@SI_NJ@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_NeverCalled")
#pragma comment(linker, "/alternatename:?ToCharString@CWideString@@QBE?AVCCharString@@XZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?_M_insert@?$_Rb_tree@W4EObjectAugmentationType@@U?$pair@$$CBW4EObjectAugmentationType@@J@std@@U?$_Select1st@U?$pair@$$CBW4EObjectAugmentationType@@J@std@@@3@U?$less@W4EObjectAugmentationType@@@3@V?$allocator@U?$pair@$$CBW4EObjectAugmentationType@@J@std@@@3@@std@@AAE?AU?$_Rb_tree_iterator@U?$pair@$$CBW4EObjectAugmentationType@@J@std@@U?$_Nonconst_traits@U?$pair@$$CBW4EObjectAugmentationType@@J@std@@@2@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@$$CBW4EObjectAugmentationType@@J@2@0@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:@Grow@28=?_M_insert_overflow@?$vector@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@std@@IAEXPAU?$pair@JJ@2@ABU32@ABU__false_type@2@I_N@Z")
extern "C" void __fastcall PushBack(Vec* self, void*, const Pair8* x);
#pragma comment(linker, "/alternatename:@PushBack@12=?push_back@?$vector@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@std@@QAEXABU?$pair@JJ@2@@Z")
extern "C" Construct Entries; extern "C" const Pair8* __fastcall Place(const Vec* self, void*, const int* key);
#pragma comment(linker, "/alternatename:@Entries@44=?ConstructWeaponItemEntriesPC@CTCInventoryWeapons@@AAEXAAV?$vector@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@std@@PAVCList@NUISystem@@AAV?$CCountedPointer@VCComponent@NUISystem@@@@PAVCComponent@5@PAVCManager@5@PAVCViewport@5@AAV?$CDefPointer@$$CBVCUIMiscThingsDef@NUISystem@@@@M2@Z")
#pragma comment(linker, "/alternatename:@Place@12=?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QBEPBU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z")
int Run()
{
    GrowthTest(); for (int turn = 0; turn < 500; ++turn) { FreshHeap(); Vec v = { 0, 0, 0 }; Pair8 key[40]; int n = Random(40), i; for (i = 0; i < n; ++i) { key[i] = NewPair(); PushBack(&v, 0, &key[i]); } CHECK(Length(&v) == n && (!n || !memcmp(v.First, key, 8 * n))); free(v.First); HeapIsEmpty(); }
    for (int round = 0; round < 3000; ++round) { Pair8 p[12]; int n = Random(12), i, k = 0, want = 0; for (i = 0; i < n; ++i) { k += 1 + Random(3); p[i].Key = k; p[i].Value = 0; } int key = Random(40) - 2; while (want < n && p[want].Key < key) ++want; Vec v = { (char*)p, (char*)(p + n), (char*)(p + 12) }; CHECK(Place(&v, 0, &key) == p + want); }
    WeaponTest(Entries, true, 3000);
    printf(g_fails ? "005c9a95_TEST FAIL\n" : "005c9a95_TEST PASS\n");
    return g_fails ? 1 : 0;
}
}
#include <process.h>
int main() { int result = BehaviourTest::Run(); fflush(stdout); _exit(result); }       // without the destructors of the constants: they have no text
