// Behaviour test for 0x00628000 CTCQuickAccessMenu::Activate(), linked with the row's object: with items and expressions, called again while active, without expressions, with nothing (the list is deleted) and with
// expressions only; the lists, entries and actions it builds and the state it leaves.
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
static void* g_CMenuEntry[200];
static void** Kind(const char* name) { if (!strncmp(name, "UI_LIST", 7)) return g_CList; if (!strncmp(name, "UI_QUICK_ACCESS_LIST", 20)) return g_CList; if (!strncmp(name, "entry", 5)) return g_CMenuEntry; return g_CComponent; }
struct SComponent { long Type; void* Component; };
static char g_thing[0xc0];                                                                                  // type bits of the components +0x20, their map +0x44
static void Give(char* thing, long type, SComponent* map, int count) { thing[0x20 + type / 8] |= 1 << (type & 7); Put(thing, 0x44, map); Put(thing, 0x48, map + count); }
static Ui* Child(const char* call, void** table)                                                              // the part a FindChild call names, made on first use
{
    char b[60]; const char* q = strchr(call, 39) + 1; int n = strcspn(q, "'"); if (n > 38) n = 38; memcpy(b, q, n); b[n] = 0; void* p = Named(b); return p ? (Ui*)p : Make(table, b);
}
struct Def { void** Table; long Count; char Raw[0x178]; };                                                  // a def: references at +4, its sub defs by type name
struct SubDef { Def* Owner; const char* Type; long Info[2]; }; static SubDef g_subs[60]; static int g_subCount = 0; static void* g_defTable[24];
static void* __fastcall GetPSubDefInfo(void* self, int, const CStr& type) { for (int i = 0; i < g_subCount; ++i) if (g_subs[i].Owner == self && !strcmp(g_subs[i].Type, Text(type))) return g_subs[i].Info; return 0; }
static Def* MakeDef(const char* name) { Def* d = (Def*)calloc(1, sizeof(Def)); for (int i = 0; i < 24; ++i) if (!g_defTable[i]) g_defTable[i] = (void*)UnusedSlot; g_defTable[14] = (void*)GetPSubDefInfo; d->Table = g_defTable; d->Count = 1000; Put(d, 0x1c, "defs"); Name(d, name); return d; }
static void AddSub(Def* owner, const char* type, long index) { SubDef& s = g_subs[g_subCount++]; s.Owner = owner; s.Type = type; s.Info[0] = index; }
static Def* DefOf(const char* call) { char b[20]; sprintf(b, "def%d", atoi(strchr(call, '(') + 1)); return (Def*)Named(b); }                    // a GetPDefFromGlobalIndex call
extern "C" { void* PMainGameComponent; void* PClass[2]; }
static char g_menu[0x30], g_inventory[0x228], g_gui[8]; static const long g_all[9] = { 1, 2, 3, 4, 5, 6, 7, 8, 9 }; static const long* g_items = g_all; static int g_itemCount = 9, g_finds = 0; static long g_things = 3;
static TreeNode* One(long key) { TreeNode* h = EmptyTree(); TreeNode* n = (TreeNode*)calloc(1, 64); n->Black = 1; n->Parent = h; Put(n, 0x10, key); h->Parent = h->Left = h->Right = n; return h; }     // a map with one entry
struct Set { char Map[20]; long Key; void* Value; }; static Set g_sets[60]; static int g_setCount = 0;                                    // entries written through operator[]
static void Sets() { char b[90]; for (int i = 0; i < g_setCount; ++i) { sprintf(b, "   %s[%ld] = %s", g_sets[i].Map, g_sets[i].Key, Id(g_sets[i].Value)); Say(b); } g_setCount = 0; }
// stand-ins: outside functions first, then the class-table slots
extern "C" void* __fastcall M0_CCharString(CStr* self, int, const char* text, long length) { new (self) CStr(text, length); return self; }
extern "C" void* __fastcall M1_CWideString(CWide* self, int, const CWide& other) { new (self) CWide(other); return self; }
extern "C" void* __fastcall M2_CWideString(CWide* self, int, const wchar_t* text) { new (self) CWide(text); return self; }
extern "C" void* __fastcall M3_CWideString(CWide* self) { new (self) CWide(L""); return self; }
extern "C" void __fastcall M4_CAction(void* self) { }
extern "C" void __fastcall M5_CCharString(CStr* self) { self->~CStr(); }
extern "C" void __fastcall M6_CWideString(CWide* self) { self->~CWide(); }
extern "C" void* __fastcall M9_operator(CWide* self, int, const CWide& other) { self->Data = other.Data; return self; }
extern "C" void* __fastcall M10_operator(void* self, int, const long& key) { Set& s = g_sets[g_setCount++]; strcpy(s.Map, self == g_inventory + 0x1fc ? "ItemsMenuEntries" : self == g_inventory + 0x208 ? "AssignedIcons" : "FAIL"); s.Key = key; return &s.Value; }
extern "C" void* __fastcall M11_operator(CWide* self, int, const CWide& other) { wchar_t t[300]; wcscpy(t, Text(*self)); wcscat(t, Text(other)); CWide s(t); self->Data = s.Data; return self; }
extern "C" void __fastcall M12_AddMode(void* self, int, long a0, bool a1) { B(self, "AddMode"); N(a0); N(a1); E(); }
extern "C" void __fastcall M13_AddParam(long* self, int, void* param, Counted& action) { Append((Link*)self[1], param); if (action.Data != self) Say("FAIL: another action"); }
extern "C" void* __fastcall M14_CreateComponent(void* self, int, const CStr& name, bool b) { Ui* u = Make(Kind(Text(name)), Text(name)); B(self, "CreateComponent"); Q(name); N(b); E(); return u; }
extern "C" void* __fastcall M15_CreateMenuEntryComponent(void* self, int, const CWide& text, float a, float b, const CStr& c, float d, CStr e, float f, CStr g) { Ui* u = Make(Kind("entry"), "entry"); B(self, "CreateMenuEntryComponent"); Q(text); F(a); F(b); Q(c); F(d); Q(e); F(f); Q(g); E(); return u; }
extern "C" double __fastcall M16_GFGetTime(void) { B("GFGetTime");  long v = E(); return *(float*)&v; }
extern "C" void __fastcall M17_GetAllItems(void* self, int, long** items) { B(self, "GetAllItems"); E(); long* v = (long*)malloc(8 * g_itemCount + 8); for (int i = 0; i < g_itemCount; ++i) { v[2 * i] = g_items[i]; v[2 * i + 1] = i + 2; } items[0] = v; items[1] = items[2] = v + 2 * g_itemCount; }
extern "C" void* __fastcall M18_GetDefinitionManager(void* self, int) { B(self, "GetDefinitionManager");  return (void*)E(); }
extern "C" void* __fastcall M19_GetInstance() { return g_manager; }
extern "C" void* __fastcall M20_GetItemsListUI(void* self, int, long& count, void* parent) { B(self, "GetItemsListUI"); N(count); I(parent); E(); count = g_things; return g_things < 0 ? 0 : Make(g_CList, "things"); }
extern "C" void* __fastcall M21_GetMainPlayer(void* self, int) { B(self, "GetMainPlayer");  return (void*)E(); }
extern "C" void* __fastcall M22_GetPDefFromGlobalIndex(void* self, int, void* r, long a0) { B(self, "GetPDefFromGlobalIndex"); N(a0); long v = E(); *(long*)r = v; if (v) ++((long*)v)[1]; return r; }
extern "C" void* __fastcall M23_GetPDefFromGlobalIndex(void* self, int, void* r, long a0) { B(self, "GetPDefFromGlobalIndex"); N(a0); long v = E(); *(long*)r = v; if (v) ++((long*)v)[1]; return r; }
extern "C" void* __fastcall M24_GetPlayerManager(void* self, int) { B(self, "GetPlayerManager");  return (void*)E(); }
extern "C" void* __fastcall M25_GetTextBySymbol(void* self, int, void* r, const CStr& a0) { B(self, "GetTextBySymbol"); Q(a0); new (r) CWide((const wchar_t*)E()); return r; }
extern "C" void* __fastcall M26_GetXString(void* r) { new (r) CWide(L" x "); return r; }
extern "C" void __fastcall M29_SetSpecialAbilityButtonsAsDisplaying(void* self, int, bool a0, bool a1) { B(self, "SetSpecialAbilityButtonsAsDisplaying"); N(a0); N(a1); E(); }
extern "C" void __cdecl M30_Sprintf(CWide* self, const wchar_t* format, long value) { wchar_t t[60]; swprintf(t, format, value); CWide s(t); self->Data = s.Data; }
extern "C" void __fastcall M31__M_insert_overflow(void*** self, int, void** at, void* const& value, void*, unsigned int count, bool) { int n = self[1] - self[0]; if (at != self[1] || count != 1) Say("FAIL: not at the end"); void** v = (void**)calloc(2 * n + 2, 4); if (n) memcpy(v, self[0], 4 * n); v[n] = value; self[0] = v; self[1] = v + n + 1; self[2] = v + (n ? 2 * n : 1); }
static void* __fastcall V0_FindChild(void* self, int, CStr a0) { B(self, "FindChild"); Q(a0); return (void*)E(); }
static void __fastcall V1_Initialise(void* self, int) { B(self, "Initialise");  E(); }
static void __fastcall V2_ChangeState(void* self, int, void* a0) { B(self, "ChangeState"); I(a0); E(); }
static void __fastcall V3_ChangeState(void* self, int, long a0, float a1) { B(self, "ChangeState"); N(a0); F(a1); E(); }
static void __fastcall V4_ChangeState(void* self, int, long a0) { B(self, "ChangeState"); N(a0); E(); }
static void __fastcall V5_AddChild(void* self, int, void** a0) { B(self, "AddChild"); I(*a0); E(); }
static void __fastcall S_SetDeletion(void* self, int, long method, Link* parents) { B(self, "SetDeletion"); N(method); N(parents->Next == parents); E(); }
static void __fastcall V7_AddActionOnBack(void* self, int, void** a0) { B(self, "AddActionOnBack"); Act((long*)*a0); E(); }
static void __fastcall V8_MakeUnavailable(void* self, int) { B(self, "MakeUnavailable");  E(); }
static void __fastcall V9_SetInventory(void* self, int, void* a0) { B(self, "SetInventory"); I(a0); E(); }
static void __fastcall V10_AddThingActionParam(void* self, int, long a0) { B(self, "AddThingActionParam"); N(a0); E(); }
static void __fastcall V11_ClearActionParams(void* self, int) { B(self, "ClearActionParams");  E(); }
static void __fastcall V12_AddScrollingChildAndSetOffsets(void* self, int, void** a0) { B(self, "AddScrollingChildAndSetOffsets"); I(*a0); E(); }
static void __fastcall V13_InitialiseOffsets(void* self, int, long a0) { B(self, "InitialiseOffsets"); N(a0); E(); }
static void __fastcall V14_SetDefaultChild(void* self, int, void* a0) { B(self, "SetDefaultChild"); I(a0); E(); }
static void __fastcall V15_SetDefaultChild(void* self, int, long a0) { B(self, "SetDefaultChild"); N(a0); E(); }
static void __fastcall V16_AddActionOnVisible(void* self, int, void** a0) { B(self, "AddActionOnVisible"); Act((long*)*a0); E(); }
static void Fill_CComponent() { for (int i = 0; i < 200; ++i) g_CComponent[i] = (void*)UnusedSlot; g_CComponent[0] = (void*)Destroy; g_CComponent[0xc / 4] = (void*)V0_FindChild; g_CComponent[0xac / 4] = (void*)V1_Initialise; g_CComponent[0xb8 / 4] = (void*)V2_ChangeState; g_CComponent[0xbc / 4] = (void*)V3_ChangeState; g_CComponent[0xc0 / 4] = (void*)V4_ChangeState; g_CComponent[0xec / 4] = (void*)V5_AddChild; g_CComponent[0xf8 / 4] = (void*)S_SetDeletion; g_CComponent[0x110 / 4] = (void*)V7_AddActionOnBack; g_CComponent[0x170 / 4] = (void*)V8_MakeUnavailable; }
static void Fill_CManager() { for (int i = 0; i < 200; ++i) g_CManager[i] = (void*)UnusedSlot; g_CManager[0] = (void*)Destroy; g_CManager[0x54 / 4] = (void*)V9_SetInventory; g_CManager[0x60 / 4] = (void*)V10_AddThingActionParam; g_CManager[0x74 / 4] = (void*)V11_ClearActionParams; }
static void Fill_CList() { for (int i = 0; i < 200; ++i) g_CList[i] = (void*)UnusedSlot; g_CList[0] = (void*)Destroy; g_CList[0xc / 4] = (void*)V0_FindChild; g_CList[0xac / 4] = (void*)V1_Initialise; g_CList[0xb8 / 4] = (void*)V2_ChangeState; g_CList[0xbc / 4] = (void*)V3_ChangeState; g_CList[0xc0 / 4] = (void*)V4_ChangeState; g_CList[0xec / 4] = (void*)V5_AddChild; g_CList[0xf8 / 4] = (void*)S_SetDeletion; g_CList[0x110 / 4] = (void*)V7_AddActionOnBack; g_CList[0x170 / 4] = (void*)V8_MakeUnavailable; g_CList[0x260 / 4] = (void*)V12_AddScrollingChildAndSetOffsets; g_CList[0x270 / 4] = (void*)V13_InitialiseOffsets; g_CList[0x274 / 4] = (void*)V14_SetDefaultChild; g_CList[0x278 / 4] = (void*)V15_SetDefaultChild; }
static void Fill_CMenuEntry() { for (int i = 0; i < 200; ++i) g_CMenuEntry[i] = (void*)UnusedSlot; g_CMenuEntry[0] = (void*)Destroy; g_CMenuEntry[0xc / 4] = (void*)V0_FindChild; g_CMenuEntry[0xac / 4] = (void*)V1_Initialise; g_CMenuEntry[0xb8 / 4] = (void*)V2_ChangeState; g_CMenuEntry[0xbc / 4] = (void*)V3_ChangeState; g_CMenuEntry[0xc0 / 4] = (void*)V4_ChangeState; g_CMenuEntry[0xec / 4] = (void*)V5_AddChild; g_CMenuEntry[0xf8 / 4] = (void*)S_SetDeletion; g_CMenuEntry[0x110 / 4] = (void*)V7_AddActionOnBack; g_CMenuEntry[0x170 / 4] = (void*)V8_MakeUnavailable; g_CMenuEntry[0x258 / 4] = (void*)V10_AddThingActionParam; g_CMenuEntry[0x264 / 4] = (void*)V16_AddActionOnVisible; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@M0_CCharString@16")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@ABV0@@Z=@M1_CWideString@12")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@PBG@Z=@M2_CWideString@12")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@XZ=@M3_CWideString@4")
#pragma comment(linker, "/alternatename:??1CAction@NUISystem@@QAE@XZ=@M4_CAction@4")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@M5_CCharString@4")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=@M6_CWideString@4")
#pragma comment(linker, "/alternatename:??4CWideString@@QAEABV0@ABV0@@Z=@M9_operator@12")
#pragma comment(linker, "/alternatename:??A?$map@JPAVCComponent@NUISystem@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJPAVCComponent@NUISystem@@@std@@@4@@std@@QAEAAPAVCComponent@NUISystem@@ABJ@Z=@M10_operator@12")
#pragma comment(linker, "/alternatename:??YCWideString@@QAEABV0@ABV0@@Z=@M11_operator@12")
#pragma comment(linker, "/alternatename:?AddMode@CPlayer@@QAEXW4EPlayerMode@@_N@Z=@M12_AddMode@16")
#pragma comment(linker, "/alternatename:?AddParam@CAction@NUISystem@@QAEXPAVCActionParam@2@AAV?$CCountedPointer@VCAction@NUISystem@@@@@Z=@M13_AddParam@16")
#pragma comment(linker, "/alternatename:?CreateComponent@CManager@NUISystem@@QAEPAVCComponent@2@ABVCCharString@@_N@Z=@M14_CreateComponent@16")
#pragma comment(linker, "/alternatename:?CreateMenuEntryComponent@CManager@NUISystem@@QAEPAVCComponent@2@ABVCWideString@@MMABVCCharString@@MV5@MV5@@Z=@M15_CreateMenuEntryComponent@40")
#pragma comment(linker, "/alternatename:?GFGetTime@@YINXZ=@M16_GFGetTime@0")
#pragma comment(linker, "/alternatename:?GetAllItems@CTCInventoryBase@NInventory@@QBEXAAV?$vector@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@std@@@Z=@M17_GetAllItems@12")
#pragma comment(linker, "/alternatename:?GetDefinitionManager@CTCBase@@IBEABVCGameDefinitionManager@@XZ=@M18_GetDefinitionManager@8")
#pragma comment(linker, "/alternatename:?GetInstance@CManager@NUISystem@@SIPAV12@XZ=@M19_GetInstance@0")
#pragma comment(linker, "/alternatename:?GetItemsListUI@CTCQuickAccessMenu@@AAEPAVCComponent@NUISystem@@AAJPAV23@@Z=@M20_GetItemsListUI@16")
#pragma comment(linker, "/alternatename:?GetMainPlayer@CPlayerManager@@QAEAAVCPlayer@@XZ=@M21_GetMainPlayer@8")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=@M22_GetPDefFromGlobalIndex@16")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@J@Z=@M23_GetPDefFromGlobalIndex@16")
#pragma comment(linker, "/alternatename:?GetPlayerManager@CTCBase@@IAEAAVCPlayerManager@@XZ=@M24_GetPlayerManager@8")
#pragma comment(linker, "/alternatename:?GetTextBySymbol@CDataBank@NGameText@@QBE?BVCWideString@@ABVCCharString@@@Z=@M25_GetTextBySymbol@16")
#pragma comment(linker, "/alternatename:?GetXString@CTCInventoryStats@@SI?AVCWideString@@XZ=@M26_GetXString@4")
#pragma comment(linker, "/alternatename:?PClass@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@0V?$CCountedPointer@VCPlayerGui@@@@A=_PClass")
#pragma comment(linker, "/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_PMainGameComponent")
#pragma comment(linker, "/alternatename:?SetSpecialAbilityButtonsAsDisplaying@CPlayerGui@@QAEX_N0@Z=@M29_SetSpecialAbilityButtonsAsDisplaying@16")
#pragma comment(linker, "/alternatename:?Sprintf@CWideString@@QAAXPBGZZ=_M30_Sprintf")
#pragma comment(linker, "/alternatename:?_M_insert_overflow@?$vector@PAVCComponent@NUISystem@@V?$allocator@PAVCComponent@NUISystem@@@std@@@std@@IAEXPAPAVCComponent@NUISystem@@ABQAV34@ABU__true_type@2@I_N@Z=@M31__M_insert_overflow@28")
#pragma comment(linker, "/alternatename:@Activate@4=?Activate@CTCQuickAccessMenu@@QAEXXZ")
extern "C" void __fastcall Activate(void* self);
static long Answer(const char* call)
{
    if (strstr(call, "GetDefinitionManager(")) return (long)"defs";
    if (strstr(call, "GetPDefFromGlobalIndex(")) return (long)DefOf(call);
    if (strstr(call, "GetTextBySymbol(")) return strstr(call, "SOCIAL") ? (long)L"Social" : strstr(call, "RENOWN") ? (long)L"Renown" : strstr(call, "ALIGN") ? (long)L"Alignment" : strstr(call, "STEALTH") ? (long)L"Stealth" : strstr(call, "ITEMS") ? (long)L"Items" : (long)L"Expressions";
    if (strstr(call, "GFGetTime(")) { static float t = 12.5f; return *(long*)&t; }
    if (strstr(call, ".FindChild(")) return ++g_finds == 2 ? 0 : (long)Child(call, g_CComponent);                    // the second one is not found
    if (strstr(call, "GetPlayerManager(") || strstr(call, "GetMainPlayer(")) return (long)"player";
    return 0;
}
static const char g_expected[] =
    "-- expressions and items\n"
    "GFGetTime()\n"
    "manager.ClearActionParams()\n"
    "manager.SetInventory(inventory)\n"
    "new(16)\n"
    "new(12)\n"
    "manager.CreateComponent('UI_LIST_QUICK_ACCESS_MENU', 0)\n"
    "menu.GetItemsListUI(0, UI_LIST_QUICK_ACCESS_MENU)\n"
    "inventory.GetAllItems()\n"
    "menu.GetDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(1)\n"
    "?.GetPDefFromGlobalIndex(21)\n"
    "menu.GetDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(41)\n"
    "menu.GetDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(2)\n"
    "?.GetPDefFromGlobalIndex(22)\n"
    "menu.GetDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(42)\n"
    "menu.GetDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(3)\n"
    "?.GetPDefFromGlobalIndex(23)\n"
    "menu.GetDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(43)\n"
    "menu.GetDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(4)\n"
    "?.GetPDefFromGlobalIndex(24)\n"
    "menu.GetDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(44)\n"
    "menu.GetDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(5)\n"
    "?.GetPDefFromGlobalIndex(25)\n"
    "menu.GetDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(45)\n"
    "menu.GetDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(6)\n"
    "?.GetPDefFromGlobalIndex(26)\n"
    "menu.GetDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(46)\n"
    "menu.GetDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(7)\n"
    "?.GetPDefFromGlobalIndex(27)\n"
    "menu.GetDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(47)\n"
    "menu.GetDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(8)\n"
    "menu.GetDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(9)\n"
    "?.GetPDefFromGlobalIndex(29)\n"
    "menu.GetDefinitionManager()\n"
    "manager.CreateComponent('UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK_ACCESS', 0)\n"
    "UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK.InitialiseOffsets(4)\n"
    "bank.GetTextBySymbol('TEXT_GUI_MENU_SOCIAL')\n"
    "manager.CreateMenuEntryComponent(L'Social x 3', 0, 1, 'UI_WEAPON_MENU_ENTRY_BRANCH_TEMPLATE_NEW_FOR_QUICK_ACCESS', 0, '', 0, 'PC_BUTTON_BASTARD')\n"
    "new(12)\n"
    "UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK.AddScrollingChildAndSetOffsets(entry)\n"
    "manager.CreateComponent('UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK_ACCESS', 0)\n"
    "new(12)\n"
    "entry.AddChild(UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK#2)\n"
    "UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK#2.InitialiseOffsets(3)\n"
    "manager.CreateComponent('UI_QUICK_ACCESS_LIST_ITEMS_ACTIONS', 0)\n"
    "new(12)\n"
    "UI_QUICK_ACCESS_LIST_ITEMS_ACTIONS.SetDefaultChild(0)\n"
    "manager.CreateMenuEntryComponent(L'INVALID NAME', 0, 1, 'UI_WEAPON_MENU_ENTRY_BRANCH_TEMPLATE_FOR_QUICK_ACCESS', 0, 'UI_QUICK_ACCESS_EXPRESSION_MENU_ENTRY_TEXT', 0, 'PC_BUTTON_BASTARD')\n"
    "new(12)\n"
    "manager.CreateComponent('UI_ASSIGNED_LEFT_ITEM_ICON', 0)\n"
    "new(12)\n"
    "entry#2.AddChild(UI_ASSIGNED_LEFT_ITEM_ICON)\n"
    "UI_ASSIGNED_LEFT_ITEM_ICON.delete(1)\n"
    "delete(new7)\n"
    "new(16)\n"
    "new(12)\n"
    "new(12)\n"
    "new(12)\n"
    "entry#2.AddActionOnVisible(new8{2006 3:1 entry#2+24 3:1})\n"
    "new(16)\n"
    "new(12)\n"
    "new(12)\n"
    "entry#2.AddActionOnVisible(new12{2012 3:1 entry#2+24})\n"
    "entry#2.AddThingActionParam(1)\n"
    "UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK#2.AddScrollingChildAndSetOffsets(entry#2)\n"
    "entry#2.AddChild(UI_QUICK_ACCESS_LIST_ITEMS_ACTIONS)\n"
    "delete(new12)\n"
    "delete(new13)\n"
    "delete(new8)\n"
    "delete(new9)\n"
    "entry#2.delete(1)\n"
    "delete(new6)\n"
    "manager.CreateMenuEntryComponent(L'INVALID NAME', 0, 1, 'UI_WEAPON_MENU_ENTRY_BRANCH_TEMPLATE_FOR_QUICK_ACCESS', 0, 'UI_QUICK_ACCESS_EXPRESSION_MENU_ENTRY_TEXT', 0, 'PC_BUTTON_BASTARD')\n"
    "new(12)\n"
    "new(16)\n"
    "new(12)\n"
    "new(12)\n"
    "new(12)\n"
    "entry#3.AddActionOnVisible(new16{2006 3:5 entry#3+24 3:1})\n"
    "new(16)\n"
    "new(12)\n"
    "new(12)\n"
    "entry#3.AddActionOnVisible(new20{2012 3:5 entry#3+24})\n"
    "entry#3.AddThingActionParam(5)\n"
    "UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK#2.AddScrollingChildAndSetOffsets(entry#3)\n"
    "entry#3.AddChild(UI_QUICK_ACCESS_LIST_ITEMS_ACTIONS)\n"
    "delete(new20)\n"
    "delete(new21)\n"
    "delete(new16)\n"
    "delete(new17)\n"
    "entry#3.delete(1)\n"
    "delete(new15)\n"
    "manager.CreateMenuEntryComponent(L'INVALID NAME', 0, 1, 'UI_WEAPON_MENU_ENTRY_BRANCH_TEMPLATE_FOR_QUICK_ACCESS', 0, 'UI_QUICK_ACCESS_EXPRESSION_MENU_ENTRY_TEXT', 0, 'PC_BUTTON_BASTARD')\n"
    "new(12)\n"
    "new(16)\n"
    "new(12)\n"
    "new(12)\n"
    "new(12)\n"
    "entry#4.AddActionOnVisible(new24{2006 3:7 entry#4+24 3:1})\n"
    "new(16)\n"
    "new(12)\n"
    "new(12)\n"
    "entry#4.AddActionOnVisible(new28{2012 3:7 entry#4+24})\n"
    "entry#4.AddThingActionParam(7)\n"
    "UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK#2.AddScrollingChildAndSetOffsets(entry#4)\n"
    "entry#4.AddChild(UI_QUICK_ACCESS_LIST_ITEMS_ACTIONS)\n"
    "delete(new28)\n"
    "delete(new29)\n"
    "delete(new24)\n"
    "delete(new25)\n"
    "entry#4.delete(1)\n"
    "delete(new23)\n"
    "UI_QUICK_ACCESS_LIST_ITEMS_ACTIONS.delete(1)\n"
    "delete(new5)\n"
    "UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK#2.delete(1)\n"
    "delete(new4)\n"
    "entry.delete(1)\n"
    "delete(new3)\n"
    "bank.GetTextBySymbol('TEXT_GUI_MENU_RENOWN')\n"
    "manager.CreateMenuEntryComponent(L'Renown x 2', 0, 1, 'UI_WEAPON_MENU_ENTRY_BRANCH_TEMPLATE_NEW_FOR_QUICK_ACCESS', 0, '', 0, 'PC_BUTTON_BASTARD')\n"
    "new(12)\n"
    "UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK.AddScrollingChildAndSetOffsets(entry#5)\n"
    "manager.CreateComponent('UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK_ACCESS', 0)\n"
    "new(12)\n"
    "entry#5.AddChild(UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK#3)\n"
    "UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK#3.InitialiseOffsets(2)\n"
    "manager.CreateComponent('UI_QUICK_ACCESS_LIST_ITEMS_ACTIONS', 0)\n"
    "new(12)\n"
    "UI_QUICK_ACCESS_LIST_ITEMS_ACTIONS#2.SetDefaultChild(0)\n"
    "manager.CreateMenuEntryComponent(L'INVALID NAME', 0, 1, 'UI_WEAPON_MENU_ENTRY_BRANCH_TEMPLATE_FOR_QUICK_ACCESS', 0, 'UI_QUICK_ACCESS_EXPRESSION_MENU_ENTRY_TEXT', 0, 'PC_BUTTON_BASTARD')\n"
    "new(12)\n"
    "manager.CreateComponent('UI_ASSIGNED_RIGHT_ITEM_ICON', 0)\n"
    "new(12)\n"
    "entry#6.AddChild(UI_ASSIGNED_RIGHT_ITEM_ICON)\n"
    "UI_ASSIGNED_RIGHT_ITEM_ICON.delete(1)\n"
    "delete(new35)\n"
    "new(16)\n"
    "new(12)\n"
    "new(12)\n"
    "new(12)\n"
    "entry#6.AddActionOnVisible(new36{2006 3:2 entry#6+24 3:1})\n"
    "new(16)\n"
    "new(12)\n"
    "new(12)\n"
    "entry#6.AddActionOnVisible(new40{2012 3:2 entry#6+24})\n"
    "entry#6.AddThingActionParam(2)\n"
    "UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK#3.AddScrollingChildAndSetOffsets(entry#6)\n"
    "entry#6.AddChild(UI_QUICK_ACCESS_LIST_ITEMS_ACTIONS#2)\n"
    "delete(new40)\n"
    "delete(new41)\n"
    "delete(new36)\n"
    "delete(new37)\n"
    "entry#6.delete(1)\n"
    "delete(new34)\n"
    "manager.CreateMenuEntryComponent(L'INVALID NAME', 0, 1, 'UI_WEAPON_MENU_ENTRY_BRANCH_TEMPLATE_FOR_QUICK_ACCESS', 0, 'UI_QUICK_ACCESS_EXPRESSION_MENU_ENTRY_TEXT', 0, 'PC_BUTTON_BASTARD')\n"
    "new(12)\n"
    "new(16)\n"
    "new(12)\n"
    "new(12)\n"
    "new(12)\n"
    "entry#7.AddActionOnVisible(new44{2006 3:6 entry#7+24 3:1})\n"
    "new(16)\n"
    "new(12)\n"
    "new(12)\n"
    "entry#7.AddActionOnVisible(new48{2012 3:6 entry#7+24})\n"
    "entry#7.AddThingActionParam(6)\n"
    "UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK#3.AddScrollingChildAndSetOffsets(entry#7)\n"
    "entry#7.AddChild(UI_QUICK_ACCESS_LIST_ITEMS_ACTIONS#2)\n"
    "delete(new48)\n"
    "delete(new49)\n"
    "delete(new44)\n"
    "delete(new45)\n"
    "entry#7.delete(1)\n"
    "delete(new43)\n"
    "UI_QUICK_ACCESS_LIST_ITEMS_ACTIONS#2.delete(1)\n"
    "delete(new33)\n"
    "UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK#3.delete(1)\n"
    "delete(new32)\n"
    "entry#5.delete(1)\n"
    "delete(new31)\n"
    "bank.GetTextBySymbol('TEXT_GUI_MENU_ALIGNMENT')\n"
    "manager.CreateMenuEntryComponent(L'Alignment x 1', 0, 1, 'UI_WEAPON_MENU_ENTRY_BRANCH_TEMPLATE_NEW_FOR_QUICK_ACCESS', 0, '', 0, 'PC_BUTTON_BASTARD')\n"
    "new(12)\n"
    "UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK.AddScrollingChildAndSetOffsets(entry#8)\n"
    "manager.CreateComponent('UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK_ACCESS', 0)\n"
    "new(12)\n"
    "entry#8.AddChild(UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK#4)\n"
    "UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK#4.InitialiseOffsets(1)\n"
    "manager.CreateComponent('UI_QUICK_ACCESS_LIST_ITEMS_ACTIONS', 0)\n"
    "new(12)\n"
    "UI_QUICK_ACCESS_LIST_ITEMS_ACTIONS#3.SetDefaultChild(0)\n"
    "manager.CreateMenuEntryComponent(L'INVALID NAME', 0, 1, 'UI_WEAPON_MENU_ENTRY_BRANCH_TEMPLATE_FOR_QUICK_ACCESS', 0, 'UI_QUICK_ACCESS_EXPRESSION_MENU_ENTRY_TEXT', 0, 'PC_BUTTON_BASTARD')\n"
    "new(12)\n"
    "manager.CreateComponent('UI_ASSIGNED_UP_ITEM_ICON', 0)\n"
    "new(12)\n"
    "entry#9.AddChild(UI_ASSIGNED_UP_ITEM_ICON)\n"
    "UI_ASSIGNED_UP_ITEM_ICON.delete(1)\n"
    "delete(new55)\n"
    "new(16)\n"
    "new(12)\n"
    "new(12)\n"
    "new(12)\n"
    "entry#9.AddActionOnVisible(new56{2006 3:3 entry#9+24 3:1})\n"
    "new(16)\n"
    "new(12)\n"
    "new(12)\n"
    "entry#9.AddActionOnVisible(new60{2012 3:3 entry#9+24})\n"
    "entry#9.AddThingActionParam(3)\n"
    "UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK#4.AddScrollingChildAndSetOffsets(entry#9)\n"
    "entry#9.AddChild(UI_QUICK_ACCESS_LIST_ITEMS_ACTIONS#3)\n"
    "delete(new60)\n"
    "delete(new61)\n"
    "delete(new56)\n"
    "delete(new57)\n"
    "entry#9.delete(1)\n"
    "delete(new54)\n"
    "UI_QUICK_ACCESS_LIST_ITEMS_ACTIONS#3.delete(1)\n"
    "delete(new53)\n"
    "UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK#4.delete(1)\n"
    "delete(new52)\n"
    "entry#8.delete(1)\n"
    "delete(new51)\n"
    "bank.GetTextBySymbol('TEXT_GUI_MENU_STEALTH')\n"
    "manager.CreateMenuEntryComponent(L'Stealth x 1', 0, 1, 'UI_WEAPON_MENU_ENTRY_BRANCH_TEMPLATE_NEW_FOR_QUICK_ACCESS', 0, '', 0, 'PC_BUTTON_BASTARD')\n"
    "new(12)\n"
    "UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK.AddScrollingChildAndSetOffsets(entry#10)\n"
    "manager.CreateComponent('UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK_ACCESS', 0)\n"
    "new(12)\n"
    "entry#10.AddChild(UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK#5)\n"
    "UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK#5.InitialiseOffsets(1)\n"
    "manager.CreateComponent('UI_QUICK_ACCESS_LIST_ITEMS_ACTIONS', 0)\n"
    "new(12)\n"
    "UI_QUICK_ACCESS_LIST_ITEMS_ACTIONS#4.SetDefaultChild(0)\n"
    "manager.CreateMenuEntryComponent(L'INVALID NAME', 0, 1, 'UI_WEAPON_MENU_ENTRY_BRANCH_TEMPLATE_FOR_QUICK_ACCESS', 0, 'UI_QUICK_ACCESS_EXPRESSION_MENU_ENTRY_TEXT', 0, 'PC_BUTTON_BASTARD')\n"
    "new(12)\n"
    "manager.CreateComponent('UI_ASSIGNED_DOWN_ITEM_ICON', 0)\n"
    "new(12)\n"
    "entry#11.AddChild(UI_ASSIGNED_DOWN_ITEM_ICON)\n"
    "UI_ASSIGNED_DOWN_ITEM_ICON.delete(1)\n"
    "delete(new67)\n"
    "new(16)\n"
    "new(12)\n"
    "new(12)\n"
    "new(12)\n"
    "entry#11.AddActionOnVisible(new68{2006 3:4 entry#11+24 3:1})\n"
    "new(16)\n"
    "new(12)\n"
    "new(12)\n"
    "entry#11.AddActionOnVisible(new72{2012 3:4 entry#11+24})\n"
    "entry#11.AddThingActionParam(4)\n"
    "UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK#5.AddScrollingChildAndSetOffsets(entry#11)\n"
    "entry#11.AddChild(UI_QUICK_ACCESS_LIST_ITEMS_ACTIONS#4)\n"
    "delete(new72)\n"
    "delete(new73)\n"
    "delete(new68)\n"
    "delete(new69)\n"
    "entry#11.delete(1)\n"
    "delete(new66)\n"
    "UI_QUICK_ACCESS_LIST_ITEMS_ACTIONS#4.delete(1)\n"
    "delete(new65)\n"
    "UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK#5.delete(1)\n"
    "delete(new64)\n"
    "entry#10.delete(1)\n"
    "delete(new63)\n"
    "UI_LIST_QUICK_ACCESS_MENU.InitialiseOffsets(2)\n"
    "bank.GetTextBySymbol('TEXT_GUI_MENU_ITEMS')\n"
    "manager.CreateMenuEntryComponent(L'Items x 3', 0, 1, 'UI_WEAPON_MENU_ENTRY_BRANCH_TEMPLATE_FOR_QUICK_ACCESS_ROOT', 0, '', 0, 'PC_BUTTON_BASTARD')\n"
    "new(12)\n"
    "new(12)\n"
    "entry#12.AddActionOnBack(new1{79})\n"
    "entry#12.AddChild(things)\n"
    "UI_LIST_QUICK_ACCESS_MENU.AddScrollingChildAndSetOffsets(entry#12)\n"
    "things.delete(1)\n"
    "delete(new76)\n"
    "entry#12.delete(1)\n"
    "delete(new75)\n"
    "bank.GetTextBySymbol('TEXT_GUI_MENU_EXPRESSIONS')\n"
    "manager.CreateMenuEntryComponent(L'Expressions x 7', 25, 0.66667, 'UI_WEAPON_MENU_ENTRY_BRANCH_TEMPLATE_FOR_QUICK_ACCESS_ROOT', 0, '', 0, 'PC_BUTTON_BASTARD')\n"
    "new(12)\n"
    "new(12)\n"
    "entry#13.AddActionOnBack(new1{79})\n"
    "entry#13.AddChild(UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK)\n"
    "UI_LIST_QUICK_ACCESS_MENU.AddScrollingChildAndSetOffsets(entry#13)\n"
    "UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK.delete(1)\n"
    "delete(new78)\n"
    "entry#13.delete(1)\n"
    "delete(new77)\n"
    "UI_LIST_QUICK_ACCESS_MENU.Initialise()\n"
    "UI_LIST_QUICK_ACCESS_MENU.ChangeState(5)\n"
    "menu.GetPlayerManager()\n"
    "?.GetMainPlayer()\n"
    "?.AddMode(36, 0)\n"
    "gui.SetSpecialAbilityButtonsAsDisplaying(1, 1)\n"
    "delete(new1)\n"
    "delete(new2)\n"
    "   ItemsMenuEntries[1] = entry#2\n"
    "   AssignedIcons[2] = UI_ASSIGNED_LEFT_ITEM_ICON\n"
    "   ItemsMenuEntries[5] = entry#3\n"
    "   ItemsMenuEntries[7] = entry#4\n"
    "   ItemsMenuEntries[2] = entry#6\n"
    "   AssignedIcons[3] = UI_ASSIGNED_RIGHT_ITEM_ICON\n"
    "   ItemsMenuEntries[6] = entry#7\n"
    "   ItemsMenuEntries[3] = entry#9\n"
    "   AssignedIcons[0] = UI_ASSIGNED_UP_ITEM_ICON\n"
    "   ItemsMenuEntries[4] = entry#11\n"
    "   AssignedIcons[1] = UI_ASSIGNED_DOWN_ITEM_ICON\n"
    "-- it is active\n"
    "-- no expressions\n"
    "GFGetTime()\n"
    "manager.ClearActionParams()\n"
    "manager.SetInventory(inventory)\n"
    "new(16)\n"
    "new(12)\n"
    "manager.CreateComponent('UI_LIST_QUICK_ACCESS_MENU', 0)\n"
    "menu.GetItemsListUI(0, UI_LIST_QUICK_ACCESS_MENU#2)\n"
    "inventory.GetAllItems()\n"
    "UI_LIST_QUICK_ACCESS_MENU#2.InitialiseOffsets(1)\n"
    "bank.GetTextBySymbol('TEXT_GUI_MENU_ITEMS')\n"
    "manager.CreateMenuEntryComponent(L'Items', 0, 1, 'UI_WEAPON_MENU_ENTRY_BRANCH_TEMPLATE_FOR_QUICK_ACCESS_ROOT', 0, '', 0, 'PC_BUTTON_BASTARD')\n"
    "new(12)\n"
    "new(12)\n"
    "entry#14.AddActionOnBack(new79{79})\n"
    "entry#14.AddChild(things#2)\n"
    "UI_LIST_QUICK_ACCESS_MENU#2.AddScrollingChildAndSetOffsets(entry#14)\n"
    "things#2.delete(1)\n"
    "delete(new82)\n"
    "entry#14.delete(1)\n"
    "delete(new81)\n"
    "UI_LIST_QUICK_ACCESS_MENU#2.Initialise()\n"
    "UI_LIST_QUICK_ACCESS_MENU#2.ChangeState(5)\n"
    "menu.GetPlayerManager()\n"
    "?.GetMainPlayer()\n"
    "?.AddMode(36, 0)\n"
    "gui.SetSpecialAbilityButtonsAsDisplaying(1, 1)\n"
    "delete(new79)\n"
    "delete(new80)\n"
    "-- nothing at all\n"
    "GFGetTime()\n"
    "manager.ClearActionParams()\n"
    "manager.SetInventory(inventory)\n"
    "new(16)\n"
    "new(12)\n"
    "manager.CreateComponent('UI_LIST_QUICK_ACCESS_MENU', 0)\n"
    "menu.GetItemsListUI(0, UI_LIST_QUICK_ACCESS_MENU#3)\n"
    "inventory.GetAllItems()\n"
    "UI_LIST_QUICK_ACCESS_MENU#3.delete(1)\n"
    "delete(new83)\n"
    "delete(new84)\n"
    "-- only expressions\n"
    "GFGetTime()\n"
    "manager.ClearActionParams()\n"
    "manager.SetInventory(inventory)\n"
    "new(16)\n"
    "new(12)\n"
    "manager.CreateComponent('UI_LIST_QUICK_ACCESS_MENU', 0)\n"
    "menu.GetItemsListUI(0, UI_LIST_QUICK_ACCESS_MENU#4)\n"
    "inventory.GetAllItems()\n"
    "menu.GetDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(1)\n"
    "?.GetPDefFromGlobalIndex(21)\n"
    "menu.GetDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(41)\n"
    "menu.GetDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(2)\n"
    "?.GetPDefFromGlobalIndex(22)\n"
    "menu.GetDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(42)\n"
    "menu.GetDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(3)\n"
    "?.GetPDefFromGlobalIndex(23)\n"
    "menu.GetDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(43)\n"
    "menu.GetDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(4)\n"
    "?.GetPDefFromGlobalIndex(24)\n"
    "menu.GetDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(44)\n"
    "menu.GetDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(5)\n"
    "?.GetPDefFromGlobalIndex(25)\n"
    "menu.GetDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(45)\n"
    "menu.GetDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(6)\n"
    "?.GetPDefFromGlobalIndex(26)\n"
    "menu.GetDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(46)\n"
    "menu.GetDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(7)\n"
    "?.GetPDefFromGlobalIndex(27)\n"
    "menu.GetDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(47)\n"
    "manager.CreateComponent('UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK_ACCESS', 0)\n"
    "UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK#6.InitialiseOffsets(4)\n"
    "bank.GetTextBySymbol('TEXT_GUI_MENU_SOCIAL')\n"
    "manager.CreateMenuEntryComponent(L'Social x 3', 0, 1, 'UI_WEAPON_MENU_ENTRY_BRANCH_TEMPLATE_NEW_FOR_QUICK_ACCESS', 0, '', 0, 'PC_BUTTON_BASTARD')\n"
    "new(12)\n"
    "UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK#6.AddScrollingChildAndSetOffsets(entry#15)\n"
    "manager.CreateComponent('UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK_ACCESS', 0)\n"
    "new(12)\n"
    "entry#15.AddChild(UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK#7)\n"
    "UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK#7.InitialiseOffsets(3)\n"
    "manager.CreateComponent('UI_QUICK_ACCESS_LIST_ITEMS_ACTIONS', 0)\n"
    "new(12)\n"
    "UI_QUICK_ACCESS_LIST_ITEMS_ACTIONS#5.SetDefaultChild(0)\n"
    "manager.CreateMenuEntryComponent(L'INVALID NAME', 0, 1, 'UI_WEAPON_MENU_ENTRY_BRANCH_TEMPLATE_FOR_QUICK_ACCESS', 0, 'UI_QUICK_ACCESS_EXPRESSION_MENU_ENTRY_TEXT', 0, 'PC_BUTTON_BASTARD')\n"
    "new(12)\n"
    "manager.CreateComponent('UI_ASSIGNED_LEFT_ITEM_ICON', 0)\n"
    "new(12)\n"
    "entry#16.AddChild(UI_ASSIGNED_LEFT_ITEM_ICON#2)\n"
    "UI_ASSIGNED_LEFT_ITEM_ICON#2.delete(1)\n"
    "delete(new91)\n"
    "new(16)\n"
    "new(12)\n"
    "new(12)\n"
    "new(12)\n"
    "entry#16.AddActionOnVisible(new92{2006 3:1 entry#16+24 3:1})\n"
    "new(16)\n"
    "new(12)\n"
    "new(12)\n"
    "entry#16.AddActionOnVisible(new96{2012 3:1 entry#16+24})\n"
    "entry#16.AddThingActionParam(1)\n"
    "UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK#7.AddScrollingChildAndSetOffsets(entry#16)\n"
    "entry#16.AddChild(UI_QUICK_ACCESS_LIST_ITEMS_ACTIONS#5)\n"
    "delete(new96)\n"
    "delete(new97)\n"
    "delete(new92)\n"
    "delete(new93)\n"
    "entry#16.delete(1)\n"
    "delete(new90)\n"
    "manager.CreateMenuEntryComponent(L'INVALID NAME', 0, 1, 'UI_WEAPON_MENU_ENTRY_BRANCH_TEMPLATE_FOR_QUICK_ACCESS', 0, 'UI_QUICK_ACCESS_EXPRESSION_MENU_ENTRY_TEXT', 0, 'PC_BUTTON_BASTARD')\n"
    "new(12)\n"
    "new(16)\n"
    "new(12)\n"
    "new(12)\n"
    "new(12)\n"
    "entry#17.AddActionOnVisible(new100{2006 3:5 entry#17+24 3:1})\n"
    "new(16)\n"
    "new(12)\n"
    "new(12)\n"
    "entry#17.AddActionOnVisible(new104{2012 3:5 entry#17+24})\n"
    "entry#17.AddThingActionParam(5)\n"
    "UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK#7.AddScrollingChildAndSetOffsets(entry#17)\n"
    "entry#17.AddChild(UI_QUICK_ACCESS_LIST_ITEMS_ACTIONS#5)\n"
    "delete(new104)\n"
    "delete(new105)\n"
    "delete(new100)\n"
    "delete(new101)\n"
    "entry#17.delete(1)\n"
    "delete(new99)\n"
    "manager.CreateMenuEntryComponent(L'INVALID NAME', 0, 1, 'UI_WEAPON_MENU_ENTRY_BRANCH_TEMPLATE_FOR_QUICK_ACCESS', 0, 'UI_QUICK_ACCESS_EXPRESSION_MENU_ENTRY_TEXT', 0, 'PC_BUTTON_BASTARD')\n"
    "new(12)\n"
    "new(16)\n"
    "new(12)\n"
    "new(12)\n"
    "new(12)\n"
    "entry#18.AddActionOnVisible(new108{2006 3:7 entry#18+24 3:1})\n"
    "new(16)\n"
    "new(12)\n"
    "new(12)\n"
    "entry#18.AddActionOnVisible(new112{2012 3:7 entry#18+24})\n"
    "entry#18.AddThingActionParam(7)\n"
    "UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK#7.AddScrollingChildAndSetOffsets(entry#18)\n"
    "entry#18.AddChild(UI_QUICK_ACCESS_LIST_ITEMS_ACTIONS#5)\n"
    "delete(new112)\n"
    "delete(new113)\n"
    "delete(new108)\n"
    "delete(new109)\n"
    "entry#18.delete(1)\n"
    "delete(new107)\n"
    "UI_QUICK_ACCESS_LIST_ITEMS_ACTIONS#5.delete(1)\n"
    "delete(new89)\n"
    "UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK#7.delete(1)\n"
    "delete(new88)\n"
    "entry#15.delete(1)\n"
    "delete(new87)\n"
    "bank.GetTextBySymbol('TEXT_GUI_MENU_RENOWN')\n"
    "manager.CreateMenuEntryComponent(L'Renown x 2', 0, 1, 'UI_WEAPON_MENU_ENTRY_BRANCH_TEMPLATE_NEW_FOR_QUICK_ACCESS', 0, '', 0, 'PC_BUTTON_BASTARD')\n"
    "new(12)\n"
    "UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK#6.AddScrollingChildAndSetOffsets(entry#19)\n"
    "manager.CreateComponent('UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK_ACCESS', 0)\n"
    "new(12)\n"
    "entry#19.AddChild(UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK#8)\n"
    "UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK#8.InitialiseOffsets(2)\n"
    "manager.CreateComponent('UI_QUICK_ACCESS_LIST_ITEMS_ACTIONS', 0)\n"
    "new(12)\n"
    "UI_QUICK_ACCESS_LIST_ITEMS_ACTIONS#6.SetDefaultChild(0)\n"
    "manager.CreateMenuEntryComponent(L'INVALID NAME', 0, 1, 'UI_WEAPON_MENU_ENTRY_BRANCH_TEMPLATE_FOR_QUICK_ACCESS', 0, 'UI_QUICK_ACCESS_EXPRESSION_MENU_ENTRY_TEXT', 0, 'PC_BUTTON_BASTARD')\n"
    "new(12)\n"
    "manager.CreateComponent('UI_ASSIGNED_RIGHT_ITEM_ICON', 0)\n"
    "new(12)\n"
    "entry#20.AddChild(UI_ASSIGNED_RIGHT_ITEM_ICON#2)\n"
    "UI_ASSIGNED_RIGHT_ITEM_ICON#2.delete(1)\n"
    "delete(new119)\n"
    "new(16)\n"
    "new(12)\n"
    "new(12)\n"
    "new(12)\n"
    "entry#20.AddActionOnVisible(new120{2006 3:2 entry#20+24 3:1})\n"
    "new(16)\n"
    "new(12)\n"
    "new(12)\n"
    "entry#20.AddActionOnVisible(new124{2012 3:2 entry#20+24})\n"
    "entry#20.AddThingActionParam(2)\n"
    "UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK#8.AddScrollingChildAndSetOffsets(entry#20)\n"
    "entry#20.AddChild(UI_QUICK_ACCESS_LIST_ITEMS_ACTIONS#6)\n"
    "delete(new124)\n"
    "delete(new125)\n"
    "delete(new120)\n"
    "delete(new121)\n"
    "entry#20.delete(1)\n"
    "delete(new118)\n"
    "manager.CreateMenuEntryComponent(L'INVALID NAME', 0, 1, 'UI_WEAPON_MENU_ENTRY_BRANCH_TEMPLATE_FOR_QUICK_ACCESS', 0, 'UI_QUICK_ACCESS_EXPRESSION_MENU_ENTRY_TEXT', 0, 'PC_BUTTON_BASTARD')\n"
    "new(12)\n"
    "new(16)\n"
    "new(12)\n"
    "new(12)\n"
    "new(12)\n"
    "entry#21.AddActionOnVisible(new128{2006 3:6 entry#21+24 3:1})\n"
    "new(16)\n"
    "new(12)\n"
    "new(12)\n"
    "entry#21.AddActionOnVisible(new132{2012 3:6 entry#21+24})\n"
    "entry#21.AddThingActionParam(6)\n"
    "UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK#8.AddScrollingChildAndSetOffsets(entry#21)\n"
    "entry#21.AddChild(UI_QUICK_ACCESS_LIST_ITEMS_ACTIONS#6)\n"
    "delete(new132)\n"
    "delete(new133)\n"
    "delete(new128)\n"
    "delete(new129)\n"
    "entry#21.delete(1)\n"
    "delete(new127)\n"
    "UI_QUICK_ACCESS_LIST_ITEMS_ACTIONS#6.delete(1)\n"
    "delete(new117)\n"
    "UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK#8.delete(1)\n"
    "delete(new116)\n"
    "entry#19.delete(1)\n"
    "delete(new115)\n"
    "bank.GetTextBySymbol('TEXT_GUI_MENU_ALIGNMENT')\n"
    "manager.CreateMenuEntryComponent(L'Alignment x 1', 0, 1, 'UI_WEAPON_MENU_ENTRY_BRANCH_TEMPLATE_NEW_FOR_QUICK_ACCESS', 0, '', 0, 'PC_BUTTON_BASTARD')\n"
    "new(12)\n"
    "UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK#6.AddScrollingChildAndSetOffsets(entry#22)\n"
    "manager.CreateComponent('UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK_ACCESS', 0)\n"
    "new(12)\n"
    "entry#22.AddChild(UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK#9)\n"
    "UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK#9.InitialiseOffsets(1)\n"
    "manager.CreateComponent('UI_QUICK_ACCESS_LIST_ITEMS_ACTIONS', 0)\n"
    "new(12)\n"
    "UI_QUICK_ACCESS_LIST_ITEMS_ACTIONS#7.SetDefaultChild(0)\n"
    "manager.CreateMenuEntryComponent(L'INVALID NAME', 0, 1, 'UI_WEAPON_MENU_ENTRY_BRANCH_TEMPLATE_FOR_QUICK_ACCESS', 0, 'UI_QUICK_ACCESS_EXPRESSION_MENU_ENTRY_TEXT', 0, 'PC_BUTTON_BASTARD')\n"
    "new(12)\n"
    "manager.CreateComponent('UI_ASSIGNED_UP_ITEM_ICON', 0)\n"
    "new(12)\n"
    "entry#23.AddChild(UI_ASSIGNED_UP_ITEM_ICON#2)\n"
    "UI_ASSIGNED_UP_ITEM_ICON#2.delete(1)\n"
    "delete(new139)\n"
    "new(16)\n"
    "new(12)\n"
    "new(12)\n"
    "new(12)\n"
    "entry#23.AddActionOnVisible(new140{2006 3:3 entry#23+24 3:1})\n"
    "new(16)\n"
    "new(12)\n"
    "new(12)\n"
    "entry#23.AddActionOnVisible(new144{2012 3:3 entry#23+24})\n"
    "entry#23.AddThingActionParam(3)\n"
    "UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK#9.AddScrollingChildAndSetOffsets(entry#23)\n"
    "entry#23.AddChild(UI_QUICK_ACCESS_LIST_ITEMS_ACTIONS#7)\n"
    "delete(new144)\n"
    "delete(new145)\n"
    "delete(new140)\n"
    "delete(new141)\n"
    "entry#23.delete(1)\n"
    "delete(new138)\n"
    "UI_QUICK_ACCESS_LIST_ITEMS_ACTIONS#7.delete(1)\n"
    "delete(new137)\n"
    "UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK#9.delete(1)\n"
    "delete(new136)\n"
    "entry#22.delete(1)\n"
    "delete(new135)\n"
    "bank.GetTextBySymbol('TEXT_GUI_MENU_STEALTH')\n"
    "manager.CreateMenuEntryComponent(L'Stealth x 1', 0, 1, 'UI_WEAPON_MENU_ENTRY_BRANCH_TEMPLATE_NEW_FOR_QUICK_ACCESS', 0, '', 0, 'PC_BUTTON_BASTARD')\n"
    "new(12)\n"
    "UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK#6.AddScrollingChildAndSetOffsets(entry#24)\n"
    "manager.CreateComponent('UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK_ACCESS', 0)\n"
    "new(12)\n"
    "entry#24.AddChild(UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK#10)\n"
    "UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK#10.InitialiseOffsets(1)\n"
    "manager.CreateComponent('UI_QUICK_ACCESS_LIST_ITEMS_ACTIONS', 0)\n"
    "new(12)\n"
    "UI_QUICK_ACCESS_LIST_ITEMS_ACTIONS#8.SetDefaultChild(0)\n"
    "manager.CreateMenuEntryComponent(L'INVALID NAME', 0, 1, 'UI_WEAPON_MENU_ENTRY_BRANCH_TEMPLATE_FOR_QUICK_ACCESS', 0, 'UI_QUICK_ACCESS_EXPRESSION_MENU_ENTRY_TEXT', 0, 'PC_BUTTON_BASTARD')\n"
    "new(12)\n"
    "manager.CreateComponent('UI_ASSIGNED_DOWN_ITEM_ICON', 0)\n"
    "new(12)\n"
    "entry#25.AddChild(UI_ASSIGNED_DOWN_ITEM_ICON#2)\n"
    "UI_ASSIGNED_DOWN_ITEM_ICON#2.delete(1)\n"
    "delete(new151)\n"
    "new(16)\n"
    "new(12)\n"
    "new(12)\n"
    "new(12)\n"
    "entry#25.AddActionOnVisible(new152{2006 3:4 entry#25+24 3:1})\n"
    "new(16)\n"
    "new(12)\n"
    "new(12)\n"
    "entry#25.AddActionOnVisible(new156{2012 3:4 entry#25+24})\n"
    "entry#25.AddThingActionParam(4)\n"
    "UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK#10.AddScrollingChildAndSetOffsets(entry#25)\n"
    "entry#25.AddChild(UI_QUICK_ACCESS_LIST_ITEMS_ACTIONS#8)\n"
    "delete(new156)\n"
    "delete(new157)\n"
    "delete(new152)\n"
    "delete(new153)\n"
    "entry#25.delete(1)\n"
    "delete(new150)\n"
    "UI_QUICK_ACCESS_LIST_ITEMS_ACTIONS#8.delete(1)\n"
    "delete(new149)\n"
    "UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK#10.delete(1)\n"
    "delete(new148)\n"
    "entry#24.delete(1)\n"
    "delete(new147)\n"
    "UI_LIST_QUICK_ACCESS_MENU#4.InitialiseOffsets(1)\n"
    "bank.GetTextBySymbol('TEXT_GUI_MENU_EXPRESSIONS')\n"
    "manager.CreateMenuEntryComponent(L'Expressions x 7', 25, 0.66667, 'UI_WEAPON_MENU_ENTRY_BRANCH_TEMPLATE_FOR_QUICK_ACCESS_ROOT', 0, '', 0, 'PC_BUTTON_BASTARD')\n"
    "new(12)\n"
    "new(12)\n"
    "entry#26.AddActionOnBack(new85{79})\n"
    "entry#26.AddChild(UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK#6)\n"
    "UI_LIST_QUICK_ACCESS_MENU#4.AddScrollingChildAndSetOffsets(entry#26)\n"
    "UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK#6.delete(1)\n"
    "delete(new160)\n"
    "entry#26.delete(1)\n"
    "delete(new159)\n"
    "UI_LIST_QUICK_ACCESS_MENU#4.Initialise()\n"
    "UI_LIST_QUICK_ACCESS_MENU#4.ChangeState(5)\n"
    "menu.GetPlayerManager()\n"
    "?.GetMainPlayer()\n"
    "?.AddMode(36, 0)\n"
    "gui.SetSpecialAbilityButtonsAsDisplaying(1, 1)\n"
    "delete(new85)\n"
    "delete(new86)\n"
    "   ItemsMenuEntries[1] = entry#16\n"
    "   AssignedIcons[2] = UI_ASSIGNED_LEFT_ITEM_ICON#2\n"
    "   ItemsMenuEntries[5] = entry#17\n"
    "   ItemsMenuEntries[7] = entry#18\n"
    "   ItemsMenuEntries[2] = entry#20\n"
    "   AssignedIcons[3] = UI_ASSIGNED_RIGHT_ITEM_ICON#2\n"
    "   ItemsMenuEntries[6] = entry#21\n"
    "   ItemsMenuEntries[3] = entry#23\n"
    "   AssignedIcons[0] = UI_ASSIGNED_UP_ITEM_ICON#2\n"
    "   ItemsMenuEntries[4] = entry#25\n"
    "   AssignedIcons[1] = UI_ASSIGNED_DOWN_ITEM_ICON#2\n";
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
    g_show = argc > 1; Fill_CComponent(); Fill_CManager(); Fill_CList(); Fill_CMenuEntry(); Name(g_manager, "manager");
    Put(g_manager, 0, (void*)g_CManager); Name(g_menu, "menu"); Name(g_inventory, "inventory"); Put(g_menu, 4, (void*)g_thing); static char game[0x40]; PMainGameComponent = game; Put(game, 0x14, "bank"); Name(AT(void*, game, 0x14), "bank");
    // defs 1 to 7: expressions 21 to 27 of types 0, 1, 2, 3, 0, 1 and an unknown one; 8: a thing without expression; 9: its expression def is missing
    for (int i = 1; i <= 9; ++i) { char b[10]; sprintf(b, "def%d", i); Def* d = MakeDef(b); if (i == 8) continue; AddSub(d, "CExpressionSubDef", 20 + i); sprintf(b, "def%d", 20 + i); Put(MakeDef(b), 0x28, (long)(i == 9 ? 0 : 40 + i)); sprintf(b, "def%d", 40 + i); Put(MakeDef(b), 0x8c, (long)(i == 7 ? 9 : (i - 1) % 4)); }
    static const long quick[4] = { 3, 4, 1, 2 }; Put(g_inventory, 0x148, (void*)quick); Put(g_inventory, 0x14c, (void*)(quick + 4)); Put(g_inventory, 0x150, (void*)(quick + 4)); int strings = g_live;
    static SComponent map[1]; map[0].Type = 17; map[0].Component = g_inventory; Give(g_thing, 17, map, 1);
    Put(g_inventory, 0x1fc, One(3)); Put(g_inventory, 0x200, 1L); Put(g_inventory, 0x208, One(4)); Put(g_inventory, 0x20c, 1L); PClass[0] = g_gui; PClass[1] = Count(g_gui); Name(g_gui, "gui");
    Say("-- expressions and items"); Activate(g_menu); Sets(); CHECK2(AT(double, g_menu, 0x20) == 12.5 && g_menu[0x0c] == 1 && g_menu[0x28] == 1); CHECK2(AT(long, g_inventory, 0x200) == 0 && AT(long, g_inventory, 0x20c) == 0);
    void** v = AT(void**, g_menu, 0x10); CHECK2(AT(void**, g_menu, 0x14) == v + 1 && v[0] == Named("UI_LIST_QUICK_ACCESS_MENU"));
    Say("-- it is active"); Activate(g_menu); g_menu[0x0c] = 0; Say("-- no expressions"); g_itemCount = 0; g_things = 0; Activate(g_menu); CHECK2(g_menu[0x0c] == 1 && AT(void**, g_menu, 0x14) == AT(void**, g_menu, 0x10) + 2);
    g_menu[0x0c] = 0; g_menu[0x28] = 0; Say("-- nothing at all"); g_things = -1; Activate(g_menu); CHECK2(g_menu[0x0c] == 0 && g_menu[0x28] == 0 && AT(void**, g_menu, 0x14) == AT(void**, g_menu, 0x10) + 2);
    Say("-- only expressions"); g_itemCount = 7; Activate(g_menu); Sets(); g_live -= strings;
    if (g_show) { printf("live %d\n", g_live); return 0; }                         // with an argument: only the list of the calls
    if (Compare()) return 1;
    if (g_live != 0) { printf("FAIL: %d strings are left\n", g_live); return 1; }
    puts("00628000_TEST PASS");
    return 0;
}
