// Behaviour test for 0x0066CF00 CRegionMinimap::PopulateRegionMinimap(const CWorldMap&), linked with the row's object: a map of 4 by 4 cells with every theme number, the light where the theme uses it, one cell outside the
// map; then the buildings: one with a mesh over some cells, one reaching over the region's edge, one without mesh, one without physics and three that a scan leaves out.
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

struct Def { void** Table; long Count; char Raw[0x178]; };                                                  // a def: references at +4, its sub defs by type name
struct SubDef { Def* Owner; const char* Type; long Info[2]; }; static SubDef g_subs[60]; static int g_subCount = 0; static void* g_defTable[24];
static void* __fastcall GetPSubDefInfo(void* self, int, const CStr& type) { for (int i = 0; i < g_subCount; ++i) if (g_subs[i].Owner == self && !strcmp(g_subs[i].Type, Text(type))) return g_subs[i].Info; return 0; }
static Def* MakeDef(const char* name) { Def* d = (Def*)calloc(1, sizeof(Def)); for (int i = 0; i < 24; ++i) if (!g_defTable[i]) g_defTable[i] = (void*)UnusedSlot; g_defTable[14] = (void*)GetPSubDefInfo; d->Table = g_defTable; d->Count = 1000; Put(d, 0x1c, "defs"); Name(d, name); return d; }
static void AddSub(Def* owner, const char* type, long index) { SubDef& s = g_subs[g_subCount++]; s.Owner = owner; s.Type = type; s.Info[0] = index; }
static Def* DefOf(const char* call) { char b[20]; sprintf(b, "def%d", atoi(strchr(call, '(') + 1)); return (Def*)Named(b); }                    // a GetPDefFromGlobalIndex call
struct Cell { long Theme; float Light; }; struct Lighting { long Theme; bool Use; };
extern "C" { void* PMainGameComponent; Lighting g_lighting[9]; }
static char g_minimap[0x64], g_game[0x40], g_world[0x198], g_tools[0x18], g_map[4], g_physics[7][8]; static Cell g_cells[17]; static Link** g_list; static long g_calls = 0;
static long __fastcall GetPhysicsMeshInfo(void* self) { B(self, "GetPhysicsMeshInfo"); return E(); }
// stand-ins: outside functions first, then the class-table slots
extern "C" void __fastcall M0_CPhysicsMeshObject(void* self, int) { B(self, "~CPhysicsMeshObject");  E(); }
extern "C" void* __fastcall M1_GetBoundingBoxCentre(void* self, int, void* r) { B(self, "GetBoundingBoxCentre");  long v = E(); for (int i = 0; i < 3; ++i) ((float*)r)[i] = v ? ((float*)v)[i] : 0; return r; }
extern "C" void* __fastcall M2_GetBoundingBoxXEdge(void* self, int, void* r) { B(self, "GetBoundingBoxXEdge");  long v = E(); for (int i = 0; i < 3; ++i) ((float*)r)[i] = v ? ((float*)v)[i] : 0; return r; }
extern "C" void* __fastcall M3_GetBoundingBoxYEdge(void* self, int, void* r) { B(self, "GetBoundingBoxYEdge");  long v = E(); for (int i = 0; i < 3; ++i) ((float*)r)[i] = v ? ((float*)v)[i] : 0; return r; }
extern "C" void __fastcall M4_GetBoundingInfo(void* self, int, float* centre, float& radius) { B(self, "GetBoundingInfo"); E(); bool edge = self == g_physics[1]; centre[0] = edge ? 95.0f : 115.0f; centre[1] = edge ? 238.0f : 215.0f; centre[2] = 0; radius = 6; }
extern "C" float __fastcall M5_GetGroundSizeZAt(void* self, int, const float* a0) { B(self, "GetGroundSizeZAt"); F(a0[0]); F(a0[1]); F(a0[2]); long v = E(); return *(float*)&v; }
extern "C" void* __fastcall M6_GetPDefFromGlobalIndex(void* self, int, void* r, long a0) { B(self, "GetPDefFromGlobalIndex"); N(a0); long v = E(); *(long*)r = v; if (v) ++((long*)v)[1]; return r; }
extern "C" void* __fastcall M7_GetPhysicsMeshObject(void* self, int, void* r) { B(self, "GetPhysicsMeshObject"); E(); memset(r, 0, 0x40); return r; }
extern "C" bool __fastcall M8_GetPointIntersectionFromTo(void* self, int, const float* a0, const float* a1, void* a2) { B(self, "GetPointIntersectionFromTo"); F(a0[0]); F(a0[1]); F(a0[2]); F(a1[0]); F(a1[1]); F(a1[2]); I(a2); return E() != 0; }
extern "C" long __fastcall M9_GetStrongestEngineThemeAt(void* self, int, const float* p, long& strength) { B(self, "GetStrongestEngineThemeAt"); F(p[0]); F(p[1]); F(p[2]); N(strength); long r = E(); strength = r * 10; return r; }
extern "C" float __fastcall M10_IlluminateRegionMinimapTheme(void* self, int, void* a0, const float* a1) { B(self, "IlluminateRegionMinimapTheme"); I(a0); F(a1[0]); F(a1[1]); F(a1[2]); long v = E(); return *(float*)&v; }
extern "C" bool __fastcall M11_IsPosInMap(void* self, int, const float* a0) { B(self, "IsPosInMap"); F(a0[0]); F(a0[1]); F(a0[2]); return E() != 0; }
extern "C" void* __fastcall M13_PeekClassList(void* self, int) { B(self, "PeekClassList");  return (void*)E(); }
extern "C" void* __fastcall M14_PeekDefinitionManager(void* self, int) { B(self, "PeekDefinitionManager");  return (void*)E(); }

