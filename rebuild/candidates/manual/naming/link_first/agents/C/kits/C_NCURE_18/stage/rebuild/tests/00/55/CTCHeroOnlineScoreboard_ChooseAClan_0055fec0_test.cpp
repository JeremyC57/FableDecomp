// Behaviour test for 0x0055FEC0 CTCHeroOnlineScoreboard::ChooseAClan(), linked with the row's object: without an inventory only the picture cache and the connecting message change, with another menu open only the
// state; with menu 8 the clan list is built: title, one entry a clan with its two actions, texts and image, and the clickable parts of the screen are told to observe.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define CHECK2(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); return 1; } } while (0)
extern "C" void* _ReturnAddress(); // compiler intrinsic
#pragma intrinsic(_ReturnAddress)
extern "C" void UnusedSlot()                                                                                // the other entries of the class tables
{
    const unsigned char* r = (const unsigned char*)_ReturnAddress(); printf("FAIL: slot %lx was called that the function does not use, back at %p\n", r[-6] == 0xff ? *(const long*)(r - 4) : (long)r[-1], r); fflush(stdout); exit(3);
}
template <class T> static void Put(void* object, int at, T value) { memcpy((char*)object + at, &value, sizeof value); }
template <class T> static T At(const void* object, int at, T*) { T value; memcpy(&value, (const char*)object + at, sizeof value); return value; }
#define AT(type, object, at) At((object), (at), (type*)0)
static char g_trace[60000]; static int g_live = 0;                                                        // the calls, one a line; strings made and not yet destroyed
static struct { const void* At; char Name[40]; } g_names[2400]; static int g_named = 0;
static void Name(const void* p, const char* name) { for (int i = 0; i < g_named; ++i) if (g_names[i].At == p) { strcpy(g_names[i].Name, name); return; } g_names[g_named].At = p; strncpy(g_names[g_named++].Name, name, 39); }
static const char* Id(const void* p) { if (!p) return "0"; for (int i = g_named; i--; ) if (g_names[i].At == p) return g_names[i].Name;
    static char b[4][60]; static int k = 0; for (int at = 4; at <= 24; at += 20) for (int i = 0; i < g_named; ++i) if (g_names[i].At == (const char*)p - at) { char* s = b[k++ & 3]; sprintf(s, "%s+%d", g_names[i].Name, at); return s; }   // its second or third base
    return "?"; }
