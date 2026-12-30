// Behaviour test for 0x005F6E40 CTCInventoryAbilities::OnSerialise(CPersistContext&, bool), linked with the row's object: written (owned abilities with their names, levels, buttons and the order they came in), read back into
// a hero, and read while a hero state is about to be loaded; the four lists of the file, the calls on the way and the lists the object keeps.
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
struct Def { void** Table; long Count; char Raw[0x178]; };                                                  // a def: references at +4, its sub defs by type name
struct SubDef { Def* Owner; const char* Type; long Info[2]; }; static SubDef g_subs[60]; static int g_subCount = 0; static void* g_defTable[24];
static void* __fastcall GetPSubDefInfo(void* self, int, const CStr& type) { for (int i = 0; i < g_subCount; ++i) if (g_subs[i].Owner == self && !strcmp(g_subs[i].Type, Text(type))) return g_subs[i].Info; return 0; }
static Def* MakeDef(const char* name) { Def* d = (Def*)calloc(1, sizeof(Def)); for (int i = 0; i < 24; ++i) if (!g_defTable[i]) g_defTable[i] = (void*)UnusedSlot; g_defTable[14] = (void*)GetPSubDefInfo; d->Table = g_defTable; d->Count = 1000; Put(d, 0x1c, "defs"); Name(d, name); return d; }
static void AddSub(Def* owner, const char* type, long index) { SubDef& s = g_subs[g_subCount++]; s.Owner = owner; s.Type = type; s.Info[0] = index; }
static Def* DefOf(const char* call) { char b[20]; sprintf(b, "def%d", atoi(strchr(call, '(') + 1)); return (Def*)Named(b); }                    // a GetPDefFromGlobalIndex call
static char g_ab[0x1d8], g_world[0x198], g_context[8], g_player[0x22c], g_interface[8]; static Pair g_abilities[20]; static bool g_saving;
static void List(int at, const long* v, int n) { long* w = (long*)calloc(n + 8, 4); if (n) memcpy(w, v, 4 * n); Put(g_ab, at, w); Put(g_ab, at + 4, w + n); Put(g_ab, at + 8, w + n + 8); }                                // a vector<long>
static void ShowList(const char* name, int at) { char b[200]; sprintf(b, "   %s", name); for (long* p = AT(long*, g_ab, at); p != AT(long*, g_ab, at + 4); ++p) sprintf(b + strlen(b), " %ld", *p); Say(b); }
static void Lists() { ShowList("received", 0x154); ShowList("assigned", 0x17c); ShowList("assigned save", 0x188); char b[200]; sprintf(b, "   initialised %d, levels", g_ab[0x141]); for (int i = 0; i < 20; ++i) if (g_abilities[i].First >= 0) sprintf(b + strlen(b), " %d:%ld", i, g_abilities[i].First); Say(b); }
static void* __fastcall GetInstantiationName(void* self, int, long* r) { *r = atoi(Id(self) + 7); return r; }
// stand-ins: outside functions first, then the class-table slots
extern "C" void __fastcall M0_TransferVector(void* self, int, const char* name, long** v) { B(self, "TransferVector"); Q(name); if (g_saving) for (long* p = v[0]; p != v[1]; ++p) N(*p); E(); if (!g_saving) { long* n = (long*)calloc(4, 4); n[0] = 2; n[1] = 0; v[0] = n; v[1] = n + 2; v[2] = n + 4; } }
extern "C" void __fastcall M1_TransferVector(void* self, int, const char* name, CStr** v) { B(self, "TransferVector"); Q(name); if (g_saving) for (CStr* p = v[0]; p != v[1]; ++p) Q(*p); E(); if (g_saving) return;
    static const char* names[4] = { "ability9", "nothing", "", "ability2" }; int count = strstr(name, "Button") ? 4 : strstr(name, "Hero") ? 4 : 3; CStr* n = (CStr*)calloc(count, sizeof(CStr)); for (int i = 0; i < count; ++i) new (n + i) CStr(names[strstr(name, "Received") ? 2 * i % 3 : i]); v[0] = n; v[1] = v[2] = n + count; }
