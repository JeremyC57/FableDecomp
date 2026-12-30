// Behaviour test for 0x00666EF0 CThingCreatureBase::AutoPlaceNearBuilding(const CThingBuilding*, float), linked with the row's object: no building, a dead one and one without a mesh; then the points that the building owns, in the order the seed gives:
// dead, wrong and switched ones are left out, a point counts when it lies in this building and a place near it can be reached; without points ten tries round the building; with and without a containment volume.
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

struct SComponent { long Type; void* Component; };
static char g_thing[0xc0];                                                                                  // type bits of the components +0x20, their map +0x44
static void Give(char* thing, long type, SComponent* map, int count) { thing[0x20 + type / 8] |= 1 << (type & 7); Put(thing, 0x44, map); Put(thing, 0x48, map + count); }
extern "C" { void* BUILDING_BOUNDRY; bool __fastcall AutoPlace(void* self, int, const void* building, float distance); }
static Link* g_things = NewList(); static char g_world[0x40]; static unsigned long g_seed = 12345; static bool g_volume = false; static int g_outside = 0, g_near = 0, g_wander = 0, g_same = 0; static const char* g_mesh = "mesh"; static void* g_physics[100];
static void* Self(const char* call) { char b[60]; int n = strcspn(call, "."); memcpy(b, call, n); b[n] = 0; return Named(b); }                                // whose function it was
static bool Is(const char* call, const char* what) { const char* d = strchr(call, '.'); size_t n = strlen(what); return d && !strncmp(d + 1, what, n) && d[n + 1] == '('; }
static void* Argument(const char* call) { char b[60]; const char* q = strchr(call, '(') + 1; if (*q == ')') q += 2; int n = strcspn(q, ",)"); memcpy(b, q, n); b[n] = 0; return Named(b); }
static const void* __fastcall GetPhysicsMeshInfo(void* self) { B(self, "GetPhysicsMeshInfo"); E(); return g_mesh; }                                              // two entries of the physics component's class table
static void __fastcall ResetPosition(void* self, int, const float* place) { B(self, "ResetPosition"); F(place[0]); F(place[1]); F(place[2]); E(); }
static char* NewThing(const char* name, char type, float x, float y)                                                                                             // a thing with its type, scan flags and physics component
{
    char* t = (char*)calloc(1, 0x200); char* p = (char*)calloc(1, 0x80); Name(t, name); char b[40]; sprintf(b, "%s physics", name); Name(p, b);
    t[0x10] = type; t[0x91] = 0x0c; Put(t, 0x60, p); Put(p, 0, (void*)g_physics); Put(p, 0x28, x); Put(p, 0x2c, y); Put(p, 0x34, 1.0f); return t;
}
static void* Flag(void* thing, int flag) { ((char*)thing)[0x91] ^= flag; return thing; }
static void Own(Link* list, void* thing) { Link* n = (Link*)calloc(1, 0x20); n->Next = list; n->Prev = list->Prev; list->Prev->Next = n; list->Prev = n; Put(n, 0xc, thing); }
static void Place(void* creature, void* building, float distance) { char b[40]; bool r = AutoPlace(creature, 0, building, distance); sprintf(b, "%d", r); Say(b); }
// stand-ins: outside functions first, then the class-table slots
extern "C" void* __fastcall M0_CCharString(CStr* self, int, const CStr& other) { new (self) CStr(other); return self; }
extern "C" void __fastcall M1_CCharString(CStr* self) { self->~CStr(); }
extern "C" void __fastcall M2_CPhysicsMeshObject(void* self, int) { B(self, "~CPhysicsMeshObject");  E(); }
extern "C" bool __fastcall M3_operator(void* self, int, void* a0) { B(self, "operator()"); I(a0); return E() != 0; }
extern "C" unsigned long __fastcall M5_GFROR13(unsigned long n) { return n >> 13 | n << 19; }
extern "C" void __fastcall M6_GetBoundingInfo(char* self, int, float* centre, float& radius) { memcpy(centre, self + 0x28, 12); radius = AT(float, self, 0x34); }
extern "C" bool __fastcall M7_GetNearbyWanderPosition(void* self, int, const float* from, float radius, float* place, bool flag) { B(self, "GetNearbyWanderPosition"); F(from[0]); F(from[1]); F(radius); N(flag); E(); place[0] = from[0] + radius; return --g_wander == 0; }
extern "C" bool __fastcall M8_GetNearestNavigablePosTo(void* self, int, const float* from, float distance, float* place) { B(self, "GetNearestNavigablePosTo"); F(from[0]); F(from[1]); F(distance); E(); if (!g_same) { place[0] = from[0] + 0.5f; place[1] = from[1]; } else --g_same; place[2] = 9; return --g_near <= 0; }
extern "C" void* __fastcall M9_GetPItem(void** self) { return self[1]; }
extern "C" void* __fastcall M10_GetPWorldSeed(void* self, int) { B(self, "GetPWorldSeed");  return (void*)E(); }
extern "C" void* __fastcall M11_GetPhysPos(void* self, int, void* r) { B(self, "GetPhysPos");  long v = E(); for (int i = 0; i < 3; ++i) ((float*)r)[i] = v ? ((float*)v)[i] : 0; return r; }
extern "C" void* __fastcall M12_GetPhysicsMeshObject(void* self, int, void* result) { B(self, "GetPhysicsMeshObject"); E(); Name(result, "mesh object"); return result; }
extern "C" void* __fastcall M13_GetPos(void* self, int) { B(self, "GetPos");  return (void*)E(); }
extern "C" void* __fastcall M14_GetWorld(void* self, int) { B(self, "GetWorld");  return (void*)E(); }
extern "C" bool __fastcall M15_HasContainmentVolume(void* self, int, const CStr& a0) { B(self, "HasContainmentVolume"); Q(a0); return E() != 0; }
extern "C" void __fastcall M16_InterruptNavigation(void* self, int) { B(self, "InterruptNavigation");  E(); }
extern "C" bool __fastcall M17_IsPointInside(void* self, int, const float* a0) { B(self, "IsPointInside"); F(a0[0]); F(a0[1]); F(a0[2]); return E() != 0; }
extern "C" void* __fastcall M18_PeekTypeList(void* self, int, long a0) { B(self, "PeekTypeList"); N(a0); return (void*)E(); }

