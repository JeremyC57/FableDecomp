// Behaviour test for 0x005C71AA CTCInventoryWeapons::ConstructWeaponDescriptionNoDamageNorWeight(...), one file with the row's own text (it names a variable of the unnamed namespace of its file): augmentations from the def (more given than there are slots), from the item the hero has,
// all empty, no slots, and an item he does not have; the text as a whole.
// The row's own code, optimised as in the row (optimize("gty"), then the row's own pragmas) while the test is not. Its headers are read first: some end with optimize("", on).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_SELECTEDOWNED
#define FABLE_RETAIL_CTCINVENTORYBASE_PERITEMDATA
#define FABLE_RETAIL_CTCINVENTORYBASE_PERITEMDATA_CTOR
#define FABLE_RETAIL_CTCINVENTORYWEAPONS_METHODS
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_TEXTBANK
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_CTCINVENTORYITEM_DETAILS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_POINTEE
#include "stlport/fable_vector_long_speed.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCInventoryWeapons.h"
#include "engine/CTCInventoryItem.h"
#include "engine/CTCObjectAugmentations.h"
#include "engine/CMainGameComponent.h"
#include "engine/NGameText_CDataBank.h"
#include "engine/NUISystem_CUIMiscThingsDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CWeaponDef.h"
#include "engine/CObjectAugmentationsDef.h"
#pragma optimize("gty", on)
#include "../src/compiled/00/5c/CTCInventoryWeapons_ConstructWeaponDescriptionNoDamageNorWeight_005c71aa.cpp"
#pragma optimize("", on)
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

struct Def { void** Table; long Count; char Raw[0x178]; };                                                  // a def: references at +4, its sub defs by type name
struct SubDef { Def* Owner; const char* Type; long Info[2]; }; static SubDef g_subs[60]; static int g_subCount = 0; static void* g_defTable[24];
static void* __fastcall GetPSubDefInfo(void* self, int, const CStr& type) { for (int i = 0; i < g_subCount; ++i) if (g_subs[i].Owner == self && !strcmp(g_subs[i].Type, Text(type))) return g_subs[i].Info; return 0; }
static Def* MakeDef(const char* name) { Def* d = (Def*)calloc(1, sizeof(Def)); for (int i = 0; i < 24; ++i) if (!g_defTable[i]) g_defTable[i] = (void*)UnusedSlot; g_defTable[14] = (void*)GetPSubDefInfo; d->Table = g_defTable; d->Count = 1000; Put(d, 0x1c, "defs"); Name(d, name); return d; }
static void AddSub(Def* owner, const char* type, long index) { SubDef& s = g_subs[g_subCount++]; s.Owner = owner; s.Type = type; s.Info[0] = index; }
static Def* DefOf(const char* call) { char b[20]; sprintf(b, "def%d", atoi(strchr(call, '(') + 1)); return (Def*)Named(b); }                    // a GetPDefFromGlobalIndex call
namespace { extern const CWideString NEWLINE(L"|"); }                                 // 0x013B8BA8
#define g_newline (*(void**)&NEWLINE)
extern "C" { void* PMainGameComponent; void __fastcall Describe_(void* self, int, void* text, long item, float damage, bool fromDef); }
static char g_weapons[4], g_bank[4], g_game[0x40]; static long g_item[3] = { 0, 42, 43 }; static int g_slots = 3; static long g_number = 0;
static void Describe(long item, bool fromDef) { char b[200]; sprintf(b, "-- item %ld, from the def %d", item, fromDef); Say(b); { CWide text(L"Sword|"); Describe_(g_weapons, 0, &text, item, 1.5f, fromDef); B("text"); Q(text); E(); } }
// stand-ins: outside functions first, then the class-table slots
extern "C" void* __fastcall M0_CCharString(CStr* self, int, const char* text, long length) { new (self) CStr(text, length); return self; }
extern "C" void __fastcall M1_CCharString(CStr* self) { self->~CStr(); }
extern "C" void __fastcall M2_CWideString(CWide* self) { self->~CWide(); }
extern "C" void* __fastcall M3_operator(void* r, const CWide& a, const CWide& b) { wchar_t t[200]; wcscpy(t, Text(a)); wcscat(t, Text(b)); new (r) CWide(t); return r; }
extern "C" void* __fastcall M4_operator(CWide* self, int, const CWide& other) { wchar_t t[300]; wcscpy(t, Text(*self)); wcscat(t, Text(other)); CWide s(t); self->Data = s.Data; return self; }
extern "C" void* __fastcall M5_Get(void) { B("CGameDefinitionManager::Get");  return (void*)E(); }
extern "C" void* __fastcall M6_GetAugmentationName(void* r, long a0) { B("CTCObjectAugmentations::GetAugmentationName"); N(a0); new (r) CWide((const wchar_t*)E()); return r; }
extern "C" void* __fastcall M7_GetDefinitionManager(void* self, int) { B(self, "GetDefinitionManager");  return (void*)E(); }
extern "C" void* __fastcall M8_GetDetails(void* r, long a0) { B("CTCInventoryItem::GetDetails"); N(a0); new (r) CWide((const wchar_t*)E()); return r; }
extern "C" long __fastcall M9_GetGlobalIndexFromClassIndex(void* self, int, const CStr& a0, long a1) { B(self, "GetGlobalIndexFromClassIndex"); Q(a0); N(a1); return E(); }
extern "C" long __fastcall M10_GetNumberOfItemsOfTypeInInventory(void* self, int, long a0) { B(self, "GetNumberOfItemsOfTypeInInventory"); N(a0); return E(); }
extern "C" void* __fastcall M11_GetPDefFromGlobalIndex(void* self, int, void* r, long a0) { B(self, "GetPDefFromGlobalIndex"); N(a0); long v = E(); *(long*)r = v; if (v) ++((long*)v)[1]; return r; }
extern "C" void* __fastcall M12_GetPDefFromGlobalIndex(void* self, int, void* r, long a0) { B(self, "GetPDefFromGlobalIndex"); N(a0); long v = E(); *(long*)r = v; if (v) ++((long*)v)[1]; return r; }
extern "C" void* __fastcall M13_GetPerItemDataForItem(void* self, int, long a0) { B(self, "GetPerItemDataForItem"); N(a0); return (void*)E(); }
extern "C" void* __fastcall M14_GetTextBySymbol(void* self, int, void* r, const CStr& a0) { B(self, "GetTextBySymbol"); Q(a0); new (r) CWide((const wchar_t*)E()); return r; }
extern "C" void __fastcall M17_RefreshActiveWeaponData(void* self, int) { B(self, "RefreshActiveWeaponData");  E(); }