extern "C" void* __fastcall M2_CCharString(CStr* self, int, const CStr& other) { new (self) CStr(other); return self; }
extern "C" void* __fastcall M3_CCharString(CStr* self, int, const char* text, long length) { new (self) CStr(text, length); return self; }
extern "C" void __fastcall M4_CCharString(CStr* self) { self->~CStr(); }
extern "C" bool __fastcall M6_operator(const TText<char>* self, int, const char* text) { return strcmp(self->Text, text) == 0; }
extern "C" void* __fastcall M7_operatorclassCCharString(const long* self, int, void* r) { char b[20]; sprintf(b, "ability%ld", *self); new (r) CStr(b); return r; }
extern "C" void* __fastcall M8_Get(void) { B("CGameDefinitionManager::Get");  return (void*)E(); }
extern "C" void* __fastcall M9_GetDefinitionManager(void* self, int) { B(self, "GetDefinitionManager");  return (void*)E(); }
extern "C" long __fastcall M10_GetGlobalIndexFromClassIndex(void* self, int, const CStr& a0, long a1) { B(self, "GetGlobalIndexFromClassIndex"); Q(a0); N(a1); return E(); }
extern "C" void* __fastcall M11_GetMainPlayer(void* self, int) { B(self, "GetMainPlayer");  return (void*)E(); }
extern "C" long __fastcall M12_GetNumAssignableSpecialMoveButtons(void* self, int) { B(self, "GetNumAssignableSpecialMoveButtons");  return E(); }
extern "C" long __fastcall M13_GetNumberOfAssignableSpecialMoveButtons(void* self, int) { B(self, "GetNumberOfAssignableSpecialMoveButtons");  return E(); }
extern "C" void* __fastcall M14_GetPDefFromGlobalIndex(void* self, int, void* r, long a0) { B(self, "GetPDefFromGlobalIndex"); N(a0); long v = E(); *(long*)r = v; if (v) ++((long*)v)[1]; return r; }
extern "C" void* __fastcall M15_GetPDefFromInstantiationName(void* self, int, void* r, const CStr& a0) { B(self, "GetPDefFromInstantiationName"); Q(a0); long v = E(); *(long*)r = v; if (v) ++((long*)v)[1]; return r; }
extern "C" void __fastcall M16_InitialiseAbilities(void* self, int) { B(self, "InitialiseAbilities");  E(); }
extern "C" bool __fastcall M17_IsSaving(void* self, int) { B(self, "IsSaving");  return E() != 0; }
extern "C" void __fastcall M18_OnSerialise(void* self, int, void* a0, bool a1) { B(self, "OnSerialise"); I(a0); N(a1); E(); }
extern "C" void* __fastcall M19_PeekPlayerManager(void* self, int) { B(self, "PeekPlayerManager");  return (void*)E(); }
extern "C" void* __fastcall M20_PeekWorld(void* self, int) { B(self, "PeekWorld");  return (void*)E(); }
extern "C" void __fastcall M21_SetAbilityAsAvailable(void* self, int, long a0, bool a1, bool a2) { B(self, "SetAbilityAsAvailable"); N(a0); N(a1); N(a2); E(); }
extern "C" void __fastcall M22_SetAbilityToButton(void* self, int, long a0, long a1, bool a2) { B(self, "SetAbilityToButton"); N(a0); N(a1); N(a2); E(); }
extern "C" void __fastcall M23__M_fill_insert(long** self, int, long* at, unsigned int count, const long& value) { if (at != self[1]) Say("FAIL: not at the end"); int n = self[1] - self[0]; long* v = (long*)calloc(n + count + 1, 4); memcpy(v, self[0], 4 * n); for (unsigned int i = 0; i < count; ++i) v[n + i] = value; self[0] = v; self[1] = self[2] = v + n + count; }
extern "C" void* __fastcall M24_erase(CStr** self, int, CStr* first, CStr* last) { if (first != self[0] || last != self[1]) Say("FAIL: not all"); for (CStr* p = first; p != last; ++p) p->~CStr(); self[1] = first; return first; }
extern "C" void* __fastcall M25_erase(char** self, int, char* first, char* last) { if (last != first) memmove(first, last, self[1] - last); self[1] -= last - first; return first; }