static void* Named(const char* name) { for (int i = 0; i < g_named; ++i) if (!strcmp(g_names[i].Name, name)) return (void*)g_names[i].At; return 0; }
static char g_call[4][900]; static int g_depth = -1;                                                       // the call that is being written down
static void P(const char* s) { if (strlen(g_call[g_depth]) + strlen(s) < 890) strcat(g_call[g_depth], s); }
static void B(const char* what) { g_call[++g_depth][0] = 0; P(what); P("("); }
static void B(const void* self, const char* what) { g_call[++g_depth][0] = 0; P(Id(self)); P("."); P(what); P("("); }
static void C() { char* c = g_call[g_depth]; if (c[strlen(c) - 1] != '(') P(", "); }
static void I(const void* p) { C(); P(Id(p)); }
static void N(long n) { char b[16]; sprintf(b, "%ld", n); C(); P(b); }
static void X(unsigned long n) { char b[16]; sprintf(b, "#%08lx", n); C(); P(b); }
static void F(float f) { char b[40]; sprintf(b, "%.5g", f); C(); P(b); }
static void Q(const char* s) { C(); P("'"); P(s ? s : "(null)"); P("'"); }
static void Q(const wchar_t* s) { char b[200]; int i = 0; if (s) for (; s[i] && i < 199; ++i) b[i] = (char)s[i]; b[i] = 0; C(); P("L'"); P(b); P("'"); }
static bool g_show = false;                                                                                // with an argument the calls are printed as they come
static void Say(const char* s) { strcat(g_trace, s); strcat(g_trace, "\n"); if (g_show) { puts(s); fflush(stdout); } }
static long Answer(const char* call);                                                                       // what a call gives back; below
static long E() { P(")"); if (g_show) { puts(g_call[g_depth]); fflush(stdout); } if (strlen(g_trace) + strlen(g_call[g_depth]) < 59000) { strcat(g_trace, g_call[g_depth]); strcat(g_trace, "\n"); } long r = Answer(g_call[g_depth]); --g_depth; return r; }
inline void* __cdecl operator new(size_t, void* at) { return at; }
template <class T> struct TText { const T* Text; };
template <class T> static TText<T>* Copy(const T* s, size_t n) { TText<T>* t = (TText<T>*)calloc(1, sizeof(void*) + (n + 1) * sizeof(T)); memcpy(t + 1, s, n * sizeof(T)); t->Text = (T*)(t + 1); return t; }
struct CStr { CStr(const char* s, long n = -1) { Data = Copy(s ? s : "", n < 0 ? strlen(s ? s : "") : n); ++g_live; } CStr(const CStr& o) : Data(o.Data) { ++g_live; } ~CStr() { --g_live; } TText<char>* Data; };
struct CWide { CWide(const wchar_t* s) { Data = Copy(s ? s : L"", wcslen(s ? s : L"")); ++g_live; } CWide(const CWide& o) : Data(o.Data) { ++g_live; } ~CWide() { --g_live; } TText<wchar_t>* Data; };
static const char* Text(const CStr& s) { return s.Data ? s.Data->Text : ""; }
static const wchar_t* Text(const CWide& s) { return s.Data ? s.Data->Text : L""; }
static void Q(const CStr& s) { Q(Text(s)); }
static void Q(const CWide& s) { Q(Text(s)); }
struct Counted { void* Data; long* Info; }; struct Pair { long First, Second; };
static void __fastcall Dropped(void* data) { B("last reference to"); I(data); E(); }
static long* Count(void* data) { static long infos[2400][3]; static int n = 0; long* i = infos[n++]; i[0] = 1; i[1] = (long)Dropped; i[2] = (long)data; char b[60]; sprintf(b, "count of %.28s", Id(data)); Name(i, b); return i; }
static void* __fastcall Destroy(void* self, int, long flags) { B(self, "delete"); N(flags); E(); return self; }                 // slot 0 of the class tables
struct Link { Link* Next; Link* Prev; void* Value; };
static void Append(Link* head, void* value) { Link* n = (Link*)calloc(1, sizeof(Link)); n->Value = value; n->Next = head; n->Prev = head->Prev; head->Prev->Next = n; head->Prev = n; }
static Link* NewList() { Link* n = (Link*)calloc(1, sizeof(Link)); n->Next = n->Prev = n; return n; }
static int g_news = 0;
void* __cdecl operator new(size_t size) { void* p = calloc(1, size); char b[24]; sprintf(b, "new%d", ++g_news); Name(p, b); B("new"); N((long)size); E(); return p; }
void __cdecl operator delete(void* p) { if (p) { B("delete"); I(p); E(); } }
struct TreeNode { long Black; TreeNode* Parent; TreeNode* Left; TreeNode* Right; };
static TreeNode* EmptyTree() { TreeNode* h = (TreeNode*)calloc(1, 64); h->Left = h->Right = h; return h; }                 // the header of an empty map or set
struct Ui { void** Table; char Raw[0x2fc]; };                                                               // a component: its class table and room for the members the function reads
static Ui g_ui[500]; static int g_uis = 0;
static void __fastcall ObserveEvent(char* self, int, long event) { B(self - 4, "ObserveEvent"); N(event); E(); }       // slot 3 of the table at +4
static void* g_observer[8] = { (void*)UnusedSlot, (void*)UnusedSlot, (void*)UnusedSlot, (void*)ObserveEvent, (void*)UnusedSlot, (void*)UnusedSlot, (void*)UnusedSlot, (void*)UnusedSlot };
static Ui* Make(void** table, const char* name)                                                             // a second component of one name gets a number
{
    char b[60]; strncpy(b, name, 36); b[36] = 0; for (int k = 2; Named(b); ++k) { strncpy(b, name, 36); b[36] = 0; sprintf(b + strlen(b), "#%d", k); }
    Ui* u = &g_ui[g_uis++]; u->Table = table; Put(u, 4, (void*)g_observer); Put(u, 8, EmptyTree()); Name(u, b);
    return u;
}
static char g_manager[0x100];
static Ui* Self(const char* call) { char b[60]; int n = strcspn(call, "."); memcpy(b, call, n); b[n] = 0; return (Ui*)Named(b); }          // whose function it was
static void* Argument(const char* call) { char b[60]; const char* q = strchr(call, '(') + 1; int n = strcspn(q, ",)"); memcpy(b, q, n); b[n] = 0; return Named(b); }   // its first argument, a pointer
static void Param(long* p)                                                                                    // an action parameter: its object, or type word and a text, an object or a number
{
    if (!p || strchr(Id(p), '+')) { P(Id(p)); return; } char b[24]; sprintf(b, "%ld:", p[1]); P(b);
    if (p[1] == 4) { const wchar_t* t = Text(*(CWide*)(p + 2)); char c[2] = { 0, 0 }; while (*t) { c[0] = (char)*t++; P(c); } } else if (*Id((void*)p[2]) != '?') P(Id((void*)p[2])); else { sprintf(b, "%ld", p[2]); P(b); }
}
static void Act(long* a)                                                                                      // an action: its type and parameters (type word, then a text, an object or a number)
{
    I(a); if (!a) return; char b[24]; sprintf(b, "{%ld", a[0]); P(b);
    for (int l = 1; l < 3; ++l) { Link* h = (Link*)a[l]; if (h) for (Link* n = h->Next; n != h; n = n->Next) { if (l == 2) P(" reply"); P(" "); Param((long*)n->Value); } }
    P("}");
}
static bool Is(const char* call, const char* what) { const char* d = strchr(call, '.'); size_t n = strlen(what); return d && !strncmp(d + 1, what, n) && d[n + 1] == '('; }
static void* g_CComponent[200];
static void* g_CManager[200];
static void* g_CList[200];
static void* g_CText[200];
static void* g_CSprite[200];
static void** Kind(const char* name) { if (!strncmp(name, "PC_SCOREBOARD_CLANS_LIST", 24)) return g_CList; if (!strncmp(name, "PC_TITLE", 8)) return g_CText; if (!strncmp(name, "PC_SUBTITLE", 11)) return g_CText; if (!strncmp(name, "PC_SCORE_DESCRIPTION", 20)) return g_CText; if (!strncmp(name, "PC_CLAN_IMAGE", 13)) return g_CSprite; return g_CComponent; }
struct SComponent { long Type; void* Component; };
static char g_thing[0xc0];                                                                                  // type bits of the components +0x20, their map +0x44
static void Give(char* thing, long type, SComponent* map, int count) { thing[0x20 + type / 8] |= 1 << (type & 7); Put(thing, 0x44, map); Put(thing, 0x48, map + count); }
static char g_board[0x68], g_texture[2][4];
static Ui* Child(const char* call)                                                                            // the part a FindChild call names, made on first use
{
    char b[60]; const char* q = strchr(call, 39) + 1; int n = strcspn(q, "'"); if (n > 38) n = 38; memcpy(b, q, n); b[n] = 0; void* p = Named(b); return p ? (Ui*)p : Make(g_CComponent, b);
}
static void* __fastcall GetComponents(void* inventory) { return (char*)inventory + 0x0c; }
static void Clan(Link* clans, const wchar_t* name, long id, const wchar_t* text)                                 // Name, ClanID, Description of a list node
{
    Append(clans, 0); Link* n = (Link*)calloc(1, sizeof(Link) + 24); Link* old = clans->Prev; n->Next = clans; n->Prev = old->Prev; old->Prev->Next = n; clans->Prev = n; new (&n->Value) CWide(name); Put(&n->Value, 4, id); new ((char*)&n->Value + 8) CWide(text);
}
// stand-ins: outside functions first, then the class-table slots
extern "C" void* __fastcall M0_fill_n(void** first, unsigned int n, void* const& value) { for (; n; --n) *first++ = value; return first; }
extern "C" void* __fastcall M1_CCountedPointer(Counted* self, int, void* data) { self->Data = data; self->Info = data ? Count(data) : 0; return self; }
extern "C" void* __fastcall M2_CCountedPointer(Counted* self, int, void* data) { self->Data = data; self->Info = data ? Count(data) : 0; return self; }
extern "C" void* __fastcall M3_CAction(long* self) { self[0] = -1; self[1] = (long)NewList(); self[2] = (long)NewList(); return self; }
extern "C" void* __fastcall M4_CCharString(CStr* self, int, const char* text, long length) { new (self) CStr(text, length); return self; }
extern "C" void* __fastcall M5_CWideString(CWide* self, int, const CWide& other) { new (self) CWide(other); return self; }
extern "C" void* __fastcall M6_CWideString(CWide* self, int, const wchar_t* text) { new (self) CWide(text); return self; }
extern "C" void __fastcall M7_CCharString(CStr* self) { self->~CStr(); }
extern "C" void __fastcall M8_CWideString(CWide* self) { self->~CWide(); }
extern "C" void* __fastcall M11_CreateComponent(void* self, int, const CStr& name, bool b) { Ui* u = Make(Kind(Text(name)), Text(name)); B(self, "CreateComponent"); Q(name); N(b); E(); return u; }
extern "C" void* __fastcall M12_CreateMenuEntryComponent(void* self, int, const CWide& text, float a, float b, const CStr& c, float d, CStr e, float f, CStr g) { Ui* u = Make(g_CComponent, "entry"); B(self, "CreateMenuEntryComponent"); Q(text); F(a); F(b); Q(c); F(d); Q(e); F(f); Q(g); E(); return u; }
extern "C" void* __fastcall M13_GetCachedImage(void* self, int, void* r, const CWide& a0, long a1) { B(self, "GetCachedImage"); Q(a0); N(a1); void* v = (void*)E(); ((void**)r)[0] = v; ((long**)r)[1] = v ? Count(v) : 0; return r; }
extern "C" void* __fastcall M14_GetInstance() { return g_manager; }
extern "C" void* __fastcall M15___copy_trivial(const char* first, const char* last, char* to) { if (last != first) memmove(to, first, last - first); return to + (last - first); }
static void* __fastcall V0_FindChild(void* self, int, CStr a0) { B(self, "FindChild"); Q(a0); return (void*)E(); }
static void __fastcall V1_Initialise(void* self, int) { B(self, "Initialise");  E(); }
static void __fastcall V2_ChangeState(void* self, int, void* a0) { B(self, "ChangeState"); I(a0); E(); }
static void __fastcall V3_ChangeState(void* self, int, long a0, float a1) { B(self, "ChangeState"); N(a0); F(a1); E(); }
static void __fastcall V4_ChangeState(void* self, int, long a0) { B(self, "ChangeState"); N(a0); E(); }
static void __fastcall V5_AddChild(void* self, int, void** a0) { B(self, "AddChild"); I(*a0); E(); }
static void __fastcall V6_AddActionOnBack(void* self, int, void** a0) { B(self, "AddActionOnBack"); Act((long*)*a0); E(); }
static void __fastcall V7_AddPreAction(void* self, int, void** a0) { B(self, "AddPreAction"); Act((long*)*a0); E(); }
static void __fastcall V8_AddPositionChild(void* self, int, void* a0) { B(self, "AddPositionChild"); I(a0); E(); }
static void __fastcall V9_AddObserver(void* self, int, void* a0) { B(self, "AddObserver"); I(a0); E(); }
static void __fastcall V10_AddNonScrollingChild(void* self, int, void** a0) { B(self, "AddNonScrollingChild"); I(*a0); E(); }
static void __fastcall V11_AddScrollingChildAndSetOffsets(void* self, int, void** a0) { B(self, "AddScrollingChildAndSetOffsets"); I(*a0); E(); }
static void __fastcall V12_InitialiseOffsets(void* self, int, long a0) { B(self, "InitialiseOffsets"); N(a0); E(); }
static void __fastcall V13_SetValue(void* self, int, long a0, const CWide& a1, bool a2) { B(self, "SetValue"); N(a0); Q(a1); N(a2); E(); }
static void __fastcall V14_SetValue(void* self, int, const CWide& a0, bool a1, bool a2) { B(self, "SetValue"); Q(a0); N(a1); N(a2); E(); }
static void __fastcall V15_SetValue(void* self, int, const CStr& a0, bool a1, bool a2) { B(self, "SetValue"); Q(a0); N(a1); N(a2); E(); }
static void Fill_CComponent() { for (int i = 0; i < 200; ++i) g_CComponent[i] = (void*)UnusedSlot; g_CComponent[0] = (void*)Destroy; g_CComponent[0xc / 4] = (void*)V0_FindChild; g_CComponent[0xac / 4] = (void*)V1_Initialise; g_CComponent[0xb8 / 4] = (void*)V2_ChangeState; g_CComponent[0xbc / 4] = (void*)V3_ChangeState; g_CComponent[0xc0 / 4] = (void*)V4_ChangeState; g_CComponent[0xec / 4] = (void*)V5_AddChild; g_CComponent[0x110 / 4] = (void*)V6_AddActionOnBack; g_CComponent[0x114 / 4] = (void*)V7_AddPreAction; g_CComponent[0x1f0 / 4] = (void*)V8_AddPositionChild; }
static void Fill_CManager() { for (int i = 0; i < 200; ++i) g_CManager[i] = (void*)UnusedSlot; g_CManager[0] = (void*)Destroy; g_CManager[0x8 / 4] = (void*)V9_AddObserver; }
static void Fill_CList() { for (int i = 0; i < 200; ++i) g_CList[i] = (void*)UnusedSlot; g_CList[0] = (void*)Destroy; g_CList[0xc / 4] = (void*)V0_FindChild; g_CList[0xac / 4] = (void*)V1_Initialise; g_CList[0xb8 / 4] = (void*)V2_ChangeState; g_CList[0xbc / 4] = (void*)V3_ChangeState; g_CList[0xc0 / 4] = (void*)V4_ChangeState; g_CList[0xec / 4] = (void*)V5_AddChild; g_CList[0x110 / 4] = (void*)V6_AddActionOnBack; g_CList[0x114 / 4] = (void*)V7_AddPreAction; g_CList[0x1f0 / 4] = (void*)V8_AddPositionChild; g_CList[0x244 / 4] = (void*)V10_AddNonScrollingChild; g_CList[0x260 / 4] = (void*)V11_AddScrollingChildAndSetOffsets; g_CList[0x270 / 4] = (void*)V12_InitialiseOffsets; }
static void Fill_CText() { for (int i = 0; i < 200; ++i) g_CText[i] = (void*)UnusedSlot; g_CText[0] = (void*)Destroy; g_CText[0xc / 4] = (void*)V0_FindChild; g_CText[0xac / 4] = (void*)V1_Initialise; g_CText[0xb8 / 4] = (void*)V2_ChangeState; g_CText[0xbc / 4] = (void*)V3_ChangeState; g_CText[0xc0 / 4] = (void*)V4_ChangeState; g_CText[0xec / 4] = (void*)V5_AddChild; g_CText[0x110 / 4] = (void*)V6_AddActionOnBack; g_CText[0x114 / 4] = (void*)V7_AddPreAction; g_CText[0x1f0 / 4] = (void*)V8_AddPositionChild; g_CText[0x23c / 4] = (void*)V13_SetValue; g_CText[0x240 / 4] = (void*)V14_SetValue; g_CText[0x244 / 4] = (void*)V15_SetValue; }
static void Fill_CSprite() { for (int i = 0; i < 200; ++i) g_CSprite[i] = (void*)UnusedSlot; g_CSprite[0] = (void*)Destroy; g_CSprite[0xc / 4] = (void*)V0_FindChild; g_CSprite[0xac / 4] = (void*)V1_Initialise; g_CSprite[0xb8 / 4] = (void*)V2_ChangeState; g_CSprite[0xbc / 4] = (void*)V3_ChangeState; g_CSprite[0xc0 / 4] = (void*)V4_ChangeState; g_CSprite[0xec / 4] = (void*)V5_AddChild; g_CSprite[0x110 / 4] = (void*)V6_AddActionOnBack; g_CSprite[0x114 / 4] = (void*)V7_AddPreAction; g_CSprite[0x1f0 / 4] = (void*)V8_AddPositionChild; }
namespace NUISystem { class CComponent; }
namespace std { template<class P, class N, class T> P __fastcall fill_n(P, N, const T&); }
namespace std { template<> NUISystem::CComponent** __fastcall fill_n<NUISystem::CComponent**, unsigned int, NUISystem::CComponent*>(NUISystem::CComponent** first, unsigned int n, NUISystem::CComponent* const& value) { return (NUISystem::CComponent**)((void* (__fastcall*)(void*, unsigned int, const void*))M0_fill_n)(first, n, &value); } }
#pragma comment(linker, "/alternatename:??0?$CCountedPointer@VCAction@NUISystem@@@@QAE@PAVCAction@NUISystem@@@Z=@M1_CCountedPointer@12")
#pragma comment(linker, "/alternatename:??0?$CCountedPointer@VCComponent@NUISystem@@@@QAE@PAVCComponent@NUISystem@@@Z=@M2_CCountedPointer@12")
#pragma comment(linker, "/alternatename:??0CAction@NUISystem@@QAE@XZ=@M3_CAction@4")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@M4_CCharString@16")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@ABV0@@Z=@M5_CWideString@12")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@PBG@Z=@M6_CWideString@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@M7_CCharString@4")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=@M8_CWideString@4")
#pragma comment(linker, "/alternatename:?CreateComponent@CManager@NUISystem@@QAEPAVCComponent@2@ABVCCharString@@_N@Z=@M11_CreateComponent@16")
#pragma comment(linker, "/alternatename:?CreateMenuEntryComponent@CManager@NUISystem@@QAEPAVCComponent@2@ABVCWideString@@MMABVCCharString@@MV5@MV5@@Z=@M12_CreateMenuEntryComponent@40")
#pragma comment(linker, "/alternatename:?GetCachedImage@CTCHeroOnlineScoreboard@@AAE?AV?$CCountedPointer@VCTexture@@@@ABVCWideString@@J@Z=@M13_GetCachedImage@20")
#pragma comment(linker, "/alternatename:?GetInstance@CManager@NUISystem@@SIPAV12@XZ=@M14_GetInstance@0")
#pragma comment(linker, "/alternatename:?__copy_trivial@std@@YIPAXPBX0PAX@Z=@M15___copy_trivial@12")
#pragma comment(linker, "/alternatename:@ChooseAClan@4=?ChooseAClan@CTCHeroOnlineScoreboard@@AAEXXZ")
extern "C" void __fastcall ChooseAClan(void* self);
static long Answer(const char* call)
{
    if (strstr(call, ".GetCachedImage(")) return (long)Named(strstr(call, "41") ? "texture41" : "texture42");
    if (strstr(call, ".FindChild(")) return strstr(call, "SCROLL_LIST_DOWN") ? 0 : (long)Child(call);                // this screen has no such part
    return 0;
}
static const char g_expected[] =
    "last reference to(texture41)\n"
    "delete(count of ?)\n"
    "connecting.ChangeState(0)\n"
    "-- another menu\n"
    "connecting.ChangeState(0)\n"
    "-- the menu\n"
    "connecting.ChangeState(0)\n"
    "manager.CreateComponent('PC_SCOREBOARD_CLANS_LIST', 0)\n"
    "PC_SCOREBOARD_CLANS_LIST.FindChild('PC_UI_SCOREBOARD1_FRAME')\n"
    "manager.CreateComponent('PC_TITLE', 0)\n"
    "PC_TITLE.SetValue(L'TEXT_GUI_MENU_CHOOSE_CLAN', 1, 1)\n"
    "PC_SCOREBOARD_CLANS_LIST.AddNonScrollingChild(PC_TITLE)\n"
    "PC_UI_SCOREBOARD1_FRAME.AddPositionChild(PC_TITLE)\n"
    "manager.CreateComponent('PC_LIST_POSITION_DUMMY', 0)\n"
    "PC_SCOREBOARD_CLANS_LIST.AddNonScrollingChild(PC_LIST_POSITION_DUMMY)\n"
    "PC_LIST_POSITION_DUMMY.AddPositionChild(PC_UI_SCOREBOARD1_FRAME)\n"
    "PC_SCOREBOARD_CLANS_LIST.InitialiseOffsets(2)\n"
    "manager.CreateMenuEntryComponent(L'Heroes', 0, 1, 'PC_MENU_ENTRY_TEMPLATE', 0, '', 0, 'PC_BUTTON_BASTARD')\n"
    "PC_SCOREBOARD_CLANS_LIST.AddScrollingChildAndSetOffsets(entry)\n"
    "new(16)\n"
    "entry.AddActionOnBack(new1{274})\n"
    "new(16)\n"
    "new(12)\n"
    "entry.AddPreAction(new2{3014 4:Heroes entry+24})\n"
    "manager.CreateComponent('PC_SUBTITLE', 0)\n"
    "PC_SUBTITLE.SetValue(L'Heroes', 1, 1)\n"
    "entry.AddChild(PC_SUBTITLE)\n"
    "PC_UI_SCOREBOARD1_FRAME.AddPositionChild(PC_SUBTITLE)\n"
    "manager.CreateComponent('PC_SCORE_DESCRIPTION', 0)\n"
    "PC_SCORE_DESCRIPTION.SetValue(L'The good ones', 1, 1)\n"
    "entry.AddChild(PC_SCORE_DESCRIPTION)\n"
    "PC_UI_SCOREBOARD1_FRAME.AddPositionChild(PC_SCORE_DESCRIPTION)\n"
    "manager.CreateComponent('PC_CLAN_IMAGE', 0)\n"
    "board.GetCachedImage(L'ClanData', 41)\n"
    "entry.AddChild(PC_CLAN_IMAGE)\n"
    "PC_UI_SCOREBOARD1_FRAME.AddPositionChild(PC_CLAN_IMAGE)\n"
    "last reference to(PC_CLAN_IMAGE)\n"
    "delete(count of PC_CLAN_IMAGE)\n"
    "last reference to(PC_SCORE_DESCRIPTION)\n"
    "delete(count of PC_SCORE_DESCRIPTION)\n"
    "last reference to(PC_SUBTITLE)\n"
    "delete(count of PC_SUBTITLE)\n"
    "last reference to(new2)\n"
    "delete(count of new2)\n"
    "last reference to(new1)\n"
    "delete(count of new1)\n"
    "last reference to(entry)\n"
    "delete(count of entry)\n"
    "manager.CreateMenuEntryComponent(L'Bandits', 0, 1, 'PC_MENU_ENTRY_TEMPLATE', 0, '', 0, 'PC_BUTTON_BASTARD')\n"
    "PC_SCOREBOARD_CLANS_LIST.AddScrollingChildAndSetOffsets(entry#2)\n"
    "new(16)\n"
    "entry#2.AddActionOnBack(new4{274})\n"
    "new(16)\n"
    "new(12)\n"
    "entry#2.AddPreAction(new5{3014 4:Bandits entry#2+24})\n"
    "manager.CreateComponent('PC_SUBTITLE', 0)\n"
    "PC_SUBTITLE#2.SetValue(L'Bandits', 1, 1)\n"
    "entry#2.AddChild(PC_SUBTITLE#2)\n"
    "PC_UI_SCOREBOARD1_FRAME.AddPositionChild(PC_SUBTITLE#2)\n"
    "manager.CreateComponent('PC_SCORE_DESCRIPTION', 0)\n"
    "PC_SCORE_DESCRIPTION#2.SetValue(L'The others', 1, 1)\n"
    "entry#2.AddChild(PC_SCORE_DESCRIPTION#2)\n"
    "PC_UI_SCOREBOARD1_FRAME.AddPositionChild(PC_SCORE_DESCRIPTION#2)\n"
    "manager.CreateComponent('PC_CLAN_IMAGE', 0)\n"
    "board.GetCachedImage(L'ClanData', 42)\n"
    "entry#2.AddChild(PC_CLAN_IMAGE#2)\n"
    "PC_UI_SCOREBOARD1_FRAME.AddPositionChild(PC_CLAN_IMAGE#2)\n"
    "last reference to(PC_CLAN_IMAGE#2)\n"
    "delete(count of PC_CLAN_IMAGE#2)\n"
    "last reference to(PC_SCORE_DESCRIPTION#2)\n"
    "delete(count of PC_SCORE_DESCRIPTION#2)\n"
    "last reference to(PC_SUBTITLE#2)\n"
    "delete(count of PC_SUBTITLE#2)\n"
    "last reference to(new5)\n"
    "delete(count of new5)\n"
    "last reference to(new4)\n"
    "delete(count of new4)\n"
    "last reference to(entry#2)\n"
    "delete(count of entry#2)\n"
    "PC_SCOREBOARD_CLANS_LIST.FindChild('SCROLL_LIST_UP')\n"
    "SCROLL_LIST_UP.ObserveEvent(25)\n"
    "PC_SCOREBOARD_CLANS_LIST.FindChild('SCROLL_LIST_DOWN')\n"
    "PC_SCOREBOARD_CLANS_LIST.FindChild('SCROLL_DESCRIPTION_UP')\n"
    "SCROLL_DESCRIPTION_UP.ObserveEvent(25)\n"
    "PC_SCOREBOARD_CLANS_LIST.FindChild('SCROLL_DESCRIPTION_DOWN')\n"
    "SCROLL_DESCRIPTION_DOWN.ObserveEvent(25)\n"
    "PC_SCOREBOARD_CLANS_LIST.FindChild('PC_BACK_CLICKABLE')\n"
    "manager.AddObserver(PC_BACK_CLICKABLE+4)\n"
    "PC_BACK_CLICKABLE.ObserveEvent(25)\n"
    "PC_SCOREBOARD_CLANS_LIST.FindChild('PC_CLOSE_CLICKABLE')\n"
    "manager.AddObserver(PC_CLOSE_CLICKABLE+4)\n"
    "PC_CLOSE_CLICKABLE.ObserveEvent(25)\n"
    "PC_SCOREBOARD_CLANS_LIST.Initialise()\n"
    "PC_SCOREBOARD_CLANS_LIST.ChangeState(5)\n"
    "last reference to(PC_LIST_POSITION_DUMMY)\n"
    "delete(count of PC_LIST_POSITION_DUMMY)\n"
    "last reference to(PC_TITLE)\n"
    "delete(count of PC_TITLE)\n";