extern "C" void* __fastcall M_NewLine(void* self, int, const wchar_t* text) { static CWide s(text); --g_live; *(void**)self = s.Data; return self; }  // CWideString(const wchar_t*): NEWLINE
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@PBG@Z=@M_NewLine@12")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@M0_CCharString@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@M1_CCharString@4")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=@M2_CWideString@4")
#pragma comment(linker, "/alternatename:??H@YI?AVCWideString@@ABV0@0@Z=@M3_operator@12")
#pragma comment(linker, "/alternatename:??YCWideString@@QAEABV0@ABV0@@Z=@M4_operator@12")
#pragma comment(linker, "/alternatename:?Get@CGameDefinitionManager@@SIAAV1@XZ=@M5_Get@0")
#pragma comment(linker, "/alternatename:?GetAugmentationName@CTCObjectAugmentations@@SI?AVCWideString@@J@Z=@M6_GetAugmentationName@8")
#pragma comment(linker, "/alternatename:?GetDefinitionManager@CTCBase@@IBEABVCGameDefinitionManager@@XZ=@M7_GetDefinitionManager@8")
#pragma comment(linker, "/alternatename:?GetDetails@CTCInventoryItem@@SI?AVCWideString@@J@Z=@M8_GetDetails@8")
#pragma comment(linker, "/alternatename:?GetGlobalIndexFromClassIndex@CDefinitionManager@@QBEJABVCCharString@@J@Z=@M9_GetGlobalIndexFromClassIndex@16")
#pragma comment(linker, "/alternatename:?GetNumberOfItemsOfTypeInInventory@CTCInventoryBase@NInventory@@QBEJJ@Z=@M10_GetNumberOfItemsOfTypeInInventory@12")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=@M11_GetPDefFromGlobalIndex@16")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@J@Z=@M12_GetPDefFromGlobalIndex@16")
#pragma comment(linker, "/alternatename:?GetPerItemDataForItem@CTCInventoryBase@NInventory@@QBEPBVCPerItemData@2@J@Z=@M13_GetPerItemDataForItem@12")
#pragma comment(linker, "/alternatename:?GetTextBySymbol@CDataBank@NGameText@@QBE?BVCWideString@@ABVCCharString@@@Z=@M14_GetTextBySymbol@16")
#pragma comment(linker, "/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_PMainGameComponent")
#pragma comment(linker, "/alternatename:?RefreshActiveWeaponData@CTCInventoryWeapons@@QBEXXZ=@M17_RefreshActiveWeaponData@8")
#pragma comment(linker, "/alternatename:@Describe_@24=?ConstructWeaponDescriptionNoDamageNorWeight@CTCInventoryWeapons@@QBEXAAVCWideString@@JM_N@Z")
extern "C" void __fastcall Describe_(void* self, int, void* text, long item, float damage, bool fromDef);
static long Answer(const char* call)
{
    if (strstr(call, "GetDefinitionManager(") || strstr(call, "CGameDefinitionManager::Get(")) return (long)"defs";
    if (strstr(call, "GetGlobalIndexFromClassIndex(")) return 50;
    if (strstr(call, "GetPDefFromGlobalIndex(")) return (long)DefOf(call);
    if (strstr(call, "GetNumberOfItemsOfTypeInInventory(")) return g_number;
    if (strstr(call, "GetPerItemDataForItem(")) { static char data[0x40]; Put(data, 0, (void*)g_item); Put(data, 4, (void*)(g_item + g_slots)); return (long)data; }
    if (strstr(call, "GetAugmentationName(")) return atoi(strchr(call, '(') + 1) % 2 ? (long)L"Fire" : (long)L"Speed";
    if (strstr(call, "GetDetails(")) return (long)L"Details";
    if (strstr(call, "GetTextBySymbol(")) return strstr(call, "NONE") ? (long)L"none" : (long)L"Augmentations:";
    return 0;
}
static const char g_expected[] =
    "-- item 7, from the def 1\n"
    "weapons.RefreshActiveWeaponData()\n"
    "CGameDefinitionManager::Get()\n"
    "?.GetGlobalIndexFromClassIndex('UI_MISC_THINGS_DEF', 1)\n"
    "CGameDefinitionManager::Get()\n"
    "?.GetPDefFromGlobalIndex(50)\n"
    "weapons.GetDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(7)\n"
    "?.GetPDefFromGlobalIndex(8)\n"
    "?.GetPDefFromGlobalIndex(9)\n"
    "bank.GetTextBySymbol('TEXT_GUI_MENU_AUGMENTATIONS')\n"
    "CTCObjectAugmentations::GetAugmentationName(31)\n"
    "CTCObjectAugmentations::GetAugmentationName(33)\n"
    "CTCInventoryItem::GetDetails(7)\n"
    "text(L'Sword|Augmentations: Fire, Fire|Details')\n"
    "-- item 7, from the def 0\n"
    "weapons.RefreshActiveWeaponData()\n"
    "CGameDefinitionManager::Get()\n"
    "?.GetGlobalIndexFromClassIndex('UI_MISC_THINGS_DEF', 1)\n"
    "CGameDefinitionManager::Get()\n"
    "?.GetPDefFromGlobalIndex(50)\n"
    "weapons.GetDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(7)\n"
    "?.GetPDefFromGlobalIndex(8)\n"
    "weapons.GetNumberOfItemsOfTypeInInventory(7)\n"
    "weapons.GetPerItemDataForItem(7)\n"
    "bank.GetTextBySymbol('TEXT_GUI_MENU_AUGMENTATIONS')\n"
    "CTCObjectAugmentations::GetAugmentationName(42)\n"
    "CTCObjectAugmentations::GetAugmentationName(43)\n"
    "CTCInventoryItem::GetDetails(7)\n"
    "text(L'Sword|Augmentations: Speed, Fire|Details')\n"
    "-- item 7, from the def 0\n"
    "weapons.RefreshActiveWeaponData()\n"
    "CGameDefinitionManager::Get()\n"
    "?.GetGlobalIndexFromClassIndex('UI_MISC_THINGS_DEF', 1)\n"
    "CGameDefinitionManager::Get()\n"
    "?.GetPDefFromGlobalIndex(50)\n"
    "weapons.GetDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(7)\n"
    "?.GetPDefFromGlobalIndex(8)\n"
    "weapons.GetNumberOfItemsOfTypeInInventory(7)\n"
    "weapons.GetPerItemDataForItem(7)\n"
    "bank.GetTextBySymbol('TEXT_GUI_MENU_AUGMENTATIONS')\n"
    "CTCObjectAugmentations::GetAugmentationName(42)\n"
    "CTCInventoryItem::GetDetails(7)\n"
    "text(L'Sword|Augmentations: Speed|Details')\n"
    "-- item 7, from the def 0\n"
    "weapons.RefreshActiveWeaponData()\n"
    "CGameDefinitionManager::Get()\n"
    "?.GetGlobalIndexFromClassIndex('UI_MISC_THINGS_DEF', 1)\n"
    "CGameDefinitionManager::Get()\n"
    "?.GetPDefFromGlobalIndex(50)\n"
    "weapons.GetDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(7)\n"
    "?.GetPDefFromGlobalIndex(8)\n"
    "weapons.GetNumberOfItemsOfTypeInInventory(7)\n"
    "weapons.GetPerItemDataForItem(7)\n"
    "bank.GetTextBySymbol('TEXT_GUI_MENU_AUGMENTATIONS')\n"
    "bank.GetTextBySymbol('TEXT_GUI_MENU_NONE')\n"
    "CTCInventoryItem::GetDetails(7)\n"
    "text(L'Sword|Augmentations: none|Details')\n"
    "-- item 7, from the def 0\n"
    "weapons.RefreshActiveWeaponData()\n"
    "CGameDefinitionManager::Get()\n"
    "?.GetGlobalIndexFromClassIndex('UI_MISC_THINGS_DEF', 1)\n"
    "CGameDefinitionManager::Get()\n"
    "?.GetPDefFromGlobalIndex(50)\n"
    "weapons.GetDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(7)\n"
    "?.GetPDefFromGlobalIndex(8)\n"
    "weapons.GetNumberOfItemsOfTypeInInventory(7)\n"
    "weapons.GetPerItemDataForItem(7)\n"
    "bank.GetTextBySymbol('TEXT_GUI_MENU_AUGMENTATIONS')\n"
    "bank.GetTextBySymbol('TEXT_GUI_MENU_NONE')\n"
    "CTCInventoryItem::GetDetails(7)\n"
    "text(L'Sword|Augmentations: none|Details')\n"
    "-- item 7, from the def 0\n"
    "weapons.RefreshActiveWeaponData()\n"
    "CGameDefinitionManager::Get()\n"
    "?.GetGlobalIndexFromClassIndex('UI_MISC_THINGS_DEF', 1)\n"
    "CGameDefinitionManager::Get()\n"
    "?.GetPDefFromGlobalIndex(50)\n"
    "weapons.GetDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(7)\n"
    "?.GetPDefFromGlobalIndex(8)\n"
    "weapons.GetNumberOfItemsOfTypeInInventory(7)\n"
    "text(L'Sword|')\n"
    "-- item 6, from the def 1\n"
    "weapons.RefreshActiveWeaponData()\n"
    "CGameDefinitionManager::Get()\n"
    "?.GetGlobalIndexFromClassIndex('UI_MISC_THINGS_DEF', 1)\n"
    "CGameDefinitionManager::Get()\n"
    "?.GetPDefFromGlobalIndex(50)\n"
    "weapons.GetDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(6)\n"
    "bank.GetTextBySymbol('TEXT_GUI_MENU_AUGMENTATIONS')\n"
    "bank.GetTextBySymbol('TEXT_GUI_MENU_NONE')\n"
    "CTCInventoryItem::GetDetails(6)\n"
    "text(L'Sword|Augmentations: none|Details')\n";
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
    Name(g_weapons, "weapons"); Name(g_bank, "bank"); Put(g_game, 0x14, (void*)g_bank); PMainGameComponent = g_game; static CWide newline(L"|"); --g_live; g_newline = newline.Data;
    Def* misc = MakeDef("misc"); char* big = (char*)calloc(1, 0x260); memcpy(big, misc, 0x40); Name(misc, "-"); Name(big, "def50"); new (big + 0x3c) CWide(L" "); new (big + 0x40) CWide(L", "); g_live -= 2;
    Def* d = MakeDef("def7"); AddSub(d, "CWeaponDef", 8); MakeDef("def8"); AddSub(d, "CObjectAugmentationsDef", 9); Def* a = MakeDef("def9"); static long first[4] = { 31, 0, 33, 34 }; Put(a, 0x28, 3L); Put(a, 0x40, first); Put(a, 0x44, first + 4); MakeDef("def6");
    Describe(7, true); g_number = 1; Describe(7, false); g_slots = 1; g_item[0] = 42; Describe(7, false); g_slots = 3; g_item[0] = g_item[1] = g_item[2] = 0; Describe(7, false); g_slots = 0; Describe(7, false); g_number = 0; Describe(7, false); Describe(6, true);
    if (g_show) { printf("live %d\n", g_live); return 0; }                         // with an argument: only the list of the calls
    if (Compare()) return 1;
    if (g_live != 0) { printf("FAIL: %d strings are left\n", g_live); return 1; }
    puts("005c71aa_TEST PASS");
    return 0;
}
