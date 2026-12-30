// Behaviour test for 0x0058AF10 CTCInventory::OpenPCOptionsMenu(), linked with the row's object: the menu is made with all its parts, the actions of the four pages, the sliders with their arrows, the display modes and the 18 steps of antialiasing,
// sliders without a range (dimmed arrows) and with one; then opened again with the list there; then made with several parts missing.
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
static char g_trace[200000]; static int g_live = 0;                                                        // the calls, one a line; strings made and not yet destroyed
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
static long E() { P(")"); if (g_show) { puts(g_call[g_depth]); fflush(stdout); } if (strlen(g_trace) + strlen(g_call[g_depth]) < 199000) { strcat(g_trace, g_call[g_depth]); strcat(g_trace, "\n"); } long r = Answer(g_call[g_depth]); --g_depth; return r; }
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
static void* g_CViewport[200];
static void* g_CText[200];
static void* g_CSlider[200];
static void* g_CTextSlider[200];
static void* g_CRedefinerList[200];
static void** Kind(const char* name) { if (!strncmp(name, "PC_OPTIONS_TEXT", 15)) return g_CText; return g_CComponent; }
struct SComponent { long Type; void* Component; };
static char g_thing[0xc0];                                                                                  // type bits of the components +0x20, their map +0x44
static void Give(char* thing, long type, SComponent* map, int count) { thing[0x20 + type / 8] |= 1 << (type & 7); Put(thing, 0x44, map); Put(thing, 0x48, map + count); }
static Ui* Child(const char* call, void** table)                                                              // the part a FindChild call names, made on first use
{
    char b[60]; const char* q = strchr(call, 39) + 1; int n = strcspn(q, "'"); if (n > 38) n = 38; memcpy(b, q, n); b[n] = 0; void* p = Named(b); return p ? (Ui*)p : Make(table, b);
}
extern "C" { void* PMainGameComponent; void __fastcall OpenPCOptionsMenu(void* self); }
static char g_inventory[0x228], g_menu[0xf8], g_game[0x40], g_system[0x180]; static const long* g_modes[3]; static const char* g_missing = "";
static void __fastcall SetPreventObserving(char* self, int, bool prevent) { B(self - 4, "SetPreventObserving"); N(prevent); E(); }        // slot 7 of the table at +4
static Ui* Coloured(Ui* u)                                                                                     // its states: two, each with a colour
{
    if (AT(void*, u, 0x24)) return u; TreeNode* h = EmptyTree(); TreeNode* a = (TreeNode*)calloc(1, 0x100); TreeNode* b = (TreeNode*)calloc(1, 0x100); a->Black = b->Black = 1; a->Parent = h; a->Right = b; b->Parent = a; Put(b, 0x10, 1L);
    Put(a, 0x2c, 0x80c82064L); Put(b, 0x2c, 0x40c82064L); h->Parent = h->Left = a; h->Right = b; Put(u, 0x24, h); return u;
}
static Ui* Slider(const char* name, void** table) { return Coloured(Make(table, name)); }
static Ui* Named2(const char* name) { void* p = Named(name); return p ? (Ui*)p : Coloured(Make(g_CComponent, name)); }
static Ui* Part(const char* call) { char b[90]; int n = strcspn(call, "."); const char* q = strchr(call, 39) + 1; q = strstr(q, "ACCEPT_CHANGES'") ? "accept" : strstr(q, "BACK'") ? "back" : strstr(q, "DEFAULTS'") ? "restore" : strstr(q, "LEFT") ? "left" : strstr(q, "RIGHT") ? "right" : strstr(q, "ACCEPT") ? "accept box" : strstr(q, "BACK") ? "back box" : "restore box"; int k = strlen(q) + 1; if (n > 38 - k) { call += n - (38 - k); n = 38 - k; } memcpy(b, call, n); b[n] = ' '; strcpy(b + n + 1, q); b[36] = 0; return Named2(b); }
static Ui* Up(const char* call) { char b[90]; int n = strcspn(call, "."); strcpy(b, strstr(call, "GetParent") ? "up " : "text "); int k = strlen(b); if (n > 36 - k) { call += n - (36 - k); n = 36 - k; } memcpy(b + k, call, n); b[k + n] = 0; return Named2(b); }
static void Plain(char* to, const char* p, size_t n)                                                            // a line without the numbers of its new objects and second copies
{
    for (size_t i = 0; i < n; ) { if (!strncmp(p + i, "new", 3) || p[i] == '#') { if (p[i] == '#') ++i; else { memcpy(to, "new", 3); to += 3; i += 3; } while (p[i] >= '0' && p[i] <= '9') ++i; } else *to++ = p[i++]; }
    *to = 0;
}
static bool OnlyCounted(const char* p, size_t n)                                                                    // lines that are only counted: memory, last references and the plain readings
{
    static const char* const names[] = { "new(", "delete(", "last reference to(", ".GetStates(", ".GetParent(", ".GetColour(", ".GetName(" };
    for (int i = 0; i < 7; ++i) { const char* f = strstr(p, names[i]); if (f && f < p + n && (f == p || i > 2)) return true; }
    return false;
}
static void Fold()                                                                                              // the trace with those lines counted; of the last opening only the lines that the first one does not have
{
    static char all[200000]; strcpy(all, g_trace); char* out = g_trace; *out = 0; char* third = strstr(all, "-- parts missing\n"); char* firstEnd = strstr(all, "-- there already\n"); int more = 0, counted = 0; char a[400], b[400];
    for (char* p = all; *p; ) {
        size_t n = strcspn(p, "\n") + 1; bool keep = !OnlyCounted(p, n); counted += !keep;
        if (keep && p > third) { ++more; Plain(a, p, n); for (char* q = all; q < firstEnd && keep; ) { size_t m = strcspn(q, "\n") + 1; Plain(b, q, m); keep = strcmp(a, b) != 0; q += m; } }
        if (keep) { memcpy(out, p, n); out += n; *out = 0; } p += n;
    }
    sprintf(out, "%d lines, %d others\n", more, counted);
}
static void Kept()                                                                                              // every component whose states no longer have their first colours, and the parts the inventory keeps
{
    char b[200]; for (int i = 0; i < g_uis; ++i) { TreeNode* h = AT(TreeNode*, &g_ui[i], 0x24); if (h) { long c = AT(long, h->Left, 0x2c), d = AT(long, h->Right, 0x2c); if (c != 0x80c82064 || d != 0x40c82064) { sprintf(b, "   colours of %s: %lx %lx", Id(&g_ui[i]), c, d); Say(b); } } }
    B("   parts"); for (void** p = AT(void**, g_inventory, 0x0c); p != AT(void**, g_inventory, 0x10); ++p) I(*p); E();
}
// stand-ins: outside functions first, then the class-table slots
extern "C" void __fastcall M0__Destroy(CStr* first, CStr* last) { for (; first != last; ++first) first->~CStr(); }
extern "C" void* __fastcall M1_CCountedPointer(Counted* self, int, void* data) { self->Data = data; self->Info = data ? Count(data) : 0; return self; }
extern "C" void* __fastcall M2_CCountedPointer(Counted* self, int, void* data) { self->Data = data; self->Info = data ? Count(data) : 0; return self; }
extern "C" void* __fastcall M3_CAction(long* self) { self[0] = -1; self[1] = (long)NewList(); self[2] = (long)NewList(); return self; }
extern "C" void* __fastcall M4_CCharString(CStr* self, int, const CStr& other) { new (self) CStr(other); return self; }
extern "C" void* __fastcall M5_CCharString(CStr* self, int, const char* text, long length) { new (self) CStr(text, length); return self; }
extern "C" void* __fastcall M6_CWideString(CWide* self) { new (self) CWide(L""); return self; }
extern "C" void __fastcall M7_CCharString(CStr* self) { self->~CStr(); }
extern "C" void __fastcall M8_CWideString(CWide* self) { self->~CWide(); }
extern "C" void* __fastcall M11_operator(CStr* self, int, const CStr& other) { self->Data = other.Data; return self; }
extern "C" void* __fastcall M12_operator(CWide* self, int, const CWide& other) { self->Data = other.Data; return self; }
extern "C" void* __fastcall M13_operator(CWide* self, int, const wchar_t* text) { CWide s(text); self->Data = s.Data; return self; }
extern "C" bool __fastcall M14_operator(const TText<char>* self, int, const char* text) { return strcmp(self->Text, text) == 0; }
extern "C" void* __fastcall M15_operator(void* r, const CWide& a, const CWide& b) { wchar_t t[200]; wcscpy(t, Text(a)); wcscat(t, Text(b)); new (r) CWide(t); return r; }
extern "C" void* __fastcall M16_operator(void* r, const CWide& a, const wchar_t* b) { wchar_t t[200]; wcscpy(t, Text(a)); wcscat(t, b); new (r) CWide(t); return r; }
extern "C" void __fastcall M17_AddParam(long* self, int, void* param, Counted& action) { Append((Link*)self[1], param); if (action.Data != self) Say("FAIL: another action"); }
extern "C" void* __fastcall M18_CreateComponent(void* self, int, const CStr& name, bool b) { Ui* u = Make(Kind(Text(name)), Text(name)); B(self, "CreateComponent"); Q(name); N(b); E(); return u; }
extern "C" void __fastcall M19_DeleteMenuComponents(void* self, int) { B(self, "DeleteMenuComponents");  E(); }
extern "C" void __fastcall M20_EnumerateAntiAliasingModes(void* self, int, long** modes) { B(self, "EnumerateAntiAliasingModes"); if (modes[0] || modes[1]) P("FAIL"); E(); long* v = (long*)malloc(18 * 4); v[0] = 0; for (int i = 1; i < 16; ++i) v[i] = i + 1; v[16] = 1; v[17] = 17; modes[0] = v; modes[1] = modes[2] = v + 18; }
extern "C" void* __fastcall M21_GFGetSystemManager(void) { B("GFGetSystemManager");  return (void*)E(); }
extern "C" void* __fastcall M22_GFIntToWideString(void* r, long value) { wchar_t t[20]; swprintf(t, L"%ld", value); new (r) CWide(t); return r; }
extern "C" void* __fastcall M23_Get(void) { B("CUserProfileManager::Get");  return (void*)E(); }
extern "C" void* __fastcall M24_GetDisplayModes(void* self, int) { B(self, "GetDisplayModes");  return (void*)E(); }
extern "C" void* __fastcall M25_GetInstance() { return g_manager; }
extern "C" void* __fastcall M26_GetTextBySymbol(void* self, int, void* r, const CStr& a0) { B(self, "GetTextBySymbol"); Q(a0); new (r) CWide((const wchar_t*)E()); return r; }
extern "C" void __fastcall M27_OpenInGameMenuPC(void* self, int, void* a0, void* a1) { B(self, "OpenInGameMenuPC"); I(a0); I(a1); E(); }
extern "C" void __fastcall M29_SetAcceptButton(void* self, int, void* a0) { B(self, "SetAcceptButton"); I(a0); E(); }
extern "C" void* __fastcall M30___copy_trivial(const char* first, const char* last, char* to) { if (last != first) memmove(to, first, last - first); return to + (last - first); }
extern "C" bool __fastcall M31_test(const long* self, int, unsigned int bit) { return (self[bit / 32] >> bit % 32 & 1) != 0; }
static void* __fastcall V0_FindChild(void* self, int, CStr a0) { B(self, "FindChild"); Q(a0); return (void*)E(); }
static void __fastcall V1_FindAllChildren(void* self, int, CStr a0, void* a1) { B(self, "FindAllChildren"); Q(a0); I(a1); E(); }
static void __fastcall V2_FindAllChildrenOfType(void* self, int, long a0, void* a1) { B(self, "FindAllChildrenOfType"); N(a0); I(a1); E(); }
static void __fastcall V3_SetPAcceptButton(void* self, int, void* a0) { B(self, "SetPAcceptButton"); I(a0); E(); }
static void __fastcall V4_SetColour(void* self, int, const unsigned long* a0) { B(self, "SetColour"); X(*a0); E(); }
static void* __fastcall V5_GetColour(void* self, int, void* r) { B(self, "GetColour");  *(long*)r = E(); return r; }
static void __fastcall V6_Initialise(void* self, int) { B(self, "Initialise");  E(); }
static void __fastcall V7_ChangeState(void* self, int, void* a0) { B(self, "ChangeState"); I(a0); E(); }
static void __fastcall V8_ChangeState(void* self, int, long a0, float a1) { B(self, "ChangeState"); N(a0); F(a1); E(); }
static void __fastcall V9_ChangeState(void* self, int, long a0) { B(self, "ChangeState"); N(a0); E(); }
static void* __fastcall V10_GetParent(void* self, int) { B(self, "GetParent");  return (void*)E(); }
static void __fastcall V11_AddChild(void* self, int, void** a0) { B(self, "AddChild"); I(*a0); E(); }
static void __fastcall V12_AddActionOnSelected(void* self, int, void** a0) { B(self, "AddActionOnSelected"); Act((long*)*a0); E(); }
static void __fastcall V13_AddActionOnInactive(void* self, int, void** a0) { B(self, "AddActionOnInactive"); Act((long*)*a0); E(); }
static void __fastcall V14_AddActionOnHovered(void* self, int, void** a0) { B(self, "AddActionOnHovered"); Act((long*)*a0); E(); }
static void __fastcall V15_AddActionOnLeftUnclicked(void* self, int, void** a0) { B(self, "AddActionOnLeftUnclicked"); Act((long*)*a0); E(); }
static void* __fastcall V16_GetStates(void* self, int) { B(self, "GetStates");  return (void*)E(); }
static void* __fastcall V17_GetName(void* self, int, void* r) { B(self, "GetName");  new (r) CStr((const char*)E()); return r; }
static void __fastcall V18_MakeUnavailableDynamically(void* self, int) { B(self, "MakeUnavailableDynamically");  E(); }
static void* __fastcall V19_FindFirstChildOfTypeNonRecursive(void* self, int, long a0) { B(self, "FindFirstChildOfTypeNonRecursive"); N(a0); return (void*)E(); }
static void __fastcall V20_AddPositionChild(void* self, int, void* a0) { B(self, "AddPositionChild"); I(a0); E(); }
static void __fastcall V21_AddObserver(void* self, int, void* a0) { B(self, "AddObserver"); I(a0); E(); }
static void __fastcall V22_AddFakeChild(void* self, int, void* a0) { B(self, "AddFakeChild"); I(a0); E(); }
static void* __fastcall V23_GetValue(void* self, int) { B(self, "GetValue");  return (void*)E(); }
static void __fastcall V24_SetValue(void* self, int, long a0, const CWide& a1, bool a2) { B(self, "SetValue"); N(a0); Q(a1); N(a2); E(); }
static void __fastcall V25_SetValue(void* self, int, const CWide& a0, bool a1, bool a2) { B(self, "SetValue"); Q(a0); N(a1); N(a2); E(); }
static void __fastcall V26_SetValue(void* self, int, const CStr& a0, bool a1, bool a2) { B(self, "SetValue"); Q(a0); N(a1); N(a2); E(); }
static void Fill_CComponent() { for (int i = 0; i < 200; ++i) g_CComponent[i] = (void*)UnusedSlot; g_CComponent[0] = (void*)Destroy; g_CComponent[0xc / 4] = (void*)V0_FindChild; g_CComponent[0x14 / 4] = (void*)V1_FindAllChildren; g_CComponent[0x18 / 4] = (void*)V2_FindAllChildrenOfType; g_CComponent[0x1c / 4] = (void*)V3_SetPAcceptButton; g_CComponent[0x34 / 4] = (void*)V4_SetColour; g_CComponent[0x38 / 4] = (void*)V5_GetColour; g_CComponent[0xac / 4] = (void*)V6_Initialise; g_CComponent[0xb8 / 4] = (void*)V7_ChangeState; g_CComponent[0xbc / 4] = (void*)V8_ChangeState; g_CComponent[0xc0 / 4] = (void*)V9_ChangeState; g_CComponent[0xd0 / 4] = (void*)V10_GetParent; g_CComponent[0xec / 4] = (void*)V11_AddChild; g_CComponent[0x10c / 4] = (void*)V12_AddActionOnSelected; g_CComponent[0x118 / 4] = (void*)V13_AddActionOnInactive; g_CComponent[0x138 / 4] = (void*)V14_AddActionOnHovered; g_CComponent[0x140 / 4] = (void*)V15_AddActionOnLeftUnclicked; g_CComponent[0x148 / 4] = (void*)V16_GetStates; g_CComponent[0x150 / 4] = (void*)V17_GetName; g_CComponent[0x174 / 4] = (void*)V18_MakeUnavailableDynamically; g_CComponent[0x184 / 4] = (void*)V19_FindFirstChildOfTypeNonRecursive; g_CComponent[0x1f0 / 4] = (void*)V20_AddPositionChild; }
static void Fill_CManager() { for (int i = 0; i < 200; ++i) g_CManager[i] = (void*)UnusedSlot; g_CManager[0] = (void*)Destroy; g_CManager[0x8 / 4] = (void*)V21_AddObserver; }
static void Fill_CViewport() { for (int i = 0; i < 200; ++i) g_CViewport[i] = (void*)UnusedSlot; g_CViewport[0] = (void*)Destroy; g_CViewport[0xc / 4] = (void*)V0_FindChild; g_CViewport[0x14 / 4] = (void*)V1_FindAllChildren; g_CViewport[0x18 / 4] = (void*)V2_FindAllChildrenOfType; g_CViewport[0x1c / 4] = (void*)V3_SetPAcceptButton; g_CViewport[0x34 / 4] = (void*)V4_SetColour; g_CViewport[0x38 / 4] = (void*)V5_GetColour; g_CViewport[0xac / 4] = (void*)V6_Initialise; g_CViewport[0xb8 / 4] = (void*)V7_ChangeState; g_CViewport[0xbc / 4] = (void*)V8_ChangeState; g_CViewport[0xc0 / 4] = (void*)V9_ChangeState; g_CViewport[0xd0 / 4] = (void*)V10_GetParent; g_CViewport[0xec / 4] = (void*)V11_AddChild; g_CViewport[0x10c / 4] = (void*)V12_AddActionOnSelected; g_CViewport[0x118 / 4] = (void*)V13_AddActionOnInactive; g_CViewport[0x138 / 4] = (void*)V14_AddActionOnHovered; g_CViewport[0x140 / 4] = (void*)V15_AddActionOnLeftUnclicked; g_CViewport[0x148 / 4] = (void*)V16_GetStates; g_CViewport[0x150 / 4] = (void*)V17_GetName; g_CViewport[0x174 / 4] = (void*)V18_MakeUnavailableDynamically; g_CViewport[0x184 / 4] = (void*)V19_FindFirstChildOfTypeNonRecursive; g_CViewport[0x1f0 / 4] = (void*)V20_AddPositionChild; g_CViewport[0x238 / 4] = (void*)V22_AddFakeChild; }
static void Fill_CText() { for (int i = 0; i < 200; ++i) g_CText[i] = (void*)UnusedSlot; g_CText[0] = (void*)Destroy; g_CText[0xc / 4] = (void*)V0_FindChild; g_CText[0x14 / 4] = (void*)V1_FindAllChildren; g_CText[0x18 / 4] = (void*)V2_FindAllChildrenOfType; g_CText[0x1c / 4] = (void*)V3_SetPAcceptButton; g_CText[0x34 / 4] = (void*)V4_SetColour; g_CText[0x38 / 4] = (void*)V5_GetColour; g_CText[0xac / 4] = (void*)V6_Initialise; g_CText[0xb8 / 4] = (void*)V7_ChangeState; g_CText[0xbc / 4] = (void*)V8_ChangeState; g_CText[0xc0 / 4] = (void*)V9_ChangeState; g_CText[0xd0 / 4] = (void*)V10_GetParent; g_CText[0xec / 4] = (void*)V11_AddChild; g_CText[0x10c / 4] = (void*)V12_AddActionOnSelected; g_CText[0x118 / 4] = (void*)V13_AddActionOnInactive; g_CText[0x138 / 4] = (void*)V14_AddActionOnHovered; g_CText[0x140 / 4] = (void*)V15_AddActionOnLeftUnclicked; g_CText[0x148 / 4] = (void*)V16_GetStates; g_CText[0x150 / 4] = (void*)V17_GetName; g_CText[0x174 / 4] = (void*)V18_MakeUnavailableDynamically; g_CText[0x184 / 4] = (void*)V19_FindFirstChildOfTypeNonRecursive; g_CText[0x1f0 / 4] = (void*)V20_AddPositionChild; g_CText[0x238 / 4] = (void*)V23_GetValue; g_CText[0x23c / 4] = (void*)V24_SetValue; g_CText[0x240 / 4] = (void*)V25_SetValue; g_CText[0x244 / 4] = (void*)V26_SetValue; }
static void Fill_CSlider() { for (int i = 0; i < 200; ++i) g_CSlider[i] = (void*)UnusedSlot; g_CSlider[0] = (void*)Destroy; g_CSlider[0xc / 4] = (void*)V0_FindChild; g_CSlider[0x14 / 4] = (void*)V1_FindAllChildren; g_CSlider[0x18 / 4] = (void*)V2_FindAllChildrenOfType; g_CSlider[0x1c / 4] = (void*)V3_SetPAcceptButton; g_CSlider[0x34 / 4] = (void*)V4_SetColour; g_CSlider[0x38 / 4] = (void*)V5_GetColour; g_CSlider[0xac / 4] = (void*)V6_Initialise; g_CSlider[0xb8 / 4] = (void*)V7_ChangeState; g_CSlider[0xbc / 4] = (void*)V8_ChangeState; g_CSlider[0xc0 / 4] = (void*)V9_ChangeState; g_CSlider[0xd0 / 4] = (void*)V10_GetParent; g_CSlider[0xec / 4] = (void*)V11_AddChild; g_CSlider[0x10c / 4] = (void*)V12_AddActionOnSelected; g_CSlider[0x118 / 4] = (void*)V13_AddActionOnInactive; g_CSlider[0x138 / 4] = (void*)V14_AddActionOnHovered; g_CSlider[0x140 / 4] = (void*)V15_AddActionOnLeftUnclicked; g_CSlider[0x148 / 4] = (void*)V16_GetStates; g_CSlider[0x150 / 4] = (void*)V17_GetName; g_CSlider[0x174 / 4] = (void*)V18_MakeUnavailableDynamically; g_CSlider[0x184 / 4] = (void*)V19_FindFirstChildOfTypeNonRecursive; g_CSlider[0x1f0 / 4] = (void*)V20_AddPositionChild; }
static void Fill_CTextSlider() { for (int i = 0; i < 200; ++i) g_CTextSlider[i] = (void*)UnusedSlot; g_CTextSlider[0] = (void*)Destroy; g_CTextSlider[0xc / 4] = (void*)V0_FindChild; g_CTextSlider[0x14 / 4] = (void*)V1_FindAllChildren; g_CTextSlider[0x18 / 4] = (void*)V2_FindAllChildrenOfType; g_CTextSlider[0x1c / 4] = (void*)V3_SetPAcceptButton; g_CTextSlider[0x34 / 4] = (void*)V4_SetColour; g_CTextSlider[0x38 / 4] = (void*)V5_GetColour; g_CTextSlider[0xac / 4] = (void*)V6_Initialise; g_CTextSlider[0xb8 / 4] = (void*)V7_ChangeState; g_CTextSlider[0xbc / 4] = (void*)V8_ChangeState; g_CTextSlider[0xc0 / 4] = (void*)V9_ChangeState; g_CTextSlider[0xd0 / 4] = (void*)V10_GetParent; g_CTextSlider[0xec / 4] = (void*)V11_AddChild; g_CTextSlider[0x10c / 4] = (void*)V12_AddActionOnSelected; g_CTextSlider[0x118 / 4] = (void*)V13_AddActionOnInactive; g_CTextSlider[0x138 / 4] = (void*)V14_AddActionOnHovered; g_CTextSlider[0x140 / 4] = (void*)V15_AddActionOnLeftUnclicked; g_CTextSlider[0x148 / 4] = (void*)V16_GetStates; g_CTextSlider[0x150 / 4] = (void*)V17_GetName; g_CTextSlider[0x174 / 4] = (void*)V18_MakeUnavailableDynamically; g_CTextSlider[0x184 / 4] = (void*)V19_FindFirstChildOfTypeNonRecursive; g_CTextSlider[0x1f0 / 4] = (void*)V20_AddPositionChild; }
static void Fill_CRedefinerList() { for (int i = 0; i < 200; ++i) g_CRedefinerList[i] = (void*)UnusedSlot; g_CRedefinerList[0] = (void*)Destroy; g_CRedefinerList[0xc / 4] = (void*)V0_FindChild; g_CRedefinerList[0x14 / 4] = (void*)V1_FindAllChildren; g_CRedefinerList[0x18 / 4] = (void*)V2_FindAllChildrenOfType; g_CRedefinerList[0x1c / 4] = (void*)V3_SetPAcceptButton; g_CRedefinerList[0x34 / 4] = (void*)V4_SetColour; g_CRedefinerList[0x38 / 4] = (void*)V5_GetColour; g_CRedefinerList[0xac / 4] = (void*)V6_Initialise; g_CRedefinerList[0xb8 / 4] = (void*)V7_ChangeState; g_CRedefinerList[0xbc / 4] = (void*)V8_ChangeState; g_CRedefinerList[0xc0 / 4] = (void*)V9_ChangeState; g_CRedefinerList[0xd0 / 4] = (void*)V10_GetParent; g_CRedefinerList[0xec / 4] = (void*)V11_AddChild; g_CRedefinerList[0x10c / 4] = (void*)V12_AddActionOnSelected; g_CRedefinerList[0x118 / 4] = (void*)V13_AddActionOnInactive; g_CRedefinerList[0x138 / 4] = (void*)V14_AddActionOnHovered; g_CRedefinerList[0x140 / 4] = (void*)V15_AddActionOnLeftUnclicked; g_CRedefinerList[0x148 / 4] = (void*)V16_GetStates; g_CRedefinerList[0x150 / 4] = (void*)V17_GetName; g_CRedefinerList[0x174 / 4] = (void*)V18_MakeUnavailableDynamically; g_CRedefinerList[0x184 / 4] = (void*)V19_FindFirstChildOfTypeNonRecursive; g_CRedefinerList[0x1f0 / 4] = (void*)V20_AddPositionChild; }
class CCharString;
namespace std { template<class P> void __fastcall _Destroy(P, P); }
namespace std { template<> void __fastcall _Destroy<CCharString*>(CCharString* first, CCharString* last) { ((void (__fastcall*)(void*, void*))M0__Destroy)(first, last); } }
#pragma comment(linker, "/alternatename:??0?$CCountedPointer@VCAction@NUISystem@@@@QAE@PAVCAction@NUISystem@@@Z=@M1_CCountedPointer@12")
#pragma comment(linker, "/alternatename:??0?$CCountedPointer@VCComponent@NUISystem@@@@QAE@PAVCComponent@NUISystem@@@Z=@M2_CCountedPointer@12")
#pragma comment(linker, "/alternatename:??0CAction@NUISystem@@QAE@XZ=@M3_CAction@4")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@M4_CCharString@12")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@M5_CCharString@16")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@XZ=@M6_CWideString@4")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@M7_CCharString@4")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=@M8_CWideString@4")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=@M11_operator@12")
#pragma comment(linker, "/alternatename:??4CWideString@@QAEABV0@ABV0@@Z=@M12_operator@12")
#pragma comment(linker, "/alternatename:??4CWideString@@QAEABV0@PBG@Z=@M13_operator@12")
#pragma comment(linker, "/alternatename:??8?$CBasicString@D@@QBE_NPBD@Z=@M14_operator@12")
#pragma comment(linker, "/alternatename:??H@YI?AVCWideString@@ABV0@0@Z=@M15_operator@12")
#pragma comment(linker, "/alternatename:??H@YI?AVCWideString@@ABV0@PBG@Z=@M16_operator@12")
#pragma comment(linker, "/alternatename:?AddParam@CAction@NUISystem@@QAEXPAVCActionParam@2@AAV?$CCountedPointer@VCAction@NUISystem@@@@@Z=@M17_AddParam@16")
#pragma comment(linker, "/alternatename:?CreateComponent@CManager@NUISystem@@QAEPAVCComponent@2@ABVCCharString@@_N@Z=@M18_CreateComponent@16")
#pragma comment(linker, "/alternatename:?DeleteMenuComponents@CTCInventory@@QAEXXZ=@M19_DeleteMenuComponents@8")
#pragma comment(linker, "/alternatename:?EnumerateAntiAliasingModes@CDisplayManager@@QAEXAAV?$CArray@W4ESurfaceMultisampleType@@@@@Z=@M20_EnumerateAntiAliasingModes@12")
#pragma comment(linker, "/alternatename:?GFGetSystemManager@@YIPAVCSystemManager@@XZ=@M21_GFGetSystemManager@0")
#pragma comment(linker, "/alternatename:?GFIntToWideString@@YI?AVCWideString@@J@Z=@M22_GFIntToWideString@8")
#pragma comment(linker, "/alternatename:?Get@CUserProfileManager@@SIAAV1@XZ=@M23_Get@0")
#pragma comment(linker, "/alternatename:?GetDisplayModes@CUserProfileManager@@QBEABV?$vector@VCDisplayModeDesc@@V?$allocator@VCDisplayModeDesc@@@std@@@std@@XZ=@M24_GetDisplayModes@8")
#pragma comment(linker, "/alternatename:?GetInstance@CManager@NUISystem@@SIPAV12@XZ=@M25_GetInstance@0")
#pragma comment(linker, "/alternatename:?GetTextBySymbol@CDataBank@NGameText@@QBE?BVCWideString@@ABVCCharString@@@Z=@M26_GetTextBySymbol@16")
#pragma comment(linker, "/alternatename:?OpenInGameMenuPC@CTCInGameMenu@@QAEXPAVCComponent@NUISystem@@0@Z=@M27_OpenInGameMenuPC@16")
#pragma comment(linker, "/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_PMainGameComponent")
#pragma comment(linker, "/alternatename:?SetAcceptButton@CRedefinerList@NUISystem@@QAEXPAVCComponent@2@@Z=@M29_SetAcceptButton@12")
#pragma comment(linker, "/alternatename:?__copy_trivial@std@@YIPAXPBX0PAX@Z=@M30___copy_trivial@12")
#pragma comment(linker, "/alternatename:?test@?$bitset@$0BBC@@std@@QBE_NI@Z=@M31_test@12")
#pragma comment(linker, "/alternatename:@OpenPCOptionsMenu@4=?OpenPCOptionsMenu@CTCInventory@@QAEXXZ")
extern "C" void __fastcall OpenPCOptionsMenu(void* self);
static long Answer(const char* call)
{
    if (strstr(call, ".FindChild(")) { char q[60]; const char* a = strchr(call, 39); int n = strcspn(a + 1, "'") + 2; memcpy(q, a, n); q[n] = 0; if (strstr(g_missing, q)) return 0; bool pages = strstr(q, "ACCEPT_CHANGES'") || strstr(q, "BACK'") || strstr(q, "DEFAULTS'") || strstr(q, "CONTAINER'") || strstr(q, "ARROW'"); return (long)Coloured(pages ? Part(call) : Child(call, strstr(q, "PC_DESCRIPTION_VIEWPORT") ? g_CViewport : strstr(q, "TEXT_SLIDER'") ? g_CTextSlider : strstr(q, "'PC_SLIDER") ? g_CSlider : strstr(q, "REDEFINER") ? g_CRedefinerList : g_CComponent)); }
    if (Is(call, "GetStates")) return (long)Self(call) + 0x24;
    if (Is(call, "GetName")) return (long)(strcmp(Id(Self(call)), "other") ? "PC_OPTIONS_LIST" : "OTHER");
    if (Is(call, "GetParent")) return (long)Up(call);
    if (Is(call, "GetColour")) return 0x80c82064;
    if (Is(call, "FindFirstChildOfTypeNonRecursive")) return strstr(call, "PC_SLIDER_SHADOW") ? 0 : (long)Up(call);
    if (Is(call, "GetValue")) { static CWide* v = 0; if (!v) { v = (CWide*)calloc(1, sizeof(CWide)); new (v) CWide(L"60"); --g_live; } return (long)v; }
    if (strstr(call, "GetTextBySymbol(")) return (long)L"Hz";
    if (strstr(call, "CUserProfileManager::Get(")) return (long)"profiles";
    if (strstr(call, "GetDisplayModes(")) return (long)g_modes;
    if (strstr(call, "GFGetSystemManager(")) return (long)g_system;
    return 0;
}
static const char* const g_pieces[] = {                                                                         // one line each
    "-- made\n",
    "inventory.DeleteMenuComponents()\n",
    "manager.CreateComponent('PC_OPTIONS_LIST', 0)\n",
    "PC_OPTIONS_LIST.FindChild('PC_UI_FADING_FRAME')\n",
    "PC_OPTIONS_LIST.FindChild('PC_DESCRIPTION_VIEWPORT')\n",
    "PC_UI_FADING_FRAME.FindChild('PC_BACK_CLICKABLE')\n",
    "manager.AddObserver(PC_BACK_CLICKABLE+4)\n",
    "PC_BACK_CLICKABLE.ObserveEvent(25)\n",
    "PC_UI_FADING_FRAME.FindChild('PC_CLOSE_CLICKABLE')\n",
    "manager.AddObserver(PC_CLOSE_CLICKABLE+4)\n",
    "PC_CLOSE_CLICKABLE.ObserveEvent(25)\n",
    "PC_OPTIONS_LIST.FindChild('PC_TITLE_OPTIONS')\n",
    "PC_UI_FADING_FRAME.AddPositionChild(PC_TITLE_OPTIONS)\n",
    "PC_OPTIONS_LIST.FindChild('PC_RING_PIC_SAVE')\n",
    "PC_UI_FADING_FRAME.AddPositionChild(PC_RING_PIC_SAVE)\n",
    "PC_OPTIONS_LIST.FindChild('PC_SAVE_DESC')\n",
    "PC_UI_FADING_FRAME.AddPositionChild(PC_SAVE_DESC)\n",
    "PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_SAVE_DESC)\n",
    "PC_OPTIONS_LIST.FindChild('PC_SAVE_SUB')\n",
    "PC_UI_FADING_FRAME.AddPositionChild(PC_SAVE_SUB)\n",
    "PC_OPTIONS_LIST.FindChild('PC_RING_PIC_LOAD')\n",
    "PC_UI_FADING_FRAME.AddPositionChild(PC_RING_PIC_LOAD)\n",
    "PC_OPTIONS_LIST.FindChild('PC_LOAD_DESC')\n",
    "PC_UI_FADING_FRAME.AddPositionChild(PC_LOAD_DESC)\n",
    "PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_LOAD_DESC)\n",
    "PC_OPTIONS_LIST.FindChild('PC_LOAD_SUB')\n",
    "PC_UI_FADING_FRAME.AddPositionChild(PC_LOAD_SUB)\n",
    "PC_OPTIONS_LIST.FindChild('PC_RING_PIC_GAMEPLAY_PREFS')\n",
    "PC_UI_FADING_FRAME.AddPositionChild(PC_RING_PIC_GAMEPLAY_PREFS)\n",
    "PC_OPTIONS_LIST.FindChild('PC_GAMEPLAY_PREFS_DESC')\n",
    "PC_UI_FADING_FRAME.AddPositionChild(PC_GAMEPLAY_PREFS_DESC)\n",
    "PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_GAMEPLAY_PREFS_DESC)\n",
    "PC_OPTIONS_LIST.FindChild('PC_GAMEPLAY_PREFS_SUB')\n",
    "PC_UI_FADING_FRAME.AddPositionChild(PC_GAMEPLAY_PREFS_SUB)\n",
    "PC_OPTIONS_LIST.FindChild('PC_RING_PIC_AUDIO_PREFS')\n",
    "PC_UI_FADING_FRAME.AddPositionChild(PC_RING_PIC_AUDIO_PREFS)\n",
    "PC_OPTIONS_LIST.FindChild('PC_AUDIO_PREFS_DESC')\n",
    "PC_UI_FADING_FRAME.AddPositionChild(PC_AUDIO_PREFS_DESC)\n",
    "PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_AUDIO_PREFS_DESC)\n",
    "PC_OPTIONS_LIST.FindChild('PC_AUDIO_PREFS_SUB')\n",
    "PC_UI_FADING_FRAME.AddPositionChild(PC_AUDIO_PREFS_SUB)\n",
    "PC_OPTIONS_LIST.FindChild('PC_RING_PIC_VIDEO_PREFS')\n",
    "PC_UI_FADING_FRAME.AddPositionChild(PC_RING_PIC_VIDEO_PREFS)\n",
    "PC_OPTIONS_LIST.FindChild('PC_VIDEO_PREFS_DESC')\n",
    "PC_UI_FADING_FRAME.AddPositionChild(PC_VIDEO_PREFS_DESC)\n",
    "PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_VIDEO_PREFS_DESC)\n",
    "PC_OPTIONS_LIST.FindChild('PC_VIDEO_PREFS_SUB')\n",
    "PC_UI_FADING_FRAME.AddPositionChild(PC_VIDEO_PREFS_SUB)\n",
    "PC_OPTIONS_LIST.FindChild('PC_RING_PIC_REDEFINE_KEYS')\n",
    "PC_UI_FADING_FRAME.AddPositionChild(PC_RING_PIC_REDEFINE_KEYS)\n",
    "PC_OPTIONS_LIST.FindChild('PC_REDEFINE_KEYS_DESC')\n",
    "PC_UI_FADING_FRAME.AddPositionChild(PC_REDEFINE_KEYS_DESC)\n",
    "PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_REDEFINE_KEYS_DESC)\n",
    "PC_OPTIONS_LIST.FindChild('PC_REDEFINE_KEYS_SUB')\n",
    "PC_UI_FADING_FRAME.AddPositionChild(PC_REDEFINE_KEYS_SUB)\n",
    "PC_OPTIONS_LIST.FindChild('PC_AUDIO_PREFS_TITLE')\n",
    "PC_UI_FADING_FRAME.AddPositionChild(PC_AUDIO_PREFS_TITLE)\n",
    "PC_OPTIONS_LIST.FindChild('PC_GAMEPLAY_PREFS_TITLE')\n",
    "PC_UI_FADING_FRAME.AddPositionChild(PC_GAMEPLAY_PREFS_TITLE)\n",
    "PC_OPTIONS_LIST.FindChild('PC_VIDEO_PREFS_TITLE')\n",
    "PC_UI_FADING_FRAME.AddPositionChild(PC_VIDEO_PREFS_TITLE)\n",
    "PC_OPTIONS_LIST.FindChild('PC_REDEFINE_KEYS_TITLE')\n",
    "PC_UI_FADING_FRAME.AddPositionChild(PC_REDEFINE_KEYS_TITLE)\n",
    "PC_OPTIONS_LIST.FindChild('PC_RING_SCOREBOARD_PREFS')\n",
    "PC_UI_FADING_FRAME.AddPositionChild(PC_RING_SCOREBOARD_PREFS)\n",
    "PC_OPTIONS_LIST.FindChild('PC_SCOREBOARD_PREFS_SUB')\n",
    "PC_UI_FADING_FRAME.AddPositionChild(PC_SCOREBOARD_PREFS_SUB)\n",
    "PC_OPTIONS_LIST.FindChild('PC_SCOREBOARD_PREFS_DESC')\n",
    "PC_UI_FADING_FRAME.AddPositionChild(PC_SCOREBOARD_PREFS_DESC)\n",
    "PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_SCOREBOARD_PREFS_DESC)\n",
    "PC_OPTIONS_LIST.FindChild('PC_SCOREBOARD_PREFS_TITLE')\n",
    "PC_UI_FADING_FRAME.AddPositionChild(PC_SCOREBOARD_PREFS_TITLE)\n",
    "PC_UI_FADING_FRAME.AddPositionChild(PC_DESCRIPTION_VIEWPORT)\n",
    "PC_OPTIONS_LIST.FindChild('PC_MENU_ENTRY_QUIT')\n",
    "PC_MENU_ENTRY_QUIT.FindAllChildren('PC_RING_PIC_QUIT', ?)\n",
    "PC_MENU_ENTRY_QUIT.FindChild('PC_QUIT_DESC')\n",
    "PC_UI_FADING_FRAME.AddPositionChild(PC_QUIT_DESC)\n",
    "PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_QUIT_DESC)\n",
    "PC_MENU_ENTRY_QUIT.FindChild('PC_QUIT_SUB')\n",
    "PC_UI_FADING_FRAME.AddPositionChild(PC_QUIT_SUB)\n",
    "menu.OpenInGameMenuPC(mouse, PC_OPTIONS_LIST)\n",
    "PC_OPTIONS_LIST.FindChild('PC_GAMEPLAY_PREFS_LIST')\n",
    "PC_OPTIONS_LIST.FindChild('PC_AUDIO_PREFS_LIST')\n",
    "PC_OPTIONS_LIST.FindChild('PC_VIDEO_PREFS_LIST')\n",
    "PC_OPTIONS_LIST.FindChild('PC_REDEFINE_KEYS_LIST')\n",
    "PC_GAMEPLAY_PREFS_LIST.FindChild('PC_OPTIONS_ACCEPT_CHANGES_CONTAINER')\n",
    "PC_GAMEPLAY_PREFS_LIST.FindChild('PC_OPTIONS_BACK_CONTAINER')\n",
    "PC_GAMEPLAY_PREFS_LIST.FindChild('PC_OPTIONS_RESTORE_DEFAULTS_CONTAINER')\n",
    "PC_GAMEPLAY_PREFS_LIST accept box.FindChild('PC_OPTIONS_ACCEPT_CHANGES')\n",
    "PC_GAMEPLAY_PREFS_LIST back box.FindChild('PC_OPTIONS_BACK')\n",
    "PC_GAMEPLAY_PREFS_LIST restore box.FindChild('PC_OPTIONS_RESTORE_DEFAULTS')\n",
    "PC_GAMEPLAY_PREFS_LIST.AddActionOnSelected(new3{245 PC_GAMEPLAY_PREFS_LIST back box back+24 5:25})\n",
    "PC_GAMEPLAY_PREFS_LIST.AddActionOnSelected(new5{245 AMEPLAY_PREFS_LIST restore box resto+24 5:25})\n",
    "PC_GAMEPLAY_PREFS_LIST.AddActionOnInactive(new7{249 _GAMEPLAY_PREFS_LIST accept box acce+24 5:25})\n",
    "PC_GAMEPLAY_PREFS_LIST.AddActionOnInactive(new9{249 PC_GAMEPLAY_PREFS_LIST back box back+24 5:25})\n",
    "PC_GAMEPLAY_PREFS_LIST.AddActionOnInactive(new11{249 AMEPLAY_PREFS_LIST restore box resto+24 5:25})\n",
    "_GAMEPLAY_PREFS_LIST accept box acce.AddActionOnLeftUnclicked(new13{231 3:4})\n",
    "PC_GAMEPLAY_PREFS_LIST back box back.AddActionOnLeftUnclicked(new15{231 3:5})\n",
    "AMEPLAY_PREFS_LIST restore box resto.AddActionOnLeftUnclicked(new17{324})\n",
    "PC_AUDIO_PREFS_LIST.FindChild('PC_OPTIONS_ACCEPT_CHANGES_CONTAINER')\n",
    "PC_AUDIO_PREFS_LIST.FindChild('PC_OPTIONS_BACK_CONTAINER')\n",
    "PC_AUDIO_PREFS_LIST.FindChild('PC_OPTIONS_RESTORE_DEFAULTS_CONTAINER')\n",
    "PC_AUDIO_PREFS_LIST accept box.FindChild('PC_OPTIONS_ACCEPT_CHANGES')\n",
    "PC_AUDIO_PREFS_LIST back box.FindChild('PC_OPTIONS_BACK')\n",
    "PC_AUDIO_PREFS_LIST restore box.FindChild('PC_OPTIONS_RESTORE_DEFAULTS')\n",
    "PC_AUDIO_PREFS_LIST.AddActionOnSelected(new20{245 PC_AUDIO_PREFS_LIST back box back+24 5:25})\n",
    "PC_AUDIO_PREFS_LIST.AddActionOnSelected(new22{245 C_AUDIO_PREFS_LIST restore box resto+24 5:25})\n",
    "PC_AUDIO_PREFS_LIST.AddActionOnInactive(new24{249 PC_AUDIO_PREFS_LIST accept box accep+24 5:25})\n",
    "PC_AUDIO_PREFS_LIST.AddActionOnInactive(new26{249 PC_AUDIO_PREFS_LIST back box back+24 5:25})\n",
    "PC_AUDIO_PREFS_LIST.AddActionOnInactive(new28{249 C_AUDIO_PREFS_LIST restore box resto+24 5:25})\n",
    "PC_AUDIO_PREFS_LIST accept box accep.AddActionOnLeftUnclicked(new30{231 3:4})\n",
    "PC_AUDIO_PREFS_LIST back box back.AddActionOnLeftUnclicked(new32{231 3:5})\n",
    "C_AUDIO_PREFS_LIST restore box resto.AddActionOnLeftUnclicked(new34{326})\n",
    "PC_VIDEO_PREFS_LIST.FindChild('PC_OPTIONS_ACCEPT_CHANGES_CONTAINER')\n",
    "PC_VIDEO_PREFS_LIST.FindChild('PC_OPTIONS_BACK_CONTAINER')\n",
    "PC_VIDEO_PREFS_LIST.FindChild('PC_OPTIONS_RESTORE_DEFAULTS_CONTAINER')\n",
    "PC_VIDEO_PREFS_LIST accept box.FindChild('PC_OPTIONS_ACCEPT_CHANGES')\n",
    "PC_VIDEO_PREFS_LIST back box.FindChild('PC_OPTIONS_BACK')\n",
    "PC_VIDEO_PREFS_LIST restore box.FindChild('PC_OPTIONS_RESTORE_DEFAULTS')\n",
    "PC_VIDEO_PREFS_LIST.AddActionOnSelected(new37{245 PC_VIDEO_PREFS_LIST back box back+24 5:25})\n",
    "PC_VIDEO_PREFS_LIST.AddActionOnSelected(new39{245 C_VIDEO_PREFS_LIST restore box resto+24 5:25})\n",
    "PC_VIDEO_PREFS_LIST.AddActionOnInactive(new41{249 PC_VIDEO_PREFS_LIST accept box accep+24 5:25})\n",
    "PC_VIDEO_PREFS_LIST.AddActionOnInactive(new43{249 PC_VIDEO_PREFS_LIST back box back+24 5:25})\n",
    "PC_VIDEO_PREFS_LIST.AddActionOnInactive(new45{249 C_VIDEO_PREFS_LIST restore box resto+24 5:25})\n",
    "PC_VIDEO_PREFS_LIST accept box accep.AddActionOnLeftUnclicked(new47{231 3:4})\n",
    "PC_VIDEO_PREFS_LIST back box back.AddActionOnLeftUnclicked(new49{231 3:5})\n",
    "C_VIDEO_PREFS_LIST restore box resto.AddActionOnLeftUnclicked(new51{325})\n",
    "PC_REDEFINE_KEYS_LIST.FindChild('PC_OPTIONS_ACCEPT_CHANGES_CONTAINER')\n",
    "PC_REDEFINE_KEYS_LIST.FindChild('PC_OPTIONS_BACK_CONTAINER')\n",
    "PC_REDEFINE_KEYS_LIST.FindChild('PC_OPTIONS_RESTORE_DEFAULTS_CONTAINER')\n",
    "PC_REDEFINE_KEYS_LIST accept box.FindChild('PC_OPTIONS_ACCEPT_CHANGES')\n",
    "PC_REDEFINE_KEYS_LIST back box.FindChild('PC_OPTIONS_BACK')\n",
    "PC_REDEFINE_KEYS_LIST restore box.FindChild('PC_OPTIONS_RESTORE_DEFAULTS')\n",
    "REDEFINE_KEYS_LIST restore box resto.SetColour(#00000000)\n",
    "PC_REDEFINE_KEYS_LIST.AddActionOnSelected(new54{3020})\n",
    "PC_REDEFINE_KEYS_LIST.AddActionOnSelected(new55{245 PC_REDEFINE_KEYS_LIST back box back+24 5:25})\n",
    "PC_REDEFINE_KEYS_LIST.AddActionOnInactive(new57{249 C_REDEFINE_KEYS_LIST accept box acce+24 5:25})\n",
    "PC_REDEFINE_KEYS_LIST.AddActionOnInactive(new59{249 PC_REDEFINE_KEYS_LIST back box back+24 5:25})\n",
    "C_REDEFINE_KEYS_LIST accept box acce.AddActionOnLeftUnclicked(new61{3019 8:1})\n",
    "C_REDEFINE_KEYS_LIST accept box acce.AddActionOnLeftUnclicked(new63{231 3:4})\n",
    "PC_REDEFINE_KEYS_LIST back box back.AddActionOnLeftUnclicked(new65{3019})\n",
    "PC_REDEFINE_KEYS_LIST back box back.AddActionOnLeftUnclicked(new66{231 3:5})\n",
    "PC_REDEFINE_KEYS_LIST.FindChild('PC_UI_REDEFINER_LIST')\n",
    "PC_UI_REDEFINER_LIST.SetAcceptButton(C_REDEFINE_KEYS_LIST accept box acce)\n",
    "PC_OPTIONS_LIST.FindChild('PC_OPTIONS_TEXT_SLIDER_WHOLE_CAMERA_UP_DOWN')\n",
    "PC_OPTIONS_TEXT_SLIDER_WHOLE_CAMERA_.FindChild('PC_OPTIONS_CAMERA_UP_DOWN_TEXT_SLIDER')\n",
    "PC_OPTIONS_LIST.FindChild('PC_OPTIONS_TEXT_SLIDER_WHOLE_SUBTITLES')\n",
    "PC_OPTIONS_TEXT_SLIDER_WHOLE_SUBTITL.FindChild('PC_OPTIONS_SUBTITLES_TEXT_SLIDER')\n",
    "PC_OPTIONS_LIST.FindChild('PC_OPTIONS_SLIDER_WHOLE_HUD_TRANSPARENCY')\n",
    "PC_OPTIONS_SLIDER_WHOLE_HUD_TRANSPAR.FindChild('PC_SLIDER_HUD_TRANSPARENCY')\n",
    "PC_OPTIONS_LIST.FindChild('PC_OPTIONS_TEXT_SLIDER_WHOLE_TUTORIALS')\n",
    "PC_OPTIONS_TEXT_SLIDER_WHOLE_TUTORIA.FindChild('PC_OPTIONS_TUTORIALS_TEXT_SLIDER')\n",
    "PC_OPTIONS_LIST.FindChild('PC_OPTIONS_TEXT_SLIDER_WHOLE_GUILD_MASTER')\n",
    "PC_OPTIONS_TEXT_SLIDER_WHOLE_GUILD_M.FindChild('PC_OPTIONS_GUILD_MASTER_TEXT_SLIDER')\n",
    "PC_OPTIONS_LIST.FindChild('PC_OPTIONS_TEXT_SLIDER_WHOLE_HUD_TOOLTIPS')\n",
    "PC_OPTIONS_TEXT_SLIDER_WHOLE_HUD_TOO.FindChild('PC_OPTIONS_HUD_TOOLTIPS_TEXT_SLIDER')\n",
    "PC_OPTIONS_LIST.FindChild('PC_OPTIONS_TEXT_SLIDER_WHOLE_CAMERA_RESETTING')\n",
    "PC_OPTIONS_TEXT_SLIDER_WHOLE_CAMERA_#2.FindChild('PC_OPTIONS_CAMERA_RESETTING_TEXT_SLIDER')\n",
    "PC_OPTIONS_LIST.FindChild('PC_OPTIONS_TEXT_SLIDER_WHOLE_BOW_CAMERA')\n",
    "PC_OPTIONS_TEXT_SLIDER_WHOLE_BOW_CAM.FindChild('PC_OPTIONS_BOW_CAMERA_TEXT_SLIDER')\n",
    "PC_OPTIONS_LIST.FindChild('PC_OPTIONS_SLIDER_WHOLE_CAMERA_SENSITIVITY')\n",
    "PC_OPTIONS_SLIDER_WHOLE_CAMERA_SENSI.FindChild('PC_SLIDER_CAMERA_SENSITIVITY')\n",
    "PC_OPTIONS_LIST.FindChild('PC_OPTIONS_TEXT_SLIDER_WHOLE_TARGETING_STATUS')\n",
    "PC_OPTIONS_TEXT_SLIDER_WHOLE_TARGETI.FindChild('PC_OPTIONS_TARGETING_STATUS_TEXT_SLIDER')\n",
    "PC_OPTIONS_LIST.FindChild('PC_OPTIONS_SLIDER_WHOLE_MUSIC')\n",
    "PC_OPTIONS_SLIDER_WHOLE_MUSIC.FindChild('PC_SLIDER_MUSIC')\n",
    "PC_OPTIONS_LIST.FindChild('PC_OPTIONS_SLIDER_WHOLE_SOUND')\n",
    "PC_OPTIONS_SLIDER_WHOLE_SOUND.FindChild('PC_SLIDER_SOUND')\n",
    "PC_OPTIONS_LIST.FindChild('PC_OPTIONS_SLIDER_WHOLE_DIALOGUE')\n",
    "PC_OPTIONS_SLIDER_WHOLE_DIALOGUE.FindChild('PC_SLIDER_DIALOGUE')\n",
    "PC_OPTIONS_LIST.FindChild('PC_OPTIONS_TEXT_SLIDER_WHOLE_RESOLUTION')\n",
    "PC_OPTIONS_TEXT_SLIDER_WHOLE_RESOLUT.FindChild('PC_OPTIONS_RESOLUTION_TEXT_SLIDER')\n",
    "PC_OPTIONS_LIST.FindChild('PC_OPTIONS_TEXT_SLIDER_WHOLE_REFRESH_RATE')\n",
    "PC_OPTIONS_TEXT_SLIDER_WHOLE_REFRESH.FindChild('PC_OPTIONS_REFRESH_RATE_TEXT_SLIDER')\n",
    "PC_OPTIONS_LIST.FindChild('PC_OPTIONS_TEXT_SLIDER_WHOLE_ANTIALIASING')\n",
    "PC_OPTIONS_TEXT_SLIDER_WHOLE_ANTIALI.FindChild('PC_OPTIONS_ANTIALIASING_TEXT_SLIDER')\n",
    "PC_OPTIONS_LIST.FindChild('PC_OPTIONS_SLIDER_WHOLE_TEXTURE_DETAIL')\n",
    "PC_OPTIONS_SLIDER_WHOLE_TEXTURE_DETA.FindChild('PC_SLIDER_TEXTURE_DETAIL')\n",
    "PC_OPTIONS_LIST.FindChild('PC_OPTIONS_SLIDER_WHOLE_MESH_DETAIL')\n",
    "PC_OPTIONS_SLIDER_WHOLE_MESH_DETAIL.FindChild('PC_SLIDER_MESH_DETAIL')\n",
    "PC_OPTIONS_LIST.FindChild('PC_OPTIONS_SLIDER_WHOLE_SHADOW_DETAIL')\n",
    "PC_OPTIONS_SLIDER_WHOLE_SHADOW_DETAI.FindChild('PC_SLIDER_SHADOW_DETAIL')\n",
    "PC_OPTIONS_LIST.FindChild('PC_OPTIONS_SLIDER_WHOLE_BRIGHTNESS')\n",
    "PC_OPTIONS_SLIDER_WHOLE_BRIGHTNESS.FindChild('PC_SLIDER_BRIGHTNESS')\n",
    "PC_OPTIONS_LIST.FindChild('PC_OPTIONS_TEXT_SLIDER_WHOLE_VERTICAL_SYNC')\n",
    "PC_OPTIONS_TEXT_SLIDER_WHOLE_VERTICA.FindChild('PC_OPTIONS_VERTICAL_SYNC_TEXT_SLIDER')\n",
    "PC_OPTIONS_LIST.FindChild('PC_OPTIONS_TEXT_SLIDER_WHOLE_SCREEN_ASPECT_RATIO')\n",
    "PC_OPTIONS_TEXT_SLIDER_WHOLE_SCREEN_.FindChild('PC_OPTIONS_SCREEN_ASPECT_RATIO_TEXT_SLIDER')\n",
    "PC_OPTIONS_LIST.FindChild('PC_OPTIONS_SLIDER_WHOLE_EFFECTS_DETAIL')\n",
    "PC_OPTIONS_SLIDER_WHOLE_EFFECTS_DETA.FindChild('PC_SLIDER_EFFECTS_DETAIL')\n",
    "PC_GAMEPLAY_PREFS_LIST.FindChild('PC_OPTIONS_ACCEPT_CHANGES')\n",
    "PC_OPTIONS_CAMERA_UP_DOWN_TEXT_SLIDE.SetPAcceptButton(PC_GAMEPLAY_PREFS_LIST accept)\n",
    "PC_OPTIONS_TEXT_SLIDER_WHOLE_CAMERA_.FindChild('PC_OPTIONS_LEFT_ARROW')\n",
    "OPTIONS_TEXT_SLIDER_WHOLE_CAMERA_ le.AddActionOnHovered(new68{272 PC_OPTIONS_TEXT_SLIDER_WHOLE_CAMERA_+24})\n",
    "OPTIONS_TEXT_SLIDER_WHOLE_CAMERA_ le.AddActionOnLeftUnclicked(new69{230 3:20 PC_OPTIONS_CAMERA_UP_DOWN_TEXT_SLIDE+24})\n",
    "PC_GAMEPLAY_PREFS_LIST.AddActionOnSelected(new71{245 OPTIONS_TEXT_SLIDER_WHOLE_CAMERA_ le+24 5:25})\n",
    "PC_GAMEPLAY_PREFS_LIST.AddActionOnInactive(new73{249 OPTIONS_TEXT_SLIDER_WHOLE_CAMERA_ le+24 5:25})\n",
    "PC_OPTIONS_TEXT_SLIDER_WHOLE_CAMERA_.FindChild('PC_OPTIONS_RIGHT_ARROW')\n",
    "PTIONS_TEXT_SLIDER_WHOLE_CAMERA_ rig.AddActionOnHovered(new75{272 PC_OPTIONS_TEXT_SLIDER_WHOLE_CAMERA_+24})\n",
    "PTIONS_TEXT_SLIDER_WHOLE_CAMERA_ rig.AddActionOnLeftUnclicked(new76{230 3:21 PC_OPTIONS_CAMERA_UP_DOWN_TEXT_SLIDE+24})\n",
    "PC_GAMEPLAY_PREFS_LIST.AddActionOnSelected(new78{245 PTIONS_TEXT_SLIDER_WHOLE_CAMERA_ rig+24 5:25})\n",
    "PC_GAMEPLAY_PREFS_LIST.AddActionOnInactive(new80{249 PTIONS_TEXT_SLIDER_WHOLE_CAMERA_ rig+24 5:25})\n",
    "PC_GAMEPLAY_PREFS_LIST.FindChild('PC_OPTIONS_ACCEPT_CHANGES')\n",
    "PC_OPTIONS_SUBTITLES_TEXT_SLIDER.SetPAcceptButton(PC_GAMEPLAY_PREFS_LIST accept)\n",
    "PC_OPTIONS_TEXT_SLIDER_WHOLE_SUBTITL.FindChild('PC_OPTIONS_LEFT_ARROW')\n",
    "OPTIONS_TEXT_SLIDER_WHOLE_SUBTITL le.AddActionOnHovered(new82{272 PC_OPTIONS_TEXT_SLIDER_WHOLE_SUBTITL+24})\n",
    "OPTIONS_TEXT_SLIDER_WHOLE_SUBTITL le.AddActionOnLeftUnclicked(new83{230 3:20 PC_OPTIONS_SUBTITLES_TEXT_SLIDER+24})\n",
    "PC_GAMEPLAY_PREFS_LIST.AddActionOnSelected(new85{245 OPTIONS_TEXT_SLIDER_WHOLE_SUBTITL le+24 5:25})\n",
    "PC_GAMEPLAY_PREFS_LIST.AddActionOnInactive(new87{249 OPTIONS_TEXT_SLIDER_WHOLE_SUBTITL le+24 5:25})\n",
    "PC_OPTIONS_TEXT_SLIDER_WHOLE_SUBTITL.FindChild('PC_OPTIONS_RIGHT_ARROW')\n",
    "PTIONS_TEXT_SLIDER_WHOLE_SUBTITL rig.AddActionOnHovered(new89{272 PC_OPTIONS_TEXT_SLIDER_WHOLE_SUBTITL+24})\n",
    "PTIONS_TEXT_SLIDER_WHOLE_SUBTITL rig.AddActionOnLeftUnclicked(new90{230 3:21 PC_OPTIONS_SUBTITLES_TEXT_SLIDER+24})\n",
    "PC_GAMEPLAY_PREFS_LIST.AddActionOnSelected(new92{245 PTIONS_TEXT_SLIDER_WHOLE_SUBTITL rig+24 5:25})\n",
    "PC_GAMEPLAY_PREFS_LIST.AddActionOnInactive(new94{249 PTIONS_TEXT_SLIDER_WHOLE_SUBTITL rig+24 5:25})\n",
    "PC_GAMEPLAY_PREFS_LIST.FindChild('PC_OPTIONS_ACCEPT_CHANGES')\n",
    "PC_SLIDER_HUD_TRANSPARENCY.SetPAcceptButton(PC_GAMEPLAY_PREFS_LIST accept)\n",
    "PC_OPTIONS_SLIDER_WHOLE_HUD_TRANSPAR.FindChild('PC_OPTIONS_LEFT_ARROW')\n",
    "OPTIONS_SLIDER_WHOLE_HUD_TRANSPAR le.AddActionOnHovered(new96{272 PC_OPTIONS_SLIDER_WHOLE_HUD_TRANSPAR+24})\n",
    "OPTIONS_SLIDER_WHOLE_HUD_TRANSPAR le.AddActionOnLeftUnclicked(new97{230 3:20 PC_SLIDER_HUD_TRANSPARENCY+24})\n",
    "PC_GAMEPLAY_PREFS_LIST.AddActionOnSelected(new99{245 OPTIONS_SLIDER_WHOLE_HUD_TRANSPAR le+24 5:25})\n",
    "PC_GAMEPLAY_PREFS_LIST.AddActionOnInactive(new101{249 OPTIONS_SLIDER_WHOLE_HUD_TRANSPAR le+24 5:25})\n",
    "PC_OPTIONS_SLIDER_WHOLE_HUD_TRANSPAR.FindChild('PC_OPTIONS_RIGHT_ARROW')\n",
    "PTIONS_SLIDER_WHOLE_HUD_TRANSPAR rig.AddActionOnHovered(new103{272 PC_OPTIONS_SLIDER_WHOLE_HUD_TRANSPAR+24})\n",
    "PTIONS_SLIDER_WHOLE_HUD_TRANSPAR rig.AddActionOnLeftUnclicked(new104{230 3:21 PC_SLIDER_HUD_TRANSPARENCY+24})\n",
    "PC_GAMEPLAY_PREFS_LIST.AddActionOnSelected(new106{245 PTIONS_SLIDER_WHOLE_HUD_TRANSPAR rig+24 5:25})\n",
    "PC_GAMEPLAY_PREFS_LIST.AddActionOnInactive(new108{249 PTIONS_SLIDER_WHOLE_HUD_TRANSPAR rig+24 5:25})\n",
    "PC_GAMEPLAY_PREFS_LIST.FindChild('PC_OPTIONS_ACCEPT_CHANGES')\n",
    "PC_OPTIONS_TUTORIALS_TEXT_SLIDER.SetPAcceptButton(PC_GAMEPLAY_PREFS_LIST accept)\n",
    "PC_OPTIONS_TEXT_SLIDER_WHOLE_TUTORIA.FindChild('PC_OPTIONS_LEFT_ARROW')\n",
    "OPTIONS_TEXT_SLIDER_WHOLE_TUTORIA le.AddActionOnHovered(new110{272 PC_OPTIONS_TEXT_SLIDER_WHOLE_TUTORIA+24})\n",
    "OPTIONS_TEXT_SLIDER_WHOLE_TUTORIA le.AddActionOnLeftUnclicked(new111{230 3:20 PC_OPTIONS_TUTORIALS_TEXT_SLIDER+24})\n",
    "PC_GAMEPLAY_PREFS_LIST.AddActionOnSelected(new113{245 OPTIONS_TEXT_SLIDER_WHOLE_TUTORIA le+24 5:25})\n",
    "PC_GAMEPLAY_PREFS_LIST.AddActionOnInactive(new115{249 OPTIONS_TEXT_SLIDER_WHOLE_TUTORIA le+24 5:25})\n",
    "PC_OPTIONS_TEXT_SLIDER_WHOLE_TUTORIA.FindChild('PC_OPTIONS_RIGHT_ARROW')\n",
    "PTIONS_TEXT_SLIDER_WHOLE_TUTORIA rig.AddActionOnHovered(new117{272 PC_OPTIONS_TEXT_SLIDER_WHOLE_TUTORIA+24})\n",
    "PTIONS_TEXT_SLIDER_WHOLE_TUTORIA rig.AddActionOnLeftUnclicked(new118{230 3:21 PC_OPTIONS_TUTORIALS_TEXT_SLIDER+24})\n",
    "PC_GAMEPLAY_PREFS_LIST.AddActionOnSelected(new120{245 PTIONS_TEXT_SLIDER_WHOLE_TUTORIA rig+24 5:25})\n",
    "PC_GAMEPLAY_PREFS_LIST.AddActionOnInactive(new122{249 PTIONS_TEXT_SLIDER_WHOLE_TUTORIA rig+24 5:25})\n",
    "PC_GAMEPLAY_PREFS_LIST.FindChild('PC_OPTIONS_ACCEPT_CHANGES')\n",
    "PC_OPTIONS_GUILD_MASTER_TEXT_SLIDER.SetPAcceptButton(PC_GAMEPLAY_PREFS_LIST accept)\n",
    "PC_OPTIONS_TEXT_SLIDER_WHOLE_GUILD_M.FindChild('PC_OPTIONS_LEFT_ARROW')\n",
    "OPTIONS_TEXT_SLIDER_WHOLE_GUILD_M le.AddActionOnHovered(new124{272 PC_OPTIONS_TEXT_SLIDER_WHOLE_GUILD_M+24})\n",
    "OPTIONS_TEXT_SLIDER_WHOLE_GUILD_M le.AddActionOnLeftUnclicked(new125{230 3:20 PC_OPTIONS_GUILD_MASTER_TEXT_SLIDER+24})\n",
    "PC_GAMEPLAY_PREFS_LIST.AddActionOnSelected(new127{245 OPTIONS_TEXT_SLIDER_WHOLE_GUILD_M le+24 5:25})\n",
    "PC_GAMEPLAY_PREFS_LIST.AddActionOnInactive(new129{249 OPTIONS_TEXT_SLIDER_WHOLE_GUILD_M le+24 5:25})\n",
    "PC_OPTIONS_TEXT_SLIDER_WHOLE_GUILD_M.FindChild('PC_OPTIONS_RIGHT_ARROW')\n",
    "PTIONS_TEXT_SLIDER_WHOLE_GUILD_M rig.AddActionOnHovered(new131{272 PC_OPTIONS_TEXT_SLIDER_WHOLE_GUILD_M+24})\n",
    "PTIONS_TEXT_SLIDER_WHOLE_GUILD_M rig.AddActionOnLeftUnclicked(new132{230 3:21 PC_OPTIONS_GUILD_MASTER_TEXT_SLIDER+24})\n",
    "PC_GAMEPLAY_PREFS_LIST.AddActionOnSelected(new134{245 PTIONS_TEXT_SLIDER_WHOLE_GUILD_M rig+24 5:25})\n",
    "PC_GAMEPLAY_PREFS_LIST.AddActionOnInactive(new136{249 PTIONS_TEXT_SLIDER_WHOLE_GUILD_M rig+24 5:25})\n",
    "PC_GAMEPLAY_PREFS_LIST.FindChild('PC_OPTIONS_ACCEPT_CHANGES')\n",
    "PC_OPTIONS_HUD_TOOLTIPS_TEXT_SLIDER.SetPAcceptButton(PC_GAMEPLAY_PREFS_LIST accept)\n",
    "PC_OPTIONS_TEXT_SLIDER_WHOLE_HUD_TOO.FindChild('PC_OPTIONS_LEFT_ARROW')\n",
    "OPTIONS_TEXT_SLIDER_WHOLE_HUD_TOO le.AddActionOnHovered(new138{272 PC_OPTIONS_TEXT_SLIDER_WHOLE_HUD_TOO+24})\n",
    "OPTIONS_TEXT_SLIDER_WHOLE_HUD_TOO le.AddActionOnLeftUnclicked(new139{230 3:20 PC_OPTIONS_HUD_TOOLTIPS_TEXT_SLIDER+24})\n",
    "PC_GAMEPLAY_PREFS_LIST.AddActionOnSelected(new141{245 OPTIONS_TEXT_SLIDER_WHOLE_HUD_TOO le+24 5:25})\n",
    "PC_GAMEPLAY_PREFS_LIST.AddActionOnInactive(new143{249 OPTIONS_TEXT_SLIDER_WHOLE_HUD_TOO le+24 5:25})\n",
    "PC_OPTIONS_TEXT_SLIDER_WHOLE_HUD_TOO.FindChild('PC_OPTIONS_RIGHT_ARROW')\n",
    "PTIONS_TEXT_SLIDER_WHOLE_HUD_TOO rig.AddActionOnHovered(new145{272 PC_OPTIONS_TEXT_SLIDER_WHOLE_HUD_TOO+24})\n",
    "PTIONS_TEXT_SLIDER_WHOLE_HUD_TOO rig.AddActionOnLeftUnclicked(new146{230 3:21 PC_OPTIONS_HUD_TOOLTIPS_TEXT_SLIDER+24})\n",
    "PC_GAMEPLAY_PREFS_LIST.AddActionOnSelected(new148{245 PTIONS_TEXT_SLIDER_WHOLE_HUD_TOO rig+24 5:25})\n",
    "PC_GAMEPLAY_PREFS_LIST.AddActionOnInactive(new150{249 PTIONS_TEXT_SLIDER_WHOLE_HUD_TOO rig+24 5:25})\n",
    "PC_GAMEPLAY_PREFS_LIST.FindChild('PC_OPTIONS_ACCEPT_CHANGES')\n",
    "PC_OPTIONS_CAMERA_RESETTING_TEXT_SLI.SetPAcceptButton(PC_GAMEPLAY_PREFS_LIST accept)\n",
    "PC_OPTIONS_TEXT_SLIDER_WHOLE_CAMERA_#2.FindChild('PC_OPTIONS_LEFT_ARROW')\n",
    "TIONS_TEXT_SLIDER_WHOLE_CAMERA_#2 le.AddActionOnHovered(new152{272 PC_OPTIONS_TEXT_SLIDER_WHOLE_CAMERA_#2+24})\n",
    "TIONS_TEXT_SLIDER_WHOLE_CAMERA_#2 le.AddActionOnLeftUnclicked(new153{230 3:20 PC_OPTIONS_CAMERA_RESETTING_TEXT_SLI+24})\n",
    "PC_GAMEPLAY_PREFS_LIST.AddActionOnSelected(new155{245 TIONS_TEXT_SLIDER_WHOLE_CAMERA_#2 le+24 5:25})\n",
    "PC_GAMEPLAY_PREFS_LIST.AddActionOnInactive(new157{249 TIONS_TEXT_SLIDER_WHOLE_CAMERA_#2 le+24 5:25})\n",
    "PC_OPTIONS_TEXT_SLIDER_WHOLE_CAMERA_#2.FindChild('PC_OPTIONS_RIGHT_ARROW')\n",
    "IONS_TEXT_SLIDER_WHOLE_CAMERA_#2 rig.AddActionOnHovered(new159{272 PC_OPTIONS_TEXT_SLIDER_WHOLE_CAMERA_#2+24})\n",
    "IONS_TEXT_SLIDER_WHOLE_CAMERA_#2 rig.AddActionOnLeftUnclicked(new160{230 3:21 PC_OPTIONS_CAMERA_RESETTING_TEXT_SLI+24})\n",
    "PC_GAMEPLAY_PREFS_LIST.AddActionOnSelected(new162{245 IONS_TEXT_SLIDER_WHOLE_CAMERA_#2 rig+24 5:25})\n",
    "PC_GAMEPLAY_PREFS_LIST.AddActionOnInactive(new164{249 IONS_TEXT_SLIDER_WHOLE_CAMERA_#2 rig+24 5:25})\n",
    "PC_GAMEPLAY_PREFS_LIST.FindChild('PC_OPTIONS_ACCEPT_CHANGES')\n",
    "PC_OPTIONS_BOW_CAMERA_TEXT_SLIDER.SetPAcceptButton(PC_GAMEPLAY_PREFS_LIST accept)\n",
    "PC_OPTIONS_TEXT_SLIDER_WHOLE_BOW_CAM.FindChild('PC_OPTIONS_LEFT_ARROW')\n",
    "OPTIONS_TEXT_SLIDER_WHOLE_BOW_CAM le.AddActionOnHovered(new166{272 PC_OPTIONS_TEXT_SLIDER_WHOLE_BOW_CAM+24})\n",
    "OPTIONS_TEXT_SLIDER_WHOLE_BOW_CAM le.AddActionOnLeftUnclicked(new167{230 3:20 PC_OPTIONS_BOW_CAMERA_TEXT_SLIDER+24})\n",
    "PC_GAMEPLAY_PREFS_LIST.AddActionOnSelected(new169{245 OPTIONS_TEXT_SLIDER_WHOLE_BOW_CAM le+24 5:25})\n",
    "PC_GAMEPLAY_PREFS_LIST.AddActionOnInactive(new171{249 OPTIONS_TEXT_SLIDER_WHOLE_BOW_CAM le+24 5:25})\n",
    "PC_OPTIONS_TEXT_SLIDER_WHOLE_BOW_CAM.FindChild('PC_OPTIONS_RIGHT_ARROW')\n",
    "PTIONS_TEXT_SLIDER_WHOLE_BOW_CAM rig.AddActionOnHovered(new173{272 PC_OPTIONS_TEXT_SLIDER_WHOLE_BOW_CAM+24})\n",
    "PTIONS_TEXT_SLIDER_WHOLE_BOW_CAM rig.AddActionOnLeftUnclicked(new174{230 3:21 PC_OPTIONS_BOW_CAMERA_TEXT_SLIDER+24})\n",
    "PC_GAMEPLAY_PREFS_LIST.AddActionOnSelected(new176{245 PTIONS_TEXT_SLIDER_WHOLE_BOW_CAM rig+24 5:25})\n",
    "PC_GAMEPLAY_PREFS_LIST.AddActionOnInactive(new178{249 PTIONS_TEXT_SLIDER_WHOLE_BOW_CAM rig+24 5:25})\n",
    "PC_GAMEPLAY_PREFS_LIST.FindChild('PC_OPTIONS_ACCEPT_CHANGES')\n",
    "PC_SLIDER_CAMERA_SENSITIVITY.SetPAcceptButton(PC_GAMEPLAY_PREFS_LIST accept)\n",
    "PC_OPTIONS_SLIDER_WHOLE_CAMERA_SENSI.FindChild('PC_OPTIONS_LEFT_ARROW')\n",
    "OPTIONS_SLIDER_WHOLE_CAMERA_SENSI le.AddActionOnHovered(new180{272 PC_OPTIONS_SLIDER_WHOLE_CAMERA_SENSI+24})\n",
    "OPTIONS_SLIDER_WHOLE_CAMERA_SENSI le.AddActionOnLeftUnclicked(new181{230 3:20 PC_SLIDER_CAMERA_SENSITIVITY+24})\n",
    "PC_GAMEPLAY_PREFS_LIST.AddActionOnSelected(new183{245 OPTIONS_SLIDER_WHOLE_CAMERA_SENSI le+24 5:25})\n",
    "PC_GAMEPLAY_PREFS_LIST.AddActionOnInactive(new185{249 OPTIONS_SLIDER_WHOLE_CAMERA_SENSI le+24 5:25})\n",
    "PC_OPTIONS_SLIDER_WHOLE_CAMERA_SENSI.FindChild('PC_OPTIONS_RIGHT_ARROW')\n",
    "PTIONS_SLIDER_WHOLE_CAMERA_SENSI rig.AddActionOnHovered(new187{272 PC_OPTIONS_SLIDER_WHOLE_CAMERA_SENSI+24})\n",
    "PTIONS_SLIDER_WHOLE_CAMERA_SENSI rig.AddActionOnLeftUnclicked(new188{230 3:21 PC_SLIDER_CAMERA_SENSITIVITY+24})\n",
    "PC_GAMEPLAY_PREFS_LIST.AddActionOnSelected(new190{245 PTIONS_SLIDER_WHOLE_CAMERA_SENSI rig+24 5:25})\n",
    "PC_GAMEPLAY_PREFS_LIST.AddActionOnInactive(new192{249 PTIONS_SLIDER_WHOLE_CAMERA_SENSI rig+24 5:25})\n",
    "PC_GAMEPLAY_PREFS_LIST.FindChild('PC_OPTIONS_ACCEPT_CHANGES')\n",
    "PC_OPTIONS_TARGETING_STATUS_TEXT_SLI.SetPAcceptButton(PC_GAMEPLAY_PREFS_LIST accept)\n",
    "PC_OPTIONS_TEXT_SLIDER_WHOLE_TARGETI.FindChild('PC_OPTIONS_LEFT_ARROW')\n",
    "OPTIONS_TEXT_SLIDER_WHOLE_TARGETI le.AddActionOnHovered(new194{272 PC_OPTIONS_TEXT_SLIDER_WHOLE_TARGETI+24})\n",
    "OPTIONS_TEXT_SLIDER_WHOLE_TARGETI le.AddActionOnLeftUnclicked(new195{230 3:20 PC_OPTIONS_TARGETING_STATUS_TEXT_SLI+24})\n",
    "PC_GAMEPLAY_PREFS_LIST.AddActionOnSelected(new197{245 OPTIONS_TEXT_SLIDER_WHOLE_TARGETI le+24 5:25})\n",
    "PC_GAMEPLAY_PREFS_LIST.AddActionOnInactive(new199{249 OPTIONS_TEXT_SLIDER_WHOLE_TARGETI le+24 5:25})\n",
    "PC_OPTIONS_TEXT_SLIDER_WHOLE_TARGETI.FindChild('PC_OPTIONS_RIGHT_ARROW')\n",
    "PTIONS_TEXT_SLIDER_WHOLE_TARGETI rig.AddActionOnHovered(new201{272 PC_OPTIONS_TEXT_SLIDER_WHOLE_TARGETI+24})\n",
    "PTIONS_TEXT_SLIDER_WHOLE_TARGETI rig.AddActionOnLeftUnclicked(new202{230 3:21 PC_OPTIONS_TARGETING_STATUS_TEXT_SLI+24})\n",
    "PC_GAMEPLAY_PREFS_LIST.AddActionOnSelected(new204{245 PTIONS_TEXT_SLIDER_WHOLE_TARGETI rig+24 5:25})\n",
    "PC_GAMEPLAY_PREFS_LIST.AddActionOnInactive(new206{249 PTIONS_TEXT_SLIDER_WHOLE_TARGETI rig+24 5:25})\n",
    "PC_AUDIO_PREFS_LIST.FindChild('PC_OPTIONS_ACCEPT_CHANGES')\n",
    "PC_SLIDER_MUSIC.SetPAcceptButton(PC_AUDIO_PREFS_LIST accept)\n",
    "PC_OPTIONS_SLIDER_WHOLE_MUSIC.FindChild('PC_OPTIONS_LEFT_ARROW')\n",
    "PC_OPTIONS_SLIDER_WHOLE_MUSIC left.AddActionOnHovered(new208{272 PC_OPTIONS_SLIDER_WHOLE_MUSIC+24})\n",
    "PC_OPTIONS_SLIDER_WHOLE_MUSIC left.AddActionOnLeftUnclicked(new209{230 3:20 PC_SLIDER_MUSIC+24})\n",
    "PC_AUDIO_PREFS_LIST.AddActionOnSelected(new211{245 PC_OPTIONS_SLIDER_WHOLE_MUSIC left+24 5:25})\n",
    "PC_AUDIO_PREFS_LIST.AddActionOnInactive(new213{249 PC_OPTIONS_SLIDER_WHOLE_MUSIC left+24 5:25})\n",
    "PC_OPTIONS_SLIDER_WHOLE_MUSIC.FindChild('PC_OPTIONS_RIGHT_ARROW')\n",
    "PC_OPTIONS_SLIDER_WHOLE_MUSIC right.AddActionOnHovered(new215{272 PC_OPTIONS_SLIDER_WHOLE_MUSIC+24})\n",
    "PC_OPTIONS_SLIDER_WHOLE_MUSIC right.AddActionOnLeftUnclicked(new216{230 3:21 PC_SLIDER_MUSIC+24})\n",
    "PC_AUDIO_PREFS_LIST.AddActionOnSelected(new218{245 PC_OPTIONS_SLIDER_WHOLE_MUSIC right+24 5:25})\n",
    "PC_AUDIO_PREFS_LIST.AddActionOnInactive(new220{249 PC_OPTIONS_SLIDER_WHOLE_MUSIC right+24 5:25})\n",
    "PC_AUDIO_PREFS_LIST.FindChild('PC_OPTIONS_ACCEPT_CHANGES')\n",
    "PC_SLIDER_SOUND.SetPAcceptButton(PC_AUDIO_PREFS_LIST accept)\n",
    "PC_OPTIONS_SLIDER_WHOLE_SOUND.FindChild('PC_OPTIONS_LEFT_ARROW')\n",
    "PC_OPTIONS_SLIDER_WHOLE_SOUND left.AddActionOnHovered(new222{272 PC_OPTIONS_SLIDER_WHOLE_SOUND+24})\n",
    "PC_OPTIONS_SLIDER_WHOLE_SOUND left.AddActionOnLeftUnclicked(new223{230 3:20 PC_SLIDER_SOUND+24})\n",
    "PC_AUDIO_PREFS_LIST.AddActionOnSelected(new225{245 PC_OPTIONS_SLIDER_WHOLE_SOUND left+24 5:25})\n",
    "PC_AUDIO_PREFS_LIST.AddActionOnInactive(new227{249 PC_OPTIONS_SLIDER_WHOLE_SOUND left+24 5:25})\n",
    "PC_OPTIONS_SLIDER_WHOLE_SOUND.FindChild('PC_OPTIONS_RIGHT_ARROW')\n",
    "PC_OPTIONS_SLIDER_WHOLE_SOUND right.AddActionOnHovered(new229{272 PC_OPTIONS_SLIDER_WHOLE_SOUND+24})\n",
    "PC_OPTIONS_SLIDER_WHOLE_SOUND right.AddActionOnLeftUnclicked(new230{230 3:21 PC_SLIDER_SOUND+24})\n",
    "PC_AUDIO_PREFS_LIST.AddActionOnSelected(new232{245 PC_OPTIONS_SLIDER_WHOLE_SOUND right+24 5:25})\n",
    "PC_AUDIO_PREFS_LIST.AddActionOnInactive(new234{249 PC_OPTIONS_SLIDER_WHOLE_SOUND right+24 5:25})\n",
    "PC_AUDIO_PREFS_LIST.FindChild('PC_OPTIONS_ACCEPT_CHANGES')\n",
    "PC_SLIDER_DIALOGUE.SetPAcceptButton(PC_AUDIO_PREFS_LIST accept)\n",
    "PC_OPTIONS_SLIDER_WHOLE_DIALOGUE.FindChild('PC_OPTIONS_LEFT_ARROW')\n",
    "PC_OPTIONS_SLIDER_WHOLE_DIALOGUE lef.AddActionOnHovered(new236{272 PC_OPTIONS_SLIDER_WHOLE_DIALOGUE+24})\n",
    "PC_OPTIONS_SLIDER_WHOLE_DIALOGUE lef.AddActionOnLeftUnclicked(new237{230 3:20 PC_SLIDER_DIALOGUE+24})\n",
    "PC_AUDIO_PREFS_LIST.AddActionOnSelected(new239{245 PC_OPTIONS_SLIDER_WHOLE_DIALOGUE lef+24 5:25})\n",
    "PC_AUDIO_PREFS_LIST.AddActionOnInactive(new241{249 PC_OPTIONS_SLIDER_WHOLE_DIALOGUE lef+24 5:25})\n",
    "PC_OPTIONS_SLIDER_WHOLE_DIALOGUE.FindChild('PC_OPTIONS_RIGHT_ARROW')\n",
    "PC_OPTIONS_SLIDER_WHOLE_DIALOGUE rig.AddActionOnHovered(new243{272 PC_OPTIONS_SLIDER_WHOLE_DIALOGUE+24})\n",
    "PC_OPTIONS_SLIDER_WHOLE_DIALOGUE rig.AddActionOnLeftUnclicked(new244{230 3:21 PC_SLIDER_DIALOGUE+24})\n",
    "PC_AUDIO_PREFS_LIST.AddActionOnSelected(new246{245 PC_OPTIONS_SLIDER_WHOLE_DIALOGUE rig+24 5:25})\n",
    "PC_AUDIO_PREFS_LIST.AddActionOnInactive(new248{249 PC_OPTIONS_SLIDER_WHOLE_DIALOGUE rig+24 5:25})\n",
    "PC_VIDEO_PREFS_LIST.FindChild('PC_OPTIONS_ACCEPT_CHANGES')\n",
    "PC_OPTIONS_RESOLUTION_TEXT_SLIDER.SetPAcceptButton(PC_VIDEO_PREFS_LIST accept)\n",
    "PC_OPTIONS_TEXT_SLIDER_WHOLE_RESOLUT.FindChild('PC_OPTIONS_LEFT_ARROW')\n",
    "OPTIONS_TEXT_SLIDER_WHOLE_RESOLUT le.AddActionOnHovered(new250{272 PC_OPTIONS_TEXT_SLIDER_WHOLE_RESOLUT+24})\n",
    "OPTIONS_TEXT_SLIDER_WHOLE_RESOLUT le.AddActionOnLeftUnclicked(new251{230 3:20 PC_OPTIONS_RESOLUTION_TEXT_SLIDER+24})\n",
    "PC_VIDEO_PREFS_LIST.AddActionOnSelected(new253{245 OPTIONS_TEXT_SLIDER_WHOLE_RESOLUT le+24 5:25})\n",
    "PC_VIDEO_PREFS_LIST.AddActionOnInactive(new255{249 OPTIONS_TEXT_SLIDER_WHOLE_RESOLUT le+24 5:25})\n",
    "PC_OPTIONS_TEXT_SLIDER_WHOLE_RESOLUT.FindChild('PC_OPTIONS_RIGHT_ARROW')\n",
    "PTIONS_TEXT_SLIDER_WHOLE_RESOLUT rig.AddActionOnHovered(new257{272 PC_OPTIONS_TEXT_SLIDER_WHOLE_RESOLUT+24})\n",
    "PTIONS_TEXT_SLIDER_WHOLE_RESOLUT rig.AddActionOnLeftUnclicked(new258{230 3:21 PC_OPTIONS_RESOLUTION_TEXT_SLIDER+24})\n",
    "PC_VIDEO_PREFS_LIST.AddActionOnSelected(new260{245 PTIONS_TEXT_SLIDER_WHOLE_RESOLUT rig+24 5:25})\n",
    "PC_VIDEO_PREFS_LIST.AddActionOnInactive(new262{249 PTIONS_TEXT_SLIDER_WHOLE_RESOLUT rig+24 5:25})\n",
    "PC_VIDEO_PREFS_LIST.FindChild('PC_OPTIONS_ACCEPT_CHANGES')\n",
    "PC_OPTIONS_REFRESH_RATE_TEXT_SLIDER.SetPAcceptButton(PC_VIDEO_PREFS_LIST accept)\n",
    "PC_OPTIONS_TEXT_SLIDER_WHOLE_REFRESH.FindChild('PC_OPTIONS_LEFT_ARROW')\n",
    "OPTIONS_TEXT_SLIDER_WHOLE_REFRESH le.AddActionOnHovered(new264{272 PC_OPTIONS_TEXT_SLIDER_WHOLE_REFRESH+24})\n",
    "OPTIONS_TEXT_SLIDER_WHOLE_REFRESH le.AddActionOnLeftUnclicked(new265{230 3:20 PC_OPTIONS_REFRESH_RATE_TEXT_SLIDER+24})\n",
    "PC_VIDEO_PREFS_LIST.AddActionOnSelected(new267{245 OPTIONS_TEXT_SLIDER_WHOLE_REFRESH le+24 5:25})\n",
    "PC_VIDEO_PREFS_LIST.AddActionOnInactive(new269{249 OPTIONS_TEXT_SLIDER_WHOLE_REFRESH le+24 5:25})\n",
    "PC_OPTIONS_TEXT_SLIDER_WHOLE_REFRESH.FindChild('PC_OPTIONS_RIGHT_ARROW')\n",
    "PTIONS_TEXT_SLIDER_WHOLE_REFRESH rig.AddActionOnHovered(new271{272 PC_OPTIONS_TEXT_SLIDER_WHOLE_REFRESH+24})\n",
    "PTIONS_TEXT_SLIDER_WHOLE_REFRESH rig.AddActionOnLeftUnclicked(new272{230 3:21 PC_OPTIONS_REFRESH_RATE_TEXT_SLIDER+24})\n",
    "PC_VIDEO_PREFS_LIST.AddActionOnSelected(new274{245 PTIONS_TEXT_SLIDER_WHOLE_REFRESH rig+24 5:25})\n",
    "PC_VIDEO_PREFS_LIST.AddActionOnInactive(new276{249 PTIONS_TEXT_SLIDER_WHOLE_REFRESH rig+24 5:25})\n",
    "PC_VIDEO_PREFS_LIST.FindChild('PC_OPTIONS_ACCEPT_CHANGES')\n",
    "PC_OPTIONS_ANTIALIASING_TEXT_SLIDER.SetPAcceptButton(PC_VIDEO_PREFS_LIST accept)\n",
    "PC_OPTIONS_TEXT_SLIDER_WHOLE_ANTIALI.FindChild('PC_OPTIONS_LEFT_ARROW')\n",
    "OPTIONS_TEXT_SLIDER_WHOLE_ANTIALI le.AddActionOnHovered(new278{272 PC_OPTIONS_TEXT_SLIDER_WHOLE_ANTIALI+24})\n",
    "OPTIONS_TEXT_SLIDER_WHOLE_ANTIALI le.AddActionOnLeftUnclicked(new279{230 3:20 PC_OPTIONS_ANTIALIASING_TEXT_SLIDER+24})\n",
    "PC_VIDEO_PREFS_LIST.AddActionOnSelected(new281{245 OPTIONS_TEXT_SLIDER_WHOLE_ANTIALI le+24 5:25})\n",
    "PC_VIDEO_PREFS_LIST.AddActionOnInactive(new283{249 OPTIONS_TEXT_SLIDER_WHOLE_ANTIALI le+24 5:25})\n",
    "PC_OPTIONS_TEXT_SLIDER_WHOLE_ANTIALI.FindChild('PC_OPTIONS_RIGHT_ARROW')\n",
    "PTIONS_TEXT_SLIDER_WHOLE_ANTIALI rig.AddActionOnHovered(new285{272 PC_OPTIONS_TEXT_SLIDER_WHOLE_ANTIALI+24})\n",
    "PTIONS_TEXT_SLIDER_WHOLE_ANTIALI rig.AddActionOnLeftUnclicked(new286{230 3:21 PC_OPTIONS_ANTIALIASING_TEXT_SLIDER+24})\n",
    "PC_VIDEO_PREFS_LIST.AddActionOnSelected(new288{245 PTIONS_TEXT_SLIDER_WHOLE_ANTIALI rig+24 5:25})\n",
    "PC_VIDEO_PREFS_LIST.AddActionOnInactive(new290{249 PTIONS_TEXT_SLIDER_WHOLE_ANTIALI rig+24 5:25})\n",
    "PC_VIDEO_PREFS_LIST.FindChild('PC_OPTIONS_ACCEPT_CHANGES')\n",
    "PC_SLIDER_TEXTURE_DETAIL.SetPAcceptButton(PC_VIDEO_PREFS_LIST accept)\n",
    "PC_OPTIONS_SLIDER_WHOLE_TEXTURE_DETA.FindChild('PC_OPTIONS_LEFT_ARROW')\n",
    "OPTIONS_SLIDER_WHOLE_TEXTURE_DETA le.AddActionOnHovered(new292{272 PC_OPTIONS_SLIDER_WHOLE_TEXTURE_DETA+24})\n",
    "OPTIONS_SLIDER_WHOLE_TEXTURE_DETA le.AddActionOnLeftUnclicked(new293{230 3:20 PC_SLIDER_TEXTURE_DETAIL+24})\n",
    "PC_VIDEO_PREFS_LIST.AddActionOnSelected(new295{245 OPTIONS_SLIDER_WHOLE_TEXTURE_DETA le+24 5:25})\n",
    "PC_VIDEO_PREFS_LIST.AddActionOnInactive(new297{249 OPTIONS_SLIDER_WHOLE_TEXTURE_DETA le+24 5:25})\n",
    "PC_OPTIONS_SLIDER_WHOLE_TEXTURE_DETA.FindChild('PC_OPTIONS_RIGHT_ARROW')\n",
    "PTIONS_SLIDER_WHOLE_TEXTURE_DETA rig.AddActionOnHovered(new299{272 PC_OPTIONS_SLIDER_WHOLE_TEXTURE_DETA+24})\n",
    "PTIONS_SLIDER_WHOLE_TEXTURE_DETA rig.AddActionOnLeftUnclicked(new300{230 3:21 PC_SLIDER_TEXTURE_DETAIL+24})\n",
    "PC_VIDEO_PREFS_LIST.AddActionOnSelected(new302{245 PTIONS_SLIDER_WHOLE_TEXTURE_DETA rig+24 5:25})\n",
    "PC_VIDEO_PREFS_LIST.AddActionOnInactive(new304{249 PTIONS_SLIDER_WHOLE_TEXTURE_DETA rig+24 5:25})\n",
    "PC_VIDEO_PREFS_LIST.FindChild('PC_OPTIONS_ACCEPT_CHANGES')\n",
    "PC_SLIDER_MESH_DETAIL.SetPAcceptButton(PC_VIDEO_PREFS_LIST accept)\n",
    "PC_OPTIONS_SLIDER_WHOLE_MESH_DETAIL.FindChild('PC_OPTIONS_LEFT_ARROW')\n",
    "_OPTIONS_SLIDER_WHOLE_MESH_DETAIL le.AddActionOnHovered(new306{272 PC_OPTIONS_SLIDER_WHOLE_MESH_DETAIL+24})\n",
    "_OPTIONS_SLIDER_WHOLE_MESH_DETAIL le.AddActionOnLeftUnclicked(new307{230 3:20 PC_SLIDER_MESH_DETAIL+24})\n",
    "PC_VIDEO_PREFS_LIST.AddActionOnSelected(new309{245 _OPTIONS_SLIDER_WHOLE_MESH_DETAIL le+24 5:25})\n",
    "PC_VIDEO_PREFS_LIST.AddActionOnInactive(new311{249 _OPTIONS_SLIDER_WHOLE_MESH_DETAIL le+24 5:25})\n",
    "PC_OPTIONS_SLIDER_WHOLE_MESH_DETAIL.FindChild('PC_OPTIONS_RIGHT_ARROW')\n",
    "OPTIONS_SLIDER_WHOLE_MESH_DETAIL rig.AddActionOnHovered(new313{272 PC_OPTIONS_SLIDER_WHOLE_MESH_DETAIL+24})\n",
    "OPTIONS_SLIDER_WHOLE_MESH_DETAIL rig.AddActionOnLeftUnclicked(new314{230 3:21 PC_SLIDER_MESH_DETAIL+24})\n",
    "PC_VIDEO_PREFS_LIST.AddActionOnSelected(new316{245 OPTIONS_SLIDER_WHOLE_MESH_DETAIL rig+24 5:25})\n",
    "PC_VIDEO_PREFS_LIST.AddActionOnInactive(new318{249 OPTIONS_SLIDER_WHOLE_MESH_DETAIL rig+24 5:25})\n",
    "PC_VIDEO_PREFS_LIST.FindChild('PC_OPTIONS_ACCEPT_CHANGES')\n",
    "PC_SLIDER_SHADOW_DETAIL.SetPAcceptButton(PC_VIDEO_PREFS_LIST accept)\n",
    "PC_OPTIONS_SLIDER_WHOLE_SHADOW_DETAI.FindChild('PC_OPTIONS_LEFT_ARROW')\n",
    "OPTIONS_SLIDER_WHOLE_SHADOW_DETAI le.AddActionOnHovered(new320{272 PC_OPTIONS_SLIDER_WHOLE_SHADOW_DETAI+24})\n",
    "OPTIONS_SLIDER_WHOLE_SHADOW_DETAI le.AddActionOnLeftUnclicked(new321{230 3:20 PC_SLIDER_SHADOW_DETAIL+24})\n",
    "PC_VIDEO_PREFS_LIST.AddActionOnSelected(new323{245 OPTIONS_SLIDER_WHOLE_SHADOW_DETAI le+24 5:25})\n",
    "PC_VIDEO_PREFS_LIST.AddActionOnInactive(new325{249 OPTIONS_SLIDER_WHOLE_SHADOW_DETAI le+24 5:25})\n",
    "PC_OPTIONS_SLIDER_WHOLE_SHADOW_DETAI.FindChild('PC_OPTIONS_RIGHT_ARROW')\n",
    "PTIONS_SLIDER_WHOLE_SHADOW_DETAI rig.AddActionOnHovered(new327{272 PC_OPTIONS_SLIDER_WHOLE_SHADOW_DETAI+24})\n",
    "PTIONS_SLIDER_WHOLE_SHADOW_DETAI rig.AddActionOnLeftUnclicked(new328{230 3:21 PC_SLIDER_SHADOW_DETAIL+24})\n",
    "PC_VIDEO_PREFS_LIST.AddActionOnSelected(new330{245 PTIONS_SLIDER_WHOLE_SHADOW_DETAI rig+24 5:25})\n",
    "PC_VIDEO_PREFS_LIST.AddActionOnInactive(new332{249 PTIONS_SLIDER_WHOLE_SHADOW_DETAI rig+24 5:25})\n",
    "PC_VIDEO_PREFS_LIST.FindChild('PC_OPTIONS_ACCEPT_CHANGES')\n",
    "PC_SLIDER_BRIGHTNESS.SetPAcceptButton(PC_VIDEO_PREFS_LIST accept)\n",
    "PC_OPTIONS_SLIDER_WHOLE_BRIGHTNESS.FindChild('PC_OPTIONS_LEFT_ARROW')\n",
    "C_OPTIONS_SLIDER_WHOLE_BRIGHTNESS le.AddActionOnHovered(new334{272 PC_OPTIONS_SLIDER_WHOLE_BRIGHTNESS+24})\n",
    "C_OPTIONS_SLIDER_WHOLE_BRIGHTNESS le.AddActionOnLeftUnclicked(new335{230 3:20 PC_SLIDER_BRIGHTNESS+24})\n",
    "PC_VIDEO_PREFS_LIST.AddActionOnSelected(new337{245 C_OPTIONS_SLIDER_WHOLE_BRIGHTNESS le+24 5:25})\n",
    "PC_VIDEO_PREFS_LIST.AddActionOnInactive(new339{249 C_OPTIONS_SLIDER_WHOLE_BRIGHTNESS le+24 5:25})\n",
    "PC_OPTIONS_SLIDER_WHOLE_BRIGHTNESS.FindChild('PC_OPTIONS_RIGHT_ARROW')\n",
    "_OPTIONS_SLIDER_WHOLE_BRIGHTNESS rig.AddActionOnHovered(new341{272 PC_OPTIONS_SLIDER_WHOLE_BRIGHTNESS+24})\n",
    "_OPTIONS_SLIDER_WHOLE_BRIGHTNESS rig.AddActionOnLeftUnclicked(new342{230 3:21 PC_SLIDER_BRIGHTNESS+24})\n",
    "PC_VIDEO_PREFS_LIST.AddActionOnSelected(new344{245 _OPTIONS_SLIDER_WHOLE_BRIGHTNESS rig+24 5:25})\n",
    "PC_VIDEO_PREFS_LIST.AddActionOnInactive(new346{249 _OPTIONS_SLIDER_WHOLE_BRIGHTNESS rig+24 5:25})\n",
    "PC_VIDEO_PREFS_LIST.FindChild('PC_OPTIONS_ACCEPT_CHANGES')\n",
    "PC_OPTIONS_VERTICAL_SYNC_TEXT_SLIDER.SetPAcceptButton(PC_VIDEO_PREFS_LIST accept)\n",
    "PC_OPTIONS_TEXT_SLIDER_WHOLE_VERTICA.FindChild('PC_OPTIONS_LEFT_ARROW')\n",
    "OPTIONS_TEXT_SLIDER_WHOLE_VERTICA le.AddActionOnHovered(new348{272 PC_OPTIONS_TEXT_SLIDER_WHOLE_VERTICA+24})\n",
    "OPTIONS_TEXT_SLIDER_WHOLE_VERTICA le.AddActionOnLeftUnclicked(new349{230 3:20 PC_OPTIONS_VERTICAL_SYNC_TEXT_SLIDER+24})\n",
    "PC_VIDEO_PREFS_LIST.AddActionOnSelected(new351{245 OPTIONS_TEXT_SLIDER_WHOLE_VERTICA le+24 5:25})\n",
    "PC_VIDEO_PREFS_LIST.AddActionOnInactive(new353{249 OPTIONS_TEXT_SLIDER_WHOLE_VERTICA le+24 5:25})\n",
    "PC_OPTIONS_TEXT_SLIDER_WHOLE_VERTICA.FindChild('PC_OPTIONS_RIGHT_ARROW')\n",
    "PTIONS_TEXT_SLIDER_WHOLE_VERTICA rig.AddActionOnHovered(new355{272 PC_OPTIONS_TEXT_SLIDER_WHOLE_VERTICA+24})\n",
    "PTIONS_TEXT_SLIDER_WHOLE_VERTICA rig.AddActionOnLeftUnclicked(new356{230 3:21 PC_OPTIONS_VERTICAL_SYNC_TEXT_SLIDER+24})\n",
    "PC_VIDEO_PREFS_LIST.AddActionOnSelected(new358{245 PTIONS_TEXT_SLIDER_WHOLE_VERTICA rig+24 5:25})\n",
    "PC_VIDEO_PREFS_LIST.AddActionOnInactive(new360{249 PTIONS_TEXT_SLIDER_WHOLE_VERTICA rig+24 5:25})\n",
    "PC_VIDEO_PREFS_LIST.FindChild('PC_OPTIONS_ACCEPT_CHANGES')\n",
    "PC_OPTIONS_SCREEN_ASPECT_RATIO_TEXT_.SetPAcceptButton(PC_VIDEO_PREFS_LIST accept)\n",
    "PC_OPTIONS_TEXT_SLIDER_WHOLE_SCREEN_.FindChild('PC_OPTIONS_LEFT_ARROW')\n",
    "OPTIONS_TEXT_SLIDER_WHOLE_SCREEN_ le.AddActionOnHovered(new362{272 PC_OPTIONS_TEXT_SLIDER_WHOLE_SCREEN_+24})\n",
    "OPTIONS_TEXT_SLIDER_WHOLE_SCREEN_ le.AddActionOnLeftUnclicked(new363{230 3:20 PC_OPTIONS_SCREEN_ASPECT_RATIO_TEXT_+24})\n",
    "PC_VIDEO_PREFS_LIST.AddActionOnSelected(new365{245 OPTIONS_TEXT_SLIDER_WHOLE_SCREEN_ le+24 5:25})\n",
    "PC_VIDEO_PREFS_LIST.AddActionOnInactive(new367{249 OPTIONS_TEXT_SLIDER_WHOLE_SCREEN_ le+24 5:25})\n",
    "PC_OPTIONS_TEXT_SLIDER_WHOLE_SCREEN_.FindChild('PC_OPTIONS_RIGHT_ARROW')\n",
    "PTIONS_TEXT_SLIDER_WHOLE_SCREEN_ rig.AddActionOnHovered(new369{272 PC_OPTIONS_TEXT_SLIDER_WHOLE_SCREEN_+24})\n",
    "PTIONS_TEXT_SLIDER_WHOLE_SCREEN_ rig.AddActionOnLeftUnclicked(new370{230 3:21 PC_OPTIONS_SCREEN_ASPECT_RATIO_TEXT_+24})\n",
    "PC_VIDEO_PREFS_LIST.AddActionOnSelected(new372{245 PTIONS_TEXT_SLIDER_WHOLE_SCREEN_ rig+24 5:25})\n",
    "PC_VIDEO_PREFS_LIST.AddActionOnInactive(new374{249 PTIONS_TEXT_SLIDER_WHOLE_SCREEN_ rig+24 5:25})\n",
    "PC_VIDEO_PREFS_LIST.FindChild('PC_OPTIONS_ACCEPT_CHANGES')\n",
    "PC_SLIDER_EFFECTS_DETAIL.SetPAcceptButton(PC_VIDEO_PREFS_LIST accept)\n",
    "PC_OPTIONS_SLIDER_WHOLE_EFFECTS_DETA.FindChild('PC_OPTIONS_LEFT_ARROW')\n",
    "OPTIONS_SLIDER_WHOLE_EFFECTS_DETA le.AddActionOnHovered(new376{272 PC_OPTIONS_SLIDER_WHOLE_EFFECTS_DETA+24})\n",
    "OPTIONS_SLIDER_WHOLE_EFFECTS_DETA le.AddActionOnLeftUnclicked(new377{230 3:20 PC_SLIDER_EFFECTS_DETAIL+24})\n",
    "PC_VIDEO_PREFS_LIST.AddActionOnSelected(new379{245 OPTIONS_SLIDER_WHOLE_EFFECTS_DETA le+24 5:25})\n",
    "PC_VIDEO_PREFS_LIST.AddActionOnInactive(new381{249 OPTIONS_SLIDER_WHOLE_EFFECTS_DETA le+24 5:25})\n",
    "PC_OPTIONS_SLIDER_WHOLE_EFFECTS_DETA.FindChild('PC_OPTIONS_RIGHT_ARROW')\n",
    "PTIONS_SLIDER_WHOLE_EFFECTS_DETA rig.AddActionOnHovered(new383{272 PC_OPTIONS_SLIDER_WHOLE_EFFECTS_DETA+24})\n",
    "PTIONS_SLIDER_WHOLE_EFFECTS_DETA rig.AddActionOnLeftUnclicked(new384{230 3:21 PC_SLIDER_EFFECTS_DETAIL+24})\n",
    "PC_VIDEO_PREFS_LIST.AddActionOnSelected(new386{245 PTIONS_SLIDER_WHOLE_EFFECTS_DETA rig+24 5:25})\n",
    "PC_VIDEO_PREFS_LIST.AddActionOnInactive(new388{249 PTIONS_SLIDER_WHOLE_EFFECTS_DETA rig+24 5:25})\n",
    "PC_OPTIONS_LIST.FindChild('PC_OPTIONS_RESOLUTION_TEXT_SLIDER')\n",
    "CUserProfileManager::Get()\n",
    "?.GetDisplayModes()\n",
    "manager.CreateComponent('PC_OPTIONS_TEXT_IN_TEXT_SLIDER_TEMPLATE', 0)\n",
    "PC_OPTIONS_TEXT_IN_TEXT_SLIDER_TEMPL.SetValue(L'800X600X16', 1, 1)\n",
    "PC_OPTIONS_RESOLUTION_TEXT_SLIDER.AddChild(PC_OPTIONS_TEXT_IN_TEXT_SLIDER_TEMPL)\n",
    "manager.CreateComponent('PC_OPTIONS_TEXT_IN_TEXT_SLIDER_TEMPLATE', 0)\n",
    "PC_OPTIONS_TEXT_IN_TEXT_SLIDER_TEMPL#2.SetValue(L'1024X768X32', 1, 1)\n",
    "PC_OPTIONS_RESOLUTION_TEXT_SLIDER.AddChild(PC_OPTIONS_TEXT_IN_TEXT_SLIDER_TEMPL#2)\n",
    "PC_OPTIONS_LIST.FindChild('PC_OPTIONS_ANTIALIASING_TEXT_SLIDER')\n",
    "GFGetSystemManager()\n",
    "display.EnumerateAntiAliasingModes()\n",
    "manager.CreateComponent('PC_OPTIONS_TEXT_IN_TEXT_SLIDER_TEMPLATE', 0)\n",
    "PC_OPTIONS_TEXT_IN_TEXT_SLIDER_TEMPL#3.SetValue(L'TEXT_GUI_MENU_OFF', 1, 1)\n",
    "PC_OPTIONS_ANTIALIASING_TEXT_SLIDER.AddChild(PC_OPTIONS_TEXT_IN_TEXT_SLIDER_TEMPL#3)\n",
    "manager.CreateComponent('PC_OPTIONS_TEXT_IN_TEXT_SLIDER_TEMPLATE', 0)\n",
    "PC_OPTIONS_TEXT_IN_TEXT_SLIDER_TEMPL#4.SetValue(L'2X', 1, 1)\n",
    "PC_OPTIONS_ANTIALIASING_TEXT_SLIDER.AddChild(PC_OPTIONS_TEXT_IN_TEXT_SLIDER_TEMPL#4)\n",
    "manager.CreateComponent('PC_OPTIONS_TEXT_IN_TEXT_SLIDER_TEMPLATE', 0)\n",
    "PC_OPTIONS_TEXT_IN_TEXT_SLIDER_TEMPL#5.SetValue(L'3X', 1, 1)\n",
    "PC_OPTIONS_ANTIALIASING_TEXT_SLIDER.AddChild(PC_OPTIONS_TEXT_IN_TEXT_SLIDER_TEMPL#5)\n",
    "manager.CreateComponent('PC_OPTIONS_TEXT_IN_TEXT_SLIDER_TEMPLATE', 0)\n",
    "PC_OPTIONS_TEXT_IN_TEXT_SLIDER_TEMPL#6.SetValue(L'4X', 1, 1)\n",
    "PC_OPTIONS_ANTIALIASING_TEXT_SLIDER.AddChild(PC_OPTIONS_TEXT_IN_TEXT_SLIDER_TEMPL#6)\n",
    "manager.CreateComponent('PC_OPTIONS_TEXT_IN_TEXT_SLIDER_TEMPLATE', 0)\n",
    "PC_OPTIONS_TEXT_IN_TEXT_SLIDER_TEMPL#7.SetValue(L'5X', 1, 1)\n",
    "PC_OPTIONS_ANTIALIASING_TEXT_SLIDER.AddChild(PC_OPTIONS_TEXT_IN_TEXT_SLIDER_TEMPL#7)\n",
    "manager.CreateComponent('PC_OPTIONS_TEXT_IN_TEXT_SLIDER_TEMPLATE', 0)\n",
    "PC_OPTIONS_TEXT_IN_TEXT_SLIDER_TEMPL#8.SetValue(L'6X', 1, 1)\n",
    "PC_OPTIONS_ANTIALIASING_TEXT_SLIDER.AddChild(PC_OPTIONS_TEXT_IN_TEXT_SLIDER_TEMPL#8)\n",
    "manager.CreateComponent('PC_OPTIONS_TEXT_IN_TEXT_SLIDER_TEMPLATE', 0)\n",
    "PC_OPTIONS_TEXT_IN_TEXT_SLIDER_TEMPL#9.SetValue(L'7X', 1, 1)\n",
    "PC_OPTIONS_ANTIALIASING_TEXT_SLIDER.AddChild(PC_OPTIONS_TEXT_IN_TEXT_SLIDER_TEMPL#9)\n",
    "manager.CreateComponent('PC_OPTIONS_TEXT_IN_TEXT_SLIDER_TEMPLATE', 0)\n",
    "PC_OPTIONS_TEXT_IN_TEXT_SLIDER_TEMPL#10.SetValue(L'8X', 1, 1)\n",
    "PC_OPTIONS_ANTIALIASING_TEXT_SLIDER.AddChild(PC_OPTIONS_TEXT_IN_TEXT_SLIDER_TEMPL#10)\n",
    "manager.CreateComponent('PC_OPTIONS_TEXT_IN_TEXT_SLIDER_TEMPLATE', 0)\n",
    "PC_OPTIONS_TEXT_IN_TEXT_SLIDER_TEMPL#11.SetValue(L'9X', 1, 1)\n",
    "PC_OPTIONS_ANTIALIASING_TEXT_SLIDER.AddChild(PC_OPTIONS_TEXT_IN_TEXT_SLIDER_TEMPL#11)\n",
    "manager.CreateComponent('PC_OPTIONS_TEXT_IN_TEXT_SLIDER_TEMPLATE', 0)\n",
    "PC_OPTIONS_TEXT_IN_TEXT_SLIDER_TEMPL#12.SetValue(L'10X', 1, 1)\n",
    "PC_OPTIONS_ANTIALIASING_TEXT_SLIDER.AddChild(PC_OPTIONS_TEXT_IN_TEXT_SLIDER_TEMPL#12)\n",
    "manager.CreateComponent('PC_OPTIONS_TEXT_IN_TEXT_SLIDER_TEMPLATE', 0)\n",
    "PC_OPTIONS_TEXT_IN_TEXT_SLIDER_TEMPL#13.SetValue(L'11X', 1, 1)\n",
    "PC_OPTIONS_ANTIALIASING_TEXT_SLIDER.AddChild(PC_OPTIONS_TEXT_IN_TEXT_SLIDER_TEMPL#13)\n",
    "manager.CreateComponent('PC_OPTIONS_TEXT_IN_TEXT_SLIDER_TEMPLATE', 0)\n",
    "PC_OPTIONS_TEXT_IN_TEXT_SLIDER_TEMPL#14.SetValue(L'12X', 1, 1)\n",
    "PC_OPTIONS_ANTIALIASING_TEXT_SLIDER.AddChild(PC_OPTIONS_TEXT_IN_TEXT_SLIDER_TEMPL#14)\n",
    "manager.CreateComponent('PC_OPTIONS_TEXT_IN_TEXT_SLIDER_TEMPLATE', 0)\n",
    "PC_OPTIONS_TEXT_IN_TEXT_SLIDER_TEMPL#15.SetValue(L'13X', 1, 1)\n",
    "PC_OPTIONS_ANTIALIASING_TEXT_SLIDER.AddChild(PC_OPTIONS_TEXT_IN_TEXT_SLIDER_TEMPL#15)\n",
    "manager.CreateComponent('PC_OPTIONS_TEXT_IN_TEXT_SLIDER_TEMPLATE', 0)\n",
    "PC_OPTIONS_TEXT_IN_TEXT_SLIDER_TEMPL#16.SetValue(L'14X', 1, 1)\n",
    "PC_OPTIONS_ANTIALIASING_TEXT_SLIDER.AddChild(PC_OPTIONS_TEXT_IN_TEXT_SLIDER_TEMPL#16)\n",
    "manager.CreateComponent('PC_OPTIONS_TEXT_IN_TEXT_SLIDER_TEMPLATE', 0)\n",
    "PC_OPTIONS_TEXT_IN_TEXT_SLIDER_TEMPL#17.SetValue(L'15X', 1, 1)\n",
    "PC_OPTIONS_ANTIALIASING_TEXT_SLIDER.AddChild(PC_OPTIONS_TEXT_IN_TEXT_SLIDER_TEMPL#17)\n",
    "manager.CreateComponent('PC_OPTIONS_TEXT_IN_TEXT_SLIDER_TEMPLATE', 0)\n",
    "PC_OPTIONS_TEXT_IN_TEXT_SLIDER_TEMPL#18.SetValue(L'16X', 1, 1)\n",
    "PC_OPTIONS_ANTIALIASING_TEXT_SLIDER.AddChild(PC_OPTIONS_TEXT_IN_TEXT_SLIDER_TEMPL#18)\n",
    "manager.CreateComponent('PC_OPTIONS_TEXT_IN_TEXT_SLIDER_TEMPLATE', 0)\n",
    "PC_OPTIONS_TEXT_IN_TEXT_SLIDER_TEMPL#19.SetValue(L'TEXT_GUI_MENU_OFF', 1, 1)\n",
    "PC_OPTIONS_ANTIALIASING_TEXT_SLIDER.AddChild(PC_OPTIONS_TEXT_IN_TEXT_SLIDER_TEMPL#19)\n",
    "manager.CreateComponent('PC_OPTIONS_TEXT_IN_TEXT_SLIDER_TEMPLATE', 0)\n",
    "PC_OPTIONS_TEXT_IN_TEXT_SLIDER_TEMPL#20.SetValue(L'TEXT_GUI_MENU_OFF', 1, 1)\n",
    "PC_OPTIONS_ANTIALIASING_TEXT_SLIDER.AddChild(PC_OPTIONS_TEXT_IN_TEXT_SLIDER_TEMPL#20)\n",
    "PC_OPTIONS_LIST.Initialise()\n",
    "PC_OPTIONS_LIST.FindChild('SCROLL_LIST_UP')\n",
    "manager.AddObserver(SCROLL_LIST_UP+4)\n",
    "SCROLL_LIST_UP.ObserveEvent(25)\n",
    "PC_OPTIONS_LIST.FindChild('SCROLL_DESCRIPTION_UP')\n",
    "manager.AddObserver(SCROLL_DESCRIPTION_UP+4)\n",
    "SCROLL_DESCRIPTION_UP.ObserveEvent(25)\n",
    "PC_OPTIONS_LIST.FindChild('SCROLL_LIST_DOWN')\n",
    "manager.AddObserver(SCROLL_LIST_DOWN+4)\n",
    "SCROLL_LIST_DOWN.ObserveEvent(25)\n",
    "PC_OPTIONS_LIST.FindChild('SCROLL_DESCRIPTION_DOWN')\n",
    "manager.AddObserver(SCROLL_DESCRIPTION_DOWN+4)\n",
    "SCROLL_DESCRIPTION_DOWN.ObserveEvent(25)\n",
    "PC_OPTIONS_LIST.FindChild('PC_SLIDER_TEXTURE_DETAIL')\n",
    "up up PC_SLIDER_TEXTURE_DETAIL.FindChild('PC_OPTIONS_LEFT_ARROW')\n",
    "up up PC_SLIDER_TEXTURE_DETAIL left.SetPreventObserving(1)\n",
    "up up PC_SLIDER_TEXTURE_DETAIL left.SetColour(#40c82064)\n",
    "up up PC_SLIDER_TEXTURE_DETAIL.FindChild('PC_OPTIONS_RIGHT_ARROW')\n",
    "up up PC_SLIDER_TEXTURE_DETAIL right.SetPreventObserving(1)\n",
    "up up PC_SLIDER_TEXTURE_DETAIL right.SetColour(#40c82064)\n",
    "up up PC_SLIDER_TEXTURE_DETAIL.FindFirstChildOfTypeNonRecursive(6)\n",
    "text up up PC_SLIDER_TEXTURE_DETAIL.MakeUnavailableDynamically()\n",
    "PC_OPTIONS_LIST.FindChild('PC_SLIDER_MESH_DETAIL')\n",
    "PC_OPTIONS_LIST.FindChild('PC_SLIDER_EFFECTS_DETAIL')\n",
    "up up PC_SLIDER_EFFECTS_DETAIL.FindChild('PC_OPTIONS_LEFT_ARROW')\n",
    "up up PC_SLIDER_EFFECTS_DETAIL left.SetPreventObserving(1)\n",
    "up up PC_SLIDER_EFFECTS_DETAIL left.SetColour(#40c82064)\n",
    "up up PC_SLIDER_EFFECTS_DETAIL.FindChild('PC_OPTIONS_RIGHT_ARROW')\n",
    "up up PC_SLIDER_EFFECTS_DETAIL right.SetPreventObserving(1)\n",
    "up up PC_SLIDER_EFFECTS_DETAIL right.SetColour(#40c82064)\n",
    "up up PC_SLIDER_EFFECTS_DETAIL.FindFirstChildOfTypeNonRecursive(6)\n",
    "text up up PC_SLIDER_EFFECTS_DETAIL.MakeUnavailableDynamically()\n",
    "PC_OPTIONS_LIST.FindChild('PC_SLIDER_SHADOW_DETAIL')\n",
    "up up PC_SLIDER_SHADOW_DETAIL.FindChild('PC_OPTIONS_LEFT_ARROW')\n",
    "up up PC_SLIDER_SHADOW_DETAIL left.SetPreventObserving(1)\n",
    "up up PC_SLIDER_SHADOW_DETAIL left.SetColour(#40c82064)\n",
    "up up PC_SLIDER_SHADOW_DETAIL.FindChild('PC_OPTIONS_RIGHT_ARROW')\n",
    "up up PC_SLIDER_SHADOW_DETAIL right.SetPreventObserving(1)\n",
    "up up PC_SLIDER_SHADOW_DETAIL right.SetColour(#40c82064)\n",
    "up up PC_SLIDER_SHADOW_DETAIL.FindFirstChildOfTypeNonRecursive(6)\n",
    "PC_OPTIONS_LIST.FindChild('PC_OPTIONS_RESOLUTION_TEXT_SLIDER')\n",
    "up PC_OPTIONS_RESOLUTION_TEXT_SLIDER.FindChild('PC_OPTIONS_LEFT_ARROW')\n",
    "PC_OPTIONS_RESOLUTION_TEXT_SLIDER le.SetPreventObserving(1)\n",
    "PC_OPTIONS_RESOLUTION_TEXT_SLIDER le.SetColour(#40c82064)\n",
    "up PC_OPTIONS_RESOLUTION_TEXT_SLIDER.FindChild('PC_OPTIONS_RIGHT_ARROW')\n",
    "C_OPTIONS_RESOLUTION_TEXT_SLIDER rig.SetPreventObserving(1)\n",
    "C_OPTIONS_RESOLUTION_TEXT_SLIDER rig.SetColour(#40c82064)\n",
    "up PC_OPTIONS_RESOLUTION_TEXT_SLIDER.FindFirstChildOfTypeNonRecursive(6)\n",
    "text _OPTIONS_RESOLUTION_TEXT_SLIDER.MakeUnavailableDynamically()\n",
    "PC_OPTIONS_LIST.FindChild('PC_OPTIONS_REFRESH_RATE_TEXT_SLIDER')\n",
    "PC_OPTIONS_LIST.FindChild('PC_OPTIONS_ANTIALIASING_TEXT_SLIDER')\n",
    "up _OPTIONS_ANTIALIASING_TEXT_SLIDER.FindChild('PC_OPTIONS_LEFT_ARROW')\n",
    "_OPTIONS_ANTIALIASING_TEXT_SLIDER le.SetPreventObserving(1)\n",
    "_OPTIONS_ANTIALIASING_TEXT_SLIDER le.SetColour(#40c82064)\n",
    "up _OPTIONS_ANTIALIASING_TEXT_SLIDER.FindChild('PC_OPTIONS_RIGHT_ARROW')\n",
    "OPTIONS_ANTIALIASING_TEXT_SLIDER rig.SetPreventObserving(1)\n",
    "OPTIONS_ANTIALIASING_TEXT_SLIDER rig.SetColour(#40c82064)\n",
    "up _OPTIONS_ANTIALIASING_TEXT_SLIDER.FindFirstChildOfTypeNonRecursive(6)\n",
    "text PTIONS_ANTIALIASING_TEXT_SLIDER.MakeUnavailableDynamically()\n",
    "PC_OPTIONS_LIST.FindChild('PC_OPTIONS_REFRESH_RATE_TEXT_SLIDER')\n",
    "PC_OPTIONS_REFRESH_RATE_TEXT_SLIDER.FindAllChildrenOfType(6, ?)\n",
    "PC_OPTIONS_LIST.ChangeState(5)\n",
    "   colours of REDEFINE_KEYS_LIST restore box resto: c82064 c82064\n",
    "   colours of up up PC_SLIDER_TEXTURE_DETAIL left: 40c82064 20c82064\n",
    "   colours of up up PC_SLIDER_TEXTURE_DETAIL right: 40c82064 20c82064\n",
    "   colours of up up PC_SLIDER_EFFECTS_DETAIL left: 40c82064 20c82064\n",
    "   colours of up up PC_SLIDER_EFFECTS_DETAIL right: 40c82064 20c82064\n",
    "   colours of up up PC_SLIDER_SHADOW_DETAIL left: 40c82064 20c82064\n",
    "   colours of up up PC_SLIDER_SHADOW_DETAIL right: 40c82064 20c82064\n",
    "   colours of PC_OPTIONS_RESOLUTION_TEXT_SLIDER le: 40c82064 20c82064\n",
    "   colours of C_OPTIONS_RESOLUTION_TEXT_SLIDER rig: 40c82064 20c82064\n",
    "   colours of _OPTIONS_ANTIALIASING_TEXT_SLIDER le: 40c82064 20c82064\n",
    "   colours of OPTIONS_ANTIALIASING_TEXT_SLIDER rig: 40c82064 20c82064\n",
    "   parts(other, PC_OPTIONS_LIST)\n",
    "-- there already\n",
    "inventory.DeleteMenuComponents()\n",
    "PC_OPTIONS_LIST.FindChild('SCROLL_LIST_UP')\n",
    "manager.AddObserver(SCROLL_LIST_UP+4)\n",
    "SCROLL_LIST_UP.ObserveEvent(25)\n",
    "PC_OPTIONS_LIST.FindChild('SCROLL_DESCRIPTION_UP')\n",
    "manager.AddObserver(SCROLL_DESCRIPTION_UP+4)\n",
    "SCROLL_DESCRIPTION_UP.ObserveEvent(25)\n",
    "PC_OPTIONS_LIST.FindChild('SCROLL_LIST_DOWN')\n",
    "manager.AddObserver(SCROLL_LIST_DOWN+4)\n",
    "SCROLL_LIST_DOWN.ObserveEvent(25)\n",
    "PC_OPTIONS_LIST.FindChild('SCROLL_DESCRIPTION_DOWN')\n",
    "manager.AddObserver(SCROLL_DESCRIPTION_DOWN+4)\n",
    "SCROLL_DESCRIPTION_DOWN.ObserveEvent(25)\n",
    "PC_OPTIONS_LIST.FindChild('PC_SLIDER_TEXTURE_DETAIL')\n",
    "up up PC_SLIDER_TEXTURE_DETAIL.FindChild('PC_OPTIONS_LEFT_ARROW')\n",
    "up up PC_SLIDER_TEXTURE_DETAIL left.SetPreventObserving(1)\n",
    "up up PC_SLIDER_TEXTURE_DETAIL left.SetColour(#40c82064)\n",
    "up up PC_SLIDER_TEXTURE_DETAIL.FindChild('PC_OPTIONS_RIGHT_ARROW')\n",
    "up up PC_SLIDER_TEXTURE_DETAIL right.SetPreventObserving(1)\n",
    "up up PC_SLIDER_TEXTURE_DETAIL right.SetColour(#40c82064)\n",
    "up up PC_SLIDER_TEXTURE_DETAIL.FindFirstChildOfTypeNonRecursive(6)\n",
    "text up up PC_SLIDER_TEXTURE_DETAIL.MakeUnavailableDynamically()\n",
    "PC_OPTIONS_LIST.FindChild('PC_SLIDER_MESH_DETAIL')\n",
    "PC_OPTIONS_LIST.FindChild('PC_SLIDER_EFFECTS_DETAIL')\n",
    "up up PC_SLIDER_EFFECTS_DETAIL.FindChild('PC_OPTIONS_LEFT_ARROW')\n",
    "up up PC_SLIDER_EFFECTS_DETAIL left.SetPreventObserving(1)\n",
    "up up PC_SLIDER_EFFECTS_DETAIL left.SetColour(#40c82064)\n",
    "up up PC_SLIDER_EFFECTS_DETAIL.FindChild('PC_OPTIONS_RIGHT_ARROW')\n",
    "up up PC_SLIDER_EFFECTS_DETAIL right.SetPreventObserving(1)\n",
    "up up PC_SLIDER_EFFECTS_DETAIL right.SetColour(#40c82064)\n",
    "up up PC_SLIDER_EFFECTS_DETAIL.FindFirstChildOfTypeNonRecursive(6)\n",
    "text up up PC_SLIDER_EFFECTS_DETAIL.MakeUnavailableDynamically()\n",
    "PC_OPTIONS_LIST.FindChild('PC_SLIDER_SHADOW_DETAIL')\n",
    "up up PC_SLIDER_SHADOW_DETAIL.FindChild('PC_OPTIONS_LEFT_ARROW')\n",
    "up up PC_SLIDER_SHADOW_DETAIL left.SetPreventObserving(1)\n",
    "up up PC_SLIDER_SHADOW_DETAIL left.SetColour(#40c82064)\n",
    "up up PC_SLIDER_SHADOW_DETAIL.FindChild('PC_OPTIONS_RIGHT_ARROW')\n",
    "up up PC_SLIDER_SHADOW_DETAIL right.SetPreventObserving(1)\n",
    "up up PC_SLIDER_SHADOW_DETAIL right.SetColour(#40c82064)\n",
    "up up PC_SLIDER_SHADOW_DETAIL.FindFirstChildOfTypeNonRecursive(6)\n",
    "PC_OPTIONS_LIST.FindChild('PC_OPTIONS_RESOLUTION_TEXT_SLIDER')\n",
    "up PC_OPTIONS_RESOLUTION_TEXT_SLIDER.FindChild('PC_OPTIONS_LEFT_ARROW')\n",
    "PC_OPTIONS_RESOLUTION_TEXT_SLIDER le.SetPreventObserving(1)\n",
    "PC_OPTIONS_RESOLUTION_TEXT_SLIDER le.SetColour(#40c82064)\n",
    "up PC_OPTIONS_RESOLUTION_TEXT_SLIDER.FindChild('PC_OPTIONS_RIGHT_ARROW')\n",
    "C_OPTIONS_RESOLUTION_TEXT_SLIDER rig.SetPreventObserving(1)\n",
    "C_OPTIONS_RESOLUTION_TEXT_SLIDER rig.SetColour(#40c82064)\n",
    "up PC_OPTIONS_RESOLUTION_TEXT_SLIDER.FindFirstChildOfTypeNonRecursive(6)\n",
    "text _OPTIONS_RESOLUTION_TEXT_SLIDER.MakeUnavailableDynamically()\n",
    "PC_OPTIONS_LIST.FindChild('PC_OPTIONS_REFRESH_RATE_TEXT_SLIDER')\n",
    "PC_OPTIONS_LIST.FindChild('PC_OPTIONS_ANTIALIASING_TEXT_SLIDER')\n",
    "up _OPTIONS_ANTIALIASING_TEXT_SLIDER.FindChild('PC_OPTIONS_LEFT_ARROW')\n",
    "_OPTIONS_ANTIALIASING_TEXT_SLIDER le.SetPreventObserving(1)\n",
    "_OPTIONS_ANTIALIASING_TEXT_SLIDER le.SetColour(#40c82064)\n",
    "up _OPTIONS_ANTIALIASING_TEXT_SLIDER.FindChild('PC_OPTIONS_RIGHT_ARROW')\n",
    "OPTIONS_ANTIALIASING_TEXT_SLIDER rig.SetPreventObserving(1)\n",
    "OPTIONS_ANTIALIASING_TEXT_SLIDER rig.SetColour(#40c82064)\n",
    "up _OPTIONS_ANTIALIASING_TEXT_SLIDER.FindFirstChildOfTypeNonRecursive(6)\n",
    "text PTIONS_ANTIALIASING_TEXT_SLIDER.MakeUnavailableDynamically()\n",
    "PC_OPTIONS_LIST.FindChild('PC_OPTIONS_REFRESH_RATE_TEXT_SLIDER')\n",
    "PC_OPTIONS_REFRESH_RATE_TEXT_SLIDER.FindAllChildrenOfType(6, ?)\n",
    "PC_OPTIONS_LIST.ChangeState(5)\n",
    "   colours of REDEFINE_KEYS_LIST restore box resto: c82064 c82064\n",
    "   colours of up up PC_SLIDER_TEXTURE_DETAIL left: 20c82064 10c82064\n",
    "   colours of up up PC_SLIDER_TEXTURE_DETAIL right: 20c82064 10c82064\n",
    "   colours of up up PC_SLIDER_EFFECTS_DETAIL left: 20c82064 10c82064\n",
    "   colours of up up PC_SLIDER_EFFECTS_DETAIL right: 20c82064 10c82064\n",
    "   colours of up up PC_SLIDER_SHADOW_DETAIL left: 20c82064 10c82064\n",
    "   colours of up up PC_SLIDER_SHADOW_DETAIL right: 20c82064 10c82064\n",
    "   colours of PC_OPTIONS_RESOLUTION_TEXT_SLIDER le: 20c82064 10c82064\n",
    "   colours of C_OPTIONS_RESOLUTION_TEXT_SLIDER rig: 20c82064 10c82064\n",
    "   colours of _OPTIONS_ANTIALIASING_TEXT_SLIDER le: 20c82064 10c82064\n",
    "   colours of OPTIONS_ANTIALIASING_TEXT_SLIDER rig: 20c82064 10c82064\n",
    "   parts(other, PC_OPTIONS_LIST)\n",
    "-- parts missing\n",
    "IONS_TEXT_SLIDER_WHOLE_CAMERA_#3 rig.AddActionOnLeftUnclicked(new458{230 3:21 PC_OPTIONS_CAMERA_UP_DOWN_TEXT_SLIDE#2+24})\n",
    "IONS_TEXT_SLIDER_WHOLE_SUBTITL#2 rig.AddActionOnHovered(new464{272 PC_OPTIONS_TEXT_SLIDER_WHOLE_SUBTITL#2+24})\n",
    "IONS_TEXT_SLIDER_WHOLE_SUBTITL#2 rig.AddActionOnLeftUnclicked(new465{230 3:21 PC_OPTIONS_SUBTITLES_TEXT_SLIDER+24})\n",
    "PC_GAMEPLAY_PREFS_LIST.AddActionOnSelected(new467{245 IONS_TEXT_SLIDER_WHOLE_SUBTITL#2 rig+24 5:25})\n",
    "PC_GAMEPLAY_PREFS_LIST.AddActionOnInactive(new469{249 IONS_TEXT_SLIDER_WHOLE_SUBTITL#2 rig+24 5:25})\n",
    "IONS_SLIDER_WHOLE_HUD_TRANSPAR#2 rig.AddActionOnHovered(new471{272 PC_OPTIONS_SLIDER_WHOLE_HUD_TRANSPAR#2+24})\n",
    "IONS_SLIDER_WHOLE_HUD_TRANSPAR#2 rig.AddActionOnLeftUnclicked(new472{230 3:21 PC_SLIDER_HUD_TRANSPARENCY+24})\n",
    "PC_GAMEPLAY_PREFS_LIST.AddActionOnSelected(new474{245 IONS_SLIDER_WHOLE_HUD_TRANSPAR#2 rig+24 5:25})\n",
    "PC_GAMEPLAY_PREFS_LIST.AddActionOnInactive(new476{249 IONS_SLIDER_WHOLE_HUD_TRANSPAR#2 rig+24 5:25})\n",
    "IONS_TEXT_SLIDER_WHOLE_TUTORIA#2 rig.AddActionOnHovered(new478{272 PC_OPTIONS_TEXT_SLIDER_WHOLE_TUTORIA#2+24})\n",
    "IONS_TEXT_SLIDER_WHOLE_TUTORIA#2 rig.AddActionOnLeftUnclicked(new479{230 3:21 PC_OPTIONS_TUTORIALS_TEXT_SLIDER+24})\n",
    "PC_GAMEPLAY_PREFS_LIST.AddActionOnSelected(new481{245 IONS_TEXT_SLIDER_WHOLE_TUTORIA#2 rig+24 5:25})\n",
    "PC_GAMEPLAY_PREFS_LIST.AddActionOnInactive(new483{249 IONS_TEXT_SLIDER_WHOLE_TUTORIA#2 rig+24 5:25})\n",
    "IONS_TEXT_SLIDER_WHOLE_GUILD_M#2 rig.AddActionOnHovered(new485{272 PC_OPTIONS_TEXT_SLIDER_WHOLE_GUILD_M#2+24})\n",
    "IONS_TEXT_SLIDER_WHOLE_GUILD_M#2 rig.AddActionOnLeftUnclicked(new486{230 3:21 PC_OPTIONS_GUILD_MASTER_TEXT_SLIDER+24})\n",
    "PC_GAMEPLAY_PREFS_LIST.AddActionOnSelected(new488{245 IONS_TEXT_SLIDER_WHOLE_GUILD_M#2 rig+24 5:25})\n",
    "PC_GAMEPLAY_PREFS_LIST.AddActionOnInactive(new490{249 IONS_TEXT_SLIDER_WHOLE_GUILD_M#2 rig+24 5:25})\n",
    "IONS_TEXT_SLIDER_WHOLE_HUD_TOO#2 rig.AddActionOnHovered(new492{272 PC_OPTIONS_TEXT_SLIDER_WHOLE_HUD_TOO#2+24})\n",
    "IONS_TEXT_SLIDER_WHOLE_HUD_TOO#2 rig.AddActionOnLeftUnclicked(new493{230 3:21 PC_OPTIONS_HUD_TOOLTIPS_TEXT_SLIDER+24})\n",
    "PC_GAMEPLAY_PREFS_LIST.AddActionOnSelected(new495{245 IONS_TEXT_SLIDER_WHOLE_HUD_TOO#2 rig+24 5:25})\n",
    "PC_GAMEPLAY_PREFS_LIST.AddActionOnInactive(new497{249 IONS_TEXT_SLIDER_WHOLE_HUD_TOO#2 rig+24 5:25})\n",
    "IONS_TEXT_SLIDER_WHOLE_BOW_CAM#2 rig.AddActionOnHovered(new506{272 PC_OPTIONS_TEXT_SLIDER_WHOLE_BOW_CAM#2+24})\n",
    "IONS_TEXT_SLIDER_WHOLE_BOW_CAM#2 rig.AddActionOnLeftUnclicked(new507{230 3:21 PC_OPTIONS_BOW_CAMERA_TEXT_SLIDER+24})\n",
    "PC_GAMEPLAY_PREFS_LIST.AddActionOnSelected(new509{245 IONS_TEXT_SLIDER_WHOLE_BOW_CAM#2 rig+24 5:25})\n",
    "PC_GAMEPLAY_PREFS_LIST.AddActionOnInactive(new511{249 IONS_TEXT_SLIDER_WHOLE_BOW_CAM#2 rig+24 5:25})\n",
    "IONS_SLIDER_WHOLE_CAMERA_SENSI#2 rig.AddActionOnHovered(new513{272 PC_OPTIONS_SLIDER_WHOLE_CAMERA_SENSI#2+24})\n",
    "IONS_SLIDER_WHOLE_CAMERA_SENSI#2 rig.AddActionOnLeftUnclicked(new514{230 3:21 PC_SLIDER_CAMERA_SENSITIVITY+24})\n",
    "PC_GAMEPLAY_PREFS_LIST.AddActionOnSelected(new516{245 IONS_SLIDER_WHOLE_CAMERA_SENSI#2 rig+24 5:25})\n",
    "PC_GAMEPLAY_PREFS_LIST.AddActionOnInactive(new518{249 IONS_SLIDER_WHOLE_CAMERA_SENSI#2 rig+24 5:25})\n",
    "IONS_TEXT_SLIDER_WHOLE_TARGETI#2 rig.AddActionOnHovered(new520{272 PC_OPTIONS_TEXT_SLIDER_WHOLE_TARGETI#2+24})\n",
    "IONS_TEXT_SLIDER_WHOLE_TARGETI#2 rig.AddActionOnLeftUnclicked(new521{230 3:21 PC_OPTIONS_TARGETING_STATUS_TEXT_SLI#2+24})\n",
    "PC_GAMEPLAY_PREFS_LIST.AddActionOnSelected(new523{245 IONS_TEXT_SLIDER_WHOLE_TARGETI#2 rig+24 5:25})\n",
    "PC_GAMEPLAY_PREFS_LIST.AddActionOnInactive(new525{249 IONS_TEXT_SLIDER_WHOLE_TARGETI#2 rig+24 5:25})\n",
    "PC_OPTIONS_RESOLUTION_TEXT_SLIDER.SetPAcceptButton(PC_AUDIO_PREFS_LIST accept)\n",
    "IONS_TEXT_SLIDER_WHOLE_RESOLUT#2 rig.AddActionOnHovered(new534{272 PC_OPTIONS_TEXT_SLIDER_WHOLE_RESOLUT#2+24})\n",
    "IONS_TEXT_SLIDER_WHOLE_RESOLUT#2 rig.AddActionOnLeftUnclicked(new535{230 3:21 PC_OPTIONS_RESOLUTION_TEXT_SLIDER+24})\n",
    "PC_AUDIO_PREFS_LIST.AddActionOnSelected(new537{245 IONS_TEXT_SLIDER_WHOLE_RESOLUT#2 rig+24 5:25})\n",
    "PC_AUDIO_PREFS_LIST.AddActionOnInactive(new539{249 IONS_TEXT_SLIDER_WHOLE_RESOLUT#2 rig+24 5:25})\n",
    "PC_OPTIONS_REFRESH_RATE_TEXT_SLIDER.SetPAcceptButton(PC_AUDIO_PREFS_LIST accept)\n",
    "IONS_TEXT_SLIDER_WHOLE_REFRESH#2 rig.AddActionOnHovered(new541{272 PC_OPTIONS_TEXT_SLIDER_WHOLE_REFRESH#2+24})\n",
    "IONS_TEXT_SLIDER_WHOLE_REFRESH#2 rig.AddActionOnLeftUnclicked(new542{230 3:21 PC_OPTIONS_REFRESH_RATE_TEXT_SLIDER+24})\n",
    "PC_AUDIO_PREFS_LIST.AddActionOnSelected(new544{245 IONS_TEXT_SLIDER_WHOLE_REFRESH#2 rig+24 5:25})\n",
    "PC_AUDIO_PREFS_LIST.AddActionOnInactive(new546{249 IONS_TEXT_SLIDER_WHOLE_REFRESH#2 rig+24 5:25})\n",
    "IONS_TEXT_SLIDER_WHOLE_ANTIALI#2 rig.AddActionOnHovered(new548{272 PC_OPTIONS_TEXT_SLIDER_WHOLE_ANTIALI#2+24})\n",
    "IONS_TEXT_SLIDER_WHOLE_ANTIALI#2 rig.AddActionOnLeftUnclicked(new549{230 3:21 PC_OPTIONS_ANTIALIASING_TEXT_SLIDER+24})\n",
    "PC_VIDEO_PREFS_LIST.AddActionOnSelected(new551{245 IONS_TEXT_SLIDER_WHOLE_ANTIALI#2 rig+24 5:25})\n",
    "PC_VIDEO_PREFS_LIST.AddActionOnInactive(new553{249 IONS_TEXT_SLIDER_WHOLE_ANTIALI#2 rig+24 5:25})\n",
    "IONS_SLIDER_WHOLE_TEXTURE_DETA#2 rig.AddActionOnHovered(new555{272 PC_OPTIONS_SLIDER_WHOLE_TEXTURE_DETA#2+24})\n",
    "IONS_SLIDER_WHOLE_TEXTURE_DETA#2 rig.AddActionOnLeftUnclicked(new556{230 3:21 PC_SLIDER_TEXTURE_DETAIL+24})\n",
    "PC_VIDEO_PREFS_LIST.AddActionOnSelected(new558{245 IONS_SLIDER_WHOLE_TEXTURE_DETA#2 rig+24 5:25})\n",
    "PC_VIDEO_PREFS_LIST.AddActionOnInactive(new560{249 IONS_SLIDER_WHOLE_TEXTURE_DETA#2 rig+24 5:25})\n",
    "IONS_SLIDER_WHOLE_SHADOW_DETAI#2 rig.AddActionOnHovered(new569{272 PC_OPTIONS_SLIDER_WHOLE_SHADOW_DETAI#2+24})\n",
    "IONS_SLIDER_WHOLE_SHADOW_DETAI#2 rig.AddActionOnLeftUnclicked(new570{230 3:21 PC_SLIDER_SHADOW_DETAIL+24})\n",
    "PC_VIDEO_PREFS_LIST.AddActionOnSelected(new572{245 IONS_SLIDER_WHOLE_SHADOW_DETAI#2 rig+24 5:25})\n",
    "PC_VIDEO_PREFS_LIST.AddActionOnInactive(new574{249 IONS_SLIDER_WHOLE_SHADOW_DETAI#2 rig+24 5:25})\n",
    "IONS_TEXT_SLIDER_WHOLE_VERTICA#2 rig.AddActionOnHovered(new583{272 PC_OPTIONS_TEXT_SLIDER_WHOLE_VERTICA#2+24})\n",
    "IONS_TEXT_SLIDER_WHOLE_VERTICA#2 rig.AddActionOnLeftUnclicked(new584{230 3:21 PC_OPTIONS_VERTICAL_SYNC_TEXT_SLIDER+24})\n",
    "PC_VIDEO_PREFS_LIST.AddActionOnSelected(new586{245 IONS_TEXT_SLIDER_WHOLE_VERTICA#2 rig+24 5:25})\n",
    "PC_VIDEO_PREFS_LIST.AddActionOnInactive(new588{249 IONS_TEXT_SLIDER_WHOLE_VERTICA#2 rig+24 5:25})\n",
    "IONS_TEXT_SLIDER_WHOLE_SCREEN_#2 rig.AddActionOnHovered(new590{272 PC_OPTIONS_TEXT_SLIDER_WHOLE_SCREEN_#2+24})\n",
    "IONS_TEXT_SLIDER_WHOLE_SCREEN_#2 rig.AddActionOnLeftUnclicked(new591{230 3:21 PC_OPTIONS_SCREEN_ASPECT_RATIO_TEXT_#2+24})\n",
    "PC_VIDEO_PREFS_LIST.AddActionOnSelected(new593{245 IONS_TEXT_SLIDER_WHOLE_SCREEN_#2 rig+24 5:25})\n",
    "PC_VIDEO_PREFS_LIST.AddActionOnInactive(new595{249 IONS_TEXT_SLIDER_WHOLE_SCREEN_#2 rig+24 5:25})\n",
    "IONS_SLIDER_WHOLE_EFFECTS_DETA#2 rig.AddActionOnHovered(new597{272 PC_OPTIONS_SLIDER_WHOLE_EFFECTS_DETA#2+24})\n",
    "IONS_SLIDER_WHOLE_EFFECTS_DETA#2 rig.AddActionOnLeftUnclicked(new598{230 3:21 PC_SLIDER_EFFECTS_DETAIL+24})\n",
    "PC_VIDEO_PREFS_LIST.AddActionOnSelected(new600{245 IONS_SLIDER_WHOLE_EFFECTS_DETA#2 rig+24 5:25})\n",
    "PC_VIDEO_PREFS_LIST.AddActionOnInactive(new602{249 IONS_SLIDER_WHOLE_EFFECTS_DETA#2 rig+24 5:25})\n",
    "   colours of up up PC_SLIDER_TEXTURE_DETAIL left: 20c82064 10c82064\n",
    "   colours of up up PC_SLIDER_TEXTURE_DETAIL right: 10c82064 8c82064\n",
    "   colours of up up PC_SLIDER_EFFECTS_DETAIL left: 20c82064 10c82064\n",
    "   colours of up up PC_SLIDER_EFFECTS_DETAIL right: 10c82064 8c82064\n",
    "   colours of up up PC_SLIDER_SHADOW_DETAIL left: 20c82064 10c82064\n",
    "   colours of up up PC_SLIDER_SHADOW_DETAIL right: 10c82064 8c82064\n",
    "   colours of PC_OPTIONS_RESOLUTION_TEXT_SLIDER le: 20c82064 10c82064\n",
    "   colours of C_OPTIONS_RESOLUTION_TEXT_SLIDER rig: 10c82064 8c82064\n",
    "   colours of _OPTIONS_ANTIALIASING_TEXT_SLIDER le: 20c82064 10c82064\n",
    "   colours of OPTIONS_ANTIALIASING_TEXT_SLIDER rig: 10c82064 8c82064\n",
    "466 lines, 1553 others\n"
};
static char g_expected[100000];
static int Compare()                                                                                        // the first line that differs
{
    char* to = g_expected; for (int i = 0; i < sizeof(g_pieces) / sizeof(*g_pieces); ++i) { strcpy(to, g_pieces[i]); to += strlen(to); }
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
    g_show = argc > 1; Fill_CComponent(); Fill_CManager(); Fill_CViewport(); Fill_CText(); Fill_CSlider(); Fill_CTextSlider(); Fill_CRedefinerList(); Name(g_manager, "manager");
    g_observer[7] = (void*)SetPreventObserving;
    int show = g_show; g_show = 0; Put(g_manager, 0, (void*)g_CManager); Name(g_inventory, "inventory"); Name(g_menu, "menu"); Put(g_inventory, 4, (void*)g_thing); Put(g_game, 0x14, (void*)"bank"); Name(AT(void*, g_game, 0x14), "bank"); PMainGameComponent = g_game; Put(g_system, 0x60, (void*)"display"); Name(AT(void*, g_system, 0x60), "display");
    static SComponent map[1]; map[0].Type = 0xc6; map[0].Component = g_menu; Give(g_thing, 0xc6, map, 1); Ui* mouse = Make(g_CComponent, "mouse"); Put(g_inventory, 0x214, mouse);
    static void* parts[4]; parts[0] = Make(g_CComponent, "other"); Put(g_inventory, 0x0c, (void*)parts); Put(g_inventory, 0x10, (void*)(parts + 1)); Put(g_inventory, 0x14, (void*)(parts + 4));
    static const long modes[2][4] = { { 800, 600, 16, 60 }, { 1024, 768, 32, 75 } }; g_modes[0] = modes[0]; g_modes[1] = g_modes[2] = modes[2]; Put(Slider("PC_SLIDER_MESH_DETAIL", g_CSlider), 0x194, 1.0f); Put(Slider("PC_OPTIONS_REFRESH_RATE_TEXT_SLIDER", g_CTextSlider), 0x19c, 2L);
    Say("-- made"); OpenPCOptionsMenu(g_inventory); Kept(); CHECK2(AT(long, g_inventory, 0x21c) == 4);
    Say("-- there already"); OpenPCOptionsMenu(g_inventory); Kept();
    Say("-- parts missing"); Put(g_inventory, 0x10, (void*)(parts + 1)); g_missing = "'PC_DESCRIPTION_VIEWPORT' 'PC_SAVE_DESC' 'PC_LOAD_SUB' 'PC_QUIT_SUB' 'PC_OPTIONS_LEFT_ARROW' 'PC_SLIDER_MUSIC' 'PC_OPTIONS_SLIDER_WHOLE_SOUND' 'SCROLL_LIST_UP'"; g_modes[1] = g_modes[0]; OpenPCOptionsMenu(g_inventory); Kept(); Fold(); g_show = show; if (show) printf("%s", g_trace);
    if (g_show) { printf("live %d\n", g_live); return 0; }                         // with an argument: only the list of the calls
    if (Compare()) return 1;
    if (g_live != 0) { printf("FAIL: %d strings are left\n", g_live); return 1; }
    puts("0058af10_TEST PASS");
    return 0;
}
