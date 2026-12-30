// Behaviour test for 0x004B5500 CQuestManager::LoadGameState(CStringParser&), linked with the row's object: a text with every part (cards of both kinds, things alive, dead and unknown, saved text, quests, disabled names, screens), then a text with none, then one with empty parts.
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
static char g_manager[0x100];

struct TreeNode { long Black; TreeNode* Parent; TreeNode* Left; TreeNode* Right; };
static TreeNode* EmptyTree() { TreeNode* h = (TreeNode*)calloc(1, 64); h->Left = h->Right = h; return h; }                 // the header of an empty map or set
#define AS(T, p, at) (*(T*)((char*)(p) + (at)))
extern "C" { void* g_day; void* g_night; bool g_enabled = true; Counted g_sections; }
static char g_mgr[0xb4], g_world[0x198], g_map[4], g_messages[4], g_interface[4], g_infos[4], g_section[4]; static void* g_worldTable[60];
static CStr* NewStr(const char* t) { CStr* s = (CStr*)calloc(1, sizeof(CStr)); new (s) CStr(t); --g_live; return s; }
static bool Less(const CStr& a, const CStr& b) { return strcmp(Text(a), Text(b)) < 0; }                         // the sets of names: nodes with the name at +10
static TreeNode* Bound(TreeNode* h, const CStr& key, bool upper) { TreeNode* best = h; for (TreeNode* n = h->Parent; n; ) if (upper ? Less(key, AS(CStr, n, 0x10)) : !Less(AS(CStr, n, 0x10), key)) { best = n; n = n->Left; } else n = n->Right; return best; }
static TreeNode* PutIn(TreeNode** set, const CStr& value)
{
    TreeNode* h = *set; TreeNode* up = h; TreeNode* n = h->Parent; bool left = true; while (n) { up = n; left = Less(value, AS(CStr, n, 0x10)); n = left ? n->Left : n->Right; }
    TreeNode* z = (TreeNode*)calloc(1, 64); z->Black = 1; z->Parent = up; new ((char*)z + 0x10) CStr(value); Put(set, 4, AT(long, set, 4) + 1);
    if (up == h) h->Parent = h->Left = h->Right = z; else if (left) { up->Left = z; if (up == h->Left) h->Left = z; } else { up->Right = z; if (up == h->Right) h->Right = z; }
    return z;
}
static void Walk(TreeNode* n, void (*each)(const CStr&)) { if (!n) return; Walk(n->Left, each); each(AS(CStr, n, 0x10)); Walk(n->Right, each); }
static void WriteName(const CStr& s) { Q(s); }
static const CStr* g_gone; static TreeNode** g_to; static void Keep(const CStr& s) { if (&s != g_gone) PutIn(g_to, s); }
static void TakeOut(TreeNode** set, TreeNode* node) { TreeNode* h = *set; TreeNode* old = h->Parent; h->Parent = 0; h->Left = h->Right = h; Put(set, 4, 0L); int live = g_live; g_gone = (CStr*)((char*)node + 0x10); g_to = set; Walk(old, Keep); g_live = live - 1; }
static const char* g_file = "";                                                                             // the text the parser reads
static void Space() { while (*g_file == ' ') ++g_file; }
static const char* Token(const char* stop) { static char b[4][200]; static int k = 0; char* t = b[k++ & 3]; int n = strcspn(g_file, stop); memcpy(t, g_file, n); t[n] = 0; g_file += n; return t; }
struct CDataFake { void** Table; }; static void* g_dataTable[3]; static CDataFake g_masterData = { g_dataTable };
static void __fastcall Init(void* self) { B(self, "Init"); E(); }
static void* __fastcall AllocData() { B("AllocData"); E(); return &g_masterData; }
static char g_scripts[4][4]; static int g_script = 0;
static void* __fastcall AllocScript(void* data, void* world) { B("AllocScript"); I(data); I(world); E(); static const char* n[4] = { "script0", "script1", "script2", "script3" }; Name(g_scripts[g_script], n[g_script]); return g_scripts[g_script++]; }
static char* Info(const char* name, bool master) { char* i = (char*)calloc(1, 0x14); Put(i, 0, (void*)AllocScript); Put(i, 4, (void*)AllocData); Put(i, 8, NewStr(name)->Data); i[0x10] = master; char b[30]; sprintf(b, "info of %s", name); Name(i, b); return i; }
static char* g_hero; static char* g_guild; static char g_things[3][0x100];
static void* __fastcall GetThingManager(void* self) { return (void*)"things"; }
static void* __fastcall GetWorldMap(void* self) { return g_map; }
static void Start()
{
    for (int i = 0; i < 60; ++i) g_worldTable[i] = (void*)UnusedSlot; g_worldTable[3] = (void*)GetThingManager; g_worldTable[12] = (void*)GetWorldMap; Put(g_world, 0, (void*)g_worldTable); Put(g_world, 0x38, (void*)g_interface); Put(g_world, 0x60, (void*)g_messages);
    Name(g_mgr, "quests"); Name(g_map, "map"); Name(g_messages, "messages"); Name(g_interface, "interface"); Name(g_infos, "infos"); Name(g_section, "sections"); Name(&g_masterData, "masterData"); g_dataTable[0] = g_dataTable[1] = (void*)UnusedSlot; g_dataTable[2] = (void*)Init;
    g_day = NewStr("DAY")->Data; g_night = NewStr("NIGHT")->Data; g_sections.Data = g_section; g_sections.Info = Count(g_section); Name(g_sections.Info, "count of sections");
    Put(g_mgr, 0x7c, (void*)g_world); Put(g_mgr, 0x78, (void*)g_infos); Put(g_mgr, 0x84, 70L); static const int lists[7] = { 0x38, 0x3c, 0x58, 0x5c, 0x60, 0x68, 0x6c }; for (int j = 0; j < 7; ++j) Put(g_mgr, lists[j], NewList()); Put(g_mgr, 0x9c, EmptyTree());
    static void* persist[2][3]; persist[0][0] = persist[0][1] = NewStr("Guild")->Data; persist[0][2] = NewStr("guild script")->Data; persist[1][0] = persist[1][1] = NewStr("Plain")->Data; persist[1][2] = NewStr("plain script")->Data; Put(g_mgr, 0x0c, (void*)persist); Put(g_mgr, 0x10, (void*)(persist + 2)); Put(g_mgr, 0x14, (void*)(persist + 2));
    g_hero = Info("Hero", true); g_guild = Info("Guild", false); static const char* t[3] = { "thing0", "thing1", "dead" }; for (int k = 0; k < 3; ++k) Name(g_things[k], t[k]); g_things[2][0x91] = 1;
}
static void Walk0(const char* name, int at) { B(name); Walk(AT(TreeNode*, g_mgr, at)->Parent, WriteName); E(); }
static void State()
{
    char b[500]; Link* h = AT(Link*, g_mgr, 0x38); for (Link* n = h->Next; n != h; n = n->Next) { char* q = (char*)n->Value; sprintf(b, "   quest %ld '%s': %s, script %s, data %s, %s%sreferences %ld", AT(long, q, 0), Text(AS(CStr, q, 0x30)), Id(AT(void*, q, 4)), Id(AT(void*, q, 8)), Id(AT(void*, q, 0x28)), q[0x24] ? "persistent, " : "", q[0x25] ? "with resources, " : "", *(long*)n[1].Next); Say(b); }
    Walk0("waiting", 0x9c);
    h = AT(Link*, g_mgr, 0x58); for (Link* c = h->Next; c != h; c = c->Next) { char* q = (char*)&c->Value; sprintf(b, "   card '%s' '%s' %d %ld", Text(AS(CStr, q, 0)), Text(AS(CStr, q, 4)), q[8], AT(long, q, 0x0c)); Say(b); }
    static const char* names[2] = { "active", "completed" }; for (int i = 0; i < 2; ++i) { h = AT(Link*, g_mgr, 0x5c + 4 * i); for (Link* t = h->Next; t != h; t = t->Next) { sprintf(b, "   %s %s", names[i], Id((void*)t[1].Next)); Say(b); } }
    static const char* vectors[2] = { "disabled", "between" }; for (int j = 0; j < 2; ++j) for (CStr* s = AT(CStr*, g_mgr, 0x40 + 12 * j); s != AT(CStr*, g_mgr, 0x44 + 12 * j); ++s) { sprintf(b, "   %s '%s'", vectors[j], Text(*s)); Say(b); }
    sprintf(b, "   next id %ld, frame %ld, cards need updating %d, between %ld", AT(long, g_mgr, 0x84), AT(long, g_mgr, 0x64), g_mgr[0x8f], AT(long, g_mgr, 0x98)); Say(b);
}
// stand-ins: outside functions first, then the class-table slots
extern "C" void* __fastcall M0_CActiveQuest(char* self, int, long id, const CStr& name, void* info, void* script, void* data, bool loaded) { Name(self, "quest"); B("CActiveQuest"); N(id); Q(name); I(info); I(script); I(data); N(loaded); E(); Put(self, 0, id); Put(self, 4, info); Put(self, 8, script); Put(self, 0x0c, script ? Count(script) : 0); self[0x24] = 1; self[0x25] = loaded; Put(self, 0x28, data); new (self + 0x30) CStr(name); return self; }
extern "C" void* __fastcall M1_CBaseIntelligentPointer(void** self) { self[1] = 0; return self; }
extern "C" void* __fastcall M2_CCharString(CStr* self, int, const CStr& other) { new (self) CStr(other); return self; }
extern "C" void* __fastcall M3_CCharString(CStr* self, int, const char* text, long length) { new (self) CStr(text, length); return self; }
extern "C" void* __fastcall M4_CCharString(CStr* self) { new (self) CStr(""); return self; }
extern "C" void __fastcall M5_CCodeSectionManager(void* self, int) { B(self, "CCodeSectionManager");  E(); }
extern "C" void __fastcall M6_CActiveQuest(char* self) { B(self, "~CActiveQuest"); E(); }
extern "C" void __fastcall M7_CBaseIntelligentPointer(void** self) { self[1] = 0; }
extern "C" void __fastcall M8_CCharString(CStr* self) { self->~CStr(); }
extern "C" void* __fastcall M11_operator(CStr* self, int, const CStr& other) { self->Data = other.Data; return self; }
extern "C" bool __fastcall M12_operator(const TText<char>* self, int, const char* text) { return strcmp(self->Text, text) == 0; }
extern "C" bool __fastcall M13_operator(const CStr* self, int, const char* text) { return strcmp(Text(*self), text) != 0; }
extern "C" void* __fastcall M14_operator(void* r, const CStr& a, const CStr& b) { char t[200]; strcpy(t, Text(a)); strcat(t, Text(b)); new (r) CStr(t); return r; }
extern "C" void* __fastcall M15_operator(void* r, const CStr& a, const char* b) { char t[200]; strcpy(t, Text(a)); strcat(t, b); new (r) CStr(t); return r; }
extern "C" void __fastcall M16_Activate(void* self, int) { B(self, "Activate");  E(); }
extern "C" void* __fastcall M17_AddMessage(void* self, int, long a0, long a1, const float* a2, void* a3, void* a4, float a5, float a6, long a7) { B(self, "AddMessage"); N(a0); N(a1); F(a2[0]); F(a2[1]); F(a2[2]); I(a3); I(a4); F(a5); F(a6); N(a7); return (void*)E(); }
extern "C" void __fastcall M19_DisplayProgress(const CStr& a0, float a1, bool a2, bool a3) { B("NProgressDisplay::DisplayProgress"); Q(a0); F(a1); N(a2); N(a3); E(); }
extern "C" long __fastcall M20_GetFrame(void) { B("CWorld::GetFrame");  return E(); }
extern "C" long __fastcall M21_GetHandleFromLongName(void* self, int, CStr a0) { B(self, "GetHandleFromLongName"); Q(a0); return E(); }
extern "C" long __fastcall M22_GetIndexFromRegisteredQuest(void* self, int, const CStr& a0) { B(self, "GetIndexFromRegisteredQuest"); Q(a0); return E(); }
extern "C" void* __fastcall M23_GetMasterScriptDataForScript(void* self, int, void* a0) { B(self, "GetMasterScriptDataForScript"); I(a0); return (void*)E(); }
extern "C" void* __fastcall M24_GetPItem(void** self) { return self[1]; }
extern "C" void* __fastcall M25_GetPScriptInfo(void* self, int, const CStr& a0) { B(self, "GetPScriptInfo"); Q(a0); return (void*)E(); }
extern "C" void* __fastcall M26_GetPThingWithUID(void* self, int, unsigned __int64 id) { B(self, "GetPThingWithUID"); N((long)id); E(); return id == 11 ? g_things[0] : id == 12 ? g_things[1] : id == 13 ? g_things[2] : 0; }
extern "C" bool __fastcall M27_IsQuestActive(void* self, int, const CStr& a0) { B(self, "IsQuestActive"); Q(a0); return E() != 0; }
extern "C" bool __fastcall M28_IsQuestRegistered(void* self, int, const CStr& a0) { B(self, "IsQuestRegistered"); Q(a0); return E() != 0; }
extern "C" bool __fastcall M29_IsSectionRegisteredLongName(void* self, int, CStr a0) { B(self, "IsSectionRegisteredLongName"); Q(a0); return E() != 0; }
extern "C" void __fastcall M30_LoadFromGameStateScript(void* self, int, const CStr& a0) { B(self, "LoadFromGameStateScript"); Q(a0); E(); }
extern "C" void __fastcall M31_LoadGameState(void* self, int, const CStr& a0) { B(self, "LoadGameState"); Q(a0); E(); }
extern "C" void __fastcall M32_LoadMasterScriptDataFromGameState(void* self, int, void* a0, const CStr& a1) { B(self, "LoadMasterScriptDataFromGameState"); I(a0); Q(a1); E(); }
extern "C" void __fastcall M33_LoadSection(void* self, int, long a0) { B(self, "LoadSection"); N(a0); E(); }
extern "C" void __fastcall M34_LoadThingsWithSectionNames(void* self, int, TreeNode** names, long type) { B(self, "LoadThingsWithSectionNames"); Walk((*names)->Parent, WriteName); N(type); E(); }
extern "C" long __fastcall M37_ReadAsInteger(void*) { Space(); return atoi(Token(" ,")); }
extern "C" void* __fastcall M38_ReadAsString(void*, int, void* r) { Space(); return new (r) CStr(Token(" ,")); }
extern "C" void* __fastcall M39_ReadAsStringUntilString(void*, int, void* r, const CStr& end) { const char* e = strstr(g_file, Text(end)); long n = e - g_file; const char* s = g_file; g_file = e; return new (r) CStr(s, n); }
extern "C" void* __fastcall M40_ReadAsStringUntilWhitespace(void*, int, void* r) { return new (r) CStr(Token(" ")); }
extern "C" unsigned __int64 __fastcall M41_ReadAsUHUGE(void*) { Space(); return _atoi64(Token(" ")); }
extern "C" bool __fastcall M42_ReadNextItemAsQuotedString(void*, int, CStr& s) { if (*g_file != 34) return false; ++g_file; char q[2] = { 34, 0 }; CStr v(Token(q)); s.Data = v.Data; ++g_file; return true; }
extern "C" unsigned __int64 __fastcall M43_RemapUIDForSerialisation(void* self, int, bool a, bool b, unsigned long c, unsigned __int64 id) { B(self, "RemapUIDForSerialisation"); N(a); N(b); N(c); char t[30]; sprintf(t, "%I64u", id); C(); P(t); E(); return id == (unsigned __int64)1 << 33 ? 11 : id + 10; }
extern "C" void __fastcall M44_SetInLimbo(void* self, int, bool a0) { B(self, "SetInLimbo"); N(a0); E(); }
extern "C" void __fastcall M45_SetPItem(void** self, int, void* item) { self[1] = item; }
extern "C" bool __fastcall M46_SkipPastNextItemIfIs(void*, int, const CStr& s) { size_t n = strlen(Text(s)); if (strncmp(g_file, Text(s), n)) return false; g_file += n; return true; }
extern "C" bool __fastcall M47_SkipPastString(void*, int, const CStr& s) { B("SkipPastString"); Q(s); E(); const char* at = strstr(g_file, Text(s)); if (!at) return false; g_file = at + strlen(Text(s)); return true; }
extern "C" long __fastcall M48_SkipWhitespace(void*) { Space(); return 0; }
extern "C" void __fastcall M49_UpdateNavMaps(void* self, int, TreeNode** names, long type) { B(self, "UpdateNavMaps"); Walk((*names)->Parent, WriteName); N(type); E(); }
extern "C" void* __fastcall M50__M_insert(TreeNode** self, int, void** r, void*, void*, const CStr& value, void*) { *r = PutIn(self, value); return r; }
extern "C" void* __fastcall M51__M_lower_bound(TreeNode** self, int, const CStr& key) { return Bound(*self, key, false); }
extern "C" void* __fastcall M52__M_upper_bound(TreeNode** self, int, const CStr& key) { return Bound(*self, key, true); }
extern "C" void __fastcall M53_clear(Link** self) { (*self)->Next = (*self)->Prev = *self; }
extern "C" void __fastcall M54_clear(Link** self) { (*self)->Next = (*self)->Prev = *self; }
extern "C" void __fastcall M55_clear(Link** self) { (*self)->Next = (*self)->Prev = *self; }
extern "C" void __fastcall M56_clear(Link** self) { (*self)->Next = (*self)->Prev = *self; }
extern "C" void __fastcall M57_erase(TreeNode** self, int, TreeNode* first, TreeNode* last) { if (first == last) return; TreeNode* l = Bound(*self, AS(CStr, first, 0x10), true); if (l != last) Say("FAIL: more than one"); TakeOut(self, first); }
extern "C" void* __fastcall M58_erase(CStr** self, int, CStr* first, CStr* last) { if (first != self[0] || last != self[1]) Say("FAIL: not all"); for (CStr* p = first; p != last; ++p) p->~CStr(); self[1] = first; return first; }

