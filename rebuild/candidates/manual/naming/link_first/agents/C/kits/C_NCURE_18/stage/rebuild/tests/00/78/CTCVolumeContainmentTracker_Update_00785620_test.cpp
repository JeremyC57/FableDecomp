// Behaviour test for 0x00785620 CTCVolumeContainmentTracker::Update(), linked with the row's object: outside every building and inside one, with the building's lighting channel, a blended one or none; the channel goes to the thing and to the living things it
// carries, only when it has changed; the bell of a shop's door rings when a player or creature goes into or out of a shop with a permanent display, not for a tavern, not on the first update and not without sound.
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
struct Def { void** Table; long Count; char Raw[0x178]; };                                                  // a def: references at +4, its sub defs by type name
struct SubDef { Def* Owner; const char* Type; long Info[2]; }; static SubDef g_subs[60]; static int g_subCount = 0; static void* g_defTable[24];
static void* __fastcall GetPSubDefInfo(void* self, int, const CStr& type) { for (int i = 0; i < g_subCount; ++i) if (g_subs[i].Owner == self && !strcmp(g_subs[i].Type, Text(type))) return g_subs[i].Info; return 0; }
static Def* MakeDef(const char* name) { Def* d = (Def*)calloc(1, sizeof(Def)); for (int i = 0; i < 24; ++i) if (!g_defTable[i]) g_defTable[i] = (void*)UnusedSlot; g_defTable[14] = (void*)GetPSubDefInfo; d->Table = g_defTable; d->Count = 1000; Put(d, 0x1c, "defs"); Name(d, name); return d; }
static void AddSub(Def* owner, const char* type, long index) { SubDef& s = g_subs[g_subCount++]; s.Owner = owner; s.Type = type; s.Info[0] = index; }
static Def* DefOf(const char* call) { char b[20]; sprintf(b, "def%d", atoi(strchr(call, '(') + 1)); return (Def*)Named(b); }                    // a GetPDefFromGlobalIndex call
extern "C" { void* BUILDING_BOUNDRY; void* PMainGameComponent; char* PSoundManager; long LayerInfo[4][4]; long MaxLayers; unsigned long NoLookups, NoThingsScanned, SearchID; void __fastcall Update(void* self); }
static Link* g_things = NewList(); static char g_world[0x40], g_tracker[0x24], g_def[0x40], g_game[0x40], g_sound[0x4c], g_tools[0x20], g_map[0x20]; static void* g_carried[4]; static int g_index = 77, g_noDoor = 0; static long g_sizes[5]; static void** g_layers[3]; static void* g_cells[16];
static bool Is(const char* call, const char* what) { const char* d = strchr(call, '.'); size_t n = strlen(what); return d && !strncmp(d + 1, what, n) && d[n + 1] == '('; }
static void* Self(const char* call) { char b[60]; int n = strcspn(call, "."); memcpy(b, call, n); b[n] = 0; return Named(b); }                                // whose function it was
static char* NewThing(const char* name, char type, float x, float y)                                                                                             // a thing with its type, scan flags and physics component
{
    char* t = (char*)calloc(1, 0x200); char* p = (char*)calloc(1, 0x80); Name(t, name); char b[40]; sprintf(b, "%s physics", name); Name(p, b);
    t[0x10] = type; t[0x91] = 0x0c; Put(t, 0x60, p); Put(p, 0x28, x); Put(p, 0x2c, y); Put(p, 0x34, 5.0f); return t;
}
static void Channel(char* thing, char a, char b, char c) { char* g = (char*)calloc(1, 0x80); char n[40]; sprintf(n, "%s graphic", Id(thing)); Name(g, n); g[0x40] = a; g[0x41] = b; g[0x42] = c; Put(thing, 0x64, g); }
static void Cell(int x, int y, void* thing) { char* e = (char*)calloc(1, 0x60); Put(e, 4, thing); void** link = (void**)calloc(2, 4); link[0] = e; link[1] = g_cells[x + 4 * y]; g_cells[x + 4 * y] = link; }                     // an entry of the rough map in front of the others
static void Go(char* thing, float x, float y)
{
    char* p = AT(char*, thing, 0x60); Put(p, 0x28, x); Put(p, 0x2c, y); Update(g_tracker); char b[80]; sprintf(b, "   inside %s, channel %d %d %d, updated %d", Id(AT(void*, g_tracker, 0x10)), g_tracker[0x14], g_tracker[0x15], g_tracker[0x16], g_tracker[0x18]); Say(b);
}
// stand-ins: outside functions first, then the class-table slots
extern "C" void* __fastcall M0_C2DBoxI(long* self, int, const long* centre, long size) { B("C2DBoxI"); N(centre[0]); N(centre[1]); N(size); E(); self[0] = centre[0] - size; self[1] = centre[1] - size; self[2] = centre[0] + size; self[3] = centre[1] + size; return self; }
extern "C" void* __fastcall M1_CBaseIntelligentPointer(void** self) { self[1] = 0; return self; }
extern "C" void* __fastcall M2_CCharString(CStr* self, int, const CStr& other) { new (self) CStr(other); return self; }
extern "C" void* __fastcall M3_CCharString(CStr* self, int, const char* text, long length) { new (self) CStr(text, length); return self; }
extern "C" void* __fastcall M4_CSoundInit(long* self) { for (int i = 0; i < 8; ++i) self[i] = i; return self; }
extern "C" void __fastcall M5_CBaseIntelligentPointer(void** self) { self[1] = 0; }
extern "C" void __fastcall M6_CCharString(CStr* self) { self->~CStr(); }
extern "C" bool __fastcall M8_operator(const long* self, int, char* thing) { B("has component"); N(*self); I(thing); E(); return thing[0x10] == 6 && !g_noDoor; }
extern "C" bool __fastcall M9_operator(void* self, int, void* thing) { B("in the containment volume"); I(thing); E(); return true; }
extern "C" void __fastcall M11_CalculateBlendedLightingChannel(void* self, int, char* channel) { B(self, "CalculateBlendedLightingChannel"); E(); channel[0] = 40; channel[1] = 41; channel[2] = 42; }
extern "C" void* __fastcall M12_ClipAndConvertWorldMapAreaToLocalArea(void* self, int, long* result, const void* map, const long* area) { B(self, "ClipAndConvertWorldMapAreaToLocalArea"); I(map); for (int i = 0; i < 4; ++i) N(area[i]); E(); result[0] = 2; result[1] = 2; result[2] = 6; result[3] = 4; return result; }
extern "C" void __fastcall M13_GetAllCarriedThings(void* self, int, void** things) { B(self, "GetAllCarriedThings"); E(); void** v = (void**)malloc(16); int n = 0; for (; g_carried[n]; ++n) v[n] = g_carried[n]; things[0] = v; things[1] = things[2] = v + n; }
extern "C" void __fastcall M14_GetAllThingMapsInArea(void* self, int, const long* area, void** maps) { B(self, "GetAllThingMapsInArea"); for (int i = 0; i < 4; ++i) N(area[i]); E(); void** v = (void**)malloc(4); v[0] = g_map; maps[0] = v; maps[1] = maps[2] = v + 1; }
extern "C" void __fastcall M15_GetBoundingInfo(char* self, int, float* centre, float& radius) { memcpy(centre, self + 0x28, 12); radius = AT(float, self, 0x34); }
extern "C" void* __fastcall M16_GetPDefFromGlobalIndex(void* self, int, void* r, long a0) { B(self, "GetPDefFromGlobalIndex"); N(a0); long v = E(); *(long*)r = v; if (v) ++((long*)v)[1]; return r; }
extern "C" void* __fastcall M17_GetPItem(void** self) { return self[1]; }
extern "C" void* __fastcall M18_GetPos(void* self, int) { B(self, "GetPos");  return (void*)E(); }
extern "C" long __fastcall M19_GetSoundIndexFromSymbol(void* self, int, const CStr& a0) { B(self, "GetSoundIndexFromSymbol"); Q(a0); return E(); }
extern "C" void* __fastcall M20_GetWorld(void* self, int) { B(self, "GetWorld");  return (void*)E(); }
extern "C" void* __fastcall M27_PeekThingSearchTools(void* self, int) { B(self, "PeekThingSearchTools");  return (void*)E(); }
extern "C" void* __fastcall M28_PeekTypeList(void* self, int, long a0) { B(self, "PeekTypeList"); N(a0); return (void*)E(); }
extern "C" unsigned long __fastcall M29_PlayAttachedSample(void* self, int, const long* pair, const long* init, bool a, bool b, bool c) { B(self, "PlayAttachedSample"); N(pair[0]); N(pair[1]); for (int i = 0; i < 8; ++i) N(init[i]); N(a); N(b); N(c); E(); return 1; }
extern "C" void __fastcall M31_SetAsChanged(void* self, int, long a0) { B(self, "SetAsChanged"); N(a0); E(); }
extern "C" void __fastcall M32_SetLightingChannel(char* self, int, const char* channel, bool a, bool b) { B(self, "SetLightingChannel"); N(channel[0]); N(channel[1]); N(channel[2]); N(a); N(b); E(); memcpy(self + 0x40, channel, 3); }
extern "C" void __fastcall M33_SetPItem(void** self, int, void* item) { self[1] = item; }

