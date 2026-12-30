// Behaviour test for 0x00531EC0 NUISystem::CComponent::Update(float), linked with the row's object: the position children, the children and the children to delete get zooms, positions (eight ways, by what the component
// says about its position, zoom and coordinates) and colour, and the children's deletion requests are carried out.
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
static void** Kind(const char* name) {  return g_CComponent; }
extern "C" { float g_width = 1280, g_height = 960, g_defaultWidth = 640, g_defaultHeight = 480; bool g_relativeCoords = true; }          // the screen is twice the default one
static Ui* g_me; static Ui* g_gone = 0; static Ui* g_elsewhere = 0; static bool g_position, g_zoom, g_relative, g_quiet = false;
static void Two(int at, float x, float y) { Put(g_me, at, x); Put(g_me, at + 4, y); }
static void Vector(void* o, int at, void** first, int count) { Put(o, at, first); Put(o, at + 4, first + 2 * count); Put(o, at + 8, first + 2 * count); }
// stand-ins: outside functions first, then the class-table slots
static void __fastcall V0_Update(void* self, int, float a0) { B(self, "Update"); F(a0); E(); }
static void __fastcall V1_SetParentPosition(void* self, int, const float* a0) { B(self, "SetParentPosition"); F(a0[0]); F(a0[1]); E(); }
static void __fastcall V2_SetParentZoom(void* self, int, const float* a0) { B(self, "SetParentZoom"); F(a0[0]); F(a0[1]); E(); }
static void __fastcall V3_SetParentColour(void* self, int, const unsigned long* a0) { B(self, "SetParentColour"); X(*a0); E(); }
static void __fastcall V4_UpdatePosition(void* self, int, float a0) { B(self, "UpdatePosition"); F(a0); E(); }
static void __fastcall V5_UpdateZoom(void* self, int, float a0) { B(self, "UpdateZoom"); F(a0); E(); }
static void __fastcall V6_UpdateColour(void* self, int, float a0) { B(self, "UpdateColour"); F(a0); E(); }
static void __fastcall V7_ChangeState(void* self, int, void* a0) { B(self, "ChangeState"); I(a0); E(); }
static void __fastcall V8_ChangeState(void* self, int, long a0, float a1) { B(self, "ChangeState"); N(a0); F(a1); E(); }
static void __fastcall V9_ChangeState(void* self, int, long a0) { B(self, "ChangeState"); N(a0); E(); }
static bool __fastcall V10_ChangedState(void* self, int) { B(self, "ChangedState");  return E() != 0; }
static void __fastcall V11_SetParent(void* self, int, void* a0) { B(self, "SetParent"); I(a0); E(); }
static void* __fastcall V12_GetParent(void* self, int) { B(self, "GetParent");  return (void*)E(); }
static void __fastcall S_SetDeletion(void* self, int, long method, Link* parents) { B(self, "SetDeletion"); N(method); N(parents->Next == parents); E(); }
static void* __fastcall V14_GetDeletion(void* self, int) { B(self, "GetDeletion");  return (void*)E(); }
static void __fastcall V15_RemoveChild(void* self, int, long a0) { B(self, "RemoveChild"); N(a0); E(); }
static long __fastcall V16_GetCurrentStateIndex(void* self, int) { B(self, "GetCurrentStateIndex");  return E(); }
static bool __fastcall V17_IsBastardChild(void* self, int) { B(self, "IsBastardChild");  return E() != 0; }
static bool __fastcall V18_IsPositionIndependent(void* self, int) { B(self, "IsPositionIndependent");  return E() != 0; }
static bool __fastcall V19_IsZoomIndependent(void* self, int) { B(self, "IsZoomIndependent");  return E() != 0; }
static void __fastcall V20_SetRelativeParentPosition(void* self, int, const float* a0) { B(self, "SetRelativeParentPosition"); F(a0[0]); F(a0[1]); E(); }
static void __fastcall V21_SetRelativeParentZoom(void* self, int, const float* a0) { B(self, "SetRelativeParentZoom"); F(a0[0]); F(a0[1]); E(); }
static bool __fastcall V22_IsUsingRelativePosition(void* self, int) { B(self, "IsUsingRelativePosition");  return E() != 0; }
static void* __fastcall V23_GetPositionParent(void* self, int) { B(self, "GetPositionParent");  return (void*)E(); }
static void Fill_CComponent() { for (int i = 0; i < 200; ++i) g_CComponent[i] = (void*)UnusedSlot; g_CComponent[0] = (void*)Destroy; g_CComponent[0x4 / 4] = (void*)V0_Update; g_CComponent[0x48 / 4] = (void*)V1_SetParentPosition; g_CComponent[0x50 / 4] = (void*)V2_SetParentZoom; g_CComponent[0x58 / 4] = (void*)V3_SetParentColour; g_CComponent[0x88 / 4] = (void*)V4_UpdatePosition; g_CComponent[0x94 / 4] = (void*)V5_UpdateZoom; g_CComponent[0xa0 / 4] = (void*)V6_UpdateColour; g_CComponent[0xb8 / 4] = (void*)V7_ChangeState; g_CComponent[0xbc / 4] = (void*)V8_ChangeState; g_CComponent[0xc0 / 4] = (void*)V9_ChangeState; g_CComponent[0xc4 / 4] = (void*)V10_ChangedState; g_CComponent[0xcc / 4] = (void*)V11_SetParent; g_CComponent[0xd0 / 4] = (void*)V12_GetParent; g_CComponent[0xf8 / 4] = (void*)S_SetDeletion; g_CComponent[0xfc / 4] = (void*)V14_GetDeletion; g_CComponent[0x100 / 4] = (void*)V15_RemoveChild; g_CComponent[0x158 / 4] = (void*)V16_GetCurrentStateIndex; g_CComponent[0x190 / 4] = (void*)V17_IsBastardChild; g_CComponent[0x198 / 4] = (void*)V18_IsPositionIndependent; g_CComponent[0x19c / 4] = (void*)V19_IsZoomIndependent; g_CComponent[0x1c8 / 4] = (void*)V20_SetRelativeParentPosition; g_CComponent[0x1cc / 4] = (void*)V21_SetRelativeParentZoom; g_CComponent[0x1d4 / 4] = (void*)V22_IsUsingRelativePosition; g_CComponent[0x1f8 / 4] = (void*)V23_GetPositionParent; }
#pragma comment(linker, "/alternatename:?BackBufferHeight@CUIScreenUnitConverter@NUISystem@@0MA=_g_height")
#pragma comment(linker, "/alternatename:?BackBufferWidth@CUIScreenUnitConverter@NUISystem@@0MA=_g_width")
#pragma comment(linker, "/alternatename:?DefaultBackBufferHeight@CUIScreenUnitConverter@NUISystem@@0MA=_g_defaultHeight")
#pragma comment(linker, "/alternatename:?DefaultBackBufferWidth@CUIScreenUnitConverter@NUISystem@@0MA=_g_defaultWidth")
#pragma comment(linker, "/alternatename:?IsUsingRelativeCoords@CUIScreenUnitConverter@NUISystem@@0_NA=_g_relativeCoords")
#pragma comment(linker, "/alternatename:@Update@12=?Update@CComponent@NUISystem@@UAEXM@Z")
extern "C" void __fastcall Update(void* self, int, float deltaTime);
static long Answer(const char* call)
{
    if (Is(call, "GetParent")) return AT(long, Self(call), 0xc8);
    if (Is(call, "SetParent")) { Put(Self(call), 0xc8, Argument(call)); return 0; }
    if (Is(call, "GetPositionParent")) return (long)g_elsewhere;
    if (Is(call, "GetDeletion")) return (long)Self(call) + 0xd4;
    if (Is(call, "IsPositionIndependent")) return g_position;
    if (Is(call, "IsZoomIndependent")) return g_zoom;
    if (Is(call, "IsUsingRelativePosition")) return g_relative;
    if (Is(call, "ChangedState")) return 1;
    if (Is(call, "GetCurrentStateIndex")) return Self(call) == g_gone ? 2 : 1;
    return 0;
}
static const char g_expected[] =
    "-- position independent 0, zoom independent 0, relative 0\n"
    "me.UpdateZoom(0.25)\n"
    "me.UpdatePosition(0.25)\n"
    "me.UpdateColour(0.25)\n"
    "moved.SetParentZoom(7, 8)\n"
    "moved.SetRelativeParentZoom(9, 10)\n"
    "me.IsPositionIndependent()\n"
    "me.IsZoomIndependent()\n"
    "moved.SetParentPosition(228, 344)\n"
    "me.IsUsingRelativePosition()\n"
    "me.IsZoomIndependent()\n"
    "moved.SetRelativeParentPosition(1032, 2012)\n"
    "child.GetParent()\n"
    "child.SetParent(me)\n"
    "child.GetPositionParent()\n"
    "child.SetParentZoom(7, 8)\n"
    "child.SetRelativeParentZoom(9, 10)\n"
    "me.IsPositionIndependent()\n"
    "me.IsZoomIndependent()\n"
    "child.SetParentPosition(228, 344)\n"
    "me.IsUsingRelativePosition()\n"
    "me.IsZoomIndependent()\n"
    "child.SetRelativeParentPosition(1032, 2012)\n"
    "child.SetParentColour(#11223344)\n"
    "child.Update(0.25)\n"
    "child.GetDeletion()\n"
    "dying.GetParent()\n"
    "dying.SetParent(me)\n"
    "dying.GetPositionParent()\n"
    "dying.SetParentZoom(7, 8)\n"
    "dying.SetRelativeParentZoom(9, 10)\n"
    "me.IsPositionIndependent()\n"
    "me.IsZoomIndependent()\n"
    "dying.SetParentPosition(228, 344)\n"
    "me.IsUsingRelativePosition()\n"
    "me.IsZoomIndependent()\n"
    "dying.SetRelativeParentPosition(1032, 2012)\n"
    "dying.SetParentColour(#11223344)\n"
    "dying.Update(0.25)\n"
    "dying.ChangedState()\n"
    "dying.GetCurrentStateIndex()\n"
    "-- position independent 0, zoom independent 0, relative 1\n"
    "me.UpdateZoom(0.25)\n"
    "me.UpdatePosition(0.25)\n"
    "me.UpdateColour(0.25)\n"
    "moved.SetParentZoom(7, 8)\n"
    "moved.SetRelativeParentZoom(9, 10)\n"
    "me.IsPositionIndependent()\n"
    "me.IsZoomIndependent()\n"
    "moved.SetParentPosition(228, 344)\n"
    "me.IsUsingRelativePosition()\n"
    "me.IsZoomIndependent()\n"
    "moved.SetRelativeParentPosition(1064, 2024)\n"
    "child.GetParent()\n"
    "child.GetPositionParent()\n"
    "child.SetParentZoom(7, 8)\n"
    "child.SetRelativeParentZoom(9, 10)\n"
    "me.IsPositionIndependent()\n"
    "me.IsZoomIndependent()\n"
    "child.SetParentPosition(228, 344)\n"
    "me.IsUsingRelativePosition()\n"
    "me.IsZoomIndependent()\n"
    "child.SetRelativeParentPosition(1064, 2024)\n"
    "child.SetParentColour(#11223344)\n"
    "child.Update(0.25)\n"
    "child.GetDeletion()\n"
    "dying.GetParent()\n"
    "dying.GetPositionParent()\n"
    "dying.SetParentZoom(7, 8)\n"
    "dying.SetRelativeParentZoom(9, 10)\n"
    "me.IsPositionIndependent()\n"
    "me.IsZoomIndependent()\n"
    "dying.SetParentPosition(228, 344)\n"
    "me.IsUsingRelativePosition()\n"
    "me.IsZoomIndependent()\n"
    "dying.SetRelativeParentPosition(1064, 2024)\n"
    "dying.SetParentColour(#11223344)\n"
    "dying.Update(0.25)\n"
    "dying.ChangedState()\n"
    "dying.GetCurrentStateIndex()\n"
    "-- position independent 0, zoom independent 1, relative 0\n"
    "me.UpdateZoom(0.25)\n"
    "me.UpdatePosition(0.25)\n"
    "me.UpdateColour(0.25)\n"
    "moved.SetParentZoom(7, 8)\n"
    "moved.SetRelativeParentZoom(9, 10)\n"
    "me.IsPositionIndependent()\n"
    "me.IsZoomIndependent()\n"
    "moved.SetParentPosition(164, 248)\n"
    "me.IsUsingRelativePosition()\n"
    "me.IsZoomIndependent()\n"
    "moved.SetRelativeParentPosition(1064, 2048)\n"
    "child.GetParent()\n"
    "child.GetPositionParent()\n"
    "child.SetParentZoom(7, 8)\n"
    "child.SetRelativeParentZoom(9, 10)\n"
    "me.IsPositionIndependent()\n"
    "me.IsZoomIndependent()\n"
    "child.SetParentPosition(164, 248)\n"
    "me.IsUsingRelativePosition()\n"
    "me.IsZoomIndependent()\n"
    "child.SetRelativeParentPosition(1064, 2048)\n"
    "child.SetParentColour(#11223344)\n"
    "child.Update(0.25)\n"
    "child.GetDeletion()\n"
    "dying.GetParent()\n"
    "dying.GetPositionParent()\n"
    "dying.SetParentZoom(7, 8)\n"
    "dying.SetRelativeParentZoom(9, 10)\n"
    "me.IsPositionIndependent()\n"
    "me.IsZoomIndependent()\n"
    "dying.SetParentPosition(164, 248)\n"
    "me.IsUsingRelativePosition()\n"
    "me.IsZoomIndependent()\n"
    "dying.SetRelativeParentPosition(1064, 2048)\n"
    "dying.SetParentColour(#11223344)\n"
    "dying.Update(0.25)\n"
    "dying.ChangedState()\n"
    "dying.GetCurrentStateIndex()\n"
    "-- position independent 0, zoom independent 1, relative 1\n"
    "me.UpdateZoom(0.25)\n"
    "me.UpdatePosition(0.25)\n"
    "me.UpdateColour(0.25)\n"
    "moved.SetParentZoom(7, 8)\n"
    "moved.SetRelativeParentZoom(9, 10)\n"
    "me.IsPositionIndependent()\n"
    "me.IsZoomIndependent()\n"
    "moved.SetParentPosition(164, 248)\n"
    "me.IsUsingRelativePosition()\n"
    "me.IsZoomIndependent()\n"
    "moved.SetRelativeParentPosition(1128, 2096)\n"
    "child.GetParent()\n"
    "child.GetPositionParent()\n"
    "child.SetParentZoom(7, 8)\n"
    "child.SetRelativeParentZoom(9, 10)\n"
    "me.IsPositionIndependent()\n"
    "me.IsZoomIndependent()\n"
    "child.SetParentPosition(164, 248)\n"
    "me.IsUsingRelativePosition()\n"
    "me.IsZoomIndependent()\n"
    "child.SetRelativeParentPosition(1128, 2096)\n"
    "child.SetParentColour(#11223344)\n"
    "child.Update(0.25)\n"
    "child.GetDeletion()\n"
    "dying.GetParent()\n"
    "dying.GetPositionParent()\n"
    "dying.SetParentZoom(7, 8)\n"
    "dying.SetRelativeParentZoom(9, 10)\n"
    "me.IsPositionIndependent()\n"
    "me.IsZoomIndependent()\n"
    "dying.SetParentPosition(164, 248)\n"
    "me.IsUsingRelativePosition()\n"
    "me.IsZoomIndependent()\n"
    "dying.SetRelativeParentPosition(1128, 2096)\n"
    "dying.SetParentColour(#11223344)\n"
    "dying.Update(0.25)\n"
    "dying.ChangedState()\n"
    "dying.GetCurrentStateIndex()\n"
    "-- position independent 1, zoom independent 0, relative 0\n"
    "me.UpdateZoom(0.25)\n"
    "me.UpdatePosition(0.25)\n"
    "me.UpdateColour(0.25)\n"
    "moved.SetParentZoom(7, 8)\n"
    "moved.SetRelativeParentZoom(9, 10)\n"
    "me.IsPositionIndependent()\n"
    "me.IsZoomIndependent()\n"
    "moved.SetParentPosition(128, 144)\n"
    "me.IsUsingRelativePosition()\n"
    "me.IsZoomIndependent()\n"
    "moved.SetRelativeParentPosition(32, 12)\n"
    "child.GetParent()\n"
    "child.GetPositionParent()\n"
    "child.SetParentZoom(7, 8)\n"
    "child.SetRelativeParentZoom(9, 10)\n"
    "me.IsPositionIndependent()\n"
    "me.IsZoomIndependent()\n"
    "child.SetParentPosition(128, 144)\n"
    "me.IsUsingRelativePosition()\n"
    "me.IsZoomIndependent()\n"
    "child.SetRelativeParentPosition(32, 12)\n"
    "child.SetParentColour(#11223344)\n"
    "child.Update(0.25)\n"
    "child.GetDeletion()\n"
    "dying.GetParent()\n"
    "dying.GetPositionParent()\n"
    "dying.SetParentZoom(7, 8)\n"
    "dying.SetRelativeParentZoom(9, 10)\n"
    "me.IsPositionIndependent()\n"
    "me.IsZoomIndependent()\n"
    "dying.SetParentPosition(128, 144)\n"
    "me.IsUsingRelativePosition()\n"
    "me.IsZoomIndependent()\n"
    "dying.SetRelativeParentPosition(32, 12)\n"
    "dying.SetParentColour(#11223344)\n"
    "dying.Update(0.25)\n"
    "dying.ChangedState()\n"
    "dying.GetCurrentStateIndex()\n"
    "-- position independent 1, zoom independent 0, relative 1\n"
    "me.UpdateZoom(0.25)\n"
    "me.UpdatePosition(0.25)\n"
    "me.UpdateColour(0.25)\n"
    "moved.SetParentZoom(7, 8)\n"
    "moved.SetRelativeParentZoom(9, 10)\n"
    "me.IsPositionIndependent()\n"
    "me.IsZoomIndependent()\n"
    "moved.SetParentPosition(128, 144)\n"
    "me.IsUsingRelativePosition()\n"
    "me.IsZoomIndependent()\n"
    "moved.SetRelativeParentPosition(64, 24)\n"
    "child.GetParent()\n"
    "child.GetPositionParent()\n"
    "child.SetParentZoom(7, 8)\n"
    "child.SetRelativeParentZoom(9, 10)\n"
    "me.IsPositionIndependent()\n"
    "me.IsZoomIndependent()\n"
    "child.SetParentPosition(128, 144)\n"
    "me.IsUsingRelativePosition()\n"
    "me.IsZoomIndependent()\n"
    "child.SetRelativeParentPosition(64, 24)\n"
    "child.SetParentColour(#11223344)\n"
    "child.Update(0.25)\n"
    "child.GetDeletion()\n"
    "dying.GetParent()\n"
    "dying.GetPositionParent()\n"
    "dying.SetParentZoom(7, 8)\n"
    "dying.SetRelativeParentZoom(9, 10)\n"
    "me.IsPositionIndependent()\n"
    "me.IsZoomIndependent()\n"
    "dying.SetParentPosition(128, 144)\n"
    "me.IsUsingRelativePosition()\n"
    "me.IsZoomIndependent()\n"
    "dying.SetRelativeParentPosition(64, 24)\n"
    "dying.SetParentColour(#11223344)\n"
    "dying.Update(0.25)\n"
    "dying.ChangedState()\n"
    "dying.GetCurrentStateIndex()\n"
    "-- position independent 1, zoom independent 1, relative 0\n"
    "me.UpdateZoom(0.25)\n"
    "me.UpdatePosition(0.25)\n"
    "me.UpdateColour(0.25)\n"
    "moved.SetParentZoom(7, 8)\n"
    "moved.SetRelativeParentZoom(9, 10)\n"
    "me.IsPositionIndependent()\n"
    "me.IsZoomIndependent()\n"
    "moved.SetParentPosition(64, 48)\n"
    "me.IsUsingRelativePosition()\n"
    "me.IsZoomIndependent()\n"
    "moved.SetRelativeParentPosition(64, 48)\n"
    "child.GetParent()\n"
    "child.GetPositionParent()\n"
    "child.SetParentZoom(7, 8)\n"
    "child.SetRelativeParentZoom(9, 10)\n"
    "me.IsPositionIndependent()\n"
    "me.IsZoomIndependent()\n"
    "child.SetParentPosition(64, 48)\n"
    "me.IsUsingRelativePosition()\n"
    "me.IsZoomIndependent()\n"
    "child.SetRelativeParentPosition(64, 48)\n"
    "child.SetParentColour(#11223344)\n"
    "child.Update(0.25)\n"
    "child.GetDeletion()\n"
    "dying.GetParent()\n"
    "dying.GetPositionParent()\n"
    "dying.SetParentZoom(7, 8)\n"
    "dying.SetRelativeParentZoom(9, 10)\n"
    "me.IsPositionIndependent()\n"
    "me.IsZoomIndependent()\n"
    "dying.SetParentPosition(64, 48)\n"
    "me.IsUsingRelativePosition()\n"
    "me.IsZoomIndependent()\n"
    "dying.SetRelativeParentPosition(64, 48)\n"
    "dying.SetParentColour(#11223344)\n"
    "dying.Update(0.25)\n"
    "dying.ChangedState()\n"
    "dying.GetCurrentStateIndex()\n"
    "-- position independent 1, zoom independent 1, relative 1\n"
    "me.UpdateZoom(0.25)\n"
    "me.UpdatePosition(0.25)\n"
    "me.UpdateColour(0.25)\n"
    "moved.SetParentZoom(7, 8)\n"
    "moved.SetRelativeParentZoom(9, 10)\n"
    "me.IsPositionIndependent()\n"
    "me.IsZoomIndependent()\n"
    "moved.SetParentPosition(64, 48)\n"
    "me.IsUsingRelativePosition()\n"
    "me.IsZoomIndependent()\n"
    "moved.SetRelativeParentPosition(128, 96)\n"
    "child.GetParent()\n"
    "child.GetPositionParent()\n"
    "child.SetParentZoom(7, 8)\n"
    "child.SetRelativeParentZoom(9, 10)\n"
    "me.IsPositionIndependent()\n"
    "me.IsZoomIndependent()\n"
    "child.SetParentPosition(64, 48)\n"
    "me.IsUsingRelativePosition()\n"
    "me.IsZoomIndependent()\n"
    "child.SetRelativeParentPosition(128, 96)\n"
    "child.SetParentColour(#11223344)\n"
    "child.Update(0.25)\n"
    "child.GetDeletion()\n"
    "dying.GetParent()\n"
    "dying.GetPositionParent()\n"
    "dying.SetParentZoom(7, 8)\n"
    "dying.SetRelativeParentZoom(9, 10)\n"
    "me.IsPositionIndependent()\n"
    "me.IsZoomIndependent()\n"
    "dying.SetParentPosition(64, 48)\n"
    "me.IsUsingRelativePosition()\n"
    "me.IsZoomIndependent()\n"
    "dying.SetRelativeParentPosition(128, 96)\n"
    "dying.SetParentColour(#11223344)\n"
    "dying.Update(0.25)\n"
    "dying.ChangedState()\n"
    "dying.GetCurrentStateIndex()\n"
    "-- deletions\n"
    "me.UpdateZoom(0.25)\n"
    "me.UpdatePosition(0.25)\n"
    "me.UpdateColour(0.25)\n"
    "c0.GetParent()\n"
    "c0.GetPositionParent()\n"
    "c0.GetPositionParent()\n"
    "c0.IsBastardChild()\n"
    "c0.SetParentColour(#11223344)\n"
    "c0.Update(0.25)\n"
    "c0.GetDeletion()\n"
    "c1.GetParent()\n"
    "c1.GetPositionParent()\n"
    "c1.GetPositionParent()\n"
    "c1.IsBastardChild()\n"
    "c1.SetParentColour(#11223344)\n"
    "c1.Update(0.25)\n"
    "c1.GetDeletion()\n"
    "me.RemoveChild(1)\n"
    "c2.GetParent()\n"
    "c2.GetPositionParent()\n"
    "c2.GetPositionParent()\n"
    "c2.IsBastardChild()\n"
    "c2.SetParentColour(#11223344)\n"
    "c2.Update(0.25)\n"
    "c2.GetDeletion()\n"
    "c2.SetDeletion(0, 1)\n"
    "me.RemoveChild(2)\n"
    "c3.GetParent()\n"
    "c3.GetPositionParent()\n"
    "c3.GetPositionParent()\n"
    "c3.IsBastardChild()\n"
    "c3.SetParentColour(#11223344)\n"
    "c3.Update(0.25)\n"
    "c3.GetDeletion()\n"
    "c3.SetDeletion(0, 1)\n"
    "me.RemoveChild(3)\n"
    "c4.GetParent()\n"
    "c4.GetPositionParent()\n"
    "c4.GetPositionParent()\n"
    "c4.IsBastardChild()\n"
    "c4.SetParentColour(#11223344)\n"
    "c4.Update(0.25)\n"
    "c4.GetDeletion()\n"
    "me.RemoveChild(4)\n"
    "c5.GetParent()\n"
    "c5.GetPositionParent()\n"
    "c5.GetPositionParent()\n"
    "c5.IsBastardChild()\n"
    "c5.SetParentColour(#11223344)\n"
    "c5.Update(0.25)\n"
    "c5.GetDeletion()\n"
    "c6.GetParent()\n"
    "c6.GetPositionParent()\n"
    "c6.IsBastardChild()\n"
    "c6.IsBastardChild()\n"
    "-- to delete\n"
    "me.UpdateZoom(0.25)\n"
    "me.UpdatePosition(0.25)\n"
    "me.UpdateColour(0.25)\n"
    "c0.GetParent()\n"
    "c0.GetPositionParent()\n"
    "c0.GetPositionParent()\n"
    "c0.IsBastardChild()\n"
    "c0.SetParentColour(#11223344)\n"
    "c0.Update(0.25)\n"
    "c0.ChangedState()\n"
    "c0.GetCurrentStateIndex()\n"
    "c1.GetParent()\n"
    "c1.GetPositionParent()\n"
    "c1.GetPositionParent()\n"
    "c1.IsBastardChild()\n"
    "c1.SetParentColour(#11223344)\n"
    "c1.Update(0.25)\n"
    "c1.ChangedState()\n"
    "c1.GetCurrentStateIndex()\n"
    "c1.ChangeState(0)\n"
    "c1.SetParent(0)\n"
    "last reference to(c1)\n"
    "delete(count of c1)\n";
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
    g_show = argc > 1; Fill_CComponent(); Name(g_manager, "manager");
    Fill_CComponent(); g_me = Make(g_CComponent, "me"); Ui* moved = Make(g_CComponent, "moved"); Ui* child = Make(g_CComponent, "child"); Ui* dying = Make(g_CComponent, "dying");
    TreeNode* set = EmptyTree(); TreeNode* one = EmptyTree(); one->Left = one->Right = 0; one->Parent = set; set->Parent = set->Left = set->Right = one; Put(one, 0x10, moved); Put(g_me, 0x11c, set); Put(g_me, 0x120, 1L);
    static void* children[16]; static void* todelete[8]; children[0] = child; todelete[0] = dying; Vector(g_me, 0xb0, children, 1); Vector(g_me, 0xbc, todelete, 1);
    for (int i = 0; i < 500; ++i) Put(&g_ui[i], 0xd8, NewList());
    Two(0x34, 64, 48); Two(0x4c, 100, 200); Two(0x100, 1000, 2000); Two(0x74, 2, 3); Two(0x110, 0.5f, 0.25f); Two(0x7c, 7, 8); Two(0x108, 9, 10); Put(g_me, 0x94, 0x11223344L); Put(g_me, 0x30, 1.5f);
    for (int way = 0; way < 8; ++way) {
        g_position = (way & 4) != 0; g_zoom = (way & 2) != 0; g_relative = (way & 1) != 0; char b[80]; sprintf(b, "-- position independent %d, zoom independent %d, relative %d", g_position, g_zoom, g_relative); Say(b); Update(g_me, 0, 0.25f);
    }
    // deletion requests: none, all, this one, this one here (only parent / one of two / another parent's), and a child of someone else
    Say("-- deletions"); float time = AT(float, g_me, 0x30); Put(g_me, 0x120, 0L); set->Parent = 0; set->Left = set->Right = set; Vector(g_me, 0xbc, todelete, 0);
    static const long method[7] = { 0, 2, 1, 3, 3, 3, 2 }; Ui* c[7];
    for (int k = 0; k < 7; ++k) { char b[20]; sprintf(b, "c%d", k); c[k] = Make(g_CComponent, b); children[2 * k] = c[k]; Put(c[k], 0xc8, k == 6 ? moved : g_me); Put(c[k], 0xd4, method[k]); Put(c[k], 0xd8, NewList()); Put(c[k], 0xf4, 0L); }
    Append(AT(Link*, c[3], 0xd8), g_me); Append(AT(Link*, c[4], 0xd8), moved); Append(AT(Link*, c[4], 0xd8), g_me); Append(AT(Link*, c[5], 0xd8), moved);
    g_elsewhere = moved; g_quiet = true; Vector(g_me, 0xb0, children, 6); children[12] = c[6]; Vector(g_me, 0xb0, children, 7); Update(g_me, 0, 0.25f);
    // children to delete: the one that reached state 2 leaves
    Say("-- to delete"); Vector(g_me, 0xb0, children, 0); todelete[0] = c[0]; todelete[2] = c[1]; todelete[4] = c[2]; for (int j = 0; j < 3; ++j) todelete[2 * j + 1] = Count(todelete[2 * j]);
    Vector(g_me, 0xbc, todelete, 3); g_gone = c[1]; Put(c[1], 0xd4, 0L); Update(g_me, 0, 0.25f);
    if (g_show) { printf("live %d\n", g_live); return 0; }                         // with an argument: only the list of the calls
    if (Compare()) return 1;
    CHECK2(time == 3.5f && AT(void**, g_me, 0xc0) == todelete + 4 && todelete[0] == c[0] && todelete[2] == c[2]);   // time went on in every call, the middle one is out of the list
    if (g_live != 0) { printf("FAIL: %d strings are left\n", g_live); return 1; }
    puts("00531ec0_TEST PASS");
    return 0;
}