#pragma comment(linker, "/alternatename:??0CActiveQuest@CQuestManager@@QAE@JABVCCharString@@ABVCScriptInfo@@PAVCScriptBase@@PAVCScriptDataBase@@_N@Z=@M0_CActiveQuest@32")
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@M1_CBaseIntelligentPointer@4")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@M2_CCharString@12")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@M3_CCharString@16")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=@M4_CCharString@4")
#pragma comment(linker, "/alternatename:??0CCodeSectionManager@@QAE@XZ=@M5_CCodeSectionManager@8")
#pragma comment(linker, "/alternatename:??1CActiveQuest@CQuestManager@@QAE@XZ=@M6_CActiveQuest@4")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@M7_CBaseIntelligentPointer@4")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@M8_CCharString@4")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=@M11_operator@12")
#pragma comment(linker, "/alternatename:??8?$CBasicString@D@@QBE_NPBD@Z=@M12_operator@12")
#pragma comment(linker, "/alternatename:??9CCharString@@QBE_NPBD@Z=@M13_operator@12")
#pragma comment(linker, "/alternatename:??H@YI?AVCCharString@@ABV0@0@Z=@M14_operator@12")
#pragma comment(linker, "/alternatename:??H@YI?AVCCharString@@ABV0@PBD@Z=@M15_operator@12")
#pragma comment(linker, "/alternatename:?Activate@CScriptBase@@QAEXXZ=@M16_Activate@8")
#pragma comment(linker, "/alternatename:?AddMessage@CMessageEventManager@@QAEPAVCMessageEvent@@W4EMessageEventType@@KABVC3DVector@@PAVCThing@@2MMJ@Z=@M17_AddMessage@40")
#pragma comment(linker, "/alternatename:?DAY_ONLY_SUFFIX@CTCDayOrNightOnlySupport@@2VCCharString@@B=_g_day")
#pragma comment(linker, "/alternatename:?DisplayProgress@NProgressDisplay@@YIXABVCCharString@@M_N1@Z=@M19_DisplayProgress@16")
#pragma comment(linker, "/alternatename:?GetFrame@CWorld@@SIJXZ=@M20_GetFrame@0")
#pragma comment(linker, "/alternatename:?GetHandleFromLongName@CCodeSectionManager@@QAEKVCCharString@@@Z=@M21_GetHandleFromLongName@12")
#pragma comment(linker, "/alternatename:?GetIndexFromRegisteredQuest@CQuestManager@@QBEJABVCCharString@@@Z=@M22_GetIndexFromRegisteredQuest@12")
#pragma comment(linker, "/alternatename:?GetMasterScriptDataForScript@CQuestManager@@AAEPAVCScriptDataBase@@ABVCScriptInfo@@@Z=@M23_GetMasterScriptDataForScript@12")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@M24_GetPItem@4")
#pragma comment(linker, "/alternatename:?GetPScriptInfo@CScriptInfoManager@@QAEPAVCScriptInfo@@ABVCCharString@@@Z=@M25_GetPScriptInfo@12")
#pragma comment(linker, "/alternatename:?GetPThingWithUID@CThingManager@@QAEPAVCThing@@_K@Z=@M26_GetPThingWithUID@16")
#pragma comment(linker, "/alternatename:?IsQuestActive@CQuestManager@@QBE_NABVCCharString@@@Z=@M27_IsQuestActive@12")
#pragma comment(linker, "/alternatename:?IsQuestRegistered@CQuestManager@@QBE_NABVCCharString@@@Z=@M28_IsQuestRegistered@12")
#pragma comment(linker, "/alternatename:?IsSectionRegisteredLongName@CCodeSectionManager@@QAE_NVCCharString@@@Z=@M29_IsSectionRegisteredLongName@12")
#pragma comment(linker, "/alternatename:?LoadFromGameStateScript@CRuntimeQuestPersistence@NQuestManager@@QAEXAAVCCharString@@@Z=@M30_LoadFromGameStateScript@12")
#pragma comment(linker, "/alternatename:?LoadGameState@CScriptBase@@QAEXABVCCharString@@@Z=@M31_LoadGameState@12")
#pragma comment(linker, "/alternatename:?LoadMasterScriptDataFromGameState@CQuestManager@@AAEXAAVCScriptDataBase@@ABVCCharString@@@Z=@M32_LoadMasterScriptDataFromGameState@16")
#pragma comment(linker, "/alternatename:?LoadSection@CCodeSectionManager@@QAEXK@Z=@M33_LoadSection@12")
#pragma comment(linker, "/alternatename:?LoadThingsWithSectionNames@CWorldMap@@QAEXABV?$set@VCCharString@@U?$less@VCCharString@@@std@@V?$allocator@VCCharString@@@3@@std@@W4ELoadType@1@@Z=@M34_LoadThingsWithSectionNames@16")
#pragma comment(linker, "/alternatename:?NIGHT_ONLY_SUFFIX@CTCDayOrNightOnlySupport@@2VCCharString@@B=_g_night")
#pragma comment(linker, "/alternatename:?PClass@?$CTBaseSingleton@VCCodeSectionManager@@@@0V?$CCountedPointer@VCCodeSectionManager@@@@A=_g_sections")
#pragma comment(linker, "/alternatename:?ReadAsInteger@CStringParser@@QAEJXZ=@M37_ReadAsInteger@4")
#pragma comment(linker, "/alternatename:?ReadAsString@CStringParser@@QAE?AVCCharString@@XZ=@M38_ReadAsString@12")
#pragma comment(linker, "/alternatename:?ReadAsStringUntilString@CStringParser@@QAE?AVCCharString@@ABV2@@Z=@M39_ReadAsStringUntilString@16")
#pragma comment(linker, "/alternatename:?ReadAsStringUntilWhitespace@CStringParser@@QAE?AVCCharString@@XZ=@M40_ReadAsStringUntilWhitespace@12")
#pragma comment(linker, "/alternatename:?ReadAsUHUGE@CStringParser@@QAE_KXZ=@M41_ReadAsUHUGE@4")
#pragma comment(linker, "/alternatename:?ReadNextItemAsQuotedString@CStringParser@@QAE_NAAVCCharString@@@Z=@M42_ReadNextItemAsQuotedString@12")
#pragma comment(linker, "/alternatename:?RemapUIDForSerialisation@CThingManager@@QBE_K_N0K_K@Z=@M43_RemapUIDForSerialisation@28")
#pragma comment(linker, "/alternatename:?SetInLimbo@CThing@@QAEX_N@Z=@M44_SetInLimbo@12")
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@M45_SetPItem@12")
#pragma comment(linker, "/alternatename:?SkipPastNextItemIfIs@CStringParser@@QAE_NABVCCharString@@@Z=@M46_SkipPastNextItemIfIs@12")
#pragma comment(linker, "/alternatename:?SkipPastString@CStringParser@@QAE_NABVCCharString@@@Z=@M47_SkipPastString@12")
#pragma comment(linker, "/alternatename:?SkipWhitespace@CStringParser@@QAEJXZ=@M48_SkipWhitespace@4")
#pragma comment(linker, "/alternatename:?UpdateNavMaps@CWorldMap@@QAEXABV?$set@VCCharString@@U?$less@VCCharString@@@std@@V?$allocator@VCCharString@@@3@@std@@W4ELoadType@1@@Z=@M49_UpdateNavMaps@16")
#pragma comment(linker, "/alternatename:?_M_insert@?$_Rb_tree@VCCharString@@V1@U?$_Identity@VCCharString@@@std@@U?$less@VCCharString@@@3@V?$allocator@VCCharString@@@3@@std@@AAE?AU?$_Rb_tree_iterator@VCCharString@@U?$_Nonconst_traits@VCCharString@@@std@@@2@PAU_Rb_tree_node_base@2@0ABVCCharString@@0@Z=@M50__M_insert@28")
#pragma comment(linker, "/alternatename:?_M_lower_bound@?$_Rb_tree@VCCharString@@V1@U?$_Identity@VCCharString@@@std@@U?$less@VCCharString@@@3@V?$allocator@VCCharString@@@3@@std@@ABEPAU?$_Rb_tree_node@VCCharString@@@2@ABVCCharString@@@Z=@M51__M_lower_bound@12")
#pragma comment(linker, "/alternatename:?_M_upper_bound@?$_Rb_tree@VCCharString@@V1@U?$_Identity@VCCharString@@@std@@U?$less@VCCharString@@@3@V?$allocator@VCCharString@@@3@@std@@ABEPAU?$_Rb_tree_node@VCCharString@@@2@ABVCCharString@@@Z=@M52__M_upper_bound@12")
#pragma comment(linker, "/alternatename:?clear@?$_List_base@U?$pair@VCCharString@@K@std@@V?$allocator@U?$pair@VCCharString@@K@std@@@2@@std@@QAEXXZ=@M53_clear@4")
#pragma comment(linker, "/alternatename:?clear@?$_List_base@V?$CIntelligentPointer@VCThing@@@@V?$allocator@V?$CIntelligentPointer@VCThing@@@@@std@@@std@@QAEXXZ=@M54_clear@4")
#pragma comment(linker, "/alternatename:?clear@?$_List_base@VCBoast@CQuestManager@@V?$allocator@VCBoast@CQuestManager@@@std@@@std@@QAEXXZ=@M55_clear@4")
#pragma comment(linker, "/alternatename:?clear@?$_List_base@VCQuestCard@CQuestManager@@V?$allocator@VCQuestCard@CQuestManager@@@std@@@std@@QAEXXZ=@M56_clear@4")
#pragma comment(linker, "/alternatename:?erase@?$_Rb_tree@VCCharString@@V1@U?$_Identity@VCCharString@@@std@@U?$less@VCCharString@@@3@V?$allocator@VCCharString@@@3@@std@@QAEXU?$_Rb_tree_iterator@VCCharString@@U?$_Nonconst_traits@VCCharString@@@std@@@2@0@Z=@M57_erase@16")
#pragma comment(linker, "/alternatename:?erase@?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@QAEPAVCCharString@@PAV3@0@Z=@M58_erase@16")
#pragma comment(linker, "/alternatename:?g_QuestScriptsEnabled@@3_NA=_g_enabled")
#pragma comment(linker, "/alternatename:@LoadGameState@12=?LoadGameState@CQuestManager@@QAEXAAVCStringParser@@@Z")
extern "C" void __fastcall LoadGameState(void* self, int, const void* parser);
static long Answer(const char* call)
{
    if (strstr(call, "IsQuestActive(")) return strstr(call, "Active'") != 0;
    if (strstr(call, "IsQuestRegistered(")) return strstr(call, "Unknown") == 0;
    if (strstr(call, "IsSectionRegisteredLongName(")) return strstr(call, "Guild") != 0;
    if (strstr(call, "GetHandleFromLongName(")) return 9;
    if (strstr(call, "GetPScriptInfo(")) return strstr(call, "Hero") ? (long)g_hero : strstr(call, "Guild") ? (long)g_guild : 0;
    if (strstr(call, "GetMasterScriptDataForScript(")) return (long)"guildData";
    if (strstr(call, "GetIndexFromRegisteredQuest(")) return 31;
    if (strstr(call, "GetFrame(")) return 4321;
    return 0;
}
static const char g_expected[] =
    "CWorld::GetFrame()\n"
    "SkipPastString('START_QUEST_CARDS')\n"
    "SkipPastString('START_ACTIVE_QUEST_CARDS')\n"
    "?.RemapUIDForSerialisation(0, 1, 0, 8589934592)\n"
    "?.GetPThingWithUID(11)\n"
    "thing0.SetInLimbo(1)\n"
    "?.RemapUIDForSerialisation(0, 1, 0, 3)\n"
    "?.GetPThingWithUID(13)\n"
    "?.RemapUIDForSerialisation(0, 1, 0, 4)\n"
    "?.GetPThingWithUID(14)\n"
    "?.RemapUIDForSerialisation(0, 1, 0, 2)\n"
    "?.GetPThingWithUID(12)\n"
    "thing1.SetInLimbo(1)\n"
    "SkipPastString('START_SAVED_QUESTS')\n"
    "?.LoadFromGameStateScript(' saved text ')\n"
    "SkipPastString('END_SAVED_QUESTS')\n"
    "SkipPastString('START_ACTIVE_QUESTS')\n"
    "NProgressDisplay::DisplayProgress('QuestManager: Activate Quest', -1, 0, 0)\n"
    "quests.IsQuestRegistered('Hero')\n"
    "infos.GetPScriptInfo('Hero')\n"
    "NProgressDisplay::DisplayProgress('QuestManager: Activate Quest', -1, 0, 0)\n"
    "quests.IsQuestRegistered('Plain')\n"
    "infos.GetPScriptInfo('Plain')\n"
    "quests.IsQuestActive('Hero')\n"
    "sections.IsSectionRegisteredLongName('Hero')\n"
    "quests.IsQuestActive('Plain')\n"
    "sections.IsSectionRegisteredLongName('Plain')\n"
    "map.LoadThingsWithSectionNames('Hero', 'Plain', 0)\n"
    "map.UpdateNavMaps('Hero', 'Plain', 0)\n"
    "quests.IsQuestActive('Hero')\n"
    "AllocData()\n"
    "masterData.Init()\n"
    "quests.LoadMasterScriptDataFromGameState(masterData, 'Hero')\n"
    "AllocScript(masterData, interface)\n"
    "new(52)\n"
    "CActiveQuest(70, 'Hero', info of Hero, script0, masterData, 1)\n"
    "new(12)\n"
    "script0.Activate()\n"
    "quests.GetIndexFromRegisteredQuest('Hero')\n"
    "messages.AddMessage(55, 50, 0, 0, 0, 0, 0, 0, 0, 31)\n"
    "quests.IsQuestActive('Plain')\n"
    "new(52)\n"
    "new(12)\n"
    "SkipPastString('START_COMPLETED_QUESTS')\n"
    "?.RemapUIDForSerialisation(0, 1, 0, 2)\n"
    "?.GetPThingWithUID(12)\n"
    "thing1.SetInLimbo(1)\n"
    "SkipPastString('START_CG_DISABLED_QUESTS')\n"
    "SkipPastString('BETWEEN_START_AND_END_SCREEN_QUESTS')\n"
    "SkipPastString('NumberOfQuestsBetweenStartAndFinishScreens')\n"
    "   quest 70 'Hero': info of Hero, script script0, data masterData, persistent, with resources, references 1\n"
    "   quest 71 'Plain': 0, script 0, data 0, persistent, with resources, references 1\n"
    "waiting()\n"
    "   card 'FEAT_DEF' 'FeatScript' 0 17\n"
    "   card 'CARD_HERO' 'HeroScript' 1 -1\n"
    "   card 'CARD_GUILD' 'GuildScript' 0 -1\n"
    "   active thing0\n"
    "   active thing1\n"
    "   completed thing1\n"
    "   disabled 'One'\n"
    "   disabled 'Two'\n"
    "   between 'Three'\n"
    "   next id 72, frame 4321, cards need updating 0, between 6\n"
    "-- none\n"
    "CWorld::GetFrame()\n"
    "SkipPastString('START_QUEST_CARDS')\n"
    "SkipPastString('START_ACTIVE_QUEST_CARDS')\n"
    "SkipPastString('START_SAVED_QUESTS')\n"
    "SkipPastString('START_ACTIVE_QUESTS')\n"
    "SkipPastString('START_COMPLETED_QUESTS')\n"
    "SkipPastString('START_CG_DISABLED_QUESTS')\n"
    "SkipPastString('BETWEEN_START_AND_END_SCREEN_QUESTS')\n"
    "SkipPastString('NumberOfQuestsBetweenStartAndFinishScreens')\n"
    "   quest 70 'Hero': info of Hero, script script0, data masterData, persistent, with resources, references 1\n"
    "   quest 71 'Plain': 0, script 0, data 0, persistent, with resources, references 1\n"
    "waiting()\n"
    "   next id 72, frame 4321, cards need updating 0, between 6\n"
    "-- empty\n"
    "CWorld::GetFrame()\n"
    "SkipPastString('START_QUEST_CARDS')\n"
    "SkipPastString('START_ACTIVE_QUEST_CARDS')\n"
    "SkipPastString('START_SAVED_QUESTS')\n"
    "SkipPastString('START_ACTIVE_QUESTS')\n"
    "SkipPastString('START_COMPLETED_QUESTS')\n"
    "SkipPastString('START_CG_DISABLED_QUESTS')\n"
    "SkipPastString('BETWEEN_START_AND_END_SCREEN_QUESTS')\n"
    "SkipPastString('NumberOfQuestsBetweenStartAndFinishScreens')\n"
    "   quest 70 'Hero': info of Hero, script script0, data masterData, persistent, with resources, references 1\n"
    "   quest 71 'Plain': 0, script 0, data 0, persistent, with resources, references 1\n"
    "waiting()\n"
    "   next id 72, frame 4321, cards need updating 0, between 6\n";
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
    g_show = argc > 1;
    Start();
    char* old = (char*)calloc(1, 0x80); Put(g_mgr, 0x40, NewStr("old")); Put(g_mgr, 0x44, AT(char*, g_mgr, 0x40) + 4); Put(g_mgr, 0x48, AT(char*, g_mgr, 0x40) + 4); ++g_live; Append(AT(Link*, g_mgr, 0x58), old); Append(AT(Link*, g_mgr, 0x5c), old); Append(AT(Link*, g_mgr, 0x60), old); Append(AT(Link*, g_mgr, 0x3c), old); Append(AT(Link*, g_mgr, 0x68), old); Append(AT(Link*, g_mgr, 0x6c), old); g_mgr[0x8f] = 1; Put(g_mgr, 0x98, 3L);
    g_file = "START_QUEST_CARDS OBJECT_FEAT_CARD_DUMMY , \"FEAT_DEF\" , \"FeatScript\" , 17 CARD_HERO , HeroScript , 1 CARD_GUILD , GuildScript , 0 END_QUEST_CARDS START_ACTIVE_QUEST_CARDS 8589934592 3 4 2 0 START_SAVED_QUESTS saved text END_SAVED_QUESTS "
        "START_ACTIVE_QUESTS Hero Plain END_ACTIVE_QUESTS START_COMPLETED_QUESTS 2 0 START_CG_DISABLED_QUESTS One Two END_CG_DISABLED_QUESTS BETWEEN_START_AND_END_SCREEN_QUESTS Three END_BETWEEN_START_AND_END_SCREEN_QUESTS NumberOfQuestsBetweenStartAndFinishScreens 6 ";
    LoadGameState(g_mgr, 0, "parser"); State(); g_file = "nothing"; Say("-- none"); LoadGameState(g_mgr, 0, "parser"); State(); Say("-- empty"); g_file = "START_QUEST_CARDS END_QUEST_CARDS START_ACTIVE_QUEST_CARDS 0 START_ACTIVE_QUESTS END_ACTIVE_QUESTS START_COMPLETED_QUESTS 0 "; LoadGameState(g_mgr, 0, "parser"); State();
    if (g_show) { printf("live %d\n", g_live); return 0; }                         // with an argument: only the list of the calls
    if (Compare()) return 1;
    if (g_live != 8) { printf("FAIL: %d strings are left\n", g_live); return 1; }
    puts("004b5500_TEST PASS");
    return 0;
}
