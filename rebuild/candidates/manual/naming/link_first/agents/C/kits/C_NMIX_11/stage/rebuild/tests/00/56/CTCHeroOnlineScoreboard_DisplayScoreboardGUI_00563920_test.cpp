// Behaviour test for 0x00563920: CTCHeroOnlineScoreboard::DisplayScoreboardGUI()
// The early ways out, the empty scoreboard, and one activity with a record of a clan member and one of a stranger: every component that is made, what it shows, where it is put and in which order. All strings and counted pointers are given back.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
struct Str { const unsigned short* First; const unsigned short* Last; char Text[64]; }; static Str g_str[60]; static int g_strs, g_live, g_held;
static Str* Intern(const char* s) { int i; for (i = 0; i < g_strs; ++i) if (!strcmp(g_str[i].Text, s)) return g_str + i; Str* r = g_str + g_strs++; strcpy(r->Text, s); unsigned short* w = (unsigned short*)malloc(2 * strlen(s) + 2); for (i = 0; s[i]; ++i) w[i] = (unsigned char)s[i]; r->First = w; r->Last = w + strlen(s); return r; }
static void New(Str** p, const char* s) { *p = Intern(s); ++g_live; }
static void LogF(const char* f, const char* a = "", const char* b = "", const char* c = "") { char s[200]; sprintf(s, f, a, b, c); Log(s); }
extern "C" void* __fastcall MakeText(Str** p, void*, const char* s, long n) { CHECK(n == -1); New(p, s); return p; }
extern "C" void __fastcall EndText(Str** p) { CHECK(*p != 0); --g_live; }
extern "C" void* __fastcall MakeWide(Str** p, void*, const unsigned short* s) { char b[64]; int i; for (i = 0; s[i]; ++i) b[i] = (char)s[i]; b[i] = 0; New(p, b); return p; }
extern "C" void* __fastcall EmptyWide(Str** p) { New(p, ""); return p; }
extern "C" void* __fastcall CopyWide(Str** p, void*, Str** q) { *p = *q; ++g_live; return p; }
extern "C" void* __fastcall AssignWide(Str** p, void*, Str** q) { *p = *q; return p; }
extern "C" void* __fastcall AddWide(Str** p, void*, Str** q) { char b[64]; sprintf(b, "%s%s", (*p)->Text, (*q)->Text); *p = Intern(b); return p; }
extern "C" void* __fastcall AddChars(Str** p, void*, const unsigned short* s) { char b[64]; int n = strlen(strcpy(b, (*p)->Text)); while (*s) b[n++] = (char)*s++; b[n] = 0; *p = Intern(b); return p; }
extern "C" void* __fastcall ToWide(Str** p, void*, Str** result) { *result = *p; ++g_live; return result; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeText@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@EndText@4")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@PBG@Z=@MakeWide@12")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@XZ=@EmptyWide@4")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@ABV0@@Z=@CopyWide@12")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=@EndText@4")
#pragma comment(linker, "/alternatename:??4CWideString@@QAEABV0@ABV0@@Z=@AssignWide@12")
#pragma comment(linker, "/alternatename:??YCWideString@@QAEABV0@ABV0@@Z=@AddWide@12")
#pragma comment(linker, "/alternatename:??YCWideString@@QAEABV0@PBG@Z=@AddChars@12")
#pragma comment(linker, "/alternatename:?ToWideString@CCharString@@QBE?AVCWideString@@XZ=@ToWide@12")
struct Component { void** Table; void** Observer; char Rest[0x174]; long Texture[2]; char Id[4]; };
static void* g_text[170]; static void* g_list[170]; static void* g_observer[4]; static Component g_made[30], g_screen, g_frame, g_menu, g_message, g_entryText, g_mouse; static int g_count; static char g_manager;
static Component* Named(Component* c, const char* id, void** table) { c->Table = table; c->Observer = g_observer; strcpy(c->Id, id); return c; }
static Component* Add(void** table) { char id[2]; id[0] = (char)('a' + g_count); id[1] = 0; return Named(g_made + g_count++, id, table); }
extern "C" void* __fastcall Create(void* m, void*, Str** name, long flag) { CHECK(m == &g_manager && (flag & 0xff) == 0); Component* c = Add(!strcmp((*name)->Text, "PC_SUB_LIST") ? g_list : g_text); LogF("%s=%s", c->Id, (*name)->Text + 3); return c; }
extern "C" void* __fastcall CreateEntry(void* m, void*, Str** text, float a, float b, Str** shape, float c, Str* none, float d, Str* button)
{
    CHECK(m == &g_manager && a == 0.0f && b == 1.0f && c == 0.0f && d == 0.0f && !strcmp((*shape)->Text, "PC_MENU_ENTRY_TEMPLATE") && !none->Text[0] && !strcmp(button->Text, "PC_BUTTON_BASTARD")); EndText(&none); EndText(&button); Component* e = Add(g_text); LogF("%s=entry(%s)", e->Id, (*text)->Text); return e;
}
extern "C" void* __fastcall GetManager() { return &g_manager; }
#pragma comment(linker, "/alternatename:?CreateComponent@CManager@NUISystem@@QAEPAVCComponent@2@ABVCCharString@@_N@Z=@Create@16")
#pragma comment(linker, "/alternatename:?CreateMenuEntryComponent@CManager@NUISystem@@QAEPAVCComponent@2@ABVCWideString@@MMABVCCharString@@MV5@MV5@@Z=@CreateEntry@40")
#pragma comment(linker, "/alternatename:?GetInstance@CManager@NUISystem@@SIPAV12@XZ=@GetManager@0")
static void __fastcall Wrong(void*) { printf("unexpected virtual call\n"); exit(1); }
static void* __fastcall FindChild(Component* c, void*, Str* name) { LogF("%s?%s", c->Id, name->Text); EndText(&name); return c == &g_screen ? &g_frame : &g_entryText; }
static void __fastcall SetWide(Component* c, void*, Str** s, long a, long b) { CHECK((a & 0xff) == 1 && (b & 0xff) == 1); LogF("%s:%s", c->Id, (*s)->Text); }
static void __fastcall SetChars(Component* c, void*, Str** s, long a, long b) { CHECK((a & 0xff) == 1 && (b & 0xff) == 1); LogF("%s:'%s'", c->Id, (*s)->Text); }
static void __fastcall AddFixed(Component* c, void*, Component** d) { LogF("%s(%s", c->Id, (*d)->Id); }
static void __fastcall AddPosition(Component* c, void*, Component* d) { LogF("%s+%s", c->Id, d->Id); }
static void __fastcall AddChild(Component* c, void*, Component** d) { LogF("%s<%s", c->Id, (*d)->Id); }
static void __fastcall AddDynamic(Component* c, void*, Component** d) { LogF("%s<<%s", c->Id, (*d)->Id); }
static void __fastcall AddScroll(Component* c, void*, Component** d) { LogF("%s[%s", c->Id, (*d)->Id); }
static void __fastcall AddScrollDynamic(Component* c, void*, Component** d) { LogF("%s[[%s", c->Id, (*d)->Id); }
static void __fastcall Number(Component* c, void*, unsigned long n) { char b[12]; sprintf(b, "%lu", n); LogF("%s#%s", c->Id, b); }
static void __fastcall Width(Component* c, void*, float n) { char b[12]; sprintf(b, "%g", n); LogF("%s~%s", c->Id, b); }
static void __fastcall State(Component* c, void*, long n) { CHECK(c == &g_message && n == 0); Log("idle"); }
static void __fastcall Colour(Component* c, void*, const long* colour, float n, long b) { CHECK(c == &g_mouse && *colour == -1 && n == 1.0f && (b & 0xff) == 0); Log("colour"); }
static void __fastcall Observe(void** o, void*, long n) { CHECK(o == (void**)&g_mouse.Observer && n == 0x19); Log("observe"); }
static long* g_state; static void __fastcall Event(void** o, void*, long n) { CHECK(o == (void**)&g_menu.Observer && n == 4); *g_state = 9; Log("select"); }
static long g_action[4]; void* __cdecl operator new(unsigned int size) { CHECK(size == 0x10); return g_action; }
extern "C" void* __fastcall MakeAction(void* p) { CHECK(p == g_action); return p; }
extern "C" void __fastcall PushParam(void* p, void*, void** x) { CHECK(p == g_action + 1 && *x == (char*)g_made + 0x18); Log("param"); }
static void __fastcall OnInactive(Component* c, void*, long** a) { CHECK(*a == g_action && g_action[0] == 0x15); LogF("%s!", c->Id); }
extern "C" void* __fastcall Hold(void** p, void*, void* data) { p[0] = data; p[1] = 0; ++g_held; return p; }
extern "C" void __fastcall Drop(void** p) { CHECK(p[0] != 0); --g_held; }
extern "C" void* __fastcall SetTexture(long* p, void*, long* q) { CHECK(p == g_made[g_count - 1].Texture && q[0] == 0x77); LogF("%s*", g_made[g_count - 1].Id); return p; }
#pragma comment(linker, "/alternatename:??0CAction@NUISystem@@QAE@XZ=@MakeAction@4")
#pragma comment(linker, "/alternatename:?push_back@?$list@PAVCActionParam@NUISystem@@V?$allocator@PAVCActionParam@NUISystem@@@std@@@std@@QAEXABQAVCActionParam@NUISystem@@@Z=@PushParam@12")
#pragma comment(linker, "/alternatename:??0?$CCountedPointer@VCAction@NUISystem@@@@QAE@PAVCAction@NUISystem@@@Z=@Hold@12")
#pragma comment(linker, "/alternatename:??0?$CCountedPointer@VCComponent@NUISystem@@@@QAE@PAVCComponent@NUISystem@@@Z=@Hold@12")
#pragma comment(linker, "/alternatename:??1?$CCountedPointer@VCAction@NUISystem@@@@QAE@XZ=@Drop@4")
#pragma comment(linker, "/alternatename:??1?$CCountedPointer@VCComponent@NUISystem@@@@QAE@XZ=@Drop@4")
#pragma comment(linker, "/alternatename:??4?$CCountedPointer@VCTexture@@@@QAEAAV0@ABV0@@Z=@SetTexture@12")
struct Record { float Score; Str* Holder; }; struct Node { long Color; Node* Parent; Node* Left; Node* Right; long Key; Record* First; Record* Last; Record* End; }; struct Member { Member* Next; Member* Prev; Str* Name; long Id; Str* Text; };
static char g_self[0x80], g_inventory[0x220], g_thing[0x60]; static long g_map[2]; static Node g_tree, g_node[2]; static Record g_record[2]; static Member g_members, g_alice; static Str* g_info[39][4]; static bool g_empty; static long g_bank[1]; static long g_game[6];
extern "C" { long* g_gamePointer = g_game; }
extern "C" char __fastcall IsEmpty(void* p) { CHECK(p == g_self); return g_empty; }
extern "C" void __fastcall ShowError(void* p, void*, Str** s) { CHECK(p == g_self); LogF("error(%s)", (*s)->Text); }
extern "C" void* __fastcall SymbolText(void* p, void*, Str** result, Str** s) { CHECK(p == g_bank); char b[64]; sprintf(b, "<%s>", (*s)->Text); New(result, b); return result; }
extern "C" void* __fastcall ActivityName(void* p, void*, Str** result, const long* a) { CHECK(p == g_self); char b[20]; sprintf(b, "act%ld", *a); New(result, b); return result; }
extern "C" void* __fastcall ScoreText(void* p, void*, Str** result, float n) { CHECK(p == g_info[2]); char b[20]; sprintf(b, "%g", n); New(result, b); return result; }
extern "C" void* __fastcall Index(void* p, void*, const long* key) { CHECK(p == g_self + 0x44 && (*key == 2 || *key == 5)); return &g_node[*key == 5].First; }
extern "C" void* __fastcall Image(void* p, void*, long* result, Str** s, long id) { CHECK(p == g_self); char b[12]; sprintf(b, "%ld", id); LogF("%s(%s)", (*s)->Text, b); result[0] = 0x77; result[1] = 0; return result; }
#pragma comment(linker, "/alternatename:?IsScoreboardEmpty@CTCHeroOnlineScoreboard@@QAE_NXZ=@IsEmpty@4")
#pragma comment(linker, "/alternatename:?DisplayErrorMessage@CTCHeroOnlineScoreboard@@QAEXABVCWideString@@@Z=@ShowError@12")
#pragma comment(linker, "/alternatename:?GetTextBySymbol@CDataBank@NGameText@@QBE?BVCWideString@@ABVCCharString@@@Z=@SymbolText@16")
#pragma comment(linker, "/alternatename:?ActivityEnumToCharString@CTCHeroOnlineScoreboard@@AAE?AVCCharString@@ABW4EOnlineScoreboardActivity@1@@Z=@ActivityName@16")
#pragma comment(linker, "/alternatename:?GetScoreAsString@CActivity@CTCHeroOnlineScoreboard@@QAE?AVCWideString@@M@Z=@ScoreText@16")
#pragma comment(linker, "/alternatename:??A?$map@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@V?$vector@U?$pair@MVCWideString@@@std@@V?$allocator@U?$pair@MVCWideString@@@std@@@2@@std@@U?$less@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@@4@V?$allocator@U?$pair@$$CBW4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@V?$vector@U?$pair@MVCWideString@@@std@@V?$allocator@U?$pair@MVCWideString@@@std@@@2@@std@@@std@@@4@@std@@QAEAAV?$vector@U?$pair@MVCWideString@@@std@@V?$allocator@U?$pair@MVCWideString@@@std@@@2@@1@ABW4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@@Z=@Index@12")
#pragma comment(linker, "/alternatename:?GetCachedImage@CTCHeroOnlineScoreboard@@AAE?AV?$CCountedPointer@VCTexture@@@@ABVCWideString@@J@Z=@Image@20")
#pragma comment(linker, "/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_g_gamePointer")
extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?DisplayScoreboardGUI@CTCHeroOnlineScoreboard@@AAEXXZ")
static Node g_pictures;
static void Reset(bool inventory, long menu, bool screen, bool empty)
{
    int i; memset(g_self, 0, sizeof g_self); g_empty = empty; g_count = 0; At<void*>(g_self, 4) = g_thing; At<long>(g_thing, 0x20) = inventory ? 1 << 17 : ~(1 << 17); g_map[0] = 17; g_map[1] = (long)g_inventory; At<void*>(g_thing, 0x44) = g_map; At<void*>(g_thing, 0x48) = g_map + 2; At<long>(g_inventory, 0x21C) = menu; At<void*>(g_inventory, 0x214) = Named(&g_mouse, "P", g_text);
    Node* picture = (Node*)malloc(0x1C); memset(picture, 0, 0x1C); g_pictures.Parent = g_pictures.Left = g_pictures.Right = picture; picture->Parent = &g_pictures; At<void*>(g_self, 0x10) = &g_pictures; At<long>(g_self, 0x14) = 1;
    At<void*>(g_self, 0x28) = g_info; for (i = 0; i < 39; ++i) g_info[i][1] = Intern("wrong"); g_info[2][1] = Intern("about"); At<Str*>(g_self, 0x3C) = Intern("Clan"); At<void*>(g_self, 0x40) = &g_members; g_members.Next = g_members.Prev = &g_alice; g_alice.Next = g_alice.Prev = &g_members; g_members.Id = 77; g_alice.Name = Intern("Alice"); g_alice.Id = 11; g_alice.Text = Intern("Leader");
    At<void*>(g_self, 0x44) = &g_tree; g_tree.Parent = &g_node[1]; g_node[1].Key = 5; g_node[1].Left = &g_node[0]; g_node[0].Key = 2; g_node[0].First = g_record; g_node[0].Last = g_record + 2; g_record[0].Score = 9.5f; g_record[0].Holder = g_alice.Name; g_record[1].Score = 3.0f; g_record[1].Holder = Intern("Zed");
    At<long>(g_self, 0x50) = 7; g_state = (long*)(g_self + 0x50); At<long>(g_self, 0x54) = 3; At<void*>(g_self, 0x58) = screen ? Named(&g_screen, "S", g_text) : 0; At<void*>(g_self, 0x5C) = Named(&g_menu, "M", g_text); At<void*>(g_self, 0x64) = Named(&g_message, "X", g_text); Named(&g_frame, "F", g_text); Named(&g_entryText, "T", g_text); g_game[5] = (long)g_bank;
}
static void Kept(bool idle) { CHECK(g_live == 0 && g_held == 0); CHECK(At<long>(g_self, 0x50) == 0 && At<long>(g_self, 0x54) == (idle ? 3 : 100) && At<void*>(g_self, 0x5C) == (idle ? &g_menu : 0)); CHECK(At<long>(g_self, 0x14) == 0 && g_pictures.Parent == 0 && g_pictures.Left == &g_pictures && g_pictures.Right == &g_pictures); }
int main()
{
    int i; for (i = 0; i < 170; ++i) g_text[i] = g_list[i] = (void*)Wrong; for (i = 0; i < 4; ++i) g_observer[i] = (void*)Wrong; g_observer[1] = (void*)Event; g_observer[3] = (void*)Observe;
    g_text[3] = (void*)FindChild; g_text[38] = (void*)Colour; g_text[48] = (void*)State; g_text[59] = (void*)AddChild; g_text[60] = (void*)AddDynamic; g_text[124] = (void*)AddPosition; g_text[144] = (void*)SetWide; g_text[145] = (void*)SetChars; g_text[149] = (void*)Width;
    g_list[70] = (void*)OnInactive; g_list[145] = (void*)AddFixed; g_list[152] = (void*)AddScroll; g_list[153] = (void*)AddScrollDynamic; g_list[156] = (void*)Number;
    Reset(false, 8, true, false); Function(g_self); EXPECT(""); Kept(true); Reset(true, 7, true, false); Function(g_self); EXPECT(""); Kept(true); Reset(true, 8, false, false); Function(g_self); EXPECT(""); Kept(true);
    Reset(true, 8, true, true); Function(g_self); EXPECT("colour observe idle error(<TEXT_GUI_MENU_CLAN_EMPTY>) "); Kept(true);
    Reset(true, 8, true, false); Function(g_self); Kept(false);
    EXPECT("colour observe idle a=SUB_LIST S?PC_UI_SCOREBOARD1_FRAME b=TITLE b:Clan a(b F+b param a! M<<a a#39 "
        "c=entry(act2) c?MENU_ENTRY_TEXT T~230 d=SCORE_TEXT d:9.5 e=SCORE_HOLDER_TEXT e:Alice e~100 f=SCORE_BUTTON f<d f<e c<f g=SUBTITLE g:act2 c<g F+g h=SCORE_DESCRIPTION h:'about' c<h F+h i=SUB_LIST j=TITLE j:<act2> <TEXT_GUI_SCOREBOARD_RECORDS> i(j F+j i#2 "
        "k=entry(9.5) l=SCORE_HOLDER_TEXT l:Alice k<l l~100 m=SUBTITLE m:Alice k<m F+m n=SCORE_DESCRIPTION n:Leader k<n F+n o=CLAN_IMAGE MemberData(11) o* k<o F+o i[k "
        "p=entry(3) q=SCORE_HOLDER_TEXT q:Zed p<q q~100 r=SUBTITLE r:Zed p<r F+r s=SCORE_DESCRIPTION p<s F+s t=CLAN_IMAGE MemberData(77) t* p<t F+t i[p c<i a[[c select ");
    printf(g_fails ? "00563920_TEST FAIL\n" : "00563920_TEST PASS\n");
    return g_fails ? 1 : 0;
}