static int Compare()                                                                                        // the first line that differs
{
    const char* g = g_trace; const char* e = g_expected; int line = 1;
    while (*g || *e) {
        size_t n = strcspn(g, "\n"), m = strcspn(e, "\n");
        if (n != m || memcmp(g, e, n)) { printf("FAIL call %d: %.*s, expected %.*s\n", line, (int)n, g, (int)m, e); return 1; }
        g += n + (g[n] != 0); e += m + (e[m] != 0); ++line;
    }
    return 0;
}

int main(int argc, char**)
{
    g_show = argc > 1; Fill_CComponent(); Fill_CManager(); Fill_CList(); Fill_CText(); Fill_CSprite(); Name(g_manager, "manager");
    Put(g_manager, 0, (void*)g_CManager); Put(g_board, 0x10, EmptyTree()); Put(g_board, 0x64, Make(g_CComponent, "connecting")); Put(g_board, 4, (void*)g_thing); Put(g_board, 0x50, 7L);
    Name(g_board, "board");
    TreeNode* cache = AT(TreeNode*, g_board, 0x10); TreeNode* one = EmptyTree(); one->Left = one->Right = 0; one->Parent = cache; cache->Parent = cache->Left = cache->Right = one; Put(g_board, 0x14, 1L);
    Put(one, 0x10, 5L); Put(one, 0x14, (void*)g_texture[0]); Put(one, 0x18, Count(g_texture[0])); Name(g_texture[0], "texture41"); Name(g_texture[1], "texture42");
    ChooseAClan(g_board);                                                                                     // the owner has no inventory
    static SComponent map[2]; static char inventory[0x228]; static void* table[90]; table[0x148 / 4] = (void*)GetComponents; Put(inventory, 0, (void*)table); map[0].Type = 3; map[1].Type = 17; map[1].Component = inventory; Give(g_thing, 17, map, 2);
    Put(inventory, 0x21c, 5L); Say("-- another menu"); long before = AT(long, g_board, 0x50);
    ChooseAClan(g_board); long other = AT(long, g_board, 0x50);
    Put(inventory, 0x21c, 8L); Put(g_board, 0x50, 9L); Say("-- the menu");
    Link* clans = NewList(); Put(g_board, 0x38, clans); Clan(clans, L"Heroes", 41, L"The good ones"); Clan(clans, L"Bandits", 42, L"The others");
    int strings = g_live;
    ChooseAClan(g_board);
    if (g_show) { printf("live %d\n", g_live); return 0; }                         // with an argument: only the list of the calls
    if (Compare()) return 1;
    CHECK2(cache->Parent == 0 && cache->Left == cache && cache->Right == cache && AT(long, g_board, 0x14) == 0);   // the picture cache is empty
    CHECK2(before == 7 && other == 0 && AT(long, g_board, 0x50) == 0 && AT(void*, g_board, 0x58) == Named("PC_SCOREBOARD_CLANS_LIST"));
    void** screens = AT(void**, inventory, 0x0c); CHECK2(screens && AT(void**, inventory, 0x10) == screens + 1 && screens[0] == Named("PC_SCOREBOARD_CLANS_LIST"));
    CHECK2(AT(void*, Named("PC_CLAN_IMAGE"), 0x17c) == Named("texture41") && AT(void*, Named("PC_CLAN_IMAGE#2"), 0x17c) == Named("texture42"));
    g_live -= strings;
    if (g_live != 2) { printf("FAIL: %d strings are left\n", g_live); return 1; }
    puts("0055fec0_TEST PASS");
    return 0;
}