class CCharString;
namespace std { template<class T> class allocator; template<class T, class A> class vector; }
class CPersistContext { public: template<class T> void TransferVector(const char*, std::vector<T, std::allocator<T> >&); };
template<> void CPersistContext::TransferVector<long>(const char* name, std::vector<long, std::allocator<long> >& value) { ((void (__fastcall*)(void*, int, const char*, void*))M0_TransferVector)(this, 0, name, &value); }
template<> void CPersistContext::TransferVector<CCharString>(const char* name, std::vector<CCharString, std::allocator<CCharString> >& value) { ((void (__fastcall*)(void*, int, const char*, void*))M1_TransferVector)(this, 0, name, &value); }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@M2_CCharString@12")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@M3_CCharString@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@M4_CCharString@4")
#pragma comment(linker, "/alternatename:??8?$CBasicString@D@@QBE_NPBD@Z=@M6_operator@12")
#pragma comment(linker, "/alternatename:??BCDefString@@QBE?AVCCharString@@XZ=@M7_operatorclassCCharString@12")
#pragma comment(linker, "/alternatename:?Get@CGameDefinitionManager@@SIAAV1@XZ=@M8_Get@0")
#pragma comment(linker, "/alternatename:?GetDefinitionManager@CTCBase@@IBEABVCGameDefinitionManager@@XZ=@M9_GetDefinitionManager@8")
#pragma comment(linker, "/alternatename:?GetGlobalIndexFromClassIndex@CDefinitionManager@@QBEJABVCCharString@@J@Z=@M10_GetGlobalIndexFromClassIndex@16")
#pragma comment(linker, "/alternatename:?GetMainPlayer@CPlayerManager@@QBEABVCPlayer@@XZ=@M11_GetMainPlayer@8")
#pragma comment(linker, "/alternatename:?GetNumAssignableSpecialMoveButtons@CTCInventoryAbilities@@QBEJXZ=@M12_GetNumAssignableSpecialMoveButtons@8")
#pragma comment(linker, "/alternatename:?GetNumberOfAssignableSpecialMoveButtons@CGamePlayerInterface@@QBEJXZ=@M13_GetNumberOfAssignableSpecialMoveButtons@8")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@J@Z=@M14_GetPDefFromGlobalIndex@16")
#pragma comment(linker, "/alternatename:?GetPDefFromInstantiationName@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@ABVCCharString@@@Z=@M15_GetPDefFromInstantiationName@16")
#pragma comment(linker, "/alternatename:?InitialiseAbilities@CTCInventoryAbilities@@QAEXXZ=@M16_InitialiseAbilities@8")
#pragma comment(linker, "/alternatename:?IsSaving@CPersistContext@@QBE_NXZ=@M17_IsSaving@8")
#pragma comment(linker, "/alternatename:?OnSerialise@CTCInventoryBase@NInventory@@MAEXAAVCPersistContext@@_N@Z=@M18_OnSerialise@16")
#pragma comment(linker, "/alternatename:?PeekPlayerManager@CTCBase@@IBEABVCPlayerManager@@XZ=@M19_PeekPlayerManager@8")
#pragma comment(linker, "/alternatename:?PeekWorld@CTCBase@@IBEABVCWorld@@XZ=@M20_PeekWorld@8")
#pragma comment(linker, "/alternatename:?SetAbilityAsAvailable@CTCInventoryAbilities@@QAEXW4EHeroAbility@@_N1@Z=@M21_SetAbilityAsAvailable@20")
#pragma comment(linker, "/alternatename:?SetAbilityToButton@CTCInventoryAbilities@@QAEXW4EHeroAbility@@J_N@Z=@M22_SetAbilityToButton@20")
#pragma comment(linker, "/alternatename:?_M_fill_insert@?$vector@W4EHeroAbility@@V?$allocator@W4EHeroAbility@@@std@@@std@@QAEXPAW4EHeroAbility@@IABW43@@Z=@M23__M_fill_insert@20")
#pragma comment(linker, "/alternatename:?erase@?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@QAEPAVCCharString@@PAV3@0@Z=@M24_erase@16")
#pragma comment(linker, "/alternatename:?erase@?$vector@W4EHeroAbility@@V?$allocator@W4EHeroAbility@@@std@@@std@@QAEPAW4EHeroAbility@@PAW43@0@Z=@M25_erase@16")
#pragma comment(linker, "/alternatename:@OnSerialise@16=?OnSerialise@CTCInventoryAbilities@@UAEXAAVCPersistContext@@_N@Z")
extern "C" void __fastcall OnSerialise(void* self, int, void* context, bool inGameSave);
static long Answer(const char* call)
{
    if (strstr(call, "IsSaving(")) return g_saving;
    if (strstr(call, "GetDefinitionManager(") || strstr(call, "CGameDefinitionManager::Get(")) return (long)"defs";
    if (strstr(call, "GetGlobalIndexFromClassIndex(")) return 50;
    if (strstr(call, "GetPDefFromGlobalIndex(")) return (long)DefOf(call);
    if (strstr(call, "GetNumAssignableSpecialMoveButtons(")) return 5;
    if (strstr(call, "GetNumberOfAssignableSpecialMoveButtons(")) return 4;
    if (strstr(call, "PeekWorld(")) return (long)g_world;
    if (strstr(call, "GetMainPlayer(") || strstr(call, "PeekPlayerManager(")) return (long)g_player;
    if (strstr(call, "GetPDefFromInstantiationName(")) { char b[30]; const char* q = strchr(call, 39) + 1; int n = strcspn(q, "'"); memcpy(b, q, n); b[n] = 0; return (long)Named(b); }
    return 0;
}
static const char g_expected[] =
    "-- written\n"
    "context.IsSaving()\n"
    "context.TransferVector('HeroAbility', 'ability1', 'ability3', 'ability4')\n"
    "context.TransferVector('AbilityLevels', 0, 2, 1)\n"
    "abilities.GetNumAssignableSpecialMoveButtons()\n"
    "abilities.GetNumAssignableSpecialMoveButtons()\n"
    "abilities.GetNumAssignableSpecialMoveButtons()\n"
    "abilities.GetNumAssignableSpecialMoveButtons()\n"
    "abilities.GetNumAssignableSpecialMoveButtons()\n"
    "abilities.GetNumAssignableSpecialMoveButtons()\n"
    "context.TransferVector('AbilityButton', 'ability3', '', '', 'ability1', '')\n"
    "context.TransferVector('ReceivedAbilities', 'ability3', '', 'ability1', 'ability4')\n"
    "abilities.PeekWorld()\n"
    "CGameDefinitionManager::Get()\n"
    "?.GetGlobalIndexFromClassIndex('UI_MISC_THINGS_DEF', 1)\n"
    "CGameDefinitionManager::Get()\n"
    "?.GetPDefFromGlobalIndex(50)\n"
    "abilities.OnSerialise(context, 1)\n"
    "   received 3 7 5 1 4\n"
    "   assigned 3 7 5 1 4 0\n"
    "   assigned save 3 7 5 1 4 0\n"
    "   initialised 5, levels 1:0 3:2 4:1 7:3\n"
    "-- read\n"
    "context.IsSaving()\n"
    "abilities.PeekWorld()\n"
    "abilities.InitialiseAbilities()\n"
    "context.TransferVector('HeroAbility')\n"
    "context.TransferVector('AbilityLevels')\n"
    "abilities.PeekWorld()\n"
    "abilities.GetDefinitionManager()\n"
    "?.GetPDefFromInstantiationName('ability9')\n"
    "abilities.SetAbilityAsAvailable(9, 1, 0)\n"
    "abilities.GetDefinitionManager()\n"
    "?.GetPDefFromInstantiationName('nothing')\n"
    "abilities.GetDefinitionManager()\n"
    "?.GetPDefFromInstantiationName('')\n"
    "abilities.GetDefinitionManager()\n"
    "?.GetPDefFromInstantiationName('ability2')\n"
    "abilities.SetAbilityAsAvailable(2, 1, 0)\n"
    "context.TransferVector('AbilityButton')\n"
    "abilities.PeekPlayerManager()\n"
    "player.GetMainPlayer()\n"
    "interface.GetNumberOfAssignableSpecialMoveButtons()\n"
    "abilities.GetDefinitionManager()\n"
    "?.GetPDefFromInstantiationName('ability9')\n"
    "abilities.SetAbilityToButton(9, 0, 1)\n"
    "abilities.GetDefinitionManager()\n"
    "?.GetPDefFromInstantiationName('nothing')\n"
    "abilities.GetDefinitionManager()\n"
    "?.GetPDefFromInstantiationName('')\n"
    "abilities.GetDefinitionManager()\n"
    "?.GetPDefFromInstantiationName('ability2')\n"
    "abilities.SetAbilityToButton(2, 3, 1)\n"
    "abilities.PeekWorld()\n"
    "CGameDefinitionManager::Get()\n"
    "?.GetGlobalIndexFromClassIndex('UI_MISC_THINGS_DEF', 1)\n"
    "CGameDefinitionManager::Get()\n"
    "?.GetPDefFromGlobalIndex(50)\n"
    "context.TransferVector('ReceivedAbilities')\n"
    "abilities.PeekWorld()\n"
    "abilities.GetDefinitionManager()\n"
    "?.GetPDefFromInstantiationName('ability9')\n"
    "abilities.GetDefinitionManager()\n"
    "?.GetPDefFromInstantiationName('nothing')\n"
    "abilities.PeekWorld()\n"
    "CGameDefinitionManager::Get()\n"
    "?.GetGlobalIndexFromClassIndex('UI_MISC_THINGS_DEF', 1)\n"
    "CGameDefinitionManager::Get()\n"
    "?.GetPDefFromGlobalIndex(50)\n"
    "abilities.OnSerialise(context, 0)\n"
    "   received 9 0 0 0 0 0\n"
    "   assigned 9 0 0 0 0 0\n"
    "   assigned save 9 0 0 0 0 0\n"
    "   initialised 1, levels 1:0 3:2 4:1 7:3 9:2\n"
    "-- read before a hero state\n"
    "context.IsSaving()\n"
    "abilities.PeekWorld()\n"
    "context.TransferVector('HeroAbility')\n"
    "context.TransferVector('AbilityLevels')\n"
    "abilities.PeekWorld()\n"
    "context.TransferVector('AbilityButton')\n"
    "abilities.PeekPlayerManager()\n"
    "player.GetMainPlayer()\n"
    "interface.GetNumberOfAssignableSpecialMoveButtons()\n"
    "abilities.GetDefinitionManager()\n"
    "?.GetPDefFromInstantiationName('ability9')\n"
    "abilities.SetAbilityToButton(9, 0, 1)\n"
    "abilities.GetDefinitionManager()\n"
    "?.GetPDefFromInstantiationName('nothing')\n"
    "abilities.GetDefinitionManager()\n"
    "?.GetPDefFromInstantiationName('')\n"
    "abilities.GetDefinitionManager()\n"
    "?.GetPDefFromInstantiationName('ability2')\n"
    "abilities.SetAbilityToButton(2, 3, 1)\n"
    "abilities.PeekWorld()\n"
    "context.TransferVector('ReceivedAbilities')\n"
    "abilities.PeekWorld()\n"
    "abilities.PeekWorld()\n"
    "abilities.OnSerialise(context, 0)\n"
    "   received 9 0 0 0 0 0\n"
    "   assigned 9 0 0 0 0 0\n"
    "   assigned save 9 0 0 0 0 0\n"
    "   initialised 0, levels 1:0 3:2 4:1 7:3 9:2\n";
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
    Name(g_ab, "abilities"); Name(g_context, "context"); Name(g_player, "player"); Name(g_interface, "interface"); Put(g_player, 0x0c, (void*)g_interface);
    Def* misc = MakeDef("misc"); char* big = (char*)calloc(1, 0x260); memcpy(big, misc, 0x40); Name(misc, "-"); Name(big, "def50"); Put(big, 0x148, 6L);
    for (int i = 0; i < 20; ++i) { char b[12]; sprintf(b, "ability%d", i); Def* d = MakeDef(b); g_defTable[10] = (void*)GetInstantiationName; Put(d, 0x3c, (long)i); g_abilities[i].First = -1; g_abilities[i].Second = i == 7 ? 0 : (long)d; }
    g_abilities[1].First = 0; g_abilities[3].First = 2; g_abilities[4].First = 1; g_abilities[7].First = 3; Put(g_ab, 0x160, (void*)g_abilities); Put(g_ab, 0x164, (void*)(g_abilities + 20)); Put(g_ab, 0x168, (void*)(g_abilities + 20));
    static const Pair buttons[3] = { { 0, 3 }, { 2, 7 }, { 3, 1 } }; Put(g_ab, 0x16c, (void*)buttons); Put(g_ab, 0x16c + 4, (void*)(buttons + 3)); Put(g_ab, 0x16c + 8, (void*)(buttons + 3));
    static const long received[5] = { 3, 7, 5, 1, 4 }; List(0x154, received, 5); List(0x17c, received, 2); List(0x188, received, 1); g_ab[0x141] = 5;
    int strings = g_live; Say("-- written"); g_saving = true; OnSerialise(g_ab, 0, g_context, true); Lists();
    Say("-- read"); g_saving = false; OnSerialise(g_ab, 0, g_context, false); Lists();
    Say("-- read before a hero state"); g_world[0x101] = 1; g_ab[0x141] = 0; OnSerialise(g_ab, 0, g_context, false); Lists(); CHECK2(g_ab[0x141] == 0); g_live = 0;
    if (g_show) { printf("live %d\n", g_live); return 0; }                         // with an argument: only the list of the calls
    if (Compare()) return 1;
    if (g_live != 0) { printf("FAIL: %d strings are left\n", g_live); return 1; }
    puts("005f6e40_TEST PASS");
    return 0;
}
