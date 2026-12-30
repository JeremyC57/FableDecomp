// Behaviour test for 0x005A6CA1 CTCInventoryTrade::AddBuyItemToListPC(...), linked with the row's object: an item for sale, one the hero already has, one he cannot pay, one out of stock, one without room and a special
// case; each with its entry, its actions with their parameters, the entry in ItemsToBuy and the way it goes into the list.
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
static void* g_CMenuEntry[200];
static void* g_CManager[200];
static void* g_CList[200];
static void** Kind(const char* name) { if (!strncmp(name, "entry", 5)) return g_CMenuEntry; return g_CComponent; }
struct SComponent { long Type; void* Component; };
static char g_thing[0xc0];                                                                                  // type bits of the components +0x20, their map +0x44
static void Give(char* thing, long type, SComponent* map, int count) { thing[0x20 + type / 8] |= 1 << (type & 7); Put(thing, 0x44, map); Put(thing, 0x48, map + count); }
extern "C" { void* PMainGameComponent; }
static void* g_trade; static bool g_have, g_affordable, g_space, g_special;
extern "C" bool __fastcall AddBuyItemToListPC(void* self, int, void* frame, long item, long quantity, void* list, void* viewport, bool dynamic);
static void Buy(bool have, bool affordable, bool space, bool special, long quantity, bool dynamic)
{
    char b[120]; sprintf(b, "-- has it %d, can pay %d, has room %d, special case %d, %ld of them, dynamic %d", have, affordable, space, special, quantity, dynamic); Say(b);
    g_have = have; g_affordable = affordable; g_space = space; g_special = special; static Ui* frame = Make(g_CComponent, "frame"); static Ui* list = Make(g_CList, "list"); static Ui* viewport = Make(g_CComponent, "viewport");
    Say(AddBuyItemToListPC(g_trade, 0, frame, 77, quantity, list, viewport, dynamic) ? "can be bought" : "cannot be bought");
}
// stand-ins: outside functions first, then the class-table slots
extern "C" void* __fastcall M0_CCountedPointer(Counted* self, int, void* data) { self->Data = data; self->Info = data ? Count(data) : 0; return self; }
extern "C" void* __fastcall M1_CAction(long* self) { self[0] = -1; self[1] = (long)NewList(); self[2] = (long)NewList(); return self; }
extern "C" void* __fastcall M2_CActionParamString(long* self, int, const CWide& value) { self[1] = 4; new (self + 2) CWide(value); return self; }
extern "C" void* __fastcall M3_CCharString(CStr* self, int, const char* text, long length) { new (self) CStr(text, length); return self; }
extern "C" void* __fastcall M4_CWideString(CWide* self, int, const wchar_t* text) { new (self) CWide(text); return self; }
extern "C" void __fastcall M5_CCharString(CStr* self) { self->~CStr(); }
extern "C" void __fastcall M6_CWideString(CWide* self) { self->~CWide(); }
extern "C" void __fastcall M9_AddParam(long* self, int, void* param, Counted& action) { Append((Link*)self[1], param); if (action.Data != self) Say("FAIL: another action"); }
extern "C" bool __fastcall M10_AlreadyHaveSpecial(void* self, int, long a0) { B(self, "AlreadyHaveSpecial"); N(a0); return E() != 0; }
extern "C" void* __fastcall M11_CreateMenuEntryComponent(void* self, int, const CWide& text, float a, float b, const CStr& c, float d, CStr e, float f, CStr g) { Ui* u = Make(Kind("entry"), "entry"); B(self, "CreateMenuEntryComponent"); Q(text); F(a); F(b); Q(c); F(d); Q(e); F(f); Q(g); E(); return u; }
extern "C" void* __fastcall M12_GetInstance() { return g_manager; }
extern "C" long __fastcall M13_GetInventoryType(long a0) { B("CTCInventoryItem::GetInventoryType"); N(a0); return E(); }
extern "C" void* __fastcall M14_GetMainPlayer(void* self, int) { B(self, "GetMainPlayer");  return (void*)E(); }
extern "C" bool __fastcall M15_IsItemAffordable(void* self, int, long a0, long a1) { B(self, "IsItemAffordable"); N(a0); N(a1); return E() != 0; }
extern "C" bool __fastcall M16_IsSpaceInInventoryForItem(void* self, int, long a0) { B(self, "IsSpaceInInventoryForItem"); N(a0); return E() != 0; }
extern "C" bool __fastcall M17_IsSpecialCase(void* self, int, long a0) { B(self, "IsSpecialCase"); N(a0); return E() != 0; }
extern "C" void* __fastcall M19_PeekPControlledCreature(void* self, int) { B(self, "PeekPControlledCreature");  return (void*)E(); }
extern "C" void __fastcall M20_ReleaseData(Counted* self) { if (self->Info && --*self->Info == 0) Dropped(self->Data); self->Data = 0; self->Info = 0; }
extern "C" void __fastcall M21_ReleaseData(Counted* self) { if (self->Info && --*self->Info == 0) Dropped(self->Data); self->Data = 0; self->Info = 0; }
extern "C" void __fastcall M22_Reset(Counted* self, int, void* data) { if (self->Info && --*self->Info == 0) Dropped(self->Data); self->Data = data; self->Info = data ? Count(data) : 0; }
extern "C" void* __fastcall M23_insert_unique(void* self, int, void* r, long* pair) { B("ItemsToBuy.insert"); if (self != (char*)g_trade + 0x144) P("FAIL"); I((void*)pair[0]); N(pair[1]); N(pair[2]); E(); return r; }
static void __fastcall V0_AddActionOnSelected(void* self, int, void** a0) { B(self, "AddActionOnSelected"); Act((long*)*a0); E(); }
static void __fastcall V1_AddActionOnBack(void* self, int, void** a0) { B(self, "AddActionOnBack"); Act((long*)*a0); E(); }
static void __fastcall V2_AddPreAction(void* self, int, void** a0) { B(self, "AddPreAction"); Act((long*)*a0); E(); }
static void __fastcall V3_MakeUnavailable(void* self, int) { B(self, "MakeUnavailable");  E(); }
static void __fastcall V4_AddUIActionParam(void* self, int, long* a0) { B(self, "AddUIActionParam"); C(); Param(a0); E(); }
static void __fastcall V5_AddActionOnUnselected(void* self, int, void** a0) { B(self, "AddActionOnUnselected"); Act((long*)*a0); E(); }
static void __fastcall V6_AddActionOnVisible(void* self, int, void** a0) { B(self, "AddActionOnVisible"); Act((long*)*a0); E(); }
static void __fastcall V7_AddScrollingChildAndSetOffsets(void* self, int, void** a0) { B(self, "AddScrollingChildAndSetOffsets"); I(*a0); E(); }
static void __fastcall V8_AddScrollingChildDynamicallyAndSetOffsets(void* self, int, void** a0) { B(self, "AddScrollingChildDynamicallyAndSetOffsets"); I(*a0); E(); }
static void Fill_CComponent() { for (int i = 0; i < 200; ++i) g_CComponent[i] = (void*)UnusedSlot; g_CComponent[0] = (void*)Destroy; g_CComponent[0x10c / 4] = (void*)V0_AddActionOnSelected; g_CComponent[0x110 / 4] = (void*)V1_AddActionOnBack; g_CComponent[0x114 / 4] = (void*)V2_AddPreAction; g_CComponent[0x170 / 4] = (void*)V3_MakeUnavailable; }
static void Fill_CMenuEntry() { for (int i = 0; i < 200; ++i) g_CMenuEntry[i] = (void*)UnusedSlot; g_CMenuEntry[0] = (void*)Destroy; g_CMenuEntry[0x10c / 4] = (void*)V0_AddActionOnSelected; g_CMenuEntry[0x110 / 4] = (void*)V1_AddActionOnBack; g_CMenuEntry[0x114 / 4] = (void*)V2_AddPreAction; g_CMenuEntry[0x170 / 4] = (void*)V3_MakeUnavailable; g_CMenuEntry[0x25c / 4] = (void*)V4_AddUIActionParam; g_CMenuEntry[0x260 / 4] = (void*)V5_AddActionOnUnselected; g_CMenuEntry[0x264 / 4] = (void*)V6_AddActionOnVisible; }
static void Fill_CManager() { for (int i = 0; i < 200; ++i) g_CManager[i] = (void*)UnusedSlot; g_CManager[0] = (void*)Destroy; g_CManager[0x6c / 4] = (void*)V4_AddUIActionParam; }
static void Fill_CList() { for (int i = 0; i < 200; ++i) g_CList[i] = (void*)UnusedSlot; g_CList[0] = (void*)Destroy; g_CList[0x10c / 4] = (void*)V0_AddActionOnSelected; g_CList[0x110 / 4] = (void*)V1_AddActionOnBack; g_CList[0x114 / 4] = (void*)V2_AddPreAction; g_CList[0x170 / 4] = (void*)V3_MakeUnavailable; g_CList[0x260 / 4] = (void*)V7_AddScrollingChildAndSetOffsets; g_CList[0x264 / 4] = (void*)V8_AddScrollingChildDynamicallyAndSetOffsets; }
#pragma comment(linker, "/alternatename:??0?$CCountedPointer@VCAction@NUISystem@@@@QAE@PAVCAction@NUISystem@@@Z=@M0_CCountedPointer@12")
#pragma comment(linker, "/alternatename:??0CAction@NUISystem@@QAE@XZ=@M1_CAction@4")
#pragma comment(linker, "/alternatename:??0CActionParamString@NUISystem@@QAE@AAVCWideString@@@Z=@M2_CActionParamString@12")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@M3_CCharString@16")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@PBG@Z=@M4_CWideString@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@M5_CCharString@4")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=@M6_CWideString@4")
#pragma comment(linker, "/alternatename:?AddParam@CAction@NUISystem@@QAEXPAVCActionParam@2@AAV?$CCountedPointer@VCAction@NUISystem@@@@@Z=@M9_AddParam@16")
#pragma comment(linker, "/alternatename:?AlreadyHaveSpecial@CTCInventoryTrade@@AAE_NJ@Z=@M10_AlreadyHaveSpecial@12")
#pragma comment(linker, "/alternatename:?CreateMenuEntryComponent@CManager@NUISystem@@QAEPAVCComponent@2@ABVCWideString@@MMABVCCharString@@MV5@MV5@@Z=@M11_CreateMenuEntryComponent@40")
#pragma comment(linker, "/alternatename:?GetInstance@CManager@NUISystem@@SIPAV12@XZ=@M12_GetInstance@0")
#pragma comment(linker, "/alternatename:?GetInventoryType@CTCInventoryItem@@SI?AW4ETCInterfaceType@@J@Z=@M13_GetInventoryType@4")
#pragma comment(linker, "/alternatename:?GetMainPlayer@CPlayerManager@@QBEABVCPlayer@@XZ=@M14_GetMainPlayer@8")
#pragma comment(linker, "/alternatename:?IsItemAffordable@CTCInventoryTrade@@QAE_NJJ@Z=@M15_IsItemAffordable@16")
#pragma comment(linker, "/alternatename:?IsSpaceInInventoryForItem@CTCInventoryBase@NInventory@@QBE_NJ@Z=@M16_IsSpaceInInventoryForItem@12")
#pragma comment(linker, "/alternatename:?IsSpecialCase@CTCInventoryTrade@@QAE_NJ@Z=@M17_IsSpecialCase@12")
#pragma comment(linker, "/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_PMainGameComponent")
#pragma comment(linker, "/alternatename:?PeekPControlledCreature@CPlayer@@QBEPBVCThingPlayerCreature@@XZ=@M19_PeekPControlledCreature@8")
#pragma comment(linker, "/alternatename:?ReleaseData@?$CCountedPointer@VCAction@NUISystem@@@@QAEXXZ=@M20_ReleaseData@4")
#pragma comment(linker, "/alternatename:?ReleaseData@?$CCountedPointer@VCComponent@NUISystem@@@@QAEXXZ=@M21_ReleaseData@4")
#pragma comment(linker, "/alternatename:?Reset@?$CCountedPointer@VCComponent@NUISystem@@@@QAEXPAVCComponent@NUISystem@@@Z=@M22_Reset@12")
#pragma comment(linker, "/alternatename:?insert_unique@?$_Rb_tree@PAVCComponent@NUISystem@@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@U?$_Select1st@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@@4@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@@4@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@U?$_Nonconst_traits@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@@2@@std@@_N@2@ABU?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@2@@Z=@M23_insert_unique@16")
#pragma comment(linker, "/alternatename:@AddBuyItemToListPC@32=?AddBuyItemToListPC@CTCInventoryTrade@@QAE_NPAVCComponent@NUISystem@@JJPAVCList@3@PAVCViewport@3@_N@Z")
extern "C" bool __fastcall AddBuyItemToListPC(void* self, int, void* frame, long item, long quantity, void* list, void* viewport, bool dynamic);
static long Answer(const char* call)
{
    if (strstr(call, "PeekPControlledCreature(")) return (long)g_thing;
    if (strstr(call, "GetMainPlayer(")) return (long)g_thing;
    if (strstr(call, "GetInventoryType(")) return 20;
    if (Is(call, "AlreadyHaveSpecial")) return g_have;
    if (Is(call, "IsItemAffordable")) return g_affordable;
    if (Is(call, "IsSpaceInInventoryForItem")) return g_space;
    if (Is(call, "IsSpecialCase")) return g_special;
    return 0;
}
static const char g_expected[] =
    "-- has it 0, can pay 1, has room 1, special case 0, 3 of them, dynamic 0\n"
    "?.GetMainPlayer()\n"
    "?.PeekPControlledCreature()\n"
    "CTCInventoryItem::GetInventoryType(77)\n"
    "trade.AlreadyHaveSpecial(77)\n"
    "trade.IsItemAffordable(77, 1)\n"
    "inventory.IsSpaceInInventoryForItem(77)\n"
    "manager.CreateMenuEntryComponent(L'INVALID NAME', 0, 1, 'PC_MENU_ENTRY_BRANCH_TEMPLATE', 0, '', 0, 'PC_BUTTON_BASTARD')\n"
    "trade.IsSpecialCase(77)\n"
    "ItemsToBuy.insert(entry, 77, 3)\n"
    "new(16)\n"
    "new(12)\n"
    "new(12)\n"
    "entry.AddActionOnSelected(new1{2000 3:77 entry+24 4:PC_MODEL frame+24})\n"
    "new(16)\n"
    "entry.AddActionOnUnselected(new4{2015 entry+24})\n"
    "new(16)\n"
    "new(12)\n"
    "entry.AddActionOnSelected(new5{2009 3:77 viewport+24 entry+24 frame+24})\n"
    "new(16)\n"
    "entry.AddActionOnUnselected(new7{2021 entry+24})\n"
    "new(16)\n"
    "new(12)\n"
    "entry.AddPreAction(new8{2010 3:77 entry+24})\n"
    "new(16)\n"
    "entry.AddActionOnUnselected(new10{2022 entry+24})\n"
    "new(16)\n"
    "new(12)\n"
    "new(12)\n"
    "entry.AddActionOnVisible(new11{2006 3:77 entry+24 3:3})\n"
    "entry.AddUIActionParam(entry+24)\n"
    "list.AddScrollingChildAndSetOffsets(entry)\n"
    "last reference to(new11)\n"
    "last reference to(new10)\n"
    "last reference to(new8)\n"
    "last reference to(new7)\n"
    "last reference to(new5)\n"
    "last reference to(new4)\n"
    "last reference to(new1)\n"
    "last reference to(entry)\n"
    "can be bought\n"
    "-- has it 1, can pay 1, has room 1, special case 0, 3 of them, dynamic 1\n"
    "?.GetMainPlayer()\n"
    "?.PeekPControlledCreature()\n"
    "CTCInventoryItem::GetInventoryType(77)\n"
    "trade.AlreadyHaveSpecial(77)\n"
    "trade.IsItemAffordable(77, 1)\n"
    "inventory.IsSpaceInInventoryForItem(77)\n"
    "manager.CreateMenuEntryComponent(L'INVALID NAME', 0, 1, 'PC_MENU_ENTRY_TEMPLATE', 0, '', 0, 'PC_BUTTON_BASTARD')\n"
    "entry#2.MakeUnavailable()\n"
    "trade.IsSpecialCase(77)\n"
    "ItemsToBuy.insert(entry#2, 77, 3)\n"
    "new(16)\n"
    "new(12)\n"
    "new(12)\n"
    "entry#2.AddActionOnSelected(new14{2000 3:77 entry#2+24 4:PC_MODEL frame+24})\n"
    "new(16)\n"
    "entry#2.AddActionOnUnselected(new17{2015 entry#2+24})\n"
    "new(16)\n"
    "new(12)\n"
    "entry#2.AddActionOnSelected(new18{2009 3:77 viewport+24 entry#2+24 frame+24})\n"
    "new(16)\n"
    "entry#2.AddActionOnUnselected(new20{2021 entry#2+24})\n"
    "new(16)\n"
    "new(12)\n"
    "entry#2.AddPreAction(new21{2010 3:77 entry#2+24})\n"
    "new(16)\n"
    "entry#2.AddActionOnUnselected(new23{2022 entry#2+24})\n"
    "new(16)\n"
    "new(12)\n"
    "new(12)\n"
    "entry#2.AddActionOnVisible(new24{2006 3:77 entry#2+24 3:3})\n"
    "entry#2.AddUIActionParam(entry#2+24)\n"
    "list.AddScrollingChildDynamicallyAndSetOffsets(entry#2)\n"
    "last reference to(new24)\n"
    "last reference to(new23)\n"
    "last reference to(new21)\n"
    "last reference to(new20)\n"
    "last reference to(new18)\n"
    "last reference to(new17)\n"
    "last reference to(new14)\n"
    "last reference to(entry#2)\n"
    "cannot be bought\n"
    "-- has it 0, can pay 0, has room 1, special case 0, 3 of them, dynamic 0\n"
    "?.GetMainPlayer()\n"
    "?.PeekPControlledCreature()\n"
    "CTCInventoryItem::GetInventoryType(77)\n"
    "trade.AlreadyHaveSpecial(77)\n"
    "trade.IsItemAffordable(77, 1)\n"
    "manager.CreateMenuEntryComponent(L'INVALID NAME', 0, 1, 'PC_MENU_ENTRY_TEMPLATE', 0, '', 0, 'PC_BUTTON_BASTARD')\n"
    "entry#3.MakeUnavailable()\n"
    "trade.IsSpecialCase(77)\n"
    "ItemsToBuy.insert(entry#3, 77, 3)\n"
    "new(16)\n"
    "new(12)\n"
    "new(12)\n"
    "entry#3.AddActionOnSelected(new27{2000 3:77 entry#3+24 4:PC_MODEL frame+24})\n"
    "new(16)\n"
    "entry#3.AddActionOnUnselected(new30{2015 entry#3+24})\n"
    "new(16)\n"
    "new(12)\n"
    "entry#3.AddActionOnSelected(new31{2009 3:77 viewport+24 entry#3+24 frame+24})\n"
    "new(16)\n"
    "entry#3.AddActionOnUnselected(new33{2021 entry#3+24})\n"
    "new(16)\n"
    "new(12)\n"
    "entry#3.AddPreAction(new34{2010 3:77 entry#3+24})\n"
    "new(16)\n"
    "entry#3.AddActionOnUnselected(new36{2022 entry#3+24})\n"
    "new(16)\n"
    "new(12)\n"
    "new(12)\n"
    "entry#3.AddActionOnVisible(new37{2006 3:77 entry#3+24 3:3})\n"
    "entry#3.AddUIActionParam(entry#3+24)\n"
    "list.AddScrollingChildAndSetOffsets(entry#3)\n"
    "last reference to(new37)\n"
    "last reference to(new36)\n"
    "last reference to(new34)\n"
    "last reference to(new33)\n"
    "last reference to(new31)\n"
    "last reference to(new30)\n"
    "last reference to(new27)\n"
    "last reference to(entry#3)\n"
    "cannot be bought\n"
    "-- has it 0, can pay 1, has room 1, special case 0, 0 of them, dynamic 0\n"
    "?.GetMainPlayer()\n"
    "?.PeekPControlledCreature()\n"
    "CTCInventoryItem::GetInventoryType(77)\n"
    "trade.AlreadyHaveSpecial(77)\n"
    "trade.IsItemAffordable(77, 1)\n"
    "inventory.IsSpaceInInventoryForItem(77)\n"
    "manager.CreateMenuEntryComponent(L'INVALID NAME', 0, 1, 'PC_MENU_ENTRY_TEMPLATE', 0, '', 0, 'PC_BUTTON_BASTARD')\n"
    "entry#4.MakeUnavailable()\n"
    "trade.IsSpecialCase(77)\n"
    "ItemsToBuy.insert(entry#4, 77, 0)\n"
    "new(16)\n"
    "new(12)\n"
    "new(12)\n"
    "entry#4.AddActionOnSelected(new40{2000 3:77 entry#4+24 4:PC_MODEL frame+24})\n"
    "new(16)\n"
    "entry#4.AddActionOnUnselected(new43{2015 entry#4+24})\n"
    "new(16)\n"
    "new(12)\n"
    "entry#4.AddActionOnSelected(new44{2009 3:77 viewport+24 entry#4+24 frame+24})\n"
    "new(16)\n"
    "entry#4.AddActionOnUnselected(new46{2021 entry#4+24})\n"
    "new(16)\n"
    "new(12)\n"
    "entry#4.AddPreAction(new47{2010 3:77 entry#4+24})\n"
    "new(16)\n"
    "entry#4.AddActionOnUnselected(new49{2022 entry#4+24})\n"
    "new(16)\n"
    "new(12)\n"
    "new(12)\n"
    "entry#4.AddActionOnVisible(new50{2006 3:77 entry#4+24 3:0})\n"
    "entry#4.AddUIActionParam(entry#4+24)\n"
    "list.AddScrollingChildAndSetOffsets(entry#4)\n"
    "last reference to(new50)\n"
    "last reference to(new49)\n"
    "last reference to(new47)\n"
    "last reference to(new46)\n"
    "last reference to(new44)\n"
    "last reference to(new43)\n"
    "last reference to(new40)\n"
    "last reference to(entry#4)\n"
    "cannot be bought\n"
    "-- has it 0, can pay 1, has room 0, special case 0, 3 of them, dynamic 0\n"
    "?.GetMainPlayer()\n"
    "?.PeekPControlledCreature()\n"
    "CTCInventoryItem::GetInventoryType(77)\n"
    "trade.AlreadyHaveSpecial(77)\n"
    "trade.IsItemAffordable(77, 1)\n"
    "inventory.IsSpaceInInventoryForItem(77)\n"
    "trade.IsSpecialCase(77)\n"
    "manager.CreateMenuEntryComponent(L'INVALID NAME', 0, 1, 'PC_MENU_ENTRY_TEMPLATE', 0, '', 0, 'PC_BUTTON_BASTARD')\n"
    "entry#5.MakeUnavailable()\n"
    "trade.IsSpecialCase(77)\n"
    "ItemsToBuy.insert(entry#5, 77, 3)\n"
    "new(16)\n"
    "new(12)\n"
    "new(12)\n"
    "entry#5.AddActionOnSelected(new53{2000 3:77 entry#5+24 4:PC_MODEL frame+24})\n"
    "new(16)\n"
    "entry#5.AddActionOnUnselected(new56{2015 entry#5+24})\n"
    "new(16)\n"
    "new(12)\n"
    "entry#5.AddActionOnSelected(new57{2009 3:77 viewport+24 entry#5+24 frame+24})\n"
    "new(16)\n"
    "entry#5.AddActionOnUnselected(new59{2021 entry#5+24})\n"
    "new(16)\n"
    "new(12)\n"
    "entry#5.AddPreAction(new60{2010 3:77 entry#5+24})\n"
    "new(16)\n"
    "entry#5.AddActionOnUnselected(new62{2022 entry#5+24})\n"
    "new(16)\n"
    "new(12)\n"
    "new(12)\n"
    "entry#5.AddActionOnVisible(new63{2006 3:77 entry#5+24 3:3})\n"
    "entry#5.AddUIActionParam(entry#5+24)\n"
    "list.AddScrollingChildAndSetOffsets(entry#5)\n"
    "last reference to(new63)\n"
    "last reference to(new62)\n"
    "last reference to(new60)\n"
    "last reference to(new59)\n"
    "last reference to(new57)\n"
    "last reference to(new56)\n"
    "last reference to(new53)\n"
    "last reference to(entry#5)\n"
    "cannot be bought\n"
    "-- has it 0, can pay 1, has room 0, special case 1, 3 of them, dynamic 1\n"
    "?.GetMainPlayer()\n"
    "?.PeekPControlledCreature()\n"
    "CTCInventoryItem::GetInventoryType(77)\n"
    "trade.AlreadyHaveSpecial(77)\n"
    "trade.IsItemAffordable(77, 1)\n"
    "inventory.IsSpaceInInventoryForItem(77)\n"
    "trade.IsSpecialCase(77)\n"
    "manager.CreateMenuEntryComponent(L'INVALID NAME', 0, 1, 'PC_MENU_ENTRY_BRANCH_TEMPLATE', 0, '', 0, 'PC_BUTTON_BASTARD')\n"
    "trade.IsSpecialCase(77)\n"
    "new(16)\n"
    "entry#6.AddActionOnBack(new66{302})\n"
    "last reference to(new66)\n"
    "ItemsToBuy.insert(entry#6, 77, 3)\n"
    "new(16)\n"
    "new(12)\n"
    "new(12)\n"
    "entry#6.AddActionOnSelected(new67{2000 3:77 entry#6+24 4:PC_MODEL frame+24})\n"
    "new(16)\n"
    "entry#6.AddActionOnUnselected(new70{2015 entry#6+24})\n"
    "new(16)\n"
    "new(12)\n"
    "entry#6.AddActionOnSelected(new71{2009 3:77 viewport+24 entry#6+24 frame+24})\n"
    "new(16)\n"
    "entry#6.AddActionOnUnselected(new73{2021 entry#6+24})\n"
    "new(16)\n"
    "new(12)\n"
    "entry#6.AddPreAction(new74{2010 3:77 entry#6+24})\n"
    "new(16)\n"
    "entry#6.AddActionOnUnselected(new76{2022 entry#6+24})\n"
    "new(16)\n"
    "new(12)\n"
    "new(12)\n"
    "entry#6.AddActionOnVisible(new77{2006 3:77 entry#6+24 3:3})\n"
    "entry#6.AddUIActionParam(entry#6+24)\n"
    "list.AddScrollingChildDynamicallyAndSetOffsets(entry#6)\n"
    "last reference to(new77)\n"
    "last reference to(new76)\n"
    "last reference to(new74)\n"
    "last reference to(new73)\n"
    "last reference to(new71)\n"
    "last reference to(new70)\n"
    "last reference to(new67)\n"
    "last reference to(entry#6)\n"
    "can be bought\n";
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
    g_show = argc > 1; Fill_CComponent(); Fill_CMenuEntry(); Fill_CManager(); Fill_CList(); Name(g_manager, "manager");
    Put(g_manager, 0, (void*)g_CManager); g_trade = calloc(1, 0x240); Name(g_trade, "trade"); static char game[0x40]; Put(game, 0x1c, 1L); PMainGameComponent = game;
    static SComponent map[1]; map[0].Type = 20; map[0].Component = Make(g_CComponent, "inventory"); Give(g_thing, 20, map, 1);
    Buy(false, true, true, false, 3, false); Buy(true, true, true, false, 3, true); Buy(false, false, true, false, 3, false); Buy(false, true, true, false, 0, false); Buy(false, true, false, false, 3, false); Buy(false, true, false, true, 3, true);
    if (g_show) { printf("live %d\n", g_live); return 0; }                         // with an argument: only the list of the calls
    if (Compare()) return 1;
    if (g_live != 6) { printf("FAIL: %d strings are left\n", g_live); return 1; }
    puts("005a6ca1_TEST PASS");
    return 0;
}