#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@M0_CCharString@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@M1_CCharString@4")
#pragma comment(linker, "/alternatename:??1CPhysicsMeshObject@@UAE@XZ=@M2_CPhysicsMeshObject@8")
#pragma comment(linker, "/alternatename:??RCThingFilter_PosInContainmentVolume@@QBE_NABVCThing@@@Z=@M3_operator@12")
#pragma comment(linker, "/alternatename:?BUILDING_BOUNDRY@@3VCCharString@@B=_BUILDING_BOUNDRY")
#pragma comment(linker, "/alternatename:?GFROR13@@YIJK@Z=@M5_GFROR13@4")
#pragma comment(linker, "/alternatename:?GetBoundingInfo@CTCPhysicsBase@@QBEXAAVC3DVector@@AAM@Z=@M6_GetBoundingInfo@16")
#pragma comment(linker, "/alternatename:?GetNearbyWanderPosition@CTCCreatureNavigation@@QBE_NABVC3DVector@@MAAV2@_N@Z=@M7_GetNearbyWanderPosition@24")
#pragma comment(linker, "/alternatename:?GetNearestNavigablePosTo@CTCCreatureNavigation@@QBE_NABVC3DVector@@MAAV2@@Z=@M8_GetNearestNavigablePosTo@20")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@M9_GetPItem@4")
#pragma comment(linker, "/alternatename:?GetPWorldSeed@CThing@@IBEPAKXZ=@M10_GetPWorldSeed@8")
#pragma comment(linker, "/alternatename:?GetPhysPos@CThing@@QBE?AVC3DVector@@XZ=@M11_GetPhysPos@12")
#pragma comment(linker, "/alternatename:?GetPhysicsMeshObject@CTCPhysicsBase@@QBE?AVCPhysicsMeshObject@@XZ=@M12_GetPhysicsMeshObject@12")
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=@M13_GetPos@8")
#pragma comment(linker, "/alternatename:?GetWorld@CThing@@IAEAAVCWorld@@XZ=@M14_GetWorld@8")
#pragma comment(linker, "/alternatename:?HasContainmentVolume@CPhysicsMeshObject@@QBE_NABVCCharString@@@Z=@M15_HasContainmentVolume@12")
#pragma comment(linker, "/alternatename:?InterruptNavigation@CTCCreatureNavigation@@QAEXXZ=@M16_InterruptNavigation@8")
#pragma comment(linker, "/alternatename:?IsPointInside@CThingBuilding@@QBE_NABVC3DVector@@@Z=@M17_IsPointInside@12")
#pragma comment(linker, "/alternatename:?PeekTypeList@CThingSearchTools@@IBEABV?$list@PAVCClass@@V?$allocator@PAVCClass@@@std@@@std@@J@Z=@M18_PeekTypeList@12")
#pragma comment(linker, "/alternatename:@AutoPlace@16=?AutoPlaceNearBuilding@CThingCreatureBase@@QAE_NPBVCThingBuilding@@M@Z")
extern "C" bool __fastcall AutoPlace(void* self, int, const void* building, float distance);
static long Answer(const char* call)
{
    if (Is(call, "GetPos")) return (long)(AT(char*, Self(call), 0x60) + 0x28);
    if (Is(call, "GetPhysPos")) return (long)(AT(char*, Self(call), 0x60) + 0x28);
    if (Is(call, "GetPWorldSeed")) return (long)&g_seed;
    if (Is(call, "HasContainmentVolume")) return g_volume;
    if (Is(call, "GetWorld")) return (long)g_world;
    if (Is(call, "PeekTypeList")) return (long)&g_things;
    if (Is(call, "IsPointInside")) return g_outside-- <= 0;
    if (strstr(call, "operator()(")) { float* p = AT(float*, Argument(call), 0x60) + 10; return (p[0] > 400) == (strstr(call, "other") != 0); }
    return 0;
}
static const char g_expected[] =
    "-- no building\n"
    "0\n"
    "-- dead\n"
    "0\n"
    "-- without a mesh\n"
    "house physics.GetPhysicsMeshInfo()\n"
    "house physics.GetPhysicsMeshInfo()\n"
    "house physics.GetPhysicsMeshInfo()\n"
    "house physics.GetPhysicsMeshInfo()\n"
    "house physics.GetPhysicsMeshInfo()\n"
    "house physics.GetPhysicsMeshInfo()\n"
    "house physics.GetPhysicsMeshInfo()\n"
    "house physics.GetPhysicsMeshInfo()\n"
    "house physics.GetPhysicsMeshInfo()\n"
    "house physics.GetPhysicsMeshInfo()\n"
    "0\n"
    "-- nothing near it can be reached\n"
    "house physics.GetPhysicsMeshInfo()\n"
    "house physics.GetPhysicsMeshObject()\n"
    "mesh object.HasContainmentVolume('BUILDING_BOUNDRY')\n"
    "mesh object.~CPhysicsMeshObject()\n"
    "house.GetPhysPos()\n"
    "navigation.GetNearbyWanderPosition(100, 200, 25, 0)\n"
    "house physics.GetPhysicsMeshInfo()\n"
    "house physics.GetPhysicsMeshObject()\n"
    "mesh object.HasContainmentVolume('BUILDING_BOUNDRY')\n"
    "mesh object.~CPhysicsMeshObject()\n"
    "house.GetPhysPos()\n"
    "navigation.GetNearbyWanderPosition(100, 200, 25, 0)\n"
    "house physics.GetPhysicsMeshInfo()\n"
    "house physics.GetPhysicsMeshObject()\n"
    "mesh object.HasContainmentVolume('BUILDING_BOUNDRY')\n"
    "mesh object.~CPhysicsMeshObject()\n"
    "house.GetPhysPos()\n"
    "navigation.GetNearbyWanderPosition(100, 200, 25, 0)\n"
    "house physics.GetPhysicsMeshInfo()\n"
    "house physics.GetPhysicsMeshObject()\n"
    "mesh object.HasContainmentVolume('BUILDING_BOUNDRY')\n"
    "mesh object.~CPhysicsMeshObject()\n"
    "house.GetPhysPos()\n"
    "navigation.GetNearbyWanderPosition(100, 200, 25, 0)\n"
    "house physics.GetPhysicsMeshInfo()\n"
    "house physics.GetPhysicsMeshObject()\n"
    "mesh object.HasContainmentVolume('BUILDING_BOUNDRY')\n"
    "mesh object.~CPhysicsMeshObject()\n"
    "house.GetPhysPos()\n"
    "navigation.GetNearbyWanderPosition(100, 200, 25, 0)\n"
    "house physics.GetPhysicsMeshInfo()\n"
    "house physics.GetPhysicsMeshObject()\n"
    "mesh object.HasContainmentVolume('BUILDING_BOUNDRY')\n"
    "mesh object.~CPhysicsMeshObject()\n"
    "house.GetPhysPos()\n"
    "navigation.GetNearbyWanderPosition(100, 200, 25, 0)\n"
    "house physics.GetPhysicsMeshInfo()\n"
    "house physics.GetPhysicsMeshObject()\n"
    "mesh object.HasContainmentVolume('BUILDING_BOUNDRY')\n"
    "mesh object.~CPhysicsMeshObject()\n"
    "house.GetPhysPos()\n"
    "navigation.GetNearbyWanderPosition(100, 200, 25, 0)\n"
    "house physics.GetPhysicsMeshInfo()\n"
    "house physics.GetPhysicsMeshObject()\n"
    "mesh object.HasContainmentVolume('BUILDING_BOUNDRY')\n"
    "mesh object.~CPhysicsMeshObject()\n"
    "house.GetPhysPos()\n"
    "navigation.GetNearbyWanderPosition(100, 200, 25, 0)\n"
    "house physics.GetPhysicsMeshInfo()\n"
    "house physics.GetPhysicsMeshObject()\n"
    "mesh object.HasContainmentVolume('BUILDING_BOUNDRY')\n"
    "mesh object.~CPhysicsMeshObject()\n"
    "house.GetPhysPos()\n"
    "navigation.GetNearbyWanderPosition(100, 200, 25, 0)\n"
    "house physics.GetPhysicsMeshInfo()\n"
    "house physics.GetPhysicsMeshObject()\n"
    "mesh object.HasContainmentVolume('BUILDING_BOUNDRY')\n"
    "mesh object.~CPhysicsMeshObject()\n"
    "house.GetPhysPos()\n"
    "navigation.GetNearbyWanderPosition(100, 200, 25, 0)\n"
    "0\n"
    "-- the third try, no containment\n"
    "house physics.GetPhysicsMeshInfo()\n"
    "house physics.GetPhysicsMeshObject()\n"
    "mesh object.HasContainmentVolume('BUILDING_BOUNDRY')\n"
    "mesh object.~CPhysicsMeshObject()\n"
    "house.GetPhysPos()\n"
    "navigation.GetNearbyWanderPosition(100, 200, 25, 0)\n"
    "house physics.GetPhysicsMeshInfo()\n"
    "house physics.GetPhysicsMeshObject()\n"
    "mesh object.HasContainmentVolume('BUILDING_BOUNDRY')\n"
    "mesh object.~CPhysicsMeshObject()\n"
    "house.GetPhysPos()\n"
    "navigation.GetNearbyWanderPosition(100, 200, 25, 0)\n"
    "house physics.GetPhysicsMeshInfo()\n"
    "house physics.GetPhysicsMeshObject()\n"
    "mesh object.HasContainmentVolume('BUILDING_BOUNDRY')\n"
    "mesh object.~CPhysicsMeshObject()\n"
    "house.GetPhysPos()\n"
    "navigation.GetNearbyWanderPosition(100, 200, 25, 0)\n"
    "navigation.InterruptNavigation()\n"
    "creature physics.ResetPosition(125, 200, 0)\n"
    "navigation.InterruptNavigation()\n"
    "1\n"
    "-- containment, the first place lies outside\n"
    "house physics.GetPhysicsMeshInfo()\n"
    "house physics.GetPhysicsMeshObject()\n"
    "mesh object.HasContainmentVolume('BUILDING_BOUNDRY')\n"
    "mesh object.~CPhysicsMeshObject()\n"
    "house.GetPhysPos()\n"
    "navigation.GetNearbyWanderPosition(100, 200, 10, 0)\n"
    "house.IsPointInside(110, 200, 0)\n"
    "house physics.GetPhysicsMeshInfo()\n"
    "house physics.GetPhysicsMeshObject()\n"
    "mesh object.HasContainmentVolume('BUILDING_BOUNDRY')\n"
    "mesh object.~CPhysicsMeshObject()\n"
    "house.GetPhysPos()\n"
    "navigation.GetNearbyWanderPosition(100, 200, 10, 0)\n"
    "house physics.GetPhysicsMeshInfo()\n"
    "house physics.GetPhysicsMeshObject()\n"
    "mesh object.HasContainmentVolume('BUILDING_BOUNDRY')\n"
    "mesh object.~CPhysicsMeshObject()\n"
    "house.GetPhysPos()\n"
    "navigation.GetNearbyWanderPosition(100, 200, 10, 0)\n"
    "house physics.GetPhysicsMeshInfo()\n"
    "house physics.GetPhysicsMeshObject()\n"
    "mesh object.HasContainmentVolume('BUILDING_BOUNDRY')\n"
    "mesh object.~CPhysicsMeshObject()\n"
    "house.GetPhysPos()\n"
    "navigation.GetNearbyWanderPosition(100, 200, 10, 0)\n"
    "house physics.GetPhysicsMeshInfo()\n"
    "house physics.GetPhysicsMeshObject()\n"
    "mesh object.HasContainmentVolume('BUILDING_BOUNDRY')\n"
    "mesh object.~CPhysicsMeshObject()\n"
    "house.GetPhysPos()\n"
    "navigation.GetNearbyWanderPosition(100, 200, 10, 0)\n"
    "house physics.GetPhysicsMeshInfo()\n"
    "house physics.GetPhysicsMeshObject()\n"
    "mesh object.HasContainmentVolume('BUILDING_BOUNDRY')\n"
    "mesh object.~CPhysicsMeshObject()\n"
    "house.GetPhysPos()\n"
    "navigation.GetNearbyWanderPosition(100, 200, 10, 0)\n"
    "house physics.GetPhysicsMeshInfo()\n"
    "house physics.GetPhysicsMeshObject()\n"
    "mesh object.HasContainmentVolume('BUILDING_BOUNDRY')\n"
    "mesh object.~CPhysicsMeshObject()\n"
    "house.GetPhysPos()\n"
    "navigation.GetNearbyWanderPosition(100, 200, 10, 0)\n"
    "house physics.GetPhysicsMeshInfo()\n"
    "house physics.GetPhysicsMeshObject()\n"
    "mesh object.HasContainmentVolume('BUILDING_BOUNDRY')\n"
    "mesh object.~CPhysicsMeshObject()\n"
    "house.GetPhysPos()\n"
    "navigation.GetNearbyWanderPosition(100, 200, 10, 0)\n"
    "house physics.GetPhysicsMeshInfo()\n"
    "house physics.GetPhysicsMeshObject()\n"
    "mesh object.HasContainmentVolume('BUILDING_BOUNDRY')\n"
    "mesh object.~CPhysicsMeshObject()\n"
    "house.GetPhysPos()\n"
    "navigation.GetNearbyWanderPosition(100, 200, 10, 0)\n"
    "house physics.GetPhysicsMeshInfo()\n"
    "house physics.GetPhysicsMeshObject()\n"
    "mesh object.HasContainmentVolume('BUILDING_BOUNDRY')\n"
    "mesh object.~CPhysicsMeshObject()\n"
    "house.GetPhysPos()\n"
    "navigation.GetNearbyWanderPosition(100, 200, 10, 0)\n"
    "0\n"
    "-- an owner without things\n"
    "house physics.GetPhysicsMeshInfo()\n"
    "house physics.GetPhysicsMeshObject()\n"
    "mesh object.HasContainmentVolume('BUILDING_BOUNDRY')\n"
    "mesh object.~CPhysicsMeshObject()\n"
    "house.GetPhysPos()\n"
    "navigation.GetNearbyWanderPosition(100, 200, 10, 0)\n"
    "house physics.GetPhysicsMeshInfo()\n"
    "house physics.GetPhysicsMeshObject()\n"
    "mesh object.HasContainmentVolume('BUILDING_BOUNDRY')\n"
    "mesh object.~CPhysicsMeshObject()\n"
    "house.GetPhysPos()\n"
    "navigation.GetNearbyWanderPosition(100, 200, 10, 0)\n"
    "house physics.GetPhysicsMeshInfo()\n"
    "house physics.GetPhysicsMeshObject()\n"
    "mesh object.HasContainmentVolume('BUILDING_BOUNDRY')\n"
    "mesh object.~CPhysicsMeshObject()\n"
    "house.GetPhysPos()\n"
    "navigation.GetNearbyWanderPosition(100, 200, 10, 0)\n"
    "house physics.GetPhysicsMeshInfo()\n"
    "house physics.GetPhysicsMeshObject()\n"
    "mesh object.HasContainmentVolume('BUILDING_BOUNDRY')\n"
    "mesh object.~CPhysicsMeshObject()\n"
    "house.GetPhysPos()\n"
    "navigation.GetNearbyWanderPosition(100, 200, 10, 0)\n"
    "house physics.GetPhysicsMeshInfo()\n"
    "house physics.GetPhysicsMeshObject()\n"
    "mesh object.HasContainmentVolume('BUILDING_BOUNDRY')\n"
    "mesh object.~CPhysicsMeshObject()\n"
    "house.GetPhysPos()\n"
    "navigation.GetNearbyWanderPosition(100, 200, 10, 0)\n"
    "house physics.GetPhysicsMeshInfo()\n"
    "house physics.GetPhysicsMeshObject()\n"
    "mesh object.HasContainmentVolume('BUILDING_BOUNDRY')\n"
    "mesh object.~CPhysicsMeshObject()\n"
    "house.GetPhysPos()\n"
    "navigation.GetNearbyWanderPosition(100, 200, 10, 0)\n"
    "house physics.GetPhysicsMeshInfo()\n"
    "house physics.GetPhysicsMeshObject()\n"
    "mesh object.HasContainmentVolume('BUILDING_BOUNDRY')\n"
    "mesh object.~CPhysicsMeshObject()\n"
    "house.GetPhysPos()\n"
    "navigation.GetNearbyWanderPosition(100, 200, 10, 0)\n"
    "house physics.GetPhysicsMeshInfo()\n"
    "house physics.GetPhysicsMeshObject()\n"
    "mesh object.HasContainmentVolume('BUILDING_BOUNDRY')\n"
    "mesh object.~CPhysicsMeshObject()\n"
    "house.GetPhysPos()\n"
    "navigation.GetNearbyWanderPosition(100, 200, 10, 0)\n"
    "house physics.GetPhysicsMeshInfo()\n"
    "house physics.GetPhysicsMeshObject()\n"
    "mesh object.HasContainmentVolume('BUILDING_BOUNDRY')\n"
    "mesh object.~CPhysicsMeshObject()\n"
    "house.GetPhysPos()\n"
    "navigation.GetNearbyWanderPosition(100, 200, 10, 0)\n"
    "house physics.GetPhysicsMeshInfo()\n"
    "house physics.GetPhysicsMeshObject()\n"
    "mesh object.HasContainmentVolume('BUILDING_BOUNDRY')\n"
    "mesh object.~CPhysicsMeshObject()\n"
    "house.GetPhysPos()\n"
    "navigation.GetNearbyWanderPosition(100, 200, 10, 0)\n"
    "0\n"
    "-- points\n"
    "house physics.GetPhysicsMeshInfo()\n"
    "house physics.GetPhysicsMeshObject()\n"
    "mesh object.HasContainmentVolume('BUILDING_BOUNDRY')\n"
    "mesh object.~CPhysicsMeshObject()\n"
    "creature.GetPWorldSeed()\n"
    "point1.GetPos()\n"
    "creature.GetWorld()\n"
    "0.PeekTypeList(3)\n"
    "?.operator()(house)\n"
    "navigation.GetNearestNavigablePosTo(101, 200, 5)\n"
    "house.IsPointInside(101.5, 200, 9)\n"
    "navigation.InterruptNavigation()\n"
    "creature physics.ResetPosition(101.5, 200, 9)\n"
    "navigation.InterruptNavigation()\n"
    "1\n"
    "-- the same place\n"
    "house physics.GetPhysicsMeshInfo()\n"
    "house physics.GetPhysicsMeshObject()\n"
    "mesh object.HasContainmentVolume('BUILDING_BOUNDRY')\n"
    "mesh object.~CPhysicsMeshObject()\n"
    "creature.GetPWorldSeed()\n"
    "point3.GetPos()\n"
    "creature.GetWorld()\n"
    "0.PeekTypeList(3)\n"
    "?.operator()(house)\n"
    "navigation.GetNearestNavigablePosTo(107, 200, 5)\n"
    "point1.GetPos()\n"
    "creature.GetWorld()\n"
    "0.PeekTypeList(3)\n"
    "?.operator()(house)\n"
    "navigation.GetNearestNavigablePosTo(101, 200, 5)\n"
    "house.IsPointInside(101.5, 200, 9)\n"
    "navigation.InterruptNavigation()\n"
    "creature physics.ResetPosition(101.5, 200, 9)\n"
    "navigation.InterruptNavigation()\n"
    "1\n"
    "-- the second near place, the first lies outside\n"
    "house physics.GetPhysicsMeshInfo()\n"
    "house physics.GetPhysicsMeshObject()\n"
    "mesh object.HasContainmentVolume('BUILDING_BOUNDRY')\n"
    "mesh object.~CPhysicsMeshObject()\n"
    "creature.GetPWorldSeed()\n"
    "far point.GetPos()\n"
    "creature.GetWorld()\n"
    "0.PeekTypeList(3)\n"
    "?.operator()(other house)\n"
    "point1.GetPos()\n"
    "creature.GetWorld()\n"
    "0.PeekTypeList(3)\n"
    "?.operator()(house)\n"
    "navigation.GetNearestNavigablePosTo(101, 200, 5)\n"
    "house.IsPointInside(101.5, 200, 9)\n"
    "point2.GetPos()\n"
    "creature.GetWorld()\n"
    "0.PeekTypeList(3)\n"
    "?.operator()(house)\n"
    "navigation.GetNearestNavigablePosTo(105, 200, 5)\n"
    "house.IsPointInside(105.5, 200, 9)\n"
    "navigation.InterruptNavigation()\n"
    "creature physics.ResetPosition(105.5, 200, 9)\n"
    "navigation.InterruptNavigation()\n"
    "1\n"
    "-- no volume\n"
    "house physics.GetPhysicsMeshInfo()\n"
    "house physics.GetPhysicsMeshObject()\n"
    "mesh object.HasContainmentVolume('BUILDING_BOUNDRY')\n"
    "mesh object.~CPhysicsMeshObject()\n"
    "creature.GetPWorldSeed()\n"
    "point2.GetPos()\n"
    "creature.GetWorld()\n"
    "0.PeekTypeList(3)\n"
    "?.operator()(house)\n"
    "navigation.GetNearestNavigablePosTo(105, 200, 5)\n"
    "far point.GetPos()\n"
    "creature.GetWorld()\n"
    "0.PeekTypeList(3)\n"
    "?.operator()(other house)\n"
    "point1.GetPos()\n"
    "creature.GetWorld()\n"
    "0.PeekTypeList(3)\n"
    "?.operator()(house)\n"
    "navigation.GetNearestNavigablePosTo(101, 200, 5)\n"
    "navigation.InterruptNavigation()\n"
    "creature physics.ResetPosition(101.5, 200, 9)\n"
    "navigation.InterruptNavigation()\n"
    "1\n"
    "-- no point can be reached\n"
    "house physics.GetPhysicsMeshInfo()\n"
    "house physics.GetPhysicsMeshObject()\n"
    "mesh object.HasContainmentVolume('BUILDING_BOUNDRY')\n"
    "mesh object.~CPhysicsMeshObject()\n"
    "creature.GetPWorldSeed()\n"
    "far point.GetPos()\n"
    "creature.GetWorld()\n"
    "0.PeekTypeList(3)\n"
    "?.operator()(other house)\n"
    "point3.GetPos()\n"
    "creature.GetWorld()\n"
    "0.PeekTypeList(3)\n"
    "?.operator()(house)\n"
    "navigation.GetNearestNavigablePosTo(107, 200, 5)\n"
    "point1.GetPos()\n"
    "creature.GetWorld()\n"
    "0.PeekTypeList(3)\n"
    "?.operator()(house)\n"
    "navigation.GetNearestNavigablePosTo(101, 200, 5)\n"
    "point2.GetPos()\n"
    "creature.GetWorld()\n"
    "0.PeekTypeList(3)\n"
    "?.operator()(house)\n"
    "navigation.GetNearestNavigablePosTo(105, 200, 5)\n"
    "house.GetPhysPos()\n"
    "navigation.GetNearbyWanderPosition(100, 200, 25, 0)\n"
    "house physics.GetPhysicsMeshInfo()\n"
    "house physics.GetPhysicsMeshObject()\n"
    "mesh object.HasContainmentVolume('BUILDING_BOUNDRY')\n"
    "mesh object.~CPhysicsMeshObject()\n"
    "creature.GetPWorldSeed()\n"
    "far point.GetPos()\n"
    "creature.GetWorld()\n"
    "0.PeekTypeList(3)\n"
    "?.operator()(other house)\n"
    "point2.GetPos()\n"
    "creature.GetWorld()\n"
    "0.PeekTypeList(3)\n"
    "?.operator()(house)\n"
    "navigation.GetNearestNavigablePosTo(105, 200, 5)\n"
    "point1.GetPos()\n"
    "creature.GetWorld()\n"
    "0.PeekTypeList(3)\n"
    "?.operator()(house)\n"
    "navigation.GetNearestNavigablePosTo(101, 200, 5)\n"
    "point3.GetPos()\n"
    "creature.GetWorld()\n"
    "0.PeekTypeList(3)\n"
    "?.operator()(house)\n"
    "navigation.GetNearestNavigablePosTo(107, 200, 5)\n"
    "house.GetPhysPos()\n"
    "navigation.GetNearbyWanderPosition(100, 200, 25, 0)\n"
    "navigation.InterruptNavigation()\n"
    "creature physics.ResetPosition(125, 200, 0)\n"
    "navigation.InterruptNavigation()\n"
    "1\n";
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
    static void* boundary[1]; BUILDING_BOUNDRY = Copy("BUILDING_BOUNDRY", 16); for (int i = 0; i < 100; ++i) g_physics[i] = (void*)UnusedSlot; g_physics[93] = (void*)GetPhysicsMeshInfo; g_physics[31] = (void*)ResetPosition;
    char* creature = NewThing("creature", 2, 0, 0); char* house = NewThing("house", 3, 100, 200); char* other = NewThing("other house", 3, 500, 500); Put(AT(char*, house, 0x60), 0x34, 20.0f); Put(AT(char*, other, 0x60), 0x34, 20.0f);
    static SComponent nav[1]; nav[0].Type = 7; nav[0].Component = (void*)"navigation"; Name(nav[0].Component, "navigation"); Give(creature, 7, nav, 1);
    Append(g_things, Flag(NewThing("not scanned", 3, 100, 200), 4)); Append(g_things, Flag(NewThing("hidden", 3, 100, 200), 0x20)); Append(g_things, other); Append(g_things, house);
    Say("-- no building"); Place(creature, 0, 5); Say("-- dead"); Flag(house, 1); Place(creature, house, 5); Flag(house, 1);
    Say("-- without a mesh"); g_mesh = 0; Place(creature, house, 5); g_mesh = "mesh";
    Say("-- nothing near it can be reached"); Place(creature, house, 5); Say("-- the third try, no containment"); g_wander = 3; Place(creature, house, 5);
    Say("-- containment, the first place lies outside"); g_volume = true; g_outside = 1; g_wander = 1; Place(creature, house, 5);
    // the building owns four usable points and four others
    Link* owned = NewList(); static char owner[0x14]; Put(owner, 0xc, owned); static SComponent map[1]; map[0].Type = 33; map[0].Component = owner; Give(house, 33, map, 1);
    Say("-- an owner without things"); Place(creature, house, 5);
    Own(owned, NewThing("point1", 5, 101, 200)); Own(owned, 0); Own(owned, Flag(NewThing("dead point", 5, 102, 200), 1)); Own(owned, NewThing("no point", 4, 103, 200));
    char* off = NewThing("switched", 5, 104, 200); Give(off, 121, 0, 0); Own(owned, off); Own(owned, NewThing("point2", 5, 105, 200)); Own(owned, NewThing("far point", 5, 501, 500)); Own(owned, NewThing("point3", 5, 107, 200));
    Say("-- points"); g_near = 1; Place(creature, house, 5); Say("-- the same place"); g_near = 1; g_same = 1; Place(creature, house, 5);
    Say("-- the second near place, the first lies outside"); g_near = 1; g_outside = 1; Place(creature, house, 5); Say("-- no volume"); g_volume = false; g_near = 2; Place(creature, house, 5); Say("-- no point can be reached"); g_near = 99; g_wander = 2; Place(creature, house, 5);
    if (g_show) { printf("live %d\n", g_live); return 0; }                         // with an argument: only the list of the calls
    if (Compare()) return 1;
    if (g_live != 0) { printf("FAIL: %d strings are left\n", g_live); return 1; }
    puts("00666ef0_TEST PASS");
    return 0;
}