#pragma comment(linker, "/alternatename:??0C2DBoxI@@QAE@ABVC2DCoordI@@J@Z=@M0_C2DBoxI@16")
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@M1_CBaseIntelligentPointer@4")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@M2_CCharString@12")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@M3_CCharString@16")
#pragma comment(linker, "/alternatename:??0CSoundInit@@QAE@XZ=@M4_CSoundInit@4")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@M5_CBaseIntelligentPointer@4")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@M6_CCharString@4")
#pragma comment(linker, "/alternatename:??RCThingFilter_HasTC@@QBE_NABVCThing@@@Z=@M8_operator@12")
#pragma comment(linker, "/alternatename:??RCThingFilter_PosInContainmentVolume@@QBE_NABVCThing@@@Z=@M9_operator@12")
#pragma comment(linker, "/alternatename:?BUILDING_BOUNDRY@@3VCCharString@@B=_BUILDING_BOUNDRY")
#pragma comment(linker, "/alternatename:?CalculateBlendedLightingChannel@CTCVolumeContainmentTracker@@AAEXAAVCEnginePrimitiveThemeChannelDesc@@@Z=@M11_CalculateBlendedLightingChannel@12")
#pragma comment(linker, "/alternatename:?ClipAndConvertWorldMapAreaToLocalArea@CThingSearchTools@@IBE?AVC2DBoxI@@ABVCThingMap@NThingMap@@ABV2@@Z=@M12_ClipAndConvertWorldMapAreaToLocalArea@20")
#pragma comment(linker, "/alternatename:?GetAllCarriedThings@CTCCarrying@@QBEXAAV?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@@Z=@M13_GetAllCarriedThings@12")
#pragma comment(linker, "/alternatename:?GetAllThingMapsInArea@CThingSearchTools@@IBEXABVC2DBoxI@@AAV?$vector@PAVCThingMap@NThingMap@@V?$allocator@PAVCThingMap@NThingMap@@@std@@@std@@@Z=@M14_GetAllThingMapsInArea@16")
#pragma comment(linker, "/alternatename:?GetBoundingInfo@CTCPhysicsBase@@QBEXAAVC3DVector@@AAM@Z=@M15_GetBoundingInfo@16")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=@M16_GetPDefFromGlobalIndex@16")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@M17_GetPItem@4")
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=@M18_GetPos@8")
#pragma comment(linker, "/alternatename:?GetSoundIndexFromSymbol@CASoundBank@@QBEJABVCCharString@@@Z=@M19_GetSoundIndexFromSymbol@12")
#pragma comment(linker, "/alternatename:?GetWorld@CTCBase@@IBEAAVCWorld@@XZ=@M20_GetWorld@8")
#pragma comment(linker, "/alternatename:?LayerInfo@NThingMap@@3QBVCLayerInfo@1@B=_LayerInfo")
#pragma comment(linker, "/alternatename:?MaxLayers@NThingMap@@3JA=_MaxLayers")
#pragma comment(linker, "/alternatename:?NoLookups@CThingSearchTools@@2KA=_NoLookups")
#pragma comment(linker, "/alternatename:?NoThingsScanned@CThingSearchTools@@2KA=_NoThingsScanned")
#pragma comment(linker, "/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_PMainGameComponent")
#pragma comment(linker, "/alternatename:?PSoundManager@@3PAVCASoundManager@@A=_PSoundManager")
#pragma comment(linker, "/alternatename:?PeekThingSearchTools@CTCBase@@IBEABVCThingSearchTools@@XZ=@M27_PeekThingSearchTools@8")
#pragma comment(linker, "/alternatename:?PeekTypeList@CThingSearchTools@@IBEABV?$list@PAVCClass@@V?$allocator@PAVCClass@@@std@@@std@@J@Z=@M28_PeekTypeList@12")
#pragma comment(linker, "/alternatename:?PlayAttachedSample@CTCSoundPlayer@@QAEKABVCSoundPair@@ABVCSoundInit@@_N22@Z=@M29_PlayAttachedSample@28")
#pragma comment(linker, "/alternatename:?SearchID@CThingSearchTools@@2KA=_SearchID")
#pragma comment(linker, "/alternatename:?SetAsChanged@CTCGraphicAppearance@NGraphicAppearance@@QAEXK@Z=@M31_SetAsChanged@12")
#pragma comment(linker, "/alternatename:?SetLightingChannel@CTCGraphicAppearance@NGraphicAppearance@@QAEXABVCEnginePrimitiveThemeChannelDesc@@_N1@Z=@M32_SetLightingChannel@20")
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@M33_SetPItem@12")
#pragma comment(linker, "/alternatename:@Update@4=?Update@CTCVolumeContainmentTracker@@QAEXXZ")
extern "C" void __fastcall Update(void* self);
static long Answer(const char* call)
{
    if (Is(call, "GetPos")) return (long)(AT(char*, Self(call), 0x60) + 0x28);
    if (Is(call, "GetWorld")) return (long)g_world;
    if (Is(call, "PeekThingSearchTools")) return (long)g_tools;
    if (Is(call, "PeekTypeList")) return (long)&g_things;
    if (Is(call, "GetSoundIndexFromSymbol")) return g_index;
    if (strstr(call, "GetPDefFromGlobalIndex(")) return (long)DefOf(call);
    return 0;
}
static const char g_expected[] =
    "-- first update, in the shop\n"
    "walker.GetPos()\n"
    "tracker.GetWorld()\n"
    "0.PeekTypeList(3)\n"
    "in the containment volume(shop)\n"
    "   inside shop, channel 0 0 0, updated 1\n"
    "-- nothing new\n"
    "walker.GetPos()\n"
    "tracker.GetWorld()\n"
    "0.PeekTypeList(3)\n"
    "in the containment volume(shop)\n"
    "   inside shop, channel 0 0 0, updated 1\n"
    "-- out, no channels\n"
    "walker.GetPos()\n"
    "tracker.GetWorld()\n"
    "0.PeekTypeList(3)\n"
    "?.GetPDefFromGlobalIndex(11)\n"
    "walker.GetPos()\n"
    "C2DBoxI(200, 200, 3)\n"
    "walker.GetPos()\n"
    "tracker.PeekThingSearchTools()\n"
    "?.GetAllThingMapsInArea(197, 197, 203, 203)\n"
    "?.ClipAndConvertWorldMapAreaToLocalArea(map, 197, 197, 203, 203)\n"
    "has component(38, far door)\n"
    "has component(38, chair)\n"
    "has component(38, near door)\n"
    "far door.GetPos()\n"
    "near door.GetPos()\n"
    "   inside 0, channel 0 0 0, updated 1\n"
    "-- into the tavern\n"
    "walker.GetPos()\n"
    "tracker.GetWorld()\n"
    "0.PeekTypeList(3)\n"
    "in the containment volume(tavern)\n"
    "   inside tavern, channel 0 0 0, updated 1\n"
    "-- back to the shop\n"
    "walker.GetPos()\n"
    "tracker.GetWorld()\n"
    "0.PeekTypeList(3)\n"
    "in the containment volume(shop)\n"
    "walker graphic.SetLightingChannel(1, 2, 3, 1, 1)\n"
    "walker graphic.SetAsChanged(4)\n"
    "carrying.GetAllCarriedThings()\n"
    "sword graphic.SetLightingChannel(1, 2, 3, 1, 1)\n"
    "sword graphic.SetAsChanged(4)\n"
    "?.GetPDefFromGlobalIndex(11)\n"
    "walker.GetPos()\n"
    "C2DBoxI(100, 200, 3)\n"
    "walker.GetPos()\n"
    "tracker.PeekThingSearchTools()\n"
    "?.GetAllThingMapsInArea(97, 197, 103, 203)\n"
    "?.ClipAndConvertWorldMapAreaToLocalArea(map, 97, 197, 103, 203)\n"
    "has component(38, far door)\n"
    "has component(38, chair)\n"
    "has component(38, near door)\n"
    "far door.GetPos()\n"
    "near door.GetPos()\n"
    "samples.GetSoundIndexFromSymbol('SND_SHOPBELL_01')\n"
    "player.PlayAttachedSample(77, 77, 0, 1, 2, 3, 4, 32784, 6, 7, 1, 0, 0)\n"
    "   inside shop, channel 1 2 3, updated 1\n"
    "-- out, blended\n"
    "walker.GetPos()\n"
    "tracker.GetWorld()\n"
    "0.PeekTypeList(3)\n"
    "tracker.CalculateBlendedLightingChannel()\n"
    "walker graphic.SetLightingChannel(40, 41, 42, 1, 1)\n"
    "walker graphic.SetAsChanged(4)\n"
    "carrying.GetAllCarriedThings()\n"
    "sword graphic.SetLightingChannel(40, 41, 42, 1, 1)\n"
    "sword graphic.SetAsChanged(4)\n"
    "?.GetPDefFromGlobalIndex(11)\n"
    "walker.GetPos()\n"
    "C2DBoxI(200, 200, 3)\n"
    "walker.GetPos()\n"
    "tracker.PeekThingSearchTools()\n"
    "?.GetAllThingMapsInArea(197, 197, 203, 203)\n"
    "?.ClipAndConvertWorldMapAreaToLocalArea(map, 197, 197, 203, 203)\n"
    "has component(38, far door)\n"
    "has component(38, chair)\n"
    "has component(38, near door)\n"
    "far door.GetPos()\n"
    "near door.GetPos()\n"
    "   inside 0, channel 40 41 42, updated 1\n"
    "-- a shop without a permanent display\n"
    "walker.GetPos()\n"
    "tracker.GetWorld()\n"
    "0.PeekTypeList(3)\n"
    "in the containment volume(plain shop)\n"
    "walker graphic.SetLightingChannel(3, 4, 5, 1, 1)\n"
    "walker graphic.SetAsChanged(4)\n"
    "carrying.GetAllCarriedThings()\n"
    "sword graphic.SetLightingChannel(3, 4, 5, 1, 1)\n"
    "sword graphic.SetAsChanged(4)\n"
    "?.GetPDefFromGlobalIndex(13)\n"
    "   inside plain shop, channel 3 4 5, updated 1\n"
    "-- the shed, only the blend factor differs\n"
    "walker.GetPos()\n"
    "tracker.GetWorld()\n"
    "0.PeekTypeList(3)\n"
    "in the containment volume(shed)\n"
    "walker graphic.SetLightingChannel(4, 5, 6, 1, 1)\n"
    "walker graphic.SetAsChanged(4)\n"
    "carrying.GetAllCarriedThings()\n"
    "sword graphic.SetLightingChannel(4, 5, 6, 1, 1)\n"
    "sword graphic.SetAsChanged(4)\n"
    "?.GetPDefFromGlobalIndex(13)\n"
    "   inside shed, channel 4 5 6, updated 1\n"
    "-- a creature into the shop, no channel of its own\n"
    "walker.GetPos()\n"
    "tracker.GetWorld()\n"
    "0.PeekTypeList(3)\n"
    "in the containment volume(shop)\n"
    "?.GetPDefFromGlobalIndex(11)\n"
    "walker.GetPos()\n"
    "C2DBoxI(100, 200, 3)\n"
    "walker.GetPos()\n"
    "tracker.PeekThingSearchTools()\n"
    "?.GetAllThingMapsInArea(97, 197, 103, 203)\n"
    "?.ClipAndConvertWorldMapAreaToLocalArea(map, 97, 197, 103, 203)\n"
    "has component(38, far door)\n"
    "has component(38, chair)\n"
    "has component(38, near door)\n"
    "far door.GetPos()\n"
    "near door.GetPos()\n"
    "samples.GetSoundIndexFromSymbol('SND_SHOPBELL_01')\n"
    "player.PlayAttachedSample(77, 77, 0, 1, 2, 3, 4, 32784, 6, 7, 1, 0, 0)\n"
    "   inside shop, channel 1 2 3, updated 1\n"
    "-- out, the sound unknown\n"
    "walker.GetPos()\n"
    "tracker.GetWorld()\n"
    "0.PeekTypeList(3)\n"
    "?.GetPDefFromGlobalIndex(11)\n"
    "walker.GetPos()\n"
    "C2DBoxI(200, 200, 3)\n"
    "walker.GetPos()\n"
    "tracker.PeekThingSearchTools()\n"
    "?.GetAllThingMapsInArea(197, 197, 203, 203)\n"
    "?.ClipAndConvertWorldMapAreaToLocalArea(map, 197, 197, 203, 203)\n"
    "has component(38, far door)\n"
    "has component(38, chair)\n"
    "has component(38, near door)\n"
    "far door.GetPos()\n"
    "near door.GetPos()\n"
    "   inside 0, channel 0 0 0, updated 1\n"
    "-- an object\n"
    "walker.GetPos()\n"
    "tracker.GetWorld()\n"
    "0.PeekTypeList(3)\n"
    "in the containment volume(shop)\n"
    "   inside shop, channel 1 2 3, updated 1\n"
    "-- no sound\n"
    "walker.GetPos()\n"
    "tracker.GetWorld()\n"
    "0.PeekTypeList(3)\n"
    "   inside 0, channel 0 0 0, updated 1\n"
    "-- no door\n"
    "walker.GetPos()\n"
    "tracker.GetWorld()\n"
    "0.PeekTypeList(3)\n"
    "in the containment volume(shop)\n"
    "?.GetPDefFromGlobalIndex(11)\n"
    "walker.GetPos()\n"
    "C2DBoxI(100, 200, 3)\n"
    "walker.GetPos()\n"
    "tracker.PeekThingSearchTools()\n"
    "?.GetAllThingMapsInArea(97, 197, 103, 203)\n"
    "?.ClipAndConvertWorldMapAreaToLocalArea(map, 97, 197, 103, 203)\n"
    "has component(38, far door)\n"
    "has component(38, chair)\n"
    "has component(38, near door)\n"
    "   inside shop, channel 1 2 3, updated 1\n"
    "-- the shop is gone\n"
    "walker.GetPos()\n"
    "tracker.GetWorld()\n"
    "0.PeekTypeList(3)\n"
    "   inside 0, channel 0 0 0, updated 1\n"
    "walker.GetPos()\n"
    "tracker.GetWorld()\n"
    "0.PeekTypeList(3)\n"
    "in the containment volume(tavern)\n"
    "   inside tavern, channel 2 3 4, updated 1\n";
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
    BUILDING_BOUNDRY = Copy("BUILDING_BOUNDRY", 16); PMainGameComponent = g_game; Put(g_game, 0x10, (void*)"samples"); Name(AT(void*, g_game, 0x10), "samples"); Name(g_tracker, "tracker"); PSoundManager = g_sound; g_sound[0x24] = 1; LayerInfo[0][1] = 1; MaxLayers = 1;
    char* walker = NewThing("walker", 1, 100, 200); char* shop = NewThing("shop", 3, 100, 200); char* tavern = NewThing("tavern", 3, 300, 300); char* shed = NewThing("shed", 3, 500, 500); char* plain = NewThing("plain shop", 3, 700, 700);
    Append(g_things, shop); Append(g_things, tavern); Append(g_things, shed); Append(g_things, plain); Put(g_tracker, 4, walker); Put(g_tracker, 0x1c, g_def);
    static SComponent own[2]; own[0].Type = 70; own[0].Component = (void*)"carrying"; Name(own[0].Component, "carrying"); Give(walker, 70, own, 1); Channel(walker, 9, 9, 9);
    char* sword = NewThing("sword", 4, 0, 0); Channel(sword, 0, 0, 0); char* dead = NewThing("dead", 4, 0, 0); Channel(dead, 0, 0, 0); dead[0x91] |= 1; g_carried[0] = sword; g_carried[1] = dead; g_carried[2] = NewThing("unseen", 4, 0, 0); g_carried[3] = 0;
    static SComponent shops[4][2]; char* houses[4]; houses[0] = shop; houses[1] = tavern; houses[2] = plain; houses[3] = shed;
    for (int i = 0; i < 4; ++i) { shops[i][0].Type = 83; shops[i][1].Type = 91; Channel(houses[i], (char)(i + 1), (char)(i + 2), (char)(i + 3)); shops[i][1].Component = AT(void*, houses[i], 0x64); Give(houses[i], 91, shops[i], 2); if (i < 3) Give(houses[i], 83, shops[i], 2); }
    Give(tavern, 171, shops[1], 2); char b[12]; for (int j = 0; j < 3; ++j) { sprintf(b, "def%d", j + 1); Def* d = MakeDef(b); AddSub(d, "CShopDef", 11 + j); Put(houses[j], 0x70, d); sprintf(b, "def%d", 11 + j); ((char*)MakeDef(b))[0x98] = j != 2; } Put(shed, 0x70, MakeDef("def4"));
    // two doors and a chair on the rough map; the nearer door has a sound player
    char* door = NewThing("near door", 6, 102, 200); static SComponent player[1]; player[0].Type = 16; player[0].Component = (void*)"player"; Name(player[0].Component, "player"); Give(door, 16, player, 1);
    Put(g_map, 4, (void*)g_sizes); g_sizes[1] = 4; Put(g_map, 0x14, (void*)g_layers); g_layers[0] = g_cells; Name(g_map, "map"); Cell(1, 1, NewThing("far door", 6, 109, 200)); Cell(2, 1, door); Cell(2, 1, NewThing("chair", 4, 100, 200)); Cell(3, 3, NewThing("outer door", 6, 100, 200));
    Say("-- first update, in the shop"); Go(walker, 100, 200); Say("-- nothing new"); Go(walker, 101, 200); Say("-- out, no channels"); g_tracker[0x20] = 0; Go(walker, 200, 200); Say("-- into the tavern"); Go(walker, 300, 300); Say("-- back to the shop"); g_tracker[0x20] = 1; Go(walker, 100, 200);
    Say("-- out, blended"); g_def[0x26] = 1; Go(walker, 200, 200); Say("-- a shop without a permanent display"); g_def[0x26] = 0; Go(walker, 700, 700); Say("-- the shed, only the blend factor differs"); AT(char*, walker, 0x64)[0x40] = 4; AT(char*, walker, 0x64)[0x41] = 5; Go(walker, 500, 500);
    Say("-- a creature into the shop, no channel of its own"); walker[0x10] = 2; Put(walker, 0x64, (void*)0); Go(walker, 100, 200); Say("-- out, the sound unknown"); g_index = 0; Go(walker, 200, 200); g_index = 77;
    Say("-- an object"); walker[0x10] = 4; Go(walker, 100, 200); walker[0x10] = 1; Say("-- no sound"); g_sound[0x24] = 0; Go(walker, 200, 200); g_sound[0x24] = 1; Say("-- no door"); g_noDoor = 1; Go(walker, 100, 200); g_noDoor = 0; Say("-- the shop is gone"); shop[0x91] |= 1; Go(walker, 200, 200); PSoundManager = 0; Go(walker, 300, 300);
    if (g_show) { printf("live %d\n", g_live); return 0; }                         // with an argument: only the list of the calls
    if (Compare()) return 1;
    if (g_live != 0) { printf("FAIL: %d strings are left\n", g_live); return 1; }
    puts("00785620_TEST PASS");
    return 0;
}
