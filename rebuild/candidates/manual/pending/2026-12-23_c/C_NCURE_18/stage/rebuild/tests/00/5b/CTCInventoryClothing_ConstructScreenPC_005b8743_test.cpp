// Behaviour test for 0x005B8743 CTCInventoryClothing::ConstructScreenPC(CComponent*), linked with the row's object: items of every part, a suit with a real part, a suit of nothing and the suit of bare skin go into their part lists;
// the entries of the screen with counts, descriptions, fixed parts, the dimmed fourth button and the made part lists; then only two parts, and a part whose list is not made.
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
static void* g_CText[200];
static void* g_CViewport[200];
static void** Kind(const char* name) { if (!strncmp(name, "PC_SUB_LIST", 11)) return g_CList; if (!strncmp(name, "UI_SUB_LIST", 11)) return g_CList; if (!strncmp(name, "entry", 5)) return g_CMenuEntry; if (!strncmp(name, "PC_TITLE", 8)) return g_CText; if (!strncmp(name, "UI_TITLE_NEW", 12)) return g_CText; if (!strncmp(name, "PC_SUBTITLE", 11)) return g_CText; if (!strncmp(name, "UI_TEXT_WEAPONS", 15)) return g_CText; if (!strncmp(name, "UI_SCROLLING", 12)) return g_CViewport; return g_CComponent; }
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
extern "C" { void* PMainGameComponent; }
static char g_clothing[0x170]; static const long g_all[9] = { 1, 2, 3, 4, 5, 6, 7, 8, 9 }; static const long* g_items = g_all; static int g_itemCount = 9; static long g_empty = -1;
static TreeNode* Suit(long item) { TreeNode* h = EmptyTree(); TreeNode* n = (TreeNode*)calloc(1, 64); n->Black = 1; n->Parent = h; Put(n, 0x10, 1L); Put(n, 0x14, item); h->Parent = h->Left = h->Right = n; return h; }     // one part and the item for it
static Ui* Button(Ui* u) { if (!AT(void*, u, 0x24)) { TreeNode* h = Suit(0); Put(h->Parent, 0x10 + 4 + 0x18, 0x80c82064L); Put(u, 0x24, h); } return u; }                              // its states: one, with a colour
// stand-ins: outside functions first, then the class-table slots
extern "C" void* __fastcall M0__Vector_base(char** self, int, unsigned int n, void*) { self[0] = self[1] = (char*)calloc(n + 1, 8); self[2] = self[0] + 8 * n; return self; }
extern "C" void* __fastcall M1_CAction(long* self) { self[0] = -1; self[1] = (long)NewList(); self[2] = (long)NewList(); return self; }
extern "C" void* __fastcall M2_CActionParamString(long* self, int, const CWide& value) { self[1] = 4; new (self + 2) CWide(value); return self; }
extern "C" void* __fastcall M3_CCharString(CStr* self, int, const char* text, long length) { new (self) CStr(text, length); return self; }
extern "C" void* __fastcall M4_CWideString(CWide* self, int, const CWide& other) { new (self) CWide(other); return self; }
extern "C" void* __fastcall M5_CWideString(CWide* self) { new (self) CWide(L""); return self; }
extern "C" void __fastcall M6__List_base(Link** self) { *self = 0; }
extern "C" void __fastcall M7_vector(CWide** self) { for (CWide* p = self[0]; p != self[1]; ++p) p->~CWide(); self[0] = self[1] = 0; }
extern "C" void __fastcall M8_CAction(void* self) { }
extern "C" void __fastcall M9_CCharString(CStr* self) { self->~CStr(); }
extern "C" void __fastcall M10_CWideString(CWide* self) { self->~CWide(); }
extern "C" void* __fastcall M13_operator(CWide* self, int, const CWide& other) { wchar_t t[300]; wcscpy(t, Text(*self)); wcscat(t, Text(other)); CWide s(t); self->Data = s.Data; return self; }
extern "C" void* __fastcall M14_ConstructClothingListPC(void* self, int, long** items, void* viewport, void* frame, long part, bool fixed) { B(self, "ConstructClothingListPC"); for (long* p = items[0]; p != items[1]; p += 2) { N(p[0]); N(p[1]); } P(";"); I(viewport); I(frame); N(part); N(fixed); E(); return part == g_empty ? 0 : Make(g_CComponent, "clothes"); }
extern "C" void __fastcall M15_ConstructTitleString(void* self, int, CWide& title) { B(self, "ConstructTitleString"); E(); CWide s(L"Clothes"); title.Data = s.Data; }
extern "C" void* __fastcall M16_CreateComponent(void* self, int, const CStr& name, bool b) { Ui* u = Make(Kind(Text(name)), Text(name)); B(self, "CreateComponent"); Q(name); N(b); E(); return u; }
extern "C" void* __fastcall M17_CreateMenuDescPC(void* self, int, void* r, const CStr& a0) { B(self, "CreateMenuDescPC"); Q(a0); void* v = (void*)E(); ((void**)r)[0] = v; ((long**)r)[1] = v ? Count(v) : 0; return r; }
extern "C" void* __fastcall M18_CreateMenuEntryComponent(void* self, int, const CWide& text, float a, float b, const CStr& c, float d, CStr e, float f, CStr g) { Ui* u = Make(Kind("entry"), "entry"); B(self, "CreateMenuEntryComponent"); Q(text); F(a); F(b); Q(c); F(d); Q(e); F(f); Q(g); E(); return u; }
extern "C" void* __fastcall M19_GFIntToWideString(void* r, long value) { wchar_t t[20]; swprintf(t, L"%ld", value); new (r) CWide(t); return r; }
extern "C" void __fastcall M20_GetAllItems(void* self, int, long** items) { B(self, "GetAllItems"); E(); long* v = (long*)malloc(8 * g_itemCount + 8); for (int i = 0; i < g_itemCount; ++i) { v[2 * i] = g_items[i]; v[2 * i + 1] = i + 2; } items[0] = v; items[1] = items[2] = v + 2 * g_itemCount; }
extern "C" void __fastcall M21_GetAppearanceModifierList(void* self, int, Link** list, long type) { B(self, "GetAppearanceModifierList"); N(type); E(); for (int i = 0; i < 3; ++i) Append(*list, (void*)(i == 0 ? 3 : i == 1 ? 8 : 1)); }
extern "C" long __fastcall M22_GetDefGlobalIndexFromName(void* self, int, const CStr& a0) { B(self, "GetDefGlobalIndexFromName"); Q(a0); return E(); }
extern "C" void* __fastcall M23_GetDefinitionManager(void* self, int) { B(self, "GetDefinitionManager");  return (void*)E(); }
extern "C" void* __fastcall M24_GetInstance() { return g_manager; }
extern "C" long __fastcall M25_GetNumberOfItemsOfTypeInInventory(void* self, int, long a0) { B(self, "GetNumberOfItemsOfTypeInInventory"); N(a0); return E(); }
extern "C" void* __fastcall M26_GetPDefFromGlobalIndex(void* self, int, void* r, long a0) { B(self, "GetPDefFromGlobalIndex"); N(a0); long v = E(); *(long*)r = v; if (v) ++((long*)v)[1]; return r; }
extern "C" void* __fastcall M27_GetPDefFromGlobalIndex(void* self, int, void* r, long a0) { B(self, "GetPDefFromGlobalIndex"); N(a0); long v = E(); *(long*)r = v; if (v) ++((long*)v)[1]; return r; }
extern "C" void* __fastcall M28_GetTextBySymbol(void* self, int, void* r, const CStr& a0) { B(self, "GetTextBySymbol"); Q(a0); new (r) CWide((const wchar_t*)E()); return r; }
extern "C" void* __fastcall M29_GetXString(void* r) { new (r) CWide(L" x "); return r; }
extern "C" void __fastcall M30_InitialiseMannequin(void* self, int) { B(self, "InitialiseMannequin");  E(); }
extern "C" void __fastcall M32_SetUpSelectedClothes(void* self, int) { B(self, "SetUpSelectedClothes");  E(); }
extern "C" void* __fastcall M33_ToCharString(const CWide* self, int, void* r) { char t[200]; int i = 0; for (const wchar_t* c = Text(*self); *c; ) t[i++] = (char)*c++; t[i] = 0; new (r) CStr(t); return r; }
extern "C" void* __fastcall M34__M_lower_bound(TreeNode** self, int, const long& key) { TreeNode* best = *self; for (TreeNode* n = best->Parent; n; ) if (AT(long, n, 0x10) < key) n = n->Right; else { best = n; n = n->Left; } return best; }
extern "C" void __cdecl M35__Rebalance(char* node, char*& root) { *node = 1; *root = 1; }
extern "C" void __fastcall M36_push_back(CWide** self, int, const CWide& value) { if (self[1] == self[2]) { int n = self[1] - self[0]; CWide* v = (CWide*)calloc(n + 8, sizeof(CWide)); if (n) memcpy(v, self[0], n * sizeof(CWide)); self[0] = v; self[1] = v + n; self[2] = v + n + 8; } new (self[1]) CWide(value); ++self[1]; }
extern "C" bool __fastcall M37_test(const long* self, int, unsigned int bit) { return (self[bit / 32] >> bit % 32 & 1) != 0; }
static void* __fastcall V0_FindChild(void* self, int, CStr a0) { B(self, "FindChild"); Q(a0); return (void*)E(); }
static void __fastcall V1_AddChild(void* self, int, void** a0) { B(self, "AddChild"); I(*a0); E(); }
static void __fastcall V2_AddAction(void* self, int, void** a0) { B(self, "AddAction"); Act((long*)*a0); E(); }
static void __fastcall V3_AddActionOnBack(void* self, int, void** a0) { B(self, "AddActionOnBack"); Act((long*)*a0); E(); }
static void* __fastcall V4_GetStates(void* self, int) { B(self, "GetStates");  return (void*)E(); }
static void __fastcall V5_SetName(void* self, int, const CStr& a0) { B(self, "SetName"); Q(a0); E(); }
static void __fastcall V6_MakeUnavailable(void* self, int) { B(self, "MakeUnavailable");  E(); }
static void __fastcall V7_AddPositionChild(void* self, int, void* a0) { B(self, "AddPositionChild"); I(a0); E(); }
static void __fastcall V8_SetInventoryClothing(void* self, int, void* a0) { B(self, "SetInventoryClothing"); I(a0); E(); }
static void __fastcall V9_SetPlayerThing(void* self, int, void* a0) { B(self, "SetPlayerThing"); I(a0); E(); }
static void __fastcall V10_AddUIActionParam(void* self, int, long* a0) { B(self, "AddUIActionParam"); C(); Param(a0); E(); }
static void __fastcall V11_AddNonScrollingChild(void* self, int, void** a0) { B(self, "AddNonScrollingChild"); I(*a0); E(); }
static void __fastcall V12_AddScrollingChildAndSetOffsets(void* self, int, void** a0) { B(self, "AddScrollingChildAndSetOffsets"); I(*a0); E(); }
static void __fastcall V13_InitialiseOffsets(void* self, int, long a0) { B(self, "InitialiseOffsets"); N(a0); E(); }
static void __fastcall V14_SetDefaultChild(void* self, int, void* a0) { B(self, "SetDefaultChild"); I(a0); E(); }
static void __fastcall V15_SetDefaultChild(void* self, int, long a0) { B(self, "SetDefaultChild"); N(a0); E(); }
static void __fastcall V16_SetValue(void* self, int, long a0, const CWide& a1, bool a2) { B(self, "SetValue"); N(a0); Q(a1); N(a2); E(); }
static void __fastcall V17_SetValue(void* self, int, const CWide& a0, bool a1, bool a2) { B(self, "SetValue"); Q(a0); N(a1); N(a2); E(); }
static void __fastcall V18_SetValue(void* self, int, const CStr& a0, bool a1, bool a2) { B(self, "SetValue"); Q(a0); N(a1); N(a2); E(); }
static void __fastcall V19_AddFakeChild(void* self, int, void* a0) { B(self, "AddFakeChild"); I(a0); E(); }
static void Fill_CComponent() { for (int i = 0; i < 200; ++i) g_CComponent[i] = (void*)UnusedSlot; g_CComponent[0] = (void*)Destroy; g_CComponent[0xc / 4] = (void*)V0_FindChild; g_CComponent[0xec / 4] = (void*)V1_AddChild; g_CComponent[0x108 / 4] = (void*)V2_AddAction; g_CComponent[0x110 / 4] = (void*)V3_AddActionOnBack; g_CComponent[0x148 / 4] = (void*)V4_GetStates; g_CComponent[0x14c / 4] = (void*)V5_SetName; g_CComponent[0x170 / 4] = (void*)V6_MakeUnavailable; g_CComponent[0x1f0 / 4] = (void*)V7_AddPositionChild; }
static void Fill_CManager() { for (int i = 0; i < 200; ++i) g_CManager[i] = (void*)UnusedSlot; g_CManager[0] = (void*)Destroy; g_CManager[0x58 / 4] = (void*)V8_SetInventoryClothing; g_CManager[0x68 / 4] = (void*)V9_SetPlayerThing; g_CManager[0x6c / 4] = (void*)V10_AddUIActionParam; }
static void Fill_CList() { for (int i = 0; i < 200; ++i) g_CList[i] = (void*)UnusedSlot; g_CList[0] = (void*)Destroy; g_CList[0xc / 4] = (void*)V0_FindChild; g_CList[0xec / 4] = (void*)V1_AddChild; g_CList[0x108 / 4] = (void*)V2_AddAction; g_CList[0x110 / 4] = (void*)V3_AddActionOnBack; g_CList[0x148 / 4] = (void*)V4_GetStates; g_CList[0x14c / 4] = (void*)V5_SetName; g_CList[0x170 / 4] = (void*)V6_MakeUnavailable; g_CList[0x1f0 / 4] = (void*)V7_AddPositionChild; g_CList[0x244 / 4] = (void*)V11_AddNonScrollingChild; g_CList[0x260 / 4] = (void*)V12_AddScrollingChildAndSetOffsets; g_CList[0x270 / 4] = (void*)V13_InitialiseOffsets; g_CList[0x274 / 4] = (void*)V14_SetDefaultChild; g_CList[0x278 / 4] = (void*)V15_SetDefaultChild; }
static void Fill_CMenuEntry() { for (int i = 0; i < 200; ++i) g_CMenuEntry[i] = (void*)UnusedSlot; g_CMenuEntry[0] = (void*)Destroy; g_CMenuEntry[0xc / 4] = (void*)V0_FindChild; g_CMenuEntry[0xec / 4] = (void*)V1_AddChild; g_CMenuEntry[0x108 / 4] = (void*)V2_AddAction; g_CMenuEntry[0x110 / 4] = (void*)V3_AddActionOnBack; g_CMenuEntry[0x148 / 4] = (void*)V4_GetStates; g_CMenuEntry[0x14c / 4] = (void*)V5_SetName; g_CMenuEntry[0x170 / 4] = (void*)V6_MakeUnavailable; g_CMenuEntry[0x1f0 / 4] = (void*)V7_AddPositionChild; g_CMenuEntry[0x25c / 4] = (void*)V10_AddUIActionParam; }
static void Fill_CText() { for (int i = 0; i < 200; ++i) g_CText[i] = (void*)UnusedSlot; g_CText[0] = (void*)Destroy; g_CText[0xc / 4] = (void*)V0_FindChild; g_CText[0xec / 4] = (void*)V1_AddChild; g_CText[0x108 / 4] = (void*)V2_AddAction; g_CText[0x110 / 4] = (void*)V3_AddActionOnBack; g_CText[0x148 / 4] = (void*)V4_GetStates; g_CText[0x14c / 4] = (void*)V5_SetName; g_CText[0x170 / 4] = (void*)V6_MakeUnavailable; g_CText[0x1f0 / 4] = (void*)V7_AddPositionChild; g_CText[0x23c / 4] = (void*)V16_SetValue; g_CText[0x240 / 4] = (void*)V17_SetValue; g_CText[0x244 / 4] = (void*)V18_SetValue; }
static void Fill_CViewport() { for (int i = 0; i < 200; ++i) g_CViewport[i] = (void*)UnusedSlot; g_CViewport[0] = (void*)Destroy; g_CViewport[0xc / 4] = (void*)V0_FindChild; g_CViewport[0xec / 4] = (void*)V1_AddChild; g_CViewport[0x108 / 4] = (void*)V2_AddAction; g_CViewport[0x110 / 4] = (void*)V3_AddActionOnBack; g_CViewport[0x148 / 4] = (void*)V4_GetStates; g_CViewport[0x14c / 4] = (void*)V5_SetName; g_CViewport[0x170 / 4] = (void*)V6_MakeUnavailable; g_CViewport[0x1f0 / 4] = (void*)V7_AddPositionChild; g_CViewport[0x238 / 4] = (void*)V19_AddFakeChild; }
#pragma comment(linker, "/alternatename:??0?$_Vector_base@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@std@@QAE@IABV?$allocator@U?$pair@JJ@std@@@1@@Z=@M0__Vector_base@16")
#pragma comment(linker, "/alternatename:??0CAction@NUISystem@@QAE@XZ=@M1_CAction@4")
#pragma comment(linker, "/alternatename:??0CActionParamString@NUISystem@@QAE@AAVCWideString@@@Z=@M2_CActionParamString@12")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@M3_CCharString@16")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@ABV0@@Z=@M4_CWideString@12")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@XZ=@M5_CWideString@4")
#pragma comment(linker, "/alternatename:??1?$_List_base@JV?$allocator@J@std@@@std@@QAE@XZ=@M6__List_base@4")
#pragma comment(linker, "/alternatename:??1?$vector@VCWideString@@V?$allocator@VCWideString@@@std@@@std@@QAE@XZ=@M7_vector@4")
#pragma comment(linker, "/alternatename:??1CAction@NUISystem@@QAE@XZ=@M8_CAction@4")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@M9_CCharString@4")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=@M10_CWideString@4")
#pragma comment(linker, "/alternatename:??YCWideString@@QAEABV0@ABV0@@Z=@M13_operator@12")
#pragma comment(linker, "/alternatename:?ConstructClothingListPC@CTCInventoryClothing@@AAEPAVCComponent@NUISystem@@AAV?$vector@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@std@@PAVCViewport@3@PAV23@W4EClothingSuitPart@@_N@Z=@M14_ConstructClothingListPC@28")
#pragma comment(linker, "/alternatename:?ConstructTitleString@CTCInventoryClothing@@QAEXAAVCWideString@@@Z=@M15_ConstructTitleString@12")
#pragma comment(linker, "/alternatename:?CreateComponent@CManager@NUISystem@@QAEPAVCComponent@2@ABVCCharString@@_N@Z=@M16_CreateComponent@16")
#pragma comment(linker, "/alternatename:?CreateMenuDescPC@CTCInventoryClothing@@AAE?AV?$CCountedPointer@VCComponent@NUISystem@@@@ABVCCharString@@@Z=@M17_CreateMenuDescPC@16")
#pragma comment(linker, "/alternatename:?CreateMenuEntryComponent@CManager@NUISystem@@QAEPAVCComponent@2@ABVCWideString@@MMABVCCharString@@MV5@MV5@@Z=@M18_CreateMenuEntryComponent@40")
#pragma comment(linker, "/alternatename:?GFIntToWideString@@YI?AVCWideString@@J@Z=@M19_GFIntToWideString@8")
#pragma comment(linker, "/alternatename:?GetAllItems@CTCInventoryBase@NInventory@@QBEXAAV?$vector@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@std@@@Z=@M20_GetAllItems@12")
#pragma comment(linker, "/alternatename:?GetAppearanceModifierList@CTCHeroAttachableAppearanceModifiers@@QBEXAAV?$list@JV?$allocator@J@std@@@std@@W4EHeroAttachableAppearanceModifierType@@@Z=@M21_GetAppearanceModifierList@16")
#pragma comment(linker, "/alternatename:?GetDefGlobalIndexFromName@CDefinitionManager@@QBEJABVCCharString@@@Z=@M22_GetDefGlobalIndexFromName@12")
#pragma comment(linker, "/alternatename:?GetDefinitionManager@CTCBase@@IBEABVCGameDefinitionManager@@XZ=@M23_GetDefinitionManager@8")
#pragma comment(linker, "/alternatename:?GetInstance@CManager@NUISystem@@SIPAV12@XZ=@M24_GetInstance@0")
#pragma comment(linker, "/alternatename:?GetNumberOfItemsOfTypeInInventory@CTCInventoryBase@NInventory@@QBEJJ@Z=@M25_GetNumberOfItemsOfTypeInInventory@12")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=@M26_GetPDefFromGlobalIndex@16")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@J@Z=@M27_GetPDefFromGlobalIndex@16")
#pragma comment(linker, "/alternatename:?GetTextBySymbol@CDataBank@NGameText@@QBE?BVCWideString@@ABVCCharString@@@Z=@M28_GetTextBySymbol@16")
#pragma comment(linker, "/alternatename:?GetXString@CTCInventoryStats@@SI?AVCWideString@@XZ=@M29_GetXString@4")
#pragma comment(linker, "/alternatename:?InitialiseMannequin@CTCInventoryClothing@@AAEXXZ=@M30_InitialiseMannequin@8")
#pragma comment(linker, "/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_PMainGameComponent")
#pragma comment(linker, "/alternatename:?SetUpSelectedClothes@CTCInventoryClothing@@AAEXXZ=@M32_SetUpSelectedClothes@8")
#pragma comment(linker, "/alternatename:?ToCharString@CWideString@@QBE?AVCCharString@@XZ=@M33_ToCharString@12")
#pragma comment(linker, "/alternatename:?_M_lower_bound@?$_Rb_tree@W4EClothingSuitPart@@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@U?$_Select1st@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@@3@U?$less@W4EClothingSuitPart@@@3@V?$allocator@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@@3@@std@@ABEPAU?$_Rb_tree_node@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@@2@ABW4EClothingSuitPart@@@Z=@M34__M_lower_bound@12")
#pragma comment(linker, "/alternatename:?_Rebalance@?$_Rb_global@_N@std@@SAXPAU_Rb_tree_node_base@2@AAPAU32@@Z=_M35__Rebalance")
#pragma comment(linker, "/alternatename:?push_back@?$vector@VCWideString@@V?$allocator@VCWideString@@@std@@@std@@QAEXABVCWideString@@@Z=@M36_push_back@12")
#pragma comment(linker, "/alternatename:?test@?$bitset@$0BBC@@std@@QBE_NI@Z=@M37_test@12")
#pragma comment(linker, "/alternatename:@Construct@12=?ConstructScreenPC@CTCInventoryClothing@@QAEPAVCComponent@NUISystem@@PAV23@@Z")
extern "C" void* __fastcall Construct(void* self, int, void* parent);
static long Answer(const char* call)
{
    if (strstr(call, "GetDefinitionManager(")) return (long)"defs";
    if (strstr(call, "GetPDefFromGlobalIndex(")) return (long)DefOf(call);
    if (strstr(call, "GetNumberOfItemsOfTypeInInventory(")) return 1;
    if (strstr(call, "GetDefGlobalIndexFromName(")) return strstr(call, "HERO_SUIT_NAKED") ? 9 : 101 + (strstr(call, "SHIRT") != 0) + 2 * (strstr(call, "GLOVES") != 0) + 3 * (strstr(call, "TROUSERS") != 0) + 4 * (strstr(call, "BOOTS") != 0);
    if (strstr(call, "GetTextBySymbol(")) return strstr(call, "HEAD") ? (long)L"Head" : strstr(call, "HANDS") ? (long)L"Hands" : strstr(call, "TORSO") ? (long)L"Torso" : strstr(call, "SUITS") ? (long)L"Suits" : strstr(call, "LEGS") ? (long)L"Legs" : (long)L"Feet";
    if (strstr(call, "CreateMenuDesc")) { char b[20]; strcpy(b, strstr(call, "CLOTHING_") + 9); b[strcspn(b, "'")] = 0; return (long)Make(g_CComponent, b); }
    if (strstr(call, ".FindChild(")) return (long)Button(Child(call, g_CViewport));
    if (Is(call, "GetStates")) return (long)Self(call) + 0x24;
    return 0;
}
static const char g_expected[] =
    "-- everything\n"
    "clothing.InitialiseMannequin()\n"
    "clothing.SetUpSelectedClothes()\n"
    "manager.SetInventoryClothing(clothing)\n"
    "manager.SetPlayerThing(?)\n"
    "parent.FindChild('PC_UI_FRAME')\n"
    "clothing.GetAllItems()\n"
    "clothing.GetDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(1)\n"
    "?.GetPDefFromGlobalIndex(21)\n"
    "clothing.GetDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(2)\n"
    "?.GetPDefFromGlobalIndex(22)\n"
    "clothing.GetDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(3)\n"
    "?.GetPDefFromGlobalIndex(23)\n"
    "clothing.GetDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(4)\n"
    "?.GetPDefFromGlobalIndex(24)\n"
    "clothing.GetDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(5)\n"
    "?.GetPDefFromGlobalIndex(25)\n"
    "clothing.GetDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(6)\n"
    "?.GetPDefFromGlobalIndex(26)\n"
    "clothing.GetNumberOfItemsOfTypeInInventory(1)\n"
    "clothing.GetDefinitionManager()\n"
    "?.GetDefGlobalIndexFromName('HERO_SUIT_NAKED')\n"
    "clothing.GetDefinitionManager()\n"
    "?.GetDefGlobalIndexFromName('OBJECT_HERO_NO_HAT')\n"
    "clothing.GetDefinitionManager()\n"
    "?.GetDefGlobalIndexFromName('OBJECT_HERO_NO_SHIRT')\n"
    "clothing.GetDefinitionManager()\n"
    "?.GetDefGlobalIndexFromName('OBJECT_HERO_NO_GLOVES')\n"
    "clothing.GetDefinitionManager()\n"
    "?.GetDefGlobalIndexFromName('OBJECT_HERO_NO_TROUSERS')\n"
    "clothing.GetDefinitionManager()\n"
    "?.GetDefGlobalIndexFromName('OBJECT_HERO_NO_BOOTS')\n"
    "clothing.GetDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(7)\n"
    "?.GetPDefFromGlobalIndex(27)\n"
    "clothing.GetNumberOfItemsOfTypeInInventory(101)\n"
    "clothing.GetDefinitionManager()\n"
    "?.GetDefGlobalIndexFromName('HERO_SUIT_NAKED')\n"
    "clothing.GetDefinitionManager()\n"
    "?.GetDefGlobalIndexFromName('OBJECT_HERO_NO_HAT')\n"
    "clothing.GetDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(8)\n"
    "clothing.GetDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(9)\n"
    "?.GetPDefFromGlobalIndex(29)\n"
    "clothing.GetNumberOfItemsOfTypeInInventory(101)\n"
    "clothing.GetDefinitionManager()\n"
    "?.GetDefGlobalIndexFromName('HERO_SUIT_NAKED')\n"
    "bank.GetTextBySymbol('TEXT_GUI_MENU_HEAD')\n"
    "clothing.CreateMenuDescPC('TEXT_GUI_MENUGUIDE_CLOTHING_HEAD')\n"
    "PC_UI_FRAME.AddPositionChild(HEAD)\n"
    "bank.GetTextBySymbol('TEXT_GUI_MENU_HANDS')\n"
    "clothing.CreateMenuDescPC('TEXT_GUI_MENUGUIDE_CLOTHING_HANDS')\n"
    "PC_UI_FRAME.AddPositionChild(HANDS)\n"
    "bank.GetTextBySymbol('TEXT_GUI_MENU_TORSO')\n"
    "clothing.CreateMenuDescPC('TEXT_GUI_MENUGUIDE_CLOTHING_TORSO')\n"
    "PC_UI_FRAME.AddPositionChild(TORSO)\n"
    "bank.GetTextBySymbol('TEXT_GUI_MENU_SUITS')\n"
    "clothing.CreateMenuDescPC('TEXT_GUI_MENUGUIDE_CLOTHING_SUITS')\n"
    "PC_UI_FRAME.AddPositionChild(SUITS)\n"
    "bank.GetTextBySymbol('TEXT_GUI_MENU_LEGS')\n"
    "clothing.CreateMenuDescPC('TEXT_GUI_MENUGUIDE_CLOTHING_LEGS')\n"
    "PC_UI_FRAME.AddPositionChild(LEGS)\n"
    "bank.GetTextBySymbol('TEXT_GUI_MENU_FEET')\n"
    "clothing.CreateMenuDescPC('TEXT_GUI_MENUGUIDE_CLOTHING_FEET')\n"
    "PC_UI_FRAME.AddPositionChild(FEET)\n"
    "manager.CreateComponent('PC_SUB_LIST', 0)\n"
    "manager.CreateComponent('PC_TITLE', 0)\n"
    "new(12)\n"
    "PC_TITLE.SetName('CLOTHING TITLE')\n"
    "clothing.ConstructTitleString()\n"
    "PC_TITLE.SetValue(L'Clothes', 1, 1)\n"
    "PC_SUB_LIST.AddNonScrollingChild(PC_TITLE)\n"
    "PC_UI_FRAME.AddPositionChild(PC_TITLE)\n"
    "PC_SUB_LIST.InitialiseOffsets(6)\n"
    "modifiers.GetAppearanceModifierList(2)\n"
    "clothing.GetDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(3)\n"
    "?.GetPDefFromGlobalIndex(23)\n"
    "clothing.GetDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(8)\n"
    "clothing.GetDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(1)\n"
    "?.GetPDefFromGlobalIndex(21)\n"
    "parent.FindChild('PC_DESCRIPTION_VIEWPORT')\n"
    "PC_UI_FRAME.AddPositionChild(PC_DESCRIPTION_VIEWPORT)\n"
    "manager.CreateMenuEntryComponent(L'Head x 2', 0, 1, 'PC_MENU_ENTRY_BRANCH_TEMPLATE', 0, '', 0, 'PC_BUTTON_BASTARD')\n"
    "new(12)\n"
    "new(16)\n"
    "new(12)\n"
    "entry.AddActionOnBack(new3{58})\n"
    "entry.AddUIActionParam(entry+24)\n"
    "entry.AddChild(HEAD)\n"
    "PC_DESCRIPTION_VIEWPORT.AddFakeChild(HEAD)\n"
    "manager.CreateComponent('PC_SUBTITLE', 0)\n"
    "new(12)\n"
    "PC_SUBTITLE.SetValue(L'Head x 2', 1, 1)\n"
    "PC_SUBTITLE.SetName('Head x 2')\n"
    "new(16)\n"
    "new(12)\n"
    "new(12)\n"
    "new(12)\n"
    "new(12)\n"
    "entry.AddAction(new6{75 2:0 4:Head x 2 3:0})\n"
    "entry.AddChild(PC_SUBTITLE)\n"
    "PC_UI_FRAME.AddPositionChild(PC_SUBTITLE)\n"
    "PC_SUB_LIST.AddScrollingChildAndSetOffsets(entry)\n"
    "clothing.ConstructClothingListPC(1, 2;, PC_DESCRIPTION_VIEWPORT, PC_UI_FRAME, 1, 0)\n"
    "new(12)\n"
    "entry.AddChild(clothes)\n"
    "clothes.delete(1)\n"
    "delete(new11)\n"
    "delete(new6)\n"
    "delete(new7)\n"
    "PC_SUBTITLE.delete(1)\n"
    "delete(new5)\n"
    "delete(new3)\n"
    "delete(new4)\n"
    "entry.delete(1)\n"
    "delete(new2)\n"
    "manager.CreateMenuEntryComponent(L'Hands x 4', 0, 1, 'PC_MENU_ENTRY_BRANCH_TEMPLATE', 0, '', 0, 'PC_BUTTON_BASTARD')\n"
    "new(12)\n"
    "new(16)\n"
    "new(12)\n"
    "entry#2.AddActionOnBack(new13{58})\n"
    "entry#2.AddUIActionParam(entry#2+24)\n"
    "entry#2.AddChild(HANDS)\n"
    "PC_DESCRIPTION_VIEWPORT.AddFakeChild(HANDS)\n"
    "manager.CreateComponent('PC_SUBTITLE', 0)\n"
    "new(12)\n"
    "PC_SUBTITLE#2.SetValue(L'Hands x 4', 1, 1)\n"
    "PC_SUBTITLE#2.SetName('Hands x 4')\n"
    "new(16)\n"
    "new(12)\n"
    "new(12)\n"
    "new(12)\n"
    "new(12)\n"
    "entry#2.AddAction(new16{75 2:0 4:Hands x 4 3:0})\n"
    "entry#2.AddChild(PC_SUBTITLE#2)\n"
    "PC_UI_FRAME.AddPositionChild(PC_SUBTITLE#2)\n"
    "PC_SUB_LIST.AddScrollingChildAndSetOffsets(entry#2)\n"
    "clothing.ConstructClothingListPC(3, 4;, PC_DESCRIPTION_VIEWPORT, PC_UI_FRAME, 3, 1)\n"
    "new(12)\n"
    "entry#2.AddChild(clothes#2)\n"
    "clothes#2.delete(1)\n"
    "delete(new21)\n"
    "delete(new16)\n"
    "delete(new17)\n"
    "PC_SUBTITLE#2.delete(1)\n"
    "delete(new15)\n"
    "delete(new13)\n"
    "delete(new14)\n"
    "entry#2.delete(1)\n"
    "delete(new12)\n"
    "manager.CreateMenuEntryComponent(L'Torso x 3', 0, 1, 'PC_MENU_ENTRY_BRANCH_TEMPLATE', 0, '', 0, 'PC_BUTTON_BASTARD')\n"
    "new(12)\n"
    "new(16)\n"
    "new(12)\n"
    "entry#3.AddActionOnBack(new23{58})\n"
    "entry#3.AddUIActionParam(entry#3+24)\n"
    "entry#3.AddChild(TORSO)\n"
    "PC_DESCRIPTION_VIEWPORT.AddFakeChild(TORSO)\n"
    "manager.CreateComponent('PC_SUBTITLE', 0)\n"
    "new(12)\n"
    "PC_SUBTITLE#3.SetValue(L'Torso x 3', 1, 1)\n"
    "PC_SUBTITLE#3.SetName('Torso x 3')\n"
    "new(16)\n"
    "new(12)\n"
    "new(12)\n"
    "new(12)\n"
    "new(12)\n"
    "entry#3.AddAction(new26{75 2:0 4:Torso x 3 3:0})\n"
    "entry#3.AddChild(PC_SUBTITLE#3)\n"
    "PC_UI_FRAME.AddPositionChild(PC_SUBTITLE#3)\n"
    "PC_SUB_LIST.AddScrollingChildAndSetOffsets(entry#3)\n"
    "clothing.ConstructClothingListPC(2, 3;, PC_DESCRIPTION_VIEWPORT, PC_UI_FRAME, 2, 0)\n"
    "new(12)\n"
    "entry#3.AddChild(clothes#3)\n"
    "clothes#3.delete(1)\n"
    "delete(new31)\n"
    "delete(new26)\n"
    "delete(new27)\n"
    "PC_SUBTITLE#3.delete(1)\n"
    "delete(new25)\n"
    "delete(new23)\n"
    "delete(new24)\n"
    "entry#3.delete(1)\n"
    "delete(new22)\n"
    "manager.CreateMenuEntryComponent(L'Suits x 17', 0, 1, 'PC_MENU_ENTRY_BRANCH_TEMPLATE', 0, '', 0, 'PC_BUTTON_BASTARD')\n"
    "new(12)\n"
    "entry#4.FindChild('PC_WEAPON_BUTTON_DYNAMIC_TEMPLATE')\n"
    "PC_WEAPON_BUTTON_DYNAMIC_TEMPLATE.GetStates()\n"
    "new(16)\n"
    "new(12)\n"
    "entry#4.AddActionOnBack(new33{58})\n"
    "entry#4.AddUIActionParam(entry#4+24)\n"
    "entry#4.AddChild(SUITS)\n"
    "PC_DESCRIPTION_VIEWPORT.AddFakeChild(SUITS)\n"
    "manager.CreateComponent('PC_SUBTITLE', 0)\n"
    "new(12)\n"
    "PC_SUBTITLE#4.SetValue(L'Suits x 17', 1, 1)\n"
    "PC_SUBTITLE#4.SetName('Suits x 17')\n"
    "new(16)\n"
    "new(12)\n"
    "new(12)\n"
    "new(12)\n"
    "new(12)\n"
    "entry#4.AddAction(new36{75 2:0 4:Suits x 17 3:0})\n"
    "entry#4.AddChild(PC_SUBTITLE#4)\n"
    "PC_UI_FRAME.AddPositionChild(PC_SUBTITLE#4)\n"
    "PC_SUB_LIST.AddScrollingChildAndSetOffsets(entry#4)\n"
    "clothing.ConstructClothingListPC(6, 7, 9, 10;, PC_DESCRIPTION_VIEWPORT, PC_UI_FRAME, 0, 0)\n"
    "new(12)\n"
    "entry#4.AddChild(clothes#4)\n"
    "clothes#4.delete(1)\n"
    "delete(new41)\n"
    "delete(new36)\n"
    "delete(new37)\n"
    "PC_SUBTITLE#4.delete(1)\n"
    "delete(new35)\n"
    "delete(new33)\n"
    "delete(new34)\n"
    "entry#4.delete(1)\n"
    "delete(new32)\n"
    "manager.CreateMenuEntryComponent(L'Legs x 5', 0, 1, 'PC_MENU_ENTRY_BRANCH_TEMPLATE', 0, '', 0, 'PC_BUTTON_BASTARD')\n"
    "new(12)\n"
    "new(16)\n"
    "new(12)\n"
    "entry#5.AddActionOnBack(new43{58})\n"
    "entry#5.AddUIActionParam(entry#5+24)\n"
    "entry#5.AddChild(LEGS)\n"
    "PC_DESCRIPTION_VIEWPORT.AddFakeChild(LEGS)\n"
    "manager.CreateComponent('PC_SUBTITLE', 0)\n"
    "new(12)\n"
    "PC_SUBTITLE#5.SetValue(L'Legs x 5', 1, 1)\n"
    "PC_SUBTITLE#5.SetName('Legs x 5')\n"
    "new(16)\n"
    "new(12)\n"
    "new(12)\n"
    "new(12)\n"
    "new(12)\n"
    "entry#5.AddAction(new46{75 2:0 4:Legs x 5 3:0})\n"
    "entry#5.AddChild(PC_SUBTITLE#5)\n"
    "PC_UI_FRAME.AddPositionChild(PC_SUBTITLE#5)\n"
    "PC_SUB_LIST.AddScrollingChildAndSetOffsets(entry#5)\n"
    "clothing.ConstructClothingListPC(4, 5;, PC_DESCRIPTION_VIEWPORT, PC_UI_FRAME, 4, 0)\n"
    "new(12)\n"
    "entry#5.AddChild(clothes#5)\n"
    "clothes#5.delete(1)\n"
    "delete(new51)\n"
    "delete(new46)\n"
    "delete(new47)\n"
    "PC_SUBTITLE#5.delete(1)\n"
    "delete(new45)\n"
    "delete(new43)\n"
    "delete(new44)\n"
    "entry#5.delete(1)\n"
    "delete(new42)\n"
    "manager.CreateMenuEntryComponent(L'Feet x 6', 0, 1, 'PC_MENU_ENTRY_BRANCH_TEMPLATE', 0, '', 0, 'PC_BUTTON_BASTARD')\n"
    "new(12)\n"
    "new(16)\n"
    "new(12)\n"
    "entry#6.AddActionOnBack(new53{58})\n"
    "entry#6.AddUIActionParam(entry#6+24)\n"
    "entry#6.AddChild(FEET)\n"
    "PC_DESCRIPTION_VIEWPORT.AddFakeChild(FEET)\n"
    "manager.CreateComponent('PC_SUBTITLE', 0)\n"
    "new(12)\n"
    "PC_SUBTITLE#6.SetValue(L'Feet x 6', 1, 1)\n"
    "PC_SUBTITLE#6.SetName('Feet x 6')\n"
    "new(16)\n"
    "new(12)\n"
    "new(12)\n"
    "new(12)\n"
    "new(12)\n"
    "entry#6.AddAction(new56{75 2:0 4:Feet x 6 3:0})\n"
    "entry#6.AddChild(PC_SUBTITLE#6)\n"
    "PC_UI_FRAME.AddPositionChild(PC_SUBTITLE#6)\n"
    "PC_SUB_LIST.AddScrollingChildAndSetOffsets(entry#6)\n"
    "clothing.ConstructClothingListPC(5, 6;, PC_DESCRIPTION_VIEWPORT, PC_UI_FRAME, 5, 0)\n"
    "new(12)\n"
    "entry#6.AddChild(clothes#6)\n"
    "clothes#6.delete(1)\n"
    "delete(new61)\n"
    "delete(new56)\n"
    "delete(new57)\n"
    "PC_SUBTITLE#6.delete(1)\n"
    "delete(new55)\n"
    "delete(new53)\n"
    "delete(new54)\n"
    "entry#6.delete(1)\n"
    "delete(new52)\n"
    "PC_SUB_LIST.SetDefaultChild(3)\n"
    "PC_TITLE.delete(1)\n"
    "delete(new1)\n"
    "last reference to(HEAD)\n"
    "delete(count of HEAD)\n"
    "last reference to(HANDS)\n"
    "delete(count of HANDS)\n"
    "last reference to(TORSO)\n"
    "delete(count of TORSO)\n"
    "last reference to(SUITS)\n"
    "delete(count of SUITS)\n"
    "last reference to(LEGS)\n"
    "delete(count of LEGS)\n"
    "last reference to(FEET)\n"
    "delete(count of FEET)\n"
    "   colour 80b32059\n"
    "-- boots and trousers, no list for the boots\n"
    "clothing.InitialiseMannequin()\n"
    "clothing.SetUpSelectedClothes()\n"
    "manager.SetInventoryClothing(clothing)\n"
    "manager.SetPlayerThing(?)\n"
    "parent.FindChild('PC_UI_FRAME')\n"
    "clothing.GetAllItems()\n"
    "clothing.GetDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(5)\n"
    "?.GetPDefFromGlobalIndex(25)\n"
    "clothing.GetDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(4)\n"
    "?.GetPDefFromGlobalIndex(24)\n"
    "bank.GetTextBySymbol('TEXT_GUI_MENU_LEGS')\n"
    "clothing.CreateMenuDescPC('TEXT_GUI_MENUGUIDE_CLOTHING_LEGS')\n"
    "PC_UI_FRAME.AddPositionChild(LEGS#2)\n"
    "bank.GetTextBySymbol('TEXT_GUI_MENU_FEET')\n"
    "clothing.CreateMenuDescPC('TEXT_GUI_MENUGUIDE_CLOTHING_FEET')\n"
    "PC_UI_FRAME.AddPositionChild(FEET#2)\n"
    "manager.CreateComponent('PC_SUB_LIST', 0)\n"
    "manager.CreateComponent('PC_TITLE', 0)\n"
    "new(12)\n"
    "PC_TITLE#2.SetName('CLOTHING TITLE')\n"
    "clothing.ConstructTitleString()\n"
    "PC_TITLE#2.SetValue(L'Clothes', 1, 1)\n"
    "PC_SUB_LIST#2.AddNonScrollingChild(PC_TITLE#2)\n"
    "PC_UI_FRAME.AddPositionChild(PC_TITLE#2)\n"
    "PC_SUB_LIST#2.InitialiseOffsets(2)\n"
    "modifiers.GetAppearanceModifierList(2)\n"
    "clothing.GetDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(3)\n"
    "?.GetPDefFromGlobalIndex(23)\n"
    "clothing.GetDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(8)\n"
    "clothing.GetDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(1)\n"
    "?.GetPDefFromGlobalIndex(21)\n"
    "parent.FindChild('PC_DESCRIPTION_VIEWPORT')\n"
    "PC_UI_FRAME.AddPositionChild(PC_DESCRIPTION_VIEWPORT)\n"
    "manager.CreateMenuEntryComponent(L'Legs x 3', 0, 1, 'PC_MENU_ENTRY_BRANCH_TEMPLATE', 0, '', 0, 'PC_BUTTON_BASTARD')\n"
    "new(12)\n"
    "new(16)\n"
    "new(12)\n"
    "entry#7.AddActionOnBack(new64{58})\n"
    "entry#7.AddUIActionParam(entry#7+24)\n"
    "entry#7.AddChild(LEGS#2)\n"
    "PC_DESCRIPTION_VIEWPORT.AddFakeChild(LEGS#2)\n"
    "manager.CreateComponent('PC_SUBTITLE', 0)\n"
    "new(12)\n"
    "PC_SUBTITLE#7.SetValue(L'Legs x 3', 1, 1)\n"
    "PC_SUBTITLE#7.SetName('Legs x 3')\n"
    "new(16)\n"
    "new(12)\n"
    "new(12)\n"
    "new(12)\n"
    "new(12)\n"
    "entry#7.AddAction(new67{75 2:0 4:Legs x 3 3:0})\n"
    "entry#7.AddChild(PC_SUBTITLE#7)\n"
    "PC_UI_FRAME.AddPositionChild(PC_SUBTITLE#7)\n"
    "PC_SUB_LIST#2.AddScrollingChildAndSetOffsets(entry#7)\n"
    "clothing.ConstructClothingListPC(4, 3;, PC_DESCRIPTION_VIEWPORT, PC_UI_FRAME, 4, 0)\n"
    "new(12)\n"
    "entry#7.AddChild(clothes#7)\n"
    "clothes#7.delete(1)\n"
    "delete(new72)\n"
    "delete(new67)\n"
    "delete(new68)\n"
    "PC_SUBTITLE#7.delete(1)\n"
    "delete(new66)\n"
    "delete(new64)\n"
    "delete(new65)\n"
    "entry#7.delete(1)\n"
    "delete(new63)\n"
    "manager.CreateMenuEntryComponent(L'Feet x 2', 0, 1, 'PC_MENU_ENTRY_BRANCH_TEMPLATE', 0, '', 0, 'PC_BUTTON_BASTARD')\n"
    "new(12)\n"
    "new(16)\n"
    "new(12)\n"
    "entry#8.AddActionOnBack(new74{58})\n"
    "entry#8.AddUIActionParam(entry#8+24)\n"
    "entry#8.AddChild(FEET#2)\n"
    "PC_DESCRIPTION_VIEWPORT.AddFakeChild(FEET#2)\n"
    "manager.CreateComponent('PC_SUBTITLE', 0)\n"
    "new(12)\n"
    "PC_SUBTITLE#8.SetValue(L'Feet x 2', 1, 1)\n"
    "PC_SUBTITLE#8.SetName('Feet x 2')\n"
    "new(16)\n"
    "new(12)\n"
    "new(12)\n"
    "new(12)\n"
    "new(12)\n"
    "entry#8.AddAction(new77{75 2:0 4:Feet x 2 3:0})\n"
    "entry#8.AddChild(PC_SUBTITLE#8)\n"
    "PC_UI_FRAME.AddPositionChild(PC_SUBTITLE#8)\n"
    "PC_SUB_LIST#2.AddScrollingChildAndSetOffsets(entry#8)\n"
    "clothing.ConstructClothingListPC(5, 2;, PC_DESCRIPTION_VIEWPORT, PC_UI_FRAME, 5, 0)\n"
    "entry#8.MakeUnavailable()\n"
    "delete(new77)\n"
    "delete(new78)\n"
    "PC_SUBTITLE#8.delete(1)\n"
    "delete(new76)\n"
    "delete(new74)\n"
    "delete(new75)\n"
    "entry#8.delete(1)\n"
    "delete(new73)\n"
    "PC_SUB_LIST#2.SetDefaultChild(0)\n"
    "PC_TITLE#2.delete(1)\n"
    "delete(new62)\n"
    "last reference to(LEGS#2)\n"
    "delete(count of LEGS#2)\n"
    "last reference to(FEET#2)\n"
    "delete(count of FEET#2)\n"
    "-- nothing\n"
    "clothing.InitialiseMannequin()\n"
    "clothing.SetUpSelectedClothes()\n"
    "manager.SetInventoryClothing(clothing)\n"
    "manager.SetPlayerThing(?)\n"
    "parent.FindChild('PC_UI_FRAME')\n"
    "clothing.GetAllItems()\n"
    "manager.CreateComponent('PC_SUB_LIST', 0)\n"
    "manager.CreateComponent('PC_TITLE', 0)\n"
    "new(12)\n"
    "PC_TITLE#3.SetName('CLOTHING TITLE')\n"
    "clothing.ConstructTitleString()\n"
    "PC_TITLE#3.SetValue(L'Clothes', 1, 1)\n"
    "PC_SUB_LIST#3.AddNonScrollingChild(PC_TITLE#3)\n"
    "PC_UI_FRAME.AddPositionChild(PC_TITLE#3)\n"
    "PC_SUB_LIST#3.InitialiseOffsets(0)\n"
    "modifiers.GetAppearanceModifierList(2)\n"
    "clothing.GetDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(3)\n"
    "?.GetPDefFromGlobalIndex(23)\n"
    "clothing.GetDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(8)\n"
    "clothing.GetDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(1)\n"
    "?.GetPDefFromGlobalIndex(21)\n"
    "parent.FindChild('PC_DESCRIPTION_VIEWPORT')\n"
    "PC_UI_FRAME.AddPositionChild(PC_DESCRIPTION_VIEWPORT)\n"
    "PC_SUB_LIST#3.SetDefaultChild(0)\n"
    "PC_TITLE#3.delete(1)\n"
    "delete(new82)\n";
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
    g_show = argc > 1; Fill_CComponent(); Fill_CManager(); Fill_CList(); Fill_CMenuEntry(); Fill_CText(); Fill_CViewport(); Name(g_manager, "manager");
    Put(g_manager, 0, (void*)g_CManager); Name(g_clothing, "clothing"); Put(g_clothing, 4, (void*)g_thing); Put(g_clothing, 0x160, EmptyTree()); static char game[0x40]; PMainGameComponent = game; Put(game, 0x14, "bank"); Name(AT(void*, game, 0x14), "bank");
    static SComponent map[1]; map[0].Type = 94; map[0].Component = (void*)"modifiers"; Name(map[0].Component, "modifiers"); Give(g_thing, 94, map, 1);
    // defs 1 to 5: helmet, shirt, gloves, trousers, boots, each with an appearance modifier 21 to 25; 6: a suit with the helmet; 7: a suit of nothing; 8: no clothing; 9: the suit of bare skin
    for (int i = 1; i <= 9; ++i) { char b[10]; sprintf(b, "def%d", i); Def* d = MakeDef(b); if (i <= 5) { AddSub(d, "CAppearanceModifierDef", 20 + i); sprintf(b, "def%d", 20 + i); Def* m = MakeDef(b); Put(m, 0x4c, (long)i); Put(m, 0x44, (long)(i != 3)); } else if (i != 8) { AddSub(d, "CHeroSuitDef", 20 + i); sprintf(b, "def%d", 20 + i); Put(MakeDef(b), 0x28, Suit(i == 6 ? 1 : 101)); } }
    Ui* parent = Make(g_CComponent, "parent"); int strings = g_live;
    Say("-- everything"); Ui* list = (Ui*)Construct(g_clothing, 0, parent); CHECK2(list == Named("PC_SUB_LIST") && AT(void*, g_clothing, 0x16c) == list);
    { char b[20]; sprintf(b, "   colour %lx", AT(long, AT(TreeNode*, Named("PC_WEAPON_BUTTON_DYNAMIC_TEMPLATE"), 0x24)->Parent, 0x2c)); Say(b); }
    Say("-- boots and trousers, no list for the boots"); static const long two[2] = { 5, 4 }; g_items = two; g_itemCount = 2; g_empty = 5; Construct(g_clothing, 0, parent);
    Say("-- nothing"); g_itemCount = 0; Construct(g_clothing, 0, parent); g_live -= strings;
    if (g_show) { printf("live %d\n", g_live); return 0; }                         // with an argument: only the list of the calls
    if (Compare()) return 1;
    if (g_live != 8) { printf("FAIL: %d strings are left\n", g_live); return 1; }
    puts("005b8743_TEST PASS");
    return 0;
}
