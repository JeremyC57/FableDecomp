// Behaviour test for 0x00597DF7 NUISystem::CFrontEndManager::GetSavedGameNames(std::vector<CWideString>&), linked with the row's object: the debug profile (saved, lost and empty names), then three slots with and without an autosave, with no
// names at all, and a manager whose empty slots have no name, so that they are taken out again; twice in a row, so that the old lists go.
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

extern "C" { char g_null = 0; }
struct Time { long V[7]; };                                                                                   // a CDateAndTime: 0 when it is a new one
static char g_x[0x100], g_manager_[4]; static bool g_debug, g_auto; static int g_first; static const wchar_t* g_sorted[6]; static int g_sortedCount; static const wchar_t* g_slots[4]; static CWide* g_slot[4];
template <class T> static T* Erase(T** self, T* first, T* last) { if (first == last) return first; for (T* p = first; p != last; ++p) p->~T(); int n = self[1] - last; memmove(first, last, n * sizeof(T)); self[1] = first + n; return first; }
template <class T> static void Fill(T** self, T* at, unsigned int count, const T& value) { if (at != self[1]) Say("FAIL: not at the end"); int n = self[1] - self[0]; T* v = (T*)calloc(n + count + 1, sizeof(T)); if (n) memcpy(v, self[0], n * sizeof(T)); for (unsigned int i = 0; i < count; ++i) new (v + n + i) T(value); self[0] = v; self[1] = self[2] = v + n + count; }
static void Show(const char* name, int at, int kind) { B(name); char* e = AT(char*, g_x, at + 4); for (char* p = AT(char*, g_x, at); p != e; p += kind == 3 ? 28 : 4) if (kind == 0) Q(*(CStr*)p); else if (kind == 1) Q(*(CWide*)p); else N(*(long*)p); E(); }
static void Set(int n, const wchar_t* a, const wchar_t* b, const wchar_t* c) { g_sorted[0] = a; g_sorted[1] = b; g_sorted[2] = c; g_sortedCount = n; }
extern "C" void __fastcall GetSavedGameNames(void* self, int, CWide** names);
static CWide* g_list[3]; static bool g_noName = false;
static void Run(const char* what) { char b[60]; sprintf(b, "-- %s", what); Say(b); GetSavedGameNames(g_x, 0, g_list); Put(g_x, 0, g_list[0]); Put(g_x, 4, g_list[1]); Show("names", 0, 1); Show("times", 0x68, 3); Show("regions", 0x74, 0); Show("maps", 0x80, 0); Show("play times", 0x8c, 2); }
// stand-ins: outside functions first, then the class-table slots
extern "C" bool __cdecl M0_operator(const wchar_t** a, const wchar_t* b) { return wcscmp(*a, b) == 0; }
extern "C" void* __fastcall M1_CCharString(CStr* self, int, const CStr& other) { new (self) CStr(other); return self; }
extern "C" void* __fastcall M2_CCharString(CStr* self, int, const char* text, long length) { new (self) CStr(text, length); return self; }
extern "C" void* __fastcall M3_CDateAndTime(long* self) { memset(self, 0, 28); return self; }
extern "C" void* __fastcall M4_CWideString(CWide* self) { new (self) CWide(L""); return self; }
extern "C" void __fastcall M5_CCharString(CStr* self) { self->~CStr(); }
extern "C" void __fastcall M6_CWideString(CWide* self) { self->~CWide(); }
extern "C" void* __fastcall M8_operator(CWide* self, int, const CWide& other) { self->Data = other.Data; return self; }
extern "C" bool __fastcall M9_operator(const CWide* self, int, const wchar_t* text) { return wcscmp(Text(*self), text) != 0; }
extern "C" void __fastcall M10_AddRegionAndTimeInfo(void* self, int, const CWide& path) { B("AddRegionAndTimeInfo"); if (self != g_x) P("FAIL"); Q(path); E(); CStr r("region"), m("map"); long t = 500; Fill((CStr**)(g_x + 116), AT(CStr*, g_x, 120), 1, r); Fill((CStr**)(g_x + 128), AT(CStr*, g_x, 132), 1, m); Fill((long**)(g_x + 140), AT(long*, g_x, 144), 1, t); }
extern "C" void* __fastcall M11_Get() { return g_manager_; }
extern "C" void* __fastcall M12_GetAutoSaveFileName(void*, int, void* r) { return new (r) CWide(L"AutoSave"); }
extern "C" void* __fastcall M13_GetEmptySlotName(void*, int, void* r) { return new (r) CWide(g_noName ? L"" : L"Empty"); }
extern "C" void* __fastcall M14_GetFileModifiedTime(long* r, const CWide& path) { memset(r, 0, 28); r[0] = 1000 + (long)wcslen(Text(path)); return r; }
extern "C" long __fastcall M15_GetMaxSaveSlots(void* self, int) { B(self, "GetMaxSaveSlots");  return E(); }
extern "C" void* __fastcall M16_GetPathNameFromFileName(void*, int, void* r, const CWide& name, bool full) { if (full) Say("FAIL: with a true flag"); wchar_t t[80]; if (wcsstr(Text(name), L"Lost") || !*Text(name)) *t = 0; else { wcscpy(t, L"C:/"); wcscat(t, Text(name)); } return new (r) CWide(t); }
extern "C" void* __fastcall M17_GetSaveSlotFileName(void*, int, long slot) { B("GetSaveSlotFileName"); N(slot); E(); if (!g_slot[slot]) { g_slot[slot] = (CWide*)calloc(1, sizeof(CWide)); new (g_slot[slot]) CWide(g_slots[slot]); --g_live; } return g_slot[slot]; }
extern "C" void __fastcall M18_GetSortedSaveNamesAndTimes(void* self, int, CWide** names, Time** times) { B("GetSortedSaveNamesAndTimes"); if (times != (Time**)(g_x + 104) || names[0] != names[1] || times[0] != times[1]) P("FAIL"); E(); for (int i = 0; i < g_sortedCount; ++i) { CWide n(g_sorted[i]); Time t; memset(&t, 0, 28); t.V[0] = 10 + i; Fill(names, names[1], 1, n); Fill(times, times[1], 1, t); } }
extern "C" bool __fastcall M19_IsDebugProfile(void* self, int) { B(self, "IsDebugProfile");  return E() != 0; }
extern "C" void* __fastcall M21_ToCharString(const CWide* self, int, void* r) { char t[200]; int i = 0; for (const wchar_t* c = Text(*self); *c; ) t[i++] = (char)*c++; t[i] = 0; new (r) CStr(t); return r; }
extern "C" void __fastcall M22__M_fill_insert(Time** self, int, Time* at, unsigned int count, const Time& value) { Fill(self, at, count, value); }
extern "C" void __fastcall M23__M_fill_insert(CWide** self, int, CWide* at, unsigned int count, const CWide& value) { Fill(self, at, count, value); }
extern "C" void* __fastcall M24_erase(long** self, int, long* first, long* last) { return Erase(self, first, last); }
extern "C" void* __fastcall M25_erase(CStr** self, int, CStr* first, CStr* last) { return Erase(self, first, last); }
extern "C" void* __fastcall M26_erase(Time** self, int, Time* first, Time* last) { return Erase(self, first, last); }
extern "C" void* __fastcall M27_erase(Time** self, int, Time* first) { return Erase(self, first, first + 1); }
extern "C" void* __fastcall M28_erase(CWide** self, int, CWide* first, CWide* last) { return Erase(self, first, last); }
extern "C" void* __fastcall M29_erase(CWide** self, int, CWide* first) { return Erase(self, first, first + 1); }

