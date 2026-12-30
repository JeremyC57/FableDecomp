// Behaviour test for 0x00577AC0 CTCInventoryExperience::OpenInventoryInternalPC(bool), linked with the row's object: opened anew, and once more after an undo and without one; screen parts, sliders, the four animators in
// their order with the points they show, the yes/no window, and the state the function leaves behind.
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
static void* g_CTCInventoryExperience[200];
static void** Kind(const char* name) { if (!strncmp(name, "PC_EXPERIENCE_SPENDING_MENU", 27)) return g_CList; return g_CComponent; }
struct SComponent { long Type; void* Component; };
static char g_thing[0xc0];                                                                                  // type bits of the components +0x20, their map +0x44
static void Give(char* thing, long type, SComponent* map, int count) { thing[0x20 + type / 8] |= 1 << (type & 7); Put(thing, 0x44, map); Put(thing, 0x48, map + count); }
static Ui* Child(const char* call, void** table)                                                              // the part a FindChild call names, made on first use
{
    char b[60]; const char* q = strchr(call, 39) + 1; int n = strcspn(q, "'"); if (n > 38) n = 38; memcpy(b, q, n); b[n] = 0; void* p = Named(b); return p ? (Ui*)p : Make(table, b);
}
extern "C" { void* PClass[2]; }
static char* g_x; static char g_gui[16]; static bool g_inventory = false, g_missing = false; static long g_sample = 0;
extern "C" void __fastcall Open(void* self, int, bool reset);
static long __fastcall GetScreenType(void*) { return 44; }
static void* g_screen[8] = { (void*)UnusedSlot, (void*)UnusedSlot, (void*)UnusedSlot, (void*)UnusedSlot, (void*)UnusedSlot, (void*)UnusedSlot, (void*)UnusedSlot, (void*)UnusedSlot };
static bool __fastcall IsInventoryScreen(void* self) { if (self != g_x + 0x130) Say("FAIL: another base"); B("IsInventoryScreen"); return E() != 0; }          // of the base at +0x130
static TreeNode* One(long key) { TreeNode* h = EmptyTree(); TreeNode* n = (TreeNode*)calloc(1, 64); n->Black = 1; n->Parent = h; Put(n, 0x10, key); for (int i = 0x14; i < 0x3c; i += 4) Put(n, i, NewList()); h->Parent = h->Left = h->Right = n; return h; }     // a map with one entry
static void State()                                                                                           // the animators in their order and the screens the inventory holds
{
    char b[200]; Link* h = AT(Link*, g_x, 0x1a4); int n = 0;
    for (Link* l = h->Next; l != h; l = l->Next) { float* a = (float*)&l->Value; sprintf(b, "   animator %s from %g to %g of %g, remaining %g%s%s", Id(AT(void*, a, 0)), a[1], a[2], a[3], a[5], AT(bool, a, 0x18) ? ", plays" : "", AT(Link*, g_x, 0x1a8) == l ? ", current" : ""); Say(b); if (++n > 9) break; }
    if (AT(Link*, g_x, 0x1a8) == h) Say("   no current animator");
    for (void** c = AT(void**, g_x, 0x0c); c != AT(void**, g_x, 0x10); ++c) { sprintf(b, "   screen %s", Id(*c)); Say(b); }
    sprintf(b, "   viewports %s, %s, pointer %s, dialog %s", Id(AT(void*, g_x, 0x1d8)), Id(AT(void*, g_x, 0x1dc)), Id(AT(void*, g_x, 0x258)), Id(AT(void*, g_x, 0x1c4))); Say(b);
}
// stand-ins: outside functions first, then the class-table slots
extern "C" void* __fastcall M0_CAction(long* self) { self[0] = -1; self[1] = (long)NewList(); self[2] = (long)NewList(); return self; }
extern "C" void* __fastcall M1_CCharString(CStr* self, int, const char* text, long length) { new (self) CStr(text, length); return self; }
extern "C" void* __fastcall M2_CSliderAnimator(float* self, int, void* slider, float start, float end, float max, float overall) { Put(self, 0, slider); self[1] = start; self[2] = end; self[3] = max; self[5] = overall; Put(self, 0x18, 0L); return self; }
extern "C" void __fastcall M3_CAction(void* self) { }
extern "C" void __fastcall M4_CCharString(CStr* self) { self->~CStr(); }
extern "C" void __fastcall M5_CWideString(CWide* self) { self->~CWide(); }
extern "C" void* __fastcall M8_operator(void** self, int, void** other) { self[0] = other[0]; self[1] = other[1]; self[2] = other[2]; other[0] = 0; return self; }
extern "C" void* __fastcall M9_operator(char* self, int, const CStr& key) { B("TutorialSoundHandles["); if (self != g_x + 0x134) P("FAIL"); Q(key); E(); return &g_sample; }
extern "C" void __fastcall M10_ConstructCategoryStrengthPC(void* self, int, void* a0) { B(self, "ConstructCategoryStrengthPC"); I(a0); E(); }
extern "C" void* __fastcall M11_CreateComponent(void* self, int, const CStr& name, bool b) { Ui* u = Make(Kind(Text(name)), Text(name)); B(self, "CreateComponent"); Q(name); N(b); E(); return u; }
extern "C" void* __fastcall M12_CreateExperienceSliders(void* self, int, void** r, void* parent, long a, bool b) { B(self, "CreateExperienceSliders"); I(parent); N(a); N(b); E(); void** v = (void**)calloc(4, 4); for (int i = 0; i < 4; ++i) v[i] = Make(g_CComponent, "slider"); r[0] = v; r[1] = r[2] = v + 4; return r; }
extern "C" void* __fastcall M13_CreateFromCharString(void* r, const CStr& text) { wchar_t t[200]; int i = 0; for (const char* c = Text(text); *c; ) t[i++] = *c++; t[i] = 0; new (r) CWide(t); return r; }
extern "C" float __fastcall M14_GetBackBufferHeight(void) { B("CUIScreenUnitConverter::GetBackBufferHeight");  long v = E(); return *(float*)&v; }
extern "C" float __fastcall M15_GetBackBufferWidth(void) { B("CUIScreenUnitConverter::GetBackBufferWidth");  long v = E(); return *(float*)&v; }
extern "C" void* __fastcall M16_GetCurrentScreen(void* self, int) { B(self, "GetCurrentScreen");  return (void*)E(); }
extern "C" void* __fastcall M17_GetInstance() { return g_manager; }
extern "C" void* __fastcall M18_GetPHeroInfoScreensManager(void* self, int) { B(self, "GetPHeroInfoScreensManager");  return (void*)E(); }
extern "C" long __fastcall M19_GetStatExperience(void* self, int, long a0) { B(self, "GetStatExperience"); N(a0); return E(); }
extern "C" void* __fastcall M20_GetTCHeroExperience(void* self, int) { B(self, "GetTCHeroExperience");  return (void*)E(); }
extern "C" void* __fastcall M21_GetTCInventoryAbilities(void* self, int) { B(self, "GetTCInventoryAbilities");  return (void*)E(); }
extern "C" void* __fastcall M22_GetUIScale(void* self, int, void* r) { B(self, "GetUIScale");  long v = E(); ((float*)r)[0] = v ? ((float*)v)[0] : 0; ((float*)r)[1] = v ? ((float*)v)[1] : 0; return r; }
extern "C" void __fastcall M23_OpenInventory(void* self, int) { B(self, "OpenInventory");  E(); }
extern "C" void __fastcall M25_SelectScreenOfType(void* self, int, long a0) { B(self, "SelectScreenOfType"); N(a0); E(); }
extern "C" void* __fastcall M26___copy_trivial(const char* first, const char* last, char* to) { if (last != first) memmove(to, first, last - first); return to + (last - first); }
extern "C" bool __fastcall M27_test(const long* self, int, unsigned int bit) { return (self[bit / 32] >> bit % 32 & 1) != 0; }
static void* __fastcall V0_FindChild(void* self, int, CStr a0) { B(self, "FindChild"); Q(a0); return (void*)E(); }
static void __fastcall V1_ChangePosition(void* self, int, const float* a0, float a1, bool a2) { B(self, "ChangePosition"); F(a0[0]); F(a0[1]); F(a1); N(a2); E(); }
static void __fastcall V2_Initialise(void* self, int) { B(self, "Initialise");  E(); }
static void __fastcall V3_ChangeState(void* self, int, void* a0) { B(self, "ChangeState"); I(a0); E(); }
static void __fastcall V4_ChangeState(void* self, int, long a0, float a1) { B(self, "ChangeState"); N(a0); F(a1); E(); }
static void __fastcall V5_ChangeState(void* self, int, long a0) { B(self, "ChangeState"); N(a0); E(); }
static void __fastcall V6_AddActionOnLeftUnclicked(void* self, int, void** a0) { B(self, "AddActionOnLeftUnclicked"); Act((long*)*a0); E(); }
static void __fastcall V7_AddPositionChild(void* self, int, void* a0) { B(self, "AddPositionChild"); I(a0); E(); }
static void __fastcall V8_AddObserver(void* self, int, void* a0) { B(self, "AddObserver"); I(a0); E(); }
static void __fastcall V9_SetTCHeroExperienceInventory(void* self, int, void* a0) { B(self, "SetTCHeroExperienceInventory"); I(a0); E(); }
static void __fastcall V10_SetAbilitiesInventory(void* self, int, void* a0) { B(self, "SetAbilitiesInventory"); I(a0); E(); }
static void __fastcall V11_SetExperienceInventory(void* self, int, void* a0) { B(self, "SetExperienceInventory"); I(a0); E(); }
static long __fastcall V12_PlaySample(void* self, int, const CStr& a0, long a1) { B(self, "PlaySample"); Q(a0); N(a1); return E(); }
static void __fastcall V13_AddNonScrollingChild(void* self, int, void** a0) { B(self, "AddNonScrollingChild"); I(*a0); E(); }
static void __fastcall V14_InitialiseOffsets(void* self, int, long a0) { B(self, "InitialiseOffsets"); N(a0); E(); }
static void Fill_CComponent() { for (int i = 0; i < 200; ++i) g_CComponent[i] = (void*)UnusedSlot; g_CComponent[0] = (void*)Destroy; g_CComponent[0xc / 4] = (void*)V0_FindChild; g_CComponent[0x7c / 4] = (void*)V1_ChangePosition; g_CComponent[0xac / 4] = (void*)V2_Initialise; g_CComponent[0xb8 / 4] = (void*)V3_ChangeState; g_CComponent[0xbc / 4] = (void*)V4_ChangeState; g_CComponent[0xc0 / 4] = (void*)V5_ChangeState; g_CComponent[0x140 / 4] = (void*)V6_AddActionOnLeftUnclicked; g_CComponent[0x1f0 / 4] = (void*)V7_AddPositionChild; }
static void Fill_CManager() { for (int i = 0; i < 200; ++i) g_CManager[i] = (void*)UnusedSlot; g_CManager[0] = (void*)Destroy; g_CManager[0x8 / 4] = (void*)V8_AddObserver; g_CManager[0x48 / 4] = (void*)V9_SetTCHeroExperienceInventory; g_CManager[0x4c / 4] = (void*)V10_SetAbilitiesInventory; g_CManager[0x50 / 4] = (void*)V11_SetExperienceInventory; g_CManager[0xa4 / 4] = (void*)V12_PlaySample; }
static void Fill_CList() { for (int i = 0; i < 200; ++i) g_CList[i] = (void*)UnusedSlot; g_CList[0] = (void*)Destroy; g_CList[0xc / 4] = (void*)V0_FindChild; g_CList[0x7c / 4] = (void*)V1_ChangePosition; g_CList[0xac / 4] = (void*)V2_Initialise; g_CList[0xb8 / 4] = (void*)V3_ChangeState; g_CList[0xbc / 4] = (void*)V4_ChangeState; g_CList[0xc0 / 4] = (void*)V5_ChangeState; g_CList[0x140 / 4] = (void*)V6_AddActionOnLeftUnclicked; g_CList[0x1f0 / 4] = (void*)V7_AddPositionChild; g_CList[0x244 / 4] = (void*)V13_AddNonScrollingChild; g_CList[0x270 / 4] = (void*)V14_InitialiseOffsets; }
static void Fill_CTCInventoryExperience() { for (int i = 0; i < 200; ++i) g_CTCInventoryExperience[i] = (void*)UnusedSlot; g_CTCInventoryExperience[0] = (void*)Destroy;  }
#pragma comment(linker, "/alternatename:??0CAction@NUISystem@@QAE@XZ=@M0_CAction@4")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@M1_CCharString@16")
#pragma comment(linker, "/alternatename:??0CSliderAnimator@@QAE@PAVCComponent@NUISystem@@MMMM@Z=@M2_CSliderAnimator@28")
#pragma comment(linker, "/alternatename:??1CAction@NUISystem@@QAE@XZ=@M3_CAction@4")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@M4_CCharString@4")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=@M5_CWideString@4")
#pragma comment(linker, "/alternatename:??4?$vector@PAVCComponent@NUISystem@@V?$allocator@PAVCComponent@NUISystem@@@std@@@std@@QAEAAV01@ABV01@@Z=@M8_operator@12")
#pragma comment(linker, "/alternatename:??A?$map@VCCharString@@KU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@K@std@@@3@@std@@QAEAAKABVCCharString@@@Z=@M9_operator@12")
#pragma comment(linker, "/alternatename:?ConstructCategoryStrengthPC@CTCInventoryExperience@@AAEXPAVCList@NUISystem@@@Z=@M10_ConstructCategoryStrengthPC@12")
#pragma comment(linker, "/alternatename:?CreateComponent@CManager@NUISystem@@QAEPAVCComponent@2@ABVCCharString@@_N@Z=@M11_CreateComponent@16")
#pragma comment(linker, "/alternatename:?CreateExperienceSliders@CTCInventoryStats@@QAE?AV?$vector@PAVCComponent@NUISystem@@V?$allocator@PAVCComponent@NUISystem@@@std@@@std@@PAVCComponent@NUISystem@@J_N@Z=@M12_CreateExperienceSliders@24")
#pragma comment(linker, "/alternatename:?CreateFromCharString@CWideString@@SI?AV1@ABVCCharString@@@Z=@M13_CreateFromCharString@8")
#pragma comment(linker, "/alternatename:?GetBackBufferHeight@CUIScreenUnitConverter@NUISystem@@SIMXZ=@M14_GetBackBufferHeight@0")
#pragma comment(linker, "/alternatename:?GetBackBufferWidth@CUIScreenUnitConverter@NUISystem@@SIMXZ=@M15_GetBackBufferWidth@0")
#pragma comment(linker, "/alternatename:?GetCurrentScreen@CManager@NHeroInformationScreens@@QAEPBVCBase@2@XZ=@M16_GetCurrentScreen@8")
#pragma comment(linker, "/alternatename:?GetInstance@CManager@NUISystem@@SIPAV12@XZ=@M17_GetInstance@0")
#pragma comment(linker, "/alternatename:?GetPHeroInfoScreensManager@CPlayerGui@@QBEPAVCManager@NHeroInformationScreens@@XZ=@M18_GetPHeroInfoScreensManager@8")
#pragma comment(linker, "/alternatename:?GetStatExperience@CTCHeroExperience@@QBEJW4EHeroExperienceStatCategory@@@Z=@M19_GetStatExperience@12")
#pragma comment(linker, "/alternatename:?GetTCHeroExperience@CTCInventoryExperience@@AAEPAVCTCHeroExperience@@XZ=@M20_GetTCHeroExperience@8")
#pragma comment(linker, "/alternatename:?GetTCInventoryAbilities@CTCInventoryExperience@@AAEPAVCTCInventoryAbilities@@XZ=@M21_GetTCInventoryAbilities@8")
#pragma comment(linker, "/alternatename:?GetUIScale@CManager@NUISystem@@QBE?AVC2DVector@@XZ=@M22_GetUIScale@12")
#pragma comment(linker, "/alternatename:?OpenInventory@CTCInventoryBase@NInventory@@UAEXXZ=@M23_OpenInventory@8")
#pragma comment(linker, "/alternatename:?PClass@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@0V?$CCountedPointer@VCPlayerGui@@@@A=_PClass")
#pragma comment(linker, "/alternatename:?SelectScreenOfType@CManager@NHeroInformationScreens@@QAEXW4EScreenType@2@@Z=@M25_SelectScreenOfType@12")
#pragma comment(linker, "/alternatename:?__copy_trivial@std@@YIPAXPBX0PAX@Z=@M26___copy_trivial@12")
#pragma comment(linker, "/alternatename:?test@?$bitset@$0BBC@@std@@QBE_NI@Z=@M27_test@12")
#pragma comment(linker, "/alternatename:@Open@12=?OpenInventoryInternalPC@CTCInventoryExperience@@UAEX_N@Z")
extern "C" void __fastcall Open(void* self, int, bool reset);
static long Answer(const char* call)
{
    if (strstr(call, "IsInventoryScreen(")) return g_inventory;
    if (strstr(call, "GetPHeroInfoScreensManager(")) return (long)"";
    if (strstr(call, "GetCurrentScreen(")) { static void* screen[2]; screen[0] = (void*)g_screen; g_screen[2] = (void*)GetScreenType; return (long)screen; }
    if (strstr(call, "PlaySample(")) return 501;
    if (strstr(call, ".FindChild(")) return g_missing && !strstr(call, "UI_FRAME") ? 0 : (long)Child(call, g_CComponent);
    if (strstr(call, "GetTCHeroExperience(")) return (long)Named("heroExperience");
    if (strstr(call, "GetTCInventoryAbilities(")) return (long)Named("stats");
    if (strstr(call, "GetStatExperience(")) return 30 + atoi(strchr(call, '(') + 1);
    if (strstr(call, "GetUIScale(")) { static float scale[2] = { 2, 3 }; return (long)scale; }
    if (strstr(call, "GetBackBufferWidth(")) { static float v = 1280; return *(long*)&v; }
    if (strstr(call, "GetBackBufferHeight(")) { static float v = 960; return *(long*)&v; }
    return 0;
}
static const char g_expected[] =
    "-- opened\n"
    "IsInventoryScreen()\n"
    "gui.GetPHeroInfoScreensManager()\n"
    "?.GetCurrentScreen()\n"
    "gui.GetPHeroInfoScreensManager()\n"
    "?.SelectScreenOfType(2)\n"
    "experience.OpenInventory()\n"
    "TutorialSoundHandles[('SND_TEXT_QST_TUTORIAL_GUI_EXPSPEND_TOPLEVEL')\n"
    "manager.PlaySample('SND_TEXT_QST_TUTORIAL_GUI_EXPSPEND_TOPLEVEL', 4)\n"
    "experience.GetTCHeroExperience()\n"
    "manager.SetTCHeroExperienceInventory(heroExperience)\n"
    "experience.GetTCInventoryAbilities()\n"
    "manager.SetAbilitiesInventory(stats)\n"
    "manager.SetExperienceInventory(experience)\n"
    "manager.CreateComponent('PC_EXPERIENCE_SPENDING_MENU', 0)\n"
    "PC_EXPERIENCE_SPENDING_MENU.FindChild('PC_UI_FRAME')\n"
    "PC_EXPERIENCE_SPENDING_MENU.FindChild('SCROLL_DESCRIPTION_UP')\n"
    "manager.AddObserver(SCROLL_DESCRIPTION_UP+4)\n"
    "SCROLL_DESCRIPTION_UP.ObserveEvent(25)\n"
    "PC_EXPERIENCE_SPENDING_MENU.FindChild('SCROLL_DESCRIPTION_DOWN')\n"
    "manager.AddObserver(SCROLL_DESCRIPTION_DOWN+4)\n"
    "SCROLL_DESCRIPTION_DOWN.ObserveEvent(25)\n"
    "PC_EXPERIENCE_SPENDING_MENU.FindChild('PC_BACK_CLICKABLE')\n"
    "manager.AddObserver(PC_BACK_CLICKABLE+4)\n"
    "PC_BACK_CLICKABLE.ObserveEvent(25)\n"
    "PC_EXPERIENCE_SPENDING_MENU.FindChild('PC_CLOSE_CLICKABLE')\n"
    "manager.AddObserver(PC_CLOSE_CLICKABLE+4)\n"
    "PC_CLOSE_CLICKABLE.ObserveEvent(25)\n"
    "PC_EXPERIENCE_SPENDING_MENU.FindChild('SCROLL_LIST_UP')\n"
    "manager.AddObserver(SCROLL_LIST_UP+4)\n"
    "SCROLL_LIST_UP.ObserveEvent(25)\n"
    "PC_EXPERIENCE_SPENDING_MENU.FindChild('SCROLL_LIST_DOWN')\n"
    "manager.AddObserver(SCROLL_LIST_DOWN+4)\n"
    "SCROLL_LIST_DOWN.ObserveEvent(25)\n"
    "PC_EXPERIENCE_SPENDING_MENU.FindChild('PC_TITLE_EXPERIENCE_SPENDING')\n"
    "PC_UI_FRAME.AddPositionChild(PC_TITLE_EXPERIENCE_SPENDING)\n"
    "PC_EXPERIENCE_SPENDING_MENU.FindChild('PC_EXPERIENCE_SPENDING_MOVIE_VIEWPORT')\n"
    "PC_EXPERIENCE_SPENDING_MENU.FindChild('PC_DESCRIPTION_VIEWPORT')\n"
    "PC_UI_FRAME.AddPositionChild(PC_EXPERIENCE_SPENDING_MOVIE_VIEWPOR)\n"
    "PC_UI_FRAME.AddPositionChild(PC_DESCRIPTION_VIEWPORT)\n"
    "manager.CreateComponent('PC_EXP_SPENDING_SLIDER_CONTAINER', 0)\n"
    "new(12)\n"
    "PC_UI_FRAME.AddPositionChild(PC_EXP_SPENDING_SLIDER_CONTAINER)\n"
    "stats.CreateExperienceSliders(PC_EXP_SPENDING_SLIDER_CONTAINER, 2, 0)\n"
    "PC_EXPERIENCE_SPENDING_MENU.AddNonScrollingChild(PC_EXP_SPENDING_SLIDER_CONTAINER)\n"
    "PC_EXP_SPENDING_SLIDER_CONTAINER.delete(1)\n"
    "delete(new1)\n"
    "PC_EXPERIENCE_SPENDING_MENU.InitialiseOffsets(3)\n"
    "experience.ConstructCategoryStrengthPC(PC_EXPERIENCE_SPENDING_MENU)\n"
    "PC_EXPERIENCE_SPENDING_MENU.Initialise()\n"
    "PC_EXPERIENCE_SPENDING_MENU.ChangeState(5)\n"
    "manager.CreateComponent('UI_MOUSE_POINTER', 0)\n"
    "UI_MOUSE_POINTER.Initialise()\n"
    "manager.CreateComponent('PC_DIALOG_YESNO_GAME', 0)\n"
    "PC_DIALOG_YESNO_GAME.FindChild('PC_YESNO_GAME_YESBUTTON')\n"
    "new(16)\n"
    "new(12)\n"
    "new(12)\n"
    "PC_YESNO_GAME_YESBUTTON.AddActionOnLeftUnclicked(new2{231 3:4})\n"
    "delete(new2)\n"
    "delete(new3)\n"
    "PC_DIALOG_YESNO_GAME.FindChild('PC_YESNO_GAME_NOBUTTON')\n"
    "new(16)\n"
    "new(12)\n"
    "new(12)\n"
    "PC_YESNO_GAME_NOBUTTON.AddActionOnLeftUnclicked(new5{231 3:5})\n"
    "delete(new5)\n"
    "delete(new6)\n"
    "PC_DIALOG_YESNO_GAME.Initialise()\n"
    "CUIScreenUnitConverter::GetBackBufferHeight()\n"
    "manager.GetUIScale()\n"
    "manager.GetUIScale()\n"
    "CUIScreenUnitConverter::GetBackBufferWidth()\n"
    "PC_DIALOG_YESNO_GAME.ChangePosition(432, 324, 0, 0)\n"
    "   no current animator\n"
    "   screen UI_MOUSE_POINTER\n"
    "   screen PC_EXPERIENCE_SPENDING_MENU\n"
    "   screen PC_DIALOG_YESNO_GAME\n"
    "   viewports PC_EXPERIENCE_SPENDING_MOVIE_VIEWPOR, PC_DESCRIPTION_VIEWPORT, pointer UI_MOUSE_POINTER, dialog PC_DIALOG_YESNO_GAME\n"
    "-- once more\n"
    "IsInventoryScreen()\n"
    "experience.OpenInventory()\n"
    "experience.GetTCHeroExperience()\n"
    "manager.SetTCHeroExperienceInventory(heroExperience)\n"
    "experience.GetTCInventoryAbilities()\n"
    "manager.SetAbilitiesInventory(stats)\n"
    "manager.SetExperienceInventory(experience)\n"
    "manager.CreateComponent('PC_EXPERIENCE_SPENDING_MENU', 0)\n"
    "PC_EXPERIENCE_SPENDING_MENU#2.FindChild('PC_UI_FRAME')\n"
    "PC_EXPERIENCE_SPENDING_MENU#2.FindChild('SCROLL_DESCRIPTION_UP')\n"
    "manager.AddObserver(SCROLL_DESCRIPTION_UP+4)\n"
    "SCROLL_DESCRIPTION_UP.ObserveEvent(25)\n"
    "PC_EXPERIENCE_SPENDING_MENU#2.FindChild('SCROLL_DESCRIPTION_DOWN')\n"
    "manager.AddObserver(SCROLL_DESCRIPTION_DOWN+4)\n"
    "SCROLL_DESCRIPTION_DOWN.ObserveEvent(25)\n"
    "PC_EXPERIENCE_SPENDING_MENU#2.FindChild('PC_BACK_CLICKABLE')\n"
    "manager.AddObserver(PC_BACK_CLICKABLE+4)\n"
    "PC_BACK_CLICKABLE.ObserveEvent(25)\n"
    "PC_EXPERIENCE_SPENDING_MENU#2.FindChild('PC_CLOSE_CLICKABLE')\n"
    "manager.AddObserver(PC_CLOSE_CLICKABLE+4)\n"
    "PC_CLOSE_CLICKABLE.ObserveEvent(25)\n"
    "PC_EXPERIENCE_SPENDING_MENU#2.FindChild('SCROLL_LIST_UP')\n"
    "manager.AddObserver(SCROLL_LIST_UP+4)\n"
    "SCROLL_LIST_UP.ObserveEvent(25)\n"
    "PC_EXPERIENCE_SPENDING_MENU#2.FindChild('SCROLL_LIST_DOWN')\n"
    "manager.AddObserver(SCROLL_LIST_DOWN+4)\n"
    "SCROLL_LIST_DOWN.ObserveEvent(25)\n"
    "PC_EXPERIENCE_SPENDING_MENU#2.FindChild('PC_TITLE_EXPERIENCE_SPENDING')\n"
    "PC_UI_FRAME.AddPositionChild(PC_TITLE_EXPERIENCE_SPENDING)\n"
    "PC_EXPERIENCE_SPENDING_MENU#2.FindChild('PC_EXPERIENCE_SPENDING_MOVIE_VIEWPORT')\n"
    "PC_EXPERIENCE_SPENDING_MENU#2.FindChild('PC_DESCRIPTION_VIEWPORT')\n"
    "PC_UI_FRAME.AddPositionChild(PC_EXPERIENCE_SPENDING_MOVIE_VIEWPOR#2)\n"
    "PC_UI_FRAME.AddPositionChild(PC_DESCRIPTION_VIEWPORT)\n"
    "manager.CreateComponent('PC_EXP_SPENDING_SLIDER_CONTAINER', 0)\n"
    "new(12)\n"
    "PC_UI_FRAME.AddPositionChild(PC_EXP_SPENDING_SLIDER_CONTAINER#2)\n"
    "stats.CreateExperienceSliders(PC_EXP_SPENDING_SLIDER_CONTAINER#2, 2, 0)\n"
    "PC_EXPERIENCE_SPENDING_MENU#2.AddNonScrollingChild(PC_EXP_SPENDING_SLIDER_CONTAINER#2)\n"
    "heroExperience.GetStatExperience(2)\n"
    "heroExperience.GetStatExperience(1)\n"
    "heroExperience.GetStatExperience(0)\n"
    "heroExperience.GetStatExperience(0)\n"
    "heroExperience.GetStatExperience(1)\n"
    "heroExperience.GetStatExperience(2)\n"
    "PC_EXP_SPENDING_SLIDER_CONTAINER#2.delete(1)\n"
    "delete(new8)\n"
    "PC_EXPERIENCE_SPENDING_MENU#2.InitialiseOffsets(3)\n"
    "experience.ConstructCategoryStrengthPC(PC_EXPERIENCE_SPENDING_MENU#2)\n"
    "PC_EXPERIENCE_SPENDING_MENU#2.Initialise()\n"
    "manager.CreateComponent('PC_DIALOG_YESNO_GAME', 0)\n"
    "PC_DIALOG_YESNO_GAME#2.FindChild('PC_YESNO_GAME_YESBUTTON')\n"
    "new(16)\n"
    "new(12)\n"
    "new(12)\n"
    "PC_YESNO_GAME_YESBUTTON.AddActionOnLeftUnclicked(new9{231 3:4})\n"
    "delete(new9)\n"
    "delete(new10)\n"
    "PC_DIALOG_YESNO_GAME#2.FindChild('PC_YESNO_GAME_NOBUTTON')\n"
    "new(16)\n"
    "new(12)\n"
    "new(12)\n"
    "PC_YESNO_GAME_NOBUTTON.AddActionOnLeftUnclicked(new12{231 3:5})\n"
    "delete(new12)\n"
    "delete(new13)\n"
    "PC_DIALOG_YESNO_GAME#2.Initialise()\n"
    "CUIScreenUnitConverter::GetBackBufferHeight()\n"
    "manager.GetUIScale()\n"
    "manager.GetUIScale()\n"
    "CUIScreenUnitConverter::GetBackBufferWidth()\n"
    "PC_DIALOG_YESNO_GAME#2.ChangePosition(432, 324, 0, 0)\n"
    "   animator slider#8 from 103 to 32 of 203, remaining 302, plays, current\n"
    "   animator slider#7 from 102 to 31 of 202, remaining 302\n"
    "   animator slider#6 from 101 to 30 of 201, remaining 302\n"
    "   animator slider#5 from 100 to 11 of 200, remaining 302\n"
    "   screen UI_MOUSE_POINTER\n"
    "   screen PC_EXPERIENCE_SPENDING_MENU\n"
    "   screen PC_DIALOG_YESNO_GAME\n"
    "   screen PC_EXPERIENCE_SPENDING_MENU#2\n"
    "   screen PC_DIALOG_YESNO_GAME#2\n"
    "   viewports PC_EXPERIENCE_SPENDING_MOVIE_VIEWPOR#2, PC_DESCRIPTION_VIEWPORT, pointer UI_MOUSE_POINTER, dialog PC_DIALOG_YESNO_GAME#2\n"
    "-- after an undo\n"
    "IsInventoryScreen()\n"
    "experience.OpenInventory()\n"
    "experience.GetTCHeroExperience()\n"
    "manager.SetTCHeroExperienceInventory(heroExperience)\n"
    "experience.GetTCInventoryAbilities()\n"
    "manager.SetAbilitiesInventory(stats)\n"
    "manager.SetExperienceInventory(experience)\n"
    "manager.CreateComponent('PC_EXPERIENCE_SPENDING_MENU', 0)\n"
    "PC_EXPERIENCE_SPENDING_MENU#3.FindChild('PC_UI_FRAME')\n"
    "PC_EXPERIENCE_SPENDING_MENU#3.FindChild('SCROLL_DESCRIPTION_UP')\n"
    "manager.AddObserver(SCROLL_DESCRIPTION_UP+4)\n"
    "SCROLL_DESCRIPTION_UP.ObserveEvent(25)\n"
    "PC_EXPERIENCE_SPENDING_MENU#3.FindChild('SCROLL_DESCRIPTION_DOWN')\n"
    "manager.AddObserver(SCROLL_DESCRIPTION_DOWN+4)\n"
    "SCROLL_DESCRIPTION_DOWN.ObserveEvent(25)\n"
    "PC_EXPERIENCE_SPENDING_MENU#3.FindChild('PC_BACK_CLICKABLE')\n"
    "manager.AddObserver(PC_BACK_CLICKABLE+4)\n"
    "PC_BACK_CLICKABLE.ObserveEvent(25)\n"
    "PC_EXPERIENCE_SPENDING_MENU#3.FindChild('PC_CLOSE_CLICKABLE')\n"
    "manager.AddObserver(PC_CLOSE_CLICKABLE+4)\n"
    "PC_CLOSE_CLICKABLE.ObserveEvent(25)\n"
    "PC_EXPERIENCE_SPENDING_MENU#3.FindChild('SCROLL_LIST_UP')\n"
    "manager.AddObserver(SCROLL_LIST_UP+4)\n"
    "SCROLL_LIST_UP.ObserveEvent(25)\n"
    "PC_EXPERIENCE_SPENDING_MENU#3.FindChild('SCROLL_LIST_DOWN')\n"
    "manager.AddObserver(SCROLL_LIST_DOWN+4)\n"
    "SCROLL_LIST_DOWN.ObserveEvent(25)\n"
    "PC_EXPERIENCE_SPENDING_MENU#3.FindChild('PC_TITLE_EXPERIENCE_SPENDING')\n"
    "PC_UI_FRAME.AddPositionChild(PC_TITLE_EXPERIENCE_SPENDING)\n"
    "PC_EXPERIENCE_SPENDING_MENU#3.FindChild('PC_EXPERIENCE_SPENDING_MOVIE_VIEWPORT')\n"
    "PC_EXPERIENCE_SPENDING_MENU#3.FindChild('PC_DESCRIPTION_VIEWPORT')\n"
    "PC_UI_FRAME.AddPositionChild(PC_EXPERIENCE_SPENDING_MOVIE_VIEWPOR#3)\n"
    "PC_UI_FRAME.AddPositionChild(PC_DESCRIPTION_VIEWPORT)\n"
    "manager.CreateComponent('PC_EXP_SPENDING_SLIDER_CONTAINER', 0)\n"
    "new(12)\n"
    "PC_UI_FRAME.AddPositionChild(PC_EXP_SPENDING_SLIDER_CONTAINER#3)\n"
    "stats.CreateExperienceSliders(PC_EXP_SPENDING_SLIDER_CONTAINER#3, 2, 0)\n"
    "PC_EXPERIENCE_SPENDING_MENU#3.AddNonScrollingChild(PC_EXP_SPENDING_SLIDER_CONTAINER#3)\n"
    "heroExperience.GetStatExperience(2)\n"
    "heroExperience.GetStatExperience(1)\n"
    "heroExperience.GetStatExperience(0)\n"
    "heroExperience.GetStatExperience(0)\n"
    "heroExperience.GetStatExperience(1)\n"
    "heroExperience.GetStatExperience(2)\n"
    "PC_EXP_SPENDING_SLIDER_CONTAINER#3.delete(1)\n"
    "delete(new15)\n"
    "PC_EXPERIENCE_SPENDING_MENU#3.InitialiseOffsets(3)\n"
    "experience.ConstructCategoryStrengthPC(PC_EXPERIENCE_SPENDING_MENU#3)\n"
    "PC_EXPERIENCE_SPENDING_MENU#3.Initialise()\n"
    "manager.CreateComponent('PC_DIALOG_YESNO_GAME', 0)\n"
    "PC_DIALOG_YESNO_GAME#3.FindChild('PC_YESNO_GAME_YESBUTTON')\n"
    "new(16)\n"
    "new(12)\n"
    "new(12)\n"
    "PC_YESNO_GAME_YESBUTTON.AddActionOnLeftUnclicked(new16{231 3:4})\n"
    "delete(new16)\n"
    "delete(new17)\n"
    "PC_DIALOG_YESNO_GAME#3.FindChild('PC_YESNO_GAME_NOBUTTON')\n"
    "new(16)\n"
    "new(12)\n"
    "new(12)\n"
    "PC_YESNO_GAME_NOBUTTON.AddActionOnLeftUnclicked(new19{231 3:5})\n"
    "delete(new19)\n"
    "delete(new20)\n"
    "PC_DIALOG_YESNO_GAME#3.Initialise()\n"
    "CUIScreenUnitConverter::GetBackBufferHeight()\n"
    "manager.GetUIScale()\n"
    "manager.GetUIScale()\n"
    "CUIScreenUnitConverter::GetBackBufferWidth()\n"
    "PC_DIALOG_YESNO_GAME#3.ChangePosition(432, 324, 0, 0)\n"
    "   animator slider#9 from 100 to 11 of 200, remaining 302, plays, current\n"
    "   animator slider#10 from 101 to 30 of 201, remaining 302\n"
    "   animator slider#11 from 102 to 31 of 202, remaining 302\n"
    "   animator slider#12 from 103 to 32 of 203, remaining 302\n"
    "   screen UI_MOUSE_POINTER\n"
    "   screen PC_EXPERIENCE_SPENDING_MENU\n"
    "   screen PC_DIALOG_YESNO_GAME\n"
    "   screen PC_EXPERIENCE_SPENDING_MENU#2\n"
    "   screen PC_DIALOG_YESNO_GAME#2\n"
    "   screen PC_EXPERIENCE_SPENDING_MENU#3\n"
    "   screen PC_DIALOG_YESNO_GAME#3\n"
    "   viewports PC_EXPERIENCE_SPENDING_MOVIE_VIEWPOR#3, PC_DESCRIPTION_VIEWPORT, pointer UI_MOUSE_POINTER, dialog PC_DIALOG_YESNO_GAME#3\n"
    "-- opened, the tutorial text was heard\n"
    "IsInventoryScreen()\n"
    "experience.OpenInventory()\n"
    "experience.GetTCHeroExperience()\n"
    "manager.SetTCHeroExperienceInventory(heroExperience)\n"
    "experience.GetTCInventoryAbilities()\n"
    "manager.SetAbilitiesInventory(stats)\n"
    "manager.SetExperienceInventory(experience)\n"
    "manager.CreateComponent('PC_EXPERIENCE_SPENDING_MENU', 0)\n"
    "PC_EXPERIENCE_SPENDING_MENU#4.FindChild('PC_UI_FRAME')\n"
    "PC_EXPERIENCE_SPENDING_MENU#4.FindChild('SCROLL_DESCRIPTION_UP')\n"
    "manager.AddObserver(SCROLL_DESCRIPTION_UP+4)\n"
    "SCROLL_DESCRIPTION_UP.ObserveEvent(25)\n"
    "PC_EXPERIENCE_SPENDING_MENU#4.FindChild('SCROLL_DESCRIPTION_DOWN')\n"
    "manager.AddObserver(SCROLL_DESCRIPTION_DOWN+4)\n"
    "SCROLL_DESCRIPTION_DOWN.ObserveEvent(25)\n"
    "PC_EXPERIENCE_SPENDING_MENU#4.FindChild('PC_BACK_CLICKABLE')\n"
    "manager.AddObserver(PC_BACK_CLICKABLE+4)\n"
    "PC_BACK_CLICKABLE.ObserveEvent(25)\n"
    "PC_EXPERIENCE_SPENDING_MENU#4.FindChild('PC_CLOSE_CLICKABLE')\n"
    "manager.AddObserver(PC_CLOSE_CLICKABLE+4)\n"
    "PC_CLOSE_CLICKABLE.ObserveEvent(25)\n"
    "PC_EXPERIENCE_SPENDING_MENU#4.FindChild('SCROLL_LIST_UP')\n"
    "manager.AddObserver(SCROLL_LIST_UP+4)\n"
    "SCROLL_LIST_UP.ObserveEvent(25)\n"
    "PC_EXPERIENCE_SPENDING_MENU#4.FindChild('SCROLL_LIST_DOWN')\n"
    "manager.AddObserver(SCROLL_LIST_DOWN+4)\n"
    "SCROLL_LIST_DOWN.ObserveEvent(25)\n"
    "PC_EXPERIENCE_SPENDING_MENU#4.FindChild('PC_TITLE_EXPERIENCE_SPENDING')\n"
    "PC_UI_FRAME.AddPositionChild(PC_TITLE_EXPERIENCE_SPENDING)\n"
    "PC_EXPERIENCE_SPENDING_MENU#4.FindChild('PC_EXPERIENCE_SPENDING_MOVIE_VIEWPORT')\n"
    "PC_EXPERIENCE_SPENDING_MENU#4.FindChild('PC_DESCRIPTION_VIEWPORT')\n"
    "PC_UI_FRAME.AddPositionChild(PC_EXPERIENCE_SPENDING_MOVIE_VIEWPOR#4)\n"
    "PC_UI_FRAME.AddPositionChild(PC_DESCRIPTION_VIEWPORT)\n"
    "manager.CreateComponent('PC_EXP_SPENDING_SLIDER_CONTAINER', 0)\n"
    "new(12)\n"
    "PC_UI_FRAME.AddPositionChild(PC_EXP_SPENDING_SLIDER_CONTAINER#4)\n"
    "stats.CreateExperienceSliders(PC_EXP_SPENDING_SLIDER_CONTAINER#4, 2, 0)\n"
    "PC_EXPERIENCE_SPENDING_MENU#4.AddNonScrollingChild(PC_EXP_SPENDING_SLIDER_CONTAINER#4)\n"
    "PC_EXP_SPENDING_SLIDER_CONTAINER#4.delete(1)\n"
    "delete(new22)\n"
    "PC_EXPERIENCE_SPENDING_MENU#4.InitialiseOffsets(3)\n"
    "experience.ConstructCategoryStrengthPC(PC_EXPERIENCE_SPENDING_MENU#4)\n"
    "PC_EXPERIENCE_SPENDING_MENU#4.Initialise()\n"
    "PC_EXPERIENCE_SPENDING_MENU#4.ChangeState(5)\n"
    "manager.CreateComponent('UI_MOUSE_POINTER', 0)\n"
    "UI_MOUSE_POINTER.Initialise()\n"
    "manager.CreateComponent('PC_DIALOG_YESNO_GAME', 0)\n"
    "PC_DIALOG_YESNO_GAME#4.FindChild('PC_YESNO_GAME_YESBUTTON')\n"
    "new(16)\n"
    "new(12)\n"
    "new(12)\n"
    "PC_YESNO_GAME_YESBUTTON.AddActionOnLeftUnclicked(new23{231 3:4})\n"
    "delete(new23)\n"
    "delete(new24)\n"
    "PC_DIALOG_YESNO_GAME#4.FindChild('PC_YESNO_GAME_NOBUTTON')\n"
    "new(16)\n"
    "new(12)\n"
    "new(12)\n"
    "PC_YESNO_GAME_NOBUTTON.AddActionOnLeftUnclicked(new26{231 3:5})\n"
    "delete(new26)\n"
    "delete(new27)\n"
    "PC_DIALOG_YESNO_GAME#4.Initialise()\n"
    "CUIScreenUnitConverter::GetBackBufferHeight()\n"
    "manager.GetUIScale()\n"
    "manager.GetUIScale()\n"
    "CUIScreenUnitConverter::GetBackBufferWidth()\n"
    "PC_DIALOG_YESNO_GAME#4.ChangePosition(432, 324, 0, 0)\n"
    "-- parts are missing\n"
    "IsInventoryScreen()\n"
    "experience.OpenInventory()\n"
    "experience.GetTCHeroExperience()\n"
    "manager.SetTCHeroExperienceInventory(heroExperience)\n"
    "experience.GetTCInventoryAbilities()\n"
    "manager.SetAbilitiesInventory(stats)\n"
    "manager.SetExperienceInventory(experience)\n"
    "manager.CreateComponent('PC_EXPERIENCE_SPENDING_MENU', 0)\n"
    "PC_EXPERIENCE_SPENDING_MENU#5.FindChild('PC_UI_FRAME')\n"
    "PC_EXPERIENCE_SPENDING_MENU#5.FindChild('SCROLL_DESCRIPTION_UP')\n"
    "PC_EXPERIENCE_SPENDING_MENU#5.FindChild('SCROLL_DESCRIPTION_DOWN')\n"
    "PC_EXPERIENCE_SPENDING_MENU#5.FindChild('PC_BACK_CLICKABLE')\n"
    "PC_EXPERIENCE_SPENDING_MENU#5.FindChild('PC_CLOSE_CLICKABLE')\n"
    "PC_EXPERIENCE_SPENDING_MENU#5.FindChild('SCROLL_LIST_UP')\n"
    "PC_EXPERIENCE_SPENDING_MENU#5.FindChild('SCROLL_LIST_DOWN')\n"
    "PC_EXPERIENCE_SPENDING_MENU#5.FindChild('PC_TITLE_EXPERIENCE_SPENDING')\n"
    "PC_EXPERIENCE_SPENDING_MENU#5.FindChild('PC_EXPERIENCE_SPENDING_MOVIE_VIEWPORT')\n"
    "PC_EXPERIENCE_SPENDING_MENU#5.FindChild('PC_DESCRIPTION_VIEWPORT')\n"
    "manager.CreateComponent('PC_EXP_SPENDING_SLIDER_CONTAINER', 0)\n"
    "new(12)\n"
    "PC_UI_FRAME.AddPositionChild(PC_EXP_SPENDING_SLIDER_CONTAINER#5)\n"
    "stats.CreateExperienceSliders(PC_EXP_SPENDING_SLIDER_CONTAINER#5, 2, 0)\n"
    "PC_EXPERIENCE_SPENDING_MENU#5.AddNonScrollingChild(PC_EXP_SPENDING_SLIDER_CONTAINER#5)\n"
    "PC_EXP_SPENDING_SLIDER_CONTAINER#5.delete(1)\n"
    "delete(new29)\n"
    "PC_EXPERIENCE_SPENDING_MENU#5.InitialiseOffsets(3)\n"
    "experience.ConstructCategoryStrengthPC(PC_EXPERIENCE_SPENDING_MENU#5)\n"
    "PC_EXPERIENCE_SPENDING_MENU#5.Initialise()\n"
    "PC_EXPERIENCE_SPENDING_MENU#5.ChangeState(5)\n"
    "manager.CreateComponent('UI_MOUSE_POINTER', 0)\n"
    "UI_MOUSE_POINTER.Initialise()\n"
    "manager.CreateComponent('PC_DIALOG_YESNO_GAME', 0)\n"
    "PC_DIALOG_YESNO_GAME#5.FindChild('PC_YESNO_GAME_YESBUTTON')\n"
    "PC_DIALOG_YESNO_GAME#5.FindChild('PC_YESNO_GAME_NOBUTTON')\n"
    "PC_DIALOG_YESNO_GAME#5.Initialise()\n"
    "CUIScreenUnitConverter::GetBackBufferHeight()\n"
    "manager.GetUIScale()\n"
    "manager.GetUIScale()\n"
    "CUIScreenUnitConverter::GetBackBufferWidth()\n"
    "PC_DIALOG_YESNO_GAME#5.ChangePosition(432, 324, 0, 0)\n"
    "   animator slider#9 from 100 to 11 of 200, remaining 302, plays\n"
    "   animator slider#10 from 101 to 30 of 201, remaining 302\n"
    "   animator slider#11 from 102 to 31 of 202, remaining 302\n"
    "   animator slider#12 from 103 to 32 of 203, remaining 302\n"
    "   no current animator\n"
    "   screen UI_MOUSE_POINTER\n"
    "   screen PC_EXPERIENCE_SPENDING_MENU\n"
    "   screen PC_DIALOG_YESNO_GAME\n"
    "   screen PC_EXPERIENCE_SPENDING_MENU#2\n"
    "   screen PC_DIALOG_YESNO_GAME#2\n"
    "   screen PC_EXPERIENCE_SPENDING_MENU#3\n"
    "   screen PC_DIALOG_YESNO_GAME#3\n"
    "   screen UI_MOUSE_POINTER#2\n"
    "   screen PC_EXPERIENCE_SPENDING_MENU#4\n"
    "   screen PC_DIALOG_YESNO_GAME#4\n"
    "   screen UI_MOUSE_POINTER#3\n"
    "   screen PC_EXPERIENCE_SPENDING_MENU#5\n"
    "   screen PC_DIALOG_YESNO_GAME#5\n"
    "   viewports 0, 0, pointer UI_MOUSE_POINTER, dialog PC_DIALOG_YESNO_GAME#5\n";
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
    g_show = argc > 1; Fill_CComponent(); Fill_CManager(); Fill_CList(); Fill_CTCInventoryExperience(); Name(g_manager, "manager");
    Put(g_manager, 0, (void*)g_CManager); g_x = (char*)calloc(1, 0x270); Name(g_x, "experience"); Name(g_gui, "gui"); Put(g_x, 4, (void*)g_thing); PClass[0] = g_gui; PClass[1] = Count(g_gui);
    Put(g_x, 0, (void*)g_CTCInventoryExperience); static void* screen[8]; for (int i = 0; i < 8; ++i) screen[i] = (void*)UnusedSlot; screen[3] = (void*)IsInventoryScreen; Put(g_x, 0x130, (void*)screen);
    static SComponent map[2]; static char hero[0x60]; map[0].Type = 20; map[0].Component = (void*)"stats"; Name(map[0].Component, "stats"); map[1].Type = 104; map[1].Component = hero; Name(hero, "heroExperience"); Give(g_thing, 20, map, 2); Give(g_thing, 104, map, 2);
    Put(hero, 0x14, 11L); for (int i = 0; i < 4; ++i) { Put(g_x, 0x260 + 4 * i, 100L + i); Put(g_x, 0x1ac + 4 * i, 200L + i); }
    Put(g_x, 0x134, EmptyTree()); Put(g_x, 0x140, One(5)); Put(g_x, 0x144, 1L); Put(g_x, 0x14c, One(6)); Put(g_x, 0x150, 1L); Put(g_x, 0x1a4, NewList()); g_x[0x18] = 7;
    Say("-- opened"); Open(g_x, 0, true); CHECK2(AT(long, g_x, 0x144) == 0 && AT(long, g_x, 0x150) == 0 && g_x[0x18] == 7 && AT(long, g_x, 0x220) == 44); State();
    CHECK2(g_sample == 501);
    g_inventory = true; Put(g_x, 0x144, 1L); Say("-- once more"); Open(g_x, 0, false); CHECK2(AT(long, g_x, 0x144) == 1 && g_x[0x18] == 0); State();
    g_x[0x214] = 1; g_x[0x1a0] = 1; Say("-- after an undo"); Open(g_x, 0, false); CHECK2(g_x[0x214] == 0); State(); Say("-- opened, the tutorial text was heard"); Open(g_x, 0, true);
    g_missing = true; Say("-- parts are missing"); Open(g_x, 0, true); State();
    if (g_show) { printf("live %d\n", g_live); return 0; }                         // with an argument: only the list of the calls
    if (Compare()) return 1;
    if (g_live != 0) { printf("FAIL: %d strings are left\n", g_live); return 1; }
    puts("00577ac0_TEST PASS");
    return 0;
}