#pragma comment(linker, "/alternatename:??1CPhysicsMeshObject@@UAE@XZ=@M0_CPhysicsMeshObject@8")
#pragma comment(linker, "/alternatename:?GetBoundingBoxCentre@CPhysicsMeshObject@@QBE?AVC3DVector@@XZ=@M1_GetBoundingBoxCentre@12")
#pragma comment(linker, "/alternatename:?GetBoundingBoxXEdge@CPhysicsMeshObject@@QBE?AVC3DVector@@XZ=@M2_GetBoundingBoxXEdge@12")
#pragma comment(linker, "/alternatename:?GetBoundingBoxYEdge@CPhysicsMeshObject@@QBE?AVC3DVector@@XZ=@M3_GetBoundingBoxYEdge@12")
#pragma comment(linker, "/alternatename:?GetBoundingInfo@CTCPhysicsBase@@QBEXAAVC3DVector@@AAM@Z=@M4_GetBoundingInfo@16")
#pragma comment(linker, "/alternatename:?GetGroundSizeZAt@CWorldMap@@QBEMABVC3DVector@@@Z=@M5_GetGroundSizeZAt@12")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@J@Z=@M6_GetPDefFromGlobalIndex@16")
#pragma comment(linker, "/alternatename:?GetPhysicsMeshObject@CTCPhysicsBase@@QBE?AVCPhysicsMeshObject@@XZ=@M7_GetPhysicsMeshObject@12")
#pragma comment(linker, "/alternatename:?GetPointIntersectionFromTo@CPhysicsMeshObject@@QBE_NABVC3DVector@@0AAVCMeshIntersectionData@@@Z=@M8_GetPointIntersectionFromTo@20")
#pragma comment(linker, "/alternatename:?GetStrongestEngineThemeAt@CWorldMap@@QBEJABVC3DVector@@AAJ@Z=@M9_GetStrongestEngineThemeAt@16")
#pragma comment(linker, "/alternatename:?IlluminateRegionMinimapTheme@CRegionMinimap@@QBEMABVCWorldMap@@ABVC3DVector@@@Z=@M10_IlluminateRegionMinimapTheme@16")
#pragma comment(linker, "/alternatename:?IsPosInMap@CWorldMap@@QBE_NABVC3DVector@@@Z=@M11_IsPosInMap@12")
#pragma comment(linker, "/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_PMainGameComponent")
#pragma comment(linker, "/alternatename:?PeekClassList@CThingSearchTools@@IBEABV?$list@PAVCClass@@V?$allocator@PAVCClass@@@std@@@std@@XZ=@M13_PeekClassList@8")
#pragma comment(linker, "/alternatename:?PeekDefinitionManager@CMainGameComponent@@QBEABVCGameDefinitionManager@@XZ=@M14_PeekDefinitionManager@8")
#pragma comment(linker, "/alternatename:?g_RegionMinimapLightingMap@@3PAURegionMinimapLightingMap@@A=_g_lighting")
#pragma comment(linker, "/alternatename:@Populate@12=?PopulateRegionMinimap@CRegionMinimap@@QAEXABVCWorldMap@@@Z")
extern "C" void __fastcall Populate(void* self, int, void* map);
static long Answer(const char* call)
{
    if (strstr(call, "GetStrongestEngineThemeAt(")) return ++g_calls;
    if (strstr(call, "PeekDefinitionManager(")) return (long)"defs";
    if (strstr(call, "GetPDefFromGlobalIndex(")) return (long)DefOf(call);
    if (strstr(call, "IsPosInMap(")) return strstr(call, "130, 220") == 0;
    if (strstr(call, "PeekClassList(")) return (long)g_list;
    if (strstr(call, "GetPhysicsMeshInfo(")) return strstr(call, "physics2") ? 0 : 1;
    if (strstr(call, "GetGroundSizeZAt(")) { static float z = 5; return *(long*)&z; }
    if (strstr(call, "Illuminate")) { static float v; v = 0.5f + g_calls; return *(long*)&v; }
    if (strstr(call, "GetPointIntersectionFromTo(")) return strstr(call, "(120") != 0 || strstr(call, "(100, 230") != 0;
    if (strstr(call, "BoundingBox")) { static float v[3] = { 1, 2, 3 }; return (long)v; }
    return 0;
}
static const char g_expected[] =
    "map.GetStrongestEngineThemeAt(100, 200, 0, 0)\n"
    "?.PeekDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(1)\n"
    "map.IsPosInMap(100, 200, 0)\n"
    "map.GetStrongestEngineThemeAt(110, 200, 0, 10)\n"
    "?.PeekDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(2)\n"
    "map.IsPosInMap(110, 200, 0)\n"
    "minimap.IlluminateRegionMinimapTheme(map, 110, 200, 0)\n"
    "map.GetStrongestEngineThemeAt(120, 200, 0, 20)\n"
    "?.PeekDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(3)\n"
    "map.IsPosInMap(120, 200, 0)\n"
    "map.GetStrongestEngineThemeAt(130, 200, 0, 30)\n"
    "?.PeekDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(4)\n"
    "map.IsPosInMap(130, 200, 0)\n"
    "map.GetStrongestEngineThemeAt(100, 210, 0, 40)\n"
    "?.PeekDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(5)\n"
    "map.IsPosInMap(100, 210, 0)\n"
    "map.GetStrongestEngineThemeAt(110, 210, 0, 50)\n"
    "?.PeekDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(6)\n"
    "map.IsPosInMap(110, 210, 0)\n"
    "map.GetStrongestEngineThemeAt(120, 210, 0, 60)\n"
    "?.PeekDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(7)\n"
    "map.IsPosInMap(120, 210, 0)\n"
    "minimap.IlluminateRegionMinimapTheme(map, 120, 210, 0)\n"
    "map.GetStrongestEngineThemeAt(130, 210, 0, 70)\n"
    "?.PeekDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(8)\n"
    "map.IsPosInMap(130, 210, 0)\n"
    "minimap.IlluminateRegionMinimapTheme(map, 130, 210, 0)\n"
    "map.GetStrongestEngineThemeAt(100, 220, 0, 80)\n"
    "?.PeekDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(9)\n"
    "map.IsPosInMap(100, 220, 0)\n"
    "minimap.IlluminateRegionMinimapTheme(map, 100, 220, 0)\n"
    "map.GetStrongestEngineThemeAt(110, 220, 0, 90)\n"
    "?.PeekDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(10)\n"
    "map.IsPosInMap(110, 220, 0)\n"
    "map.GetStrongestEngineThemeAt(120, 220, 0, 100)\n"
    "?.PeekDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(11)\n"
    "map.IsPosInMap(120, 220, 0)\n"
    "map.GetStrongestEngineThemeAt(130, 220, 0, 110)\n"
    "?.PeekDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(12)\n"
    "map.IsPosInMap(130, 220, 0)\n"
    "map.GetStrongestEngineThemeAt(100, 230, 0, 120)\n"
    "?.PeekDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(13)\n"
    "map.IsPosInMap(100, 230, 0)\n"
    "map.GetStrongestEngineThemeAt(110, 230, 0, 130)\n"
    "?.PeekDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(14)\n"
    "map.IsPosInMap(110, 230, 0)\n"
    "map.GetStrongestEngineThemeAt(120, 230, 0, 140)\n"
    "?.PeekDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(15)\n"
    "map.IsPosInMap(120, 230, 0)\n"
    "map.GetStrongestEngineThemeAt(130, 230, 0, 150)\n"
    "?.PeekDefinitionManager()\n"
    "?.GetPDefFromGlobalIndex(16)\n"
    "map.IsPosInMap(130, 230, 0)\n"
    "tools.PeekClassList()\n"
    "physics0.GetPhysicsMeshInfo()\n"
    "physics0.GetPhysicsMeshObject()\n"
    "?.GetBoundingBoxXEdge()\n"
    "?.GetBoundingBoxYEdge()\n"
    "?.GetBoundingBoxCentre()\n"
    "physics0.GetBoundingInfo()\n"
    "map.GetGroundSizeZAt(100, 200, 0)\n"
    "?.GetPointIntersectionFromTo(100, 200, 105, 100, 200, 5, ?)\n"
    "map.GetGroundSizeZAt(110, 200, 0)\n"
    "?.GetPointIntersectionFromTo(110, 200, 105, 110, 200, 5, ?)\n"
    "map.GetGroundSizeZAt(120, 200, 0)\n"
    "?.GetPointIntersectionFromTo(120, 200, 105, 120, 200, 5, ?)\n"
    "map.GetGroundSizeZAt(100, 210, 0)\n"
    "?.GetPointIntersectionFromTo(100, 210, 105, 100, 210, 5, ?)\n"
    "map.GetGroundSizeZAt(110, 210, 0)\n"
    "?.GetPointIntersectionFromTo(110, 210, 105, 110, 210, 5, ?)\n"
    "map.GetGroundSizeZAt(120, 210, 0)\n"
    "?.GetPointIntersectionFromTo(120, 210, 105, 120, 210, 5, ?)\n"
    "map.GetGroundSizeZAt(100, 220, 0)\n"
    "?.GetPointIntersectionFromTo(100, 220, 105, 100, 220, 5, ?)\n"
    "map.GetGroundSizeZAt(110, 220, 0)\n"
    "?.GetPointIntersectionFromTo(110, 220, 105, 110, 220, 5, ?)\n"
    "map.GetGroundSizeZAt(120, 220, 0)\n"
    "?.GetPointIntersectionFromTo(120, 220, 105, 120, 220, 5, ?)\n"
    "?.~CPhysicsMeshObject()\n"
    "physics1.GetPhysicsMeshInfo()\n"
    "physics1.GetPhysicsMeshObject()\n"
    "?.GetBoundingBoxXEdge()\n"
    "?.GetBoundingBoxYEdge()\n"
    "?.GetBoundingBoxCentre()\n"
    "physics1.GetBoundingInfo()\n"
    "map.GetGroundSizeZAt(100, 220, 0)\n"
    "?.GetPointIntersectionFromTo(100, 220, 105, 100, 220, 5, ?)\n"
    "map.GetGroundSizeZAt(100, 230, 0)\n"
    "?.GetPointIntersectionFromTo(100, 230, 105, 100, 230, 5, ?)\n"
    "?.~CPhysicsMeshObject()\n"
    "physics2.GetPhysicsMeshInfo()\n"
    "   row 0: 4 0, 7 2.5, 8 0, 6 0,\n"
    "   row 1: 2 0, 8 0, 8 7.5, 5 8.5,\n"
    "   row 2: 3 9.5, 0 0, 8 0, 0 0,\n"
    "   row 3: 8 0, 6 0, 2 0, 8 0,\n";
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
    Put(g_minimap, 0, 4L); static const long box[4] = { 100, 200, 140, 240 }; memcpy(g_minimap + 4, box, 16); memcpy(g_minimap + 0x14, box, 16); Put(g_minimap, 0x48, (void*)g_cells); for (int i = 0; i < 17; ++i) { g_cells[i].Theme = 77; g_cells[i].Light = 7; }
    for (int i = 0; i < 9; ++i) { g_lighting[i].Theme = i; g_lighting[i].Use = i % 2; }
    for (int i = 1; i <= 16; ++i) { char b[10]; sprintf(b, "def%d", i); Put(MakeDef(b), 0x90, (long)(i * 3 % 10)); }
    PMainGameComponent = g_game; Put(g_game, 0x24, (void*)g_world); Put(g_world, 0x20, (void*)g_tools); Name(g_map, "map"); Name(g_tools, "tools"); Name(g_minimap, "minimap");
    static void* physicsTable[100]; for (int i = 0; i < 100; ++i) physicsTable[i] = (void*)UnusedSlot; physicsTable[0x174 / 4] = (void*)GetPhysicsMeshInfo; for (int i = 0; i < 7; ++i) { Put(g_physics[i], 0, (void*)physicsTable); static const char* n[7] = { "physics0", "physics1", "physics2", "", "physics4", "physics5", "physics6" }; Name(g_physics[i], n[i]); }
    static char things[7][0xd8]; static Link* list = NewList(); g_list = &list; for (int i = 0; i < 7; ++i) { Append(list, things[i]); if (i != 3) Put(things[i], 0x60, (void*)g_physics[i]); Put(things[i], 0x6c, i == 4 ? 0x46L : 0x147L); things[i][0x91] = i == 5 ? 0x08 : i == 6 ? 0x2c : 0x0c; }
    Populate(g_minimap, 0, g_map);
    for (int y = 0; y < 4; ++y) { char b[200]; sprintf(b, "   row %d:", y); for (int x = 0; x < 4; ++x) sprintf(b + strlen(b), " %ld %.4g,", g_cells[4 * y + x].Theme, g_cells[4 * y + x].Light); Say(b); } CHECK2(g_cells[16].Theme == 77);
    if (g_show) { printf("live %d\n", g_live); return 0; }                         // with an argument: only the list of the calls
    if (Compare()) return 1;
    if (g_live != 0) { printf("FAIL: %d strings are left\n", g_live); return 1; }
    puts("0066cf00_TEST PASS");
    return 0;
}