namespace std { template<class C> class char_traits; template<class T> class allocator; template<class C, class T, class A> class basic_string; template<class C, class T, class A> bool __cdecl operator==(const basic_string<C, T, A>&, const C*); }
namespace std { template<> bool __cdecl operator==<unsigned short, char_traits<unsigned short>, allocator<unsigned short> >(const basic_string<unsigned short, char_traits<unsigned short>, allocator<unsigned short> >& a, const unsigned short* b) { return ((bool (__cdecl*)(const void*, const void*))M0_operator)(&a, b); } }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@M1_CCharString@12")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@M2_CCharString@16")
#pragma comment(linker, "/alternatename:??0CDateAndTime@@QAE@XZ=@M3_CDateAndTime@4")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@XZ=@M4_CWideString@4")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@M5_CCharString@4")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=@M6_CWideString@4")
#pragma comment(linker, "/alternatename:??4CWideString@@QAEABV0@ABV0@@Z=@M8_operator@12")
#pragma comment(linker, "/alternatename:??9CWideString@@QBE_NPBG@Z=@M9_operator@12")
#pragma comment(linker, "/alternatename:?AddRegionAndTimeInfo@CFrontEndManager@NUISystem@@IAEXABVCWideString@@@Z=@M10_AddRegionAndTimeInfo@12")
#pragma comment(linker, "/alternatename:?Get@CUserProfileManager@@SIAAV1@XZ=@M11_Get@0")
#pragma comment(linker, "/alternatename:?GetAutoSaveFileName@CUserProfileManager@@QBE?AVCWideString@@XZ=@M12_GetAutoSaveFileName@12")
#pragma comment(linker, "/alternatename:?GetEmptySlotName@CUserProfileManager@@QBE?AVCWideString@@XZ=@M13_GetEmptySlotName@12")
#pragma comment(linker, "/alternatename:?GetFileModifiedTime@CAFile@@SI?AVCDateAndTime@@ABVCWideString@@@Z=@M14_GetFileModifiedTime@8")
#pragma comment(linker, "/alternatename:?GetMaxSaveSlots@CUserProfileManager@@QBEJXZ=@M15_GetMaxSaveSlots@8")
#pragma comment(linker, "/alternatename:?GetPathNameFromFileName@CUserProfileManager@@QBE?AVCWideString@@ABV2@_N@Z=@M16_GetPathNameFromFileName@20")
#pragma comment(linker, "/alternatename:?GetSaveSlotFileName@CUserProfileManager@@QBEABVCWideString@@J@Z=@M17_GetSaveSlotFileName@12")
#pragma comment(linker, "/alternatename:?GetSortedSaveNamesAndTimes@CUserProfileManager@@QAEXAAV?$vector@VCWideString@@V?$allocator@VCWideString@@@std@@@std@@AAV?$vector@VCDateAndTime@@V?$allocator@VCDateAndTime@@@std@@@3@@Z=@M18_GetSortedSaveNamesAndTimes@16")
#pragma comment(linker, "/alternatename:?IsDebugProfile@CUserProfileManager@@QBE_NXZ=@M19_IsDebugProfile@8")
#pragma comment(linker, "/alternatename:?NullChar@CCharString@@1DB=_g_null")
#pragma comment(linker, "/alternatename:?ToCharString@CWideString@@QBE?AVCCharString@@XZ=@M21_ToCharString@12")
#pragma comment(linker, "/alternatename:?_M_fill_insert@?$vector@VCDateAndTime@@V?$allocator@VCDateAndTime@@@std@@@std@@QAEXPAVCDateAndTime@@IABV3@@Z=@M22__M_fill_insert@20")
#pragma comment(linker, "/alternatename:?_M_fill_insert@?$vector@VCWideString@@V?$allocator@VCWideString@@@std@@@std@@QAEXPAVCWideString@@IABV3@@Z=@M23__M_fill_insert@20")
#pragma comment(linker, "/alternatename:?erase@?$vector@JV?$allocator@J@std@@@std@@QAEPAJPAJ0@Z=@M24_erase@16")
#pragma comment(linker, "/alternatename:?erase@?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@QAEPAVCCharString@@PAV3@0@Z=@M25_erase@16")
#pragma comment(linker, "/alternatename:?erase@?$vector@VCDateAndTime@@V?$allocator@VCDateAndTime@@@std@@@std@@QAEPAVCDateAndTime@@PAV3@0@Z=@M26_erase@16")
#pragma comment(linker, "/alternatename:?erase@?$vector@VCDateAndTime@@V?$allocator@VCDateAndTime@@@std@@@std@@QAEPAVCDateAndTime@@PAV3@@Z=@M27_erase@12")
#pragma comment(linker, "/alternatename:?erase@?$vector@VCWideString@@V?$allocator@VCWideString@@@std@@@std@@QAEPAVCWideString@@PAV3@0@Z=@M28_erase@16")
#pragma comment(linker, "/alternatename:?erase@?$vector@VCWideString@@V?$allocator@VCWideString@@@std@@@std@@QAEPAVCWideString@@PAV3@@Z=@M29_erase@12")
#pragma comment(linker, "/alternatename:@GetSavedGameNames@12=?GetSavedGameNames@CFrontEndManager@NUISystem@@IAEXAAV?$vector@VCWideString@@V?$allocator@VCWideString@@@std@@@std@@@Z")
extern "C" void __fastcall GetSavedGameNames(void* self, int, CWide** names);
static long Answer(const char* call)
{
    if (strstr(call, "IsDebugProfile(")) return g_debug;
    if (strstr(call, "GetMaxSaveSlots(")) return 3;
    return 0;
}
static const char g_expected[] =
    "-- debug\n"
    "GetSortedSaveNamesAndTimes()\n"
    "?.IsDebugProfile()\n"
    "AddRegionAndTimeInfo(L'C:/One')\n"
    "names(L'One', L'Lost', L'Empty')\n"
    "times(1006, 0, 0)\n"
    "regions('region', '', '')\n"
    "maps('map', '', '')\n"
    "play times(500, 0, 0)\n"
    "-- autosave\n"
    "GetSortedSaveNamesAndTimes()\n"
    "?.IsDebugProfile()\n"
    "?.GetMaxSaveSlots()\n"
    "AddRegionAndTimeInfo(L'C:/AutoSave')\n"
    "GetSaveSlotFileName(0)\n"
    "AddRegionAndTimeInfo(L'C:/Slot1')\n"
    "GetSaveSlotFileName(1)\n"
    "GetSaveSlotFileName(2)\n"
    "names(L'AutoSave', L'Slot1', L'Empty', L'LostSlot')\n"
    "times(1011, 1008, 0, 0)\n"
    "regions('region', 'region', '', '')\n"
    "maps('map', 'map', '', '')\n"
    "play times(500, 500, 0, 0)\n"
    "-- no autosave\n"
    "GetSortedSaveNamesAndTimes()\n"
    "?.IsDebugProfile()\n"
    "?.GetMaxSaveSlots()\n"
    "GetSaveSlotFileName(0)\n"
    "AddRegionAndTimeInfo(L'C:/Slot1')\n"
    "GetSaveSlotFileName(1)\n"
    "GetSaveSlotFileName(2)\n"
    "names(L'Slot1', L'Empty', L'LostSlot')\n"
    "times(1008, 0, 0)\n"
    "regions('region', '', '')\n"
    "maps('map', '', '')\n"
    "play times(500, 0, 0)\n"
    "-- nothing\n"
    "GetSortedSaveNamesAndTimes()\n"
    "?.IsDebugProfile()\n"
    "?.GetMaxSaveSlots()\n"
    "GetSaveSlotFileName(0)\n"
    "AddRegionAndTimeInfo(L'C:/Slot1')\n"
    "GetSaveSlotFileName(1)\n"
    "GetSaveSlotFileName(2)\n"
    "names(L'Slot1', L'Empty', L'LostSlot')\n"
    "times(1008, 0, 0)\n"
    "regions('region', '', '')\n"
    "maps('map', '', '')\n"
    "play times(500, 0, 0)\n"
    "-- empty slots without a name\n"
    "GetSortedSaveNamesAndTimes()\n"
    "?.IsDebugProfile()\n"
    "?.GetMaxSaveSlots()\n"
    "AddRegionAndTimeInfo(L'C:/AutoSave')\n"
    "GetSaveSlotFileName(0)\n"
    "AddRegionAndTimeInfo(L'C:/Slot1')\n"
    "GetSaveSlotFileName(1)\n"
    "GetSaveSlotFileName(2)\n"
    "names(L'AutoSave', L'Slot1', L'LostSlot')\n"
    "times(1011, 1008, 0)\n"
    "regions('region', 'region', '', '')\n"
    "maps('map', 'map', '', '')\n"
    "play times(500, 500, 0, 0)\n";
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
    g_slots[0] = L"Slot1"; g_slots[1] = L""; g_slots[2] = L"LostSlot"; Set(3, L"One", L"Lost", L""); g_debug = true; Run("debug"); Set(2, L"One", L"AUTOSAVE", 0); g_debug = false; Run("autosave"); Set(1, L"One", 0, 0); Run("no autosave"); Set(0, 0, 0, 0); Run("nothing"); g_noName = true; Set(1, L"autosave", 0, 0); Run("empty slots without a name");
    if (g_show) { printf("live %d\n", g_live); return 0; }                         // with an argument: only the list of the calls
    if (Compare()) return 1;
    if (g_live != 11) { printf("FAIL: %d strings are left\n", g_live); return 1; }
    puts("00597df7_TEST PASS");
    return 0;
}
