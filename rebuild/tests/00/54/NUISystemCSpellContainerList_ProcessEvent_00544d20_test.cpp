// Behaviour test for 0x00544D20 NUISystem::CSpellContainerList::ProcessEvent(EEvent), linked with the row's object: nothing before the input delay is over; back, the list events, the two turns (also over the ends, with
// the marker moving along), assigning and taking away a spell, each with its actions and the new input time.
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
static void* g_CSpellContainerList[200];
static void* g_CSpellContainer[200];
static void* g_CSprite[200];
static void** Kind(const char* name) { if (!strncmp(name, "UI_SPELL_TEMPLATE", 17)) return g_CSprite; return g_CComponent; }
static Ui* g_list; static bool g_exclusive = true; static long g_slot = -1;
extern "C" void __fastcall ProcessEvent(void* self, int, long event);
static void Send(long event, long index, float time, float last) { char b[60]; sprintf(b, "-- event %ld at spell %ld", event, index); Say(b); Put(g_list, 0x160, index); Put(g_list, 0x30, time); Put(g_list, 0x15c, last); ProcessEvent((char*)g_list + 4, 0, event); }
// stand-ins: outside functions first, then the class-table slots
extern "C" void* __fastcall M0_CCountedPointer(Counted* self, int, void* data) { self->Data = data; self->Info = data ? Count(data) : 0; return self; }
extern "C" void* __fastcall M1_CCountedPointer(Counted* self, int, void* data) { self->Data = data; self->Info = data ? Count(data) : 0; return self; }
extern "C" void* __fastcall M2_CAction(long* self) { self[0] = -1; self[1] = (long)NewList(); self[2] = (long)NewList(); return self; }
extern "C" void* __fastcall M3_CCharString(CStr* self, int, const char* text, long length) { new (self) CStr(text, length); return self; }
extern "C" void __fastcall M4_CCountedPointer(Counted* self) { if (self->Info && --*self->Info == 0) Dropped(self->Data); self->Data = 0; self->Info = 0; }
extern "C" void __fastcall M5_CCountedPointer(Counted* self) { if (self->Info && --*self->Info == 0) Dropped(self->Data); self->Data = 0; self->Info = 0; }
extern "C" void __fastcall M6_CCharString(CStr* self) { self->~CStr(); }
extern "C" void* __fastcall M9_CreateComponent(void* self, int, const CStr& name, bool b) { Ui* u = Make(Kind(Text(name)), Text(name)); B(self, "CreateComponent"); Q(name); N(b); E(); return u; }
extern "C" void* __fastcall M10_GetInstance() { return g_manager; }
extern "C" void __fastcall M11_push_back(Link** self, int, void* const& value) { Append(*self, value); }
static void __fastcall V0_ChangePositionDelta(void* self, int, const float* a0, float a1, bool a2) { B(self, "ChangePositionDelta"); F(a0[0]); F(a0[1]); F(a1); N(a2); E(); }
static void* __fastcall V1_GetChildren(void* self, int) { B(self, "GetChildren");  return (void*)E(); }
static void* __fastcall V2_GetTargetPosition(void* self, int, void* r) { B(self, "GetTargetPosition");  long v = E(); ((float*)r)[0] = v ? ((float*)v)[0] : 0; ((float*)r)[1] = v ? ((float*)v)[1] : 0; return r; }
static void __fastcall V3_SetEvent(void* self, int, long a0) { B(self, "SetEvent"); N(a0); E(); }
static void __fastcall V4_RemoveExclusiveObserver(void* self, int, void* a0) { B(self, "RemoveExclusiveObserver"); I(a0); E(); }
static void* __fastcall V5_GetExclusiveObserver(void* self, int) { B(self, "GetExclusiveObserver");  return (void*)E(); }
static void __fastcall V6_Action(void* self, int, void** a0) { B(self, "Action"); Act((long*)*a0); E(); }
static void __fastcall V7_HideSpellSelectionChild(void* self, int) { B(self, "HideSpellSelectionChild");  E(); }
static void __fastcall V8_ScrollUp(void* self, int) { B(self, "ScrollUp");  E(); }
static void __fastcall V9_ScrollDown(void* self, int) { B(self, "ScrollDown");  E(); }
static long __fastcall V10_AssignSpell(void* self, int, void** a0, long a1) { B(self, "AssignSpell"); I(*a0); N(a1); return E(); }
static void __fastcall V11_UnAssignSpell(void* self, int, long a0) { B(self, "UnAssignSpell"); N(a0); E(); }
static void __fastcall V12_AcceptAssignments(void* self, int) { B(self, "AcceptAssignments");  E(); }
static void* __fastcall V13_GetBaseSpells(void* self, int) { B(self, "GetBaseSpells");  return (void*)E(); }
static void __fastcall V14_SetGraphicIndex(void* self, int, long a0) { B(self, "SetGraphicIndex"); N(a0); E(); }
static void Fill_CComponent() { for (int i = 0; i < 200; ++i) g_CComponent[i] = (void*)UnusedSlot; g_CComponent[0] = (void*)Destroy; g_CComponent[0x80 / 4] = (void*)V0_ChangePositionDelta; g_CComponent[0xd4 / 4] = (void*)V1_GetChildren; g_CComponent[0xdc / 4] = (void*)V2_GetTargetPosition; }
static void Fill_CManager() { for (int i = 0; i < 200; ++i) g_CManager[i] = (void*)UnusedSlot; g_CManager[0] = (void*)Destroy; g_CManager[0x0 / 4] = (void*)V3_SetEvent; g_CManager[0x10 / 4] = (void*)V4_RemoveExclusiveObserver; g_CManager[0x1c / 4] = (void*)V5_GetExclusiveObserver; g_CManager[0x38 / 4] = (void*)V6_Action; }
static void Fill_CSpellContainerList() { for (int i = 0; i < 200; ++i) g_CSpellContainerList[i] = (void*)UnusedSlot; g_CSpellContainerList[0] = (void*)Destroy; g_CSpellContainerList[0x80 / 4] = (void*)V0_ChangePositionDelta; g_CSpellContainerList[0xd4 / 4] = (void*)V1_GetChildren; g_CSpellContainerList[0xdc / 4] = (void*)V2_GetTargetPosition; g_CSpellContainerList[0x248 / 4] = (void*)V7_HideSpellSelectionChild; g_CSpellContainerList[0x25c / 4] = (void*)V8_ScrollUp; g_CSpellContainerList[0x260 / 4] = (void*)V9_ScrollDown; }
static void Fill_CSpellContainer() { for (int i = 0; i < 200; ++i) g_CSpellContainer[i] = (void*)UnusedSlot; g_CSpellContainer[0] = (void*)Destroy; g_CSpellContainer[0x80 / 4] = (void*)V0_ChangePositionDelta; g_CSpellContainer[0xd4 / 4] = (void*)V1_GetChildren; g_CSpellContainer[0xdc / 4] = (void*)V2_GetTargetPosition; g_CSpellContainer[0x23c / 4] = (void*)V10_AssignSpell; g_CSpellContainer[0x240 / 4] = (void*)V11_UnAssignSpell; g_CSpellContainer[0x248 / 4] = (void*)V12_AcceptAssignments; g_CSpellContainer[0x250 / 4] = (void*)V13_GetBaseSpells; }
static void Fill_CSprite() { for (int i = 0; i < 200; ++i) g_CSprite[i] = (void*)UnusedSlot; g_CSprite[0] = (void*)Destroy; g_CSprite[0x80 / 4] = (void*)V0_ChangePositionDelta; g_CSprite[0xd4 / 4] = (void*)V1_GetChildren; g_CSprite[0xdc / 4] = (void*)V2_GetTargetPosition; g_CSprite[0x244 / 4] = (void*)V14_SetGraphicIndex; }
#pragma comment(linker, "/alternatename:??0?$CCountedPointer@VCAction@NUISystem@@@@QAE@PAVCAction@NUISystem@@@Z=@M0_CCountedPointer@12")
#pragma comment(linker, "/alternatename:??0?$CCountedPointer@VCComponent@NUISystem@@@@QAE@PAVCComponent@NUISystem@@@Z=@M1_CCountedPointer@12")
#pragma comment(linker, "/alternatename:??0CAction@NUISystem@@QAE@XZ=@M2_CAction@4")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@M3_CCharString@16")
#pragma comment(linker, "/alternatename:??1?$CCountedPointer@VCAction@NUISystem@@@@QAE@XZ=@M4_CCountedPointer@4")
#pragma comment(linker, "/alternatename:??1?$CCountedPointer@VCComponent@NUISystem@@@@QAE@XZ=@M5_CCountedPointer@4")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@M6_CCharString@4")
#pragma comment(linker, "/alternatename:?CreateComponent@CManager@NUISystem@@QAEPAVCComponent@2@ABVCCharString@@_N@Z=@M9_CreateComponent@16")
#pragma comment(linker, "/alternatename:?GetInstance@CManager@NUISystem@@SIPAV12@XZ=@M10_GetInstance@0")
#pragma comment(linker, "/alternatename:?push_back@?$list@PAVCActionParam@NUISystem@@V?$allocator@PAVCActionParam@NUISystem@@@std@@@std@@QAEXABQAVCActionParam@NUISystem@@@Z=@M11_push_back@12")
#pragma comment(linker, "/alternatename:@ProcessEvent@12=?ProcessEvent@CSpellContainerList@NUISystem@@UAEXW4EEvent@2@@Z")
extern "C" void __fastcall ProcessEvent(void* self, int, long event);
static long Answer(const char* call)
{
    if (Is(call, "GetExclusiveObserver")) return g_exclusive ? (long)g_list + 4 : 0;
    if (Is(call, "GetChildren")) return (long)Self(call) + 0xb0;
    if (Is(call, "GetTargetPosition")) return (long)Self(call) + 0x3c;
    if (Is(call, "AssignSpell")) return g_slot;
    if (Is(call, "GetBaseSpells")) { static char spells[4 * 8]; static char* vector[3] = { spells, spells + 32, spells + 32 }; return (long)vector; }       // four spells a container
    return 0;
}
static const char g_expected[] =
    "-- event 2 at spell 0\n"
    "-- event 5 at spell 0\n"
    "manager.GetExclusiveObserver()\n"
    "-- event 5 at spell 0\n"
    "manager.GetExclusiveObserver()\n"
    "manager.RemoveExclusiveObserver(list+4)\n"
    "manager.SetEvent(5)\n"
    "list.HideSpellSelectionChild()\n"
    "a.AcceptAssignments()\n"
    "b.AcceptAssignments()\n"
    "new(16)\n"
    "manager.Action(new1{211})\n"
    "last reference to(new1)\n"
    "-- event 2 at spell 0\n"
    "manager.GetExclusiveObserver()\n"
    "manager.RemoveExclusiveObserver(list+4)\n"
    "manager.SetEvent(5)\n"
    "list.HideSpellSelectionChild()\n"
    "a.AcceptAssignments()\n"
    "b.AcceptAssignments()\n"
    "new(16)\n"
    "manager.Action(new2{211})\n"
    "last reference to(new2)\n"
    "-- event 16 at spell 0\n"
    "list.ScrollDown()\n"
    "-- event 17 at spell 0\n"
    "list.ScrollUp()\n"
    "-- event 3 at spell 0\n"
    "-- event 14 at spell 2\n"
    "-- event 14 at spell 0\n"
    "b.GetChildren()\n"
    "-- event 14 at spell 0\n"
    "b.GetChildren()\n"
    "b.GetChildren()\n"
    "b.GetChildren()\n"
    "s0.GetTargetPosition()\n"
    "s2.GetTargetPosition()\n"
    "marker.ChangePositionDelta(40, 2, 0.2, 0)\n"
    "-- event 15 at spell 2\n"
    "b.GetChildren()\n"
    "b.GetChildren()\n"
    "b.GetChildren()\n"
    "s2.GetTargetPosition()\n"
    "s0.GetTargetPosition()\n"
    "marker.ChangePositionDelta(-40, -2, 0.2, 0)\n"
    "-- event 15 at spell 0\n"
    "b.GetChildren()\n"
    "b.GetChildren()\n"
    "b.GetChildren()\n"
    "s0.GetTargetPosition()\n"
    "s1.GetTargetPosition()\n"
    "marker.ChangePositionDelta(10, 1, 0.2, 0)\n"
    "-- event 18 at spell 1\n"
    "manager.CreateComponent('UI_SPELL_TEMPLATE', 0)\n"
    "UI_SPELL_TEMPLATE.SetGraphicIndex(55)\n"
    "b.AssignSpell(UI_SPELL_TEMPLATE, 1)\n"
    "new(16)\n"
    "new(12)\n"
    "b.GetBaseSpells()\n"
    "manager.Action(new3{209 5:1})\n"
    "last reference to(new3)\n"
    "last reference to(UI_SPELL_TEMPLATE)\n"
    "-- event 18 at spell 1\n"
    "manager.CreateComponent('UI_SPELL_TEMPLATE', 0)\n"
    "UI_SPELL_TEMPLATE#2.SetGraphicIndex(55)\n"
    "a.AssignSpell(UI_SPELL_TEMPLATE#2, 1)\n"
    "new(16)\n"
    "new(12)\n"
    "a.GetBaseSpells()\n"
    "manager.Action(new5{210 5:6})\n"
    "last reference to(new5)\n"
    "new(16)\n"
    "new(12)\n"
    "a.GetBaseSpells()\n"
    "manager.Action(new7{209 5:5})\n"
    "last reference to(new7)\n"
    "last reference to(UI_SPELL_TEMPLATE#2)\n"
    "-- event 19 at spell 2\n"
    "a.UnAssignSpell(2)\n"
    "new(16)\n"
    "new(12)\n"
    "a.GetBaseSpells()\n"
    "manager.Action(new9{210 5:6})\n"
    "last reference to(new9)\n";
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
    g_show = argc > 1; Fill_CComponent(); Fill_CManager(); Fill_CSpellContainerList(); Fill_CSpellContainer(); Fill_CSprite(); Name(g_manager, "manager");
    Put(g_manager, 0, (void*)g_CManager); g_list = Make(g_CSpellContainerList, "list"); Ui* a = Make(g_CSpellContainer, "a"); Ui* b = Make(g_CSpellContainer, "b"); Ui* marker = Make(g_CComponent, "marker");
    static void* containers[2]; containers[0] = a; containers[1] = b; Put(g_list, 0x170, (void*)containers); Put(g_list, 0x174, (void*)(containers + 2)); Put(g_list, 0x178, (void*)(containers + 2));
    static void* spells[6]; for (int i = 0; i < 3; ++i) { char n[10]; sprintf(n, "s%d", i); Ui* s = Make(g_CComponent, n); spells[2 * i] = s; Put(s, 0x3c, 10.0f * i * i); Put(s, 0x40, 1.0f * i); }
    Put(b, 0xb0, (void*)spells); Put(b, 0xb4, (void*)(spells + 6)); Put(g_list, 0x164, 1L); Put(g_list, 0x17c, 55L); Put(g_list, 0x1a4, 0.5f);
    Send(2, 0, 1.25f, 1);  CHECK2(AT(float, g_list, 0x15c) == 1.0f);                                             // the delay is not over
    g_exclusive = false; Send(5, 0, 2, 1); CHECK2(AT(float, g_list, 0x15c) == 1.0f); g_exclusive = true; Send(5, 0, 2, 1); Send(2, 0, 2, 1);
    Send(16, 0, 2, 1); Send(17, 0, 2, 1); Send(3, 0, 2, 1); CHECK2(AT(float, g_list, 0x15c) == 1.0f);             // an event of others
    Send(14, 2, 2, 1); CHECK2(AT(long, g_list, 0x160) == 1); Send(14, 0, 2, 1); CHECK2(AT(long, g_list, 0x160) == 2);
    Put(g_list, 0x168, (void*)marker); Send(14, 0, 2, 1); CHECK2(AT(long, g_list, 0x160) == 2); Send(15, 2, 2, 1); CHECK2(AT(long, g_list, 0x160) == 0); Send(15, 0, 2, 1); CHECK2(AT(long, g_list, 0x160) == 1);
    Send(18, 1, 2, 1); g_slot = 2; Put(g_list, 0x164, 0L); Send(18, 1, 2, 1); Send(19, 2, 2, 1);
    if (g_show) { printf("live %d\n", g_live); return 0; }                         // with an argument: only the list of the calls
    if (Compare()) return 1;
    CHECK2(AT(float, g_list, 0x15c) == 2.0f);
    if (g_live != 0) { printf("FAIL: %d strings are left\n", g_live); return 1; }
    puts("00544d20_TEST PASS");
    return 0;
}
