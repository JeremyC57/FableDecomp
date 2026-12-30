// Behaviour test for 0x004A21F0 CWorld::LoadGameStateInternal(const CWideString&, bool), linked with the row's object: a file without a good signature, a packed file with every part, a packed one whose sizes are too large, a plain text without
// parts, a hero state (nothing of the world is touched), a dead hero and no hero; the members the header fills, the times and the calls.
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
static void* g_memory; struct Vector { float V[3]; };
#pragma comment(linker, "/alternatename:?InternalReadUnbuffered@CDataInputStream@@EAEXPAEJ@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?NeedsBufferedRead@CDataInputStream@@EAE_NJ@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?InternalReadNextSourceChunk@CDataInputStream@@EAEXAAPBEAAJ@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?ReadNullTerminatedWString@CMemoryDataInputStream@@UAE?AVCWideString@@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?ReadNullTerminatedString@CMemoryDataInputStream@@UAE?AVCCharString@@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?ReadCompressed@CMemoryDataInputStream@@UAEXPAXJ@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?Close@CDataInputStream@@UAEXXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?SetPosition@CDataInputStream@@UAEXK@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetFileInformation@CDiskFileWin32@@UAE?AVCFileInformation@@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?Clone@CDiskFileWin32@@UBEPAVCAFile@@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetAlignment@CAFile@@UBEJXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?IsIOFinished@CAFile@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetPathname@CDiskFileWin32@@UBE?AVCWideString@@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?IsOpen@CDiskFileWin32@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?SetLength@CDiskFileWin32@@UAEXJ@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetPosition@CDiskFileWin32@@UBEJXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?MovePosition@CDiskFileWin32@@UAEXJ@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?Write@CDiskFileWin32@@UAEXPBXJPAVCASuspendableProcess@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?Open@CDiskFileWin32@@UAEXABVCWideString@@W4FileAccessType@@K@Z=_UnusedSlot")
#define AS(T, p, at) (*(T*)((char*)(p) + (at)))
extern "C" { char g_null = 0; }
static bool g_binary; static long g_sizes[4]; static int g_read; static const char* g_sections; static long g_value;
static void Clear(void* self, int n) { memset((char*)self + 4, 0, n - 4); }                                       // an object without its class table
static const char* Bytes(const unsigned char* p, long n) { static char b[80]; bool same = true; for (long i = 1; i < n; ++i) if (p[i] != p[0]) same = false; sprintf(b, "%ld bytes, %s", n, !n ? "none" : !same ? "mixed" : p[0] ? "read" : "empty"); return b; }
extern "C" { long g_frame = 0; Counted g_drives, g_quests; bool __fastcall LoadGameStateInternal(void* self, int, const CWide& path, bool progress); }
static char g_world[0x198], g_things[4], g_menu[0xf8]; static char* const g_creature = g_thing; static bool g_signed, g_exists = true, g_noHero = false; static int g_times = 0;
static void* __fastcall GetThingManager(void* self) { return g_things; }
static void Clean() { memset(g_world + 0xd0, 0, 0x12); memset(g_world + 0x134, 0, 8); memset(g_world + 0x140, 0, 0x24); memset(g_world + 0x180, 0, 16); g_frame = 0; }
static void Run(const char* what, bool progress)
{
    char b[400]; sprintf(b, "-- %s", what); Say(b); g_value = 1000; g_times = 0; for (int i = 0x70; i < 0x78; ++i) g_menu[i] = 1; { CWide f(L"SAVE"); Say(LoadGameStateInternal(g_world, 0, f, progress) ? "true" : "false"); }
    sprintf(b, "   locked %d, frame %ld, disabled groups %ld, switches", g_world[0x100], g_frame, AT(long, g_world, 0xd0)); for (int j = 0xd4; j < 0xe2; ++j) strcat(b, g_world[j] ? " 1" : " 0"); Say(b);
    sprintf(b, "   saves %ld %ld, marker %g %g %g %g, seal %g %g %g %g", AT(long, g_world, 0x134), AT(long, g_world, 0x138), AT(float, g_world, 0x141), AT(float, g_world, 0x145), AT(float, g_world, 0x149), AT(float, g_world, 0x150), AT(float, g_world, 0x154), AT(float, g_world, 0x158), AT(float, g_world, 0x15c), AT(float, g_world, 0x160)); Say(b); B("   manual save"); Q(AS(CWide, g_world, 0x13c)); E();
    double* t = (double*)(g_world + 0x180); sprintf(b, "   start %g, played %g, paused time %s", t[0], t[1], *(double*)(g_menu + 0x70) == 0 ? "cleared" : "as it was"); Say(b);
}
// stand-ins: outside functions first, then the class-table slots
extern "C" void __fastcall M0_Transfer(void*, int, const char* name, long& value, const long& def) { B("Transfer"); P(name); N(def); value = ++g_value; E(); }
extern "C" void __fastcall M1_Transfer(void*, int, const char* name, unsigned long& value, const unsigned long& def) { B("Transfer"); P(name); N((long)def); value = ++g_value; E(); }
extern "C" void __fastcall M2_Transfer(void*, int, const char* name, float& value, const float& def) { B("Transfer"); P(name); F(def); value = (float)++g_value; E(); }
extern "C" void __fastcall M3_Transfer(void*, int, const char* name, double& value, const double& def) { B("Transfer"); P(name); F((float)def); value = (double)++g_value; E(); }
extern "C" void __fastcall M4_Transfer(void*, int, const char* name, Vector& value, const Vector& def) { B("Transfer"); P(name); F(def.V[0]); F(def.V[1]); F(def.V[2]); ++g_value; for (int i = 0; i < 3; ++i) value.V[i] = g_value + 0.25f * i; E(); }
extern "C" void __fastcall M5_Transfer(void*, int, const char* name, CStr& value, const CStr& def) { B("Transfer"); P(name); Q(def); char t[80]; sprintf(t, "the %s", name); { CStr v(t); value.Data = v.Data; } E(); }
extern "C" void __fastcall M6_Transfer(void*, int, const char* name, CWide& value, const CWide& def) { B("Transfer"); P(name); Q(def); { CWide v(L"the name"); value.Data = v.Data; } E(); }
extern "C" void __fastcall M7_Transfer(void*, int, const char* name, long& value, const long& def) { B("Transfer"); P(name); N(def); value = ++g_value; E(); }
extern "C" void __fastcall M8_Transfer(void*, int, const char* name, bool& value, const bool& def) { B("Transfer"); P(name); N(def); value = !def; E(); }
extern "C" void* __fastcall M9_CBaseClass(void* self) { Name(self, "parser"); return self; }
extern "C" void* __fastcall M10_CCharString(CStr* self, int, const CStr& other) { new (self) CStr(other); return self; }
extern "C" void* __fastcall M11_CCharString(CStr* self, int, const char* text, long length) { new (self) CStr(text, length); return self; }
extern "C" void* __fastcall M12_CCharString(CStr* self) { new (self) CStr(""); return self; }
extern "C" void* __fastcall M13_CDataInputStream(void* self) { Clear(self, 0x18); return self; }
extern "C" void* __fastcall M14_CDiskFileWin32(void* self, int, const CWide& path, long access, unsigned long share) { static int n = 0; static const char* names[2] = { "file", "file2" }; Clear(self, 0x1c); Name(self, names[0]); B("CDiskFileWin32"); Q(path); N(access); N(share); E(); return self; }
extern "C" void* __fastcall M15_CFileDataInputStream(void* self, int, void* file, unsigned long size) { Clear(self, 0x24); Name(self, "stream"); B("CFileDataInputStream"); I(file); N(size); E(); g_read = 0; return self; }
extern "C" void* __fastcall M16_CPersistContextReadSection(void* self) { memset(self, 0, 0x74); Name(self, "section"); return self; }
extern "C" void* __fastcall M17_CWideString(CWide* self, int, const CWide& other) { new (self) CWide(other); return self; }
extern "C" void* __fastcall M18_CWideString(CWide* self) { new (self) CWide(L""); return self; }
extern "C" void __fastcall M19_CBaseClass(void* self) { B("~CBaseClass"); E(); }
extern "C" void __fastcall M20_CBaseClassNonCopyable(void* self) { B("~CBaseClassNonCopyable"); E(); }
extern "C" void __fastcall M21_CCharString(CStr* self) { self->~CStr(); }
extern "C" void __fastcall M22_CDataStream(void* self) { B("~CDataStream"); E(); }
extern "C" void __fastcall M23_CFileDataInputStream(void* self) { B("~CFileDataInputStream"); E(); }
extern "C" void __fastcall M24_CPersistContextReadSection(void* self) { B("~CPersistContextReadSection"); E(); }
extern "C" void __fastcall M25_CWideString(CWide* self) { self->~CWide(); }
extern "C" void* __fastcall M27_operator(CStr* self, int, const CStr& other) { self->Data = other.Data; return self; }
extern "C" void* __fastcall M28_operator(void* r, const CWide& a, const CWide& b) { wchar_t t[200]; wcscpy(t, Text(a)); wcscat(t, Text(b)); new (r) CWide(t); return r; }
extern "C" void* __fastcall M29_operator(void* r, const CWide& a, const wchar_t* b) { wchar_t t[200]; wcscpy(t, Text(a)); wcscat(t, b); new (r) CWide(t); return r; }
extern "C" void __fastcall M30_ActivateWorld(void* self, int, bool a0) { B(self, "ActivateWorld"); N(a0); E(); }
extern "C" void __fastcall M31_Close(void* self, int) { B(self, "Close");  E(); }
extern "C" void __fastcall M32_DeactivateAllQuests(void* self, int) { B(self, "DeactivateAllQuests");  E(); }
extern "C" long __fastcall M33_DeleteFileW(void* self, int, const CWide& a0) { B(self, "DeleteFileW"); Q(a0); return E(); }
extern "C" double __fastcall M35_GFGetTime(void) { B("GFGetTime");  long v = E(); return *(float*)&v; }
extern "C" void* __fastcall M36_Get(void) { B("CUserProfileManager::Get");  return (void*)E(); }
extern "C" void* __fastcall M37_GetAutoSaveRegionLeavingPathName(void* self, int, void* r) { B(self, "GetAutoSaveRegionLeavingPathName");  new (r) CWide((const wchar_t*)E()); return r; }
extern "C" void* __fastcall M38_GetLevelDir(void* r) { B("NResourceDirectoryNames::GetLevelDir");  new (r) CWide((const wchar_t*)E()); return r; }
extern "C" void* __fastcall M39_GetMainPlayer(void* self, int) { B(self, "GetMainPlayer");  return (void*)E(); }
extern "C" void* __fastcall M40_GetPControlledCreature(void* self, int) { B(self, "GetPControlledCreature");  return (void*)E(); }
extern "C" void __fastcall M41_Init(void* self, int, void* stream, bool load) { Name(self, "context"); B(self, "Init"); P(stream == g_memory ? "the memory" : "FAIL"); N(load); E(); }
extern "C" void __fastcall M42_Init(void* self, int, void* parser, void* message, bool load, void* defs, void* symbols, void* other) { Name(self, "context"); B(self, "Init"); I(parser); I(message); N(load); I(defs); I(symbols); I(other); E(); }
extern "C" void __fastcall M43_Init(void* self, int, const char* text, void* message, const CStr& name, long line) { B(self, "Init"); Q(text); I(message); Q(name); N(line); E(); }
extern "C" void __fastcall M44_Load(void* self, int, void* a0) { B(self, "Load"); I(a0); E(); }
extern "C" void __fastcall M45_Load(void* self, int, const CWide& a0) { B(self, "Load"); Q(a0); E(); }
extern "C" void __fastcall M46_LoadFromFile(CStr* self, int, void* file, void* process, long length) { B("LoadFromFile"); I(file); I(process); N(length); E(); CStr t("the text"); self->Data = t.Data; }
extern "C" void __fastcall M47_LoadGameState(void* self, int, void* a0) { B(self, "LoadGameState"); I(a0); E(); }
extern "C" void __fastcall M48_LoadGameState(void* self, int, void* a0) { B(self, "LoadGameState"); I(a0); E(); }
extern "C" void __fastcall M49_LoadGameState(void* self, int, void* a0) { B(self, "LoadGameState"); I(a0); E(); }
extern "C" void __fastcall M50_LoadGameState(void* self, int, void* a0) { B(self, "LoadGameState"); I(a0); E(); }
extern "C" void __fastcall M51_LoadGameState(void* self, int, void* a0) { B(self, "LoadGameState"); I(a0); E(); }
extern "C" void __fastcall M53_OpenMemorySource(void* self, int, const unsigned char* data, unsigned long size) { g_memory = self; B("OpenMemorySource"); C(); P(Bytes(data, size)); N((long)size); E(); }
extern "C" bool __fastcall M56_PathExists(const CWide& a0) { B("CAFile::PathExists"); Q(a0); return E() != 0; }
extern "C" void __fastcall M57_PrepareForLoad(void* self, int) { B(self, "PrepareForLoad");  E(); }
extern "C" void __fastcall M58_Read(void* self, int, char* to, long size, void* process) { B(self, "Read"); N(size); I(process); E(); memcpy(to, g_binary ? "FableSav" : "START   ", 8); }
extern "C" bool __fastcall M59_ReadSection(void* self, int, void* section, const CStr& name) { B(self, "ReadSection"); I(section); Q(name); E(); return strstr(g_sections, Text(name)) != 0; }
extern "C" void __fastcall M60_ReadWithSrcChunkOverflow(void* self, int, long* to, long size) { B(self, "Read"); N(size); E(); *to = g_sizes[g_read++]; }
extern "C" void __fastcall M61_ReadZlibCompressed(void* self, int, char* to, long size) { B(self, "ReadZlibCompressed"); N(size); E(); memset(to, 7, size); }
extern "C" void __fastcall M62_SetPosition(void* self, int, long a0) { B(self, "SetPosition"); N(a0); E(); }
extern "C" void __fastcall M63_StartProgress(bool a0, bool a1, bool a2, bool a3, bool a4, bool a5) { B("NProgressDisplay::StartProgress"); N(a0); N(a1); N(a2); N(a3); N(a4); N(a5); E(); }
extern "C" void* __fastcall M64_ToWideString(const CStr* self, int, void* r) { wchar_t t[90]; int i = 0; for (const char* c = Text(*self); *c; ) t[i++] = *c++; t[i] = 0; return new (r) CWide(t); }
extern "C" bool __fastcall M65_VerifySignature(const CWide& a0) { B("CUserProfileManager::VerifySignature"); Q(a0); return E() != 0; }

class C3DVector;
class CCharString;
class CWideString;
class CWorld { public: enum ESaveType { SAVE_TYPE_ZERO }; };
class CPersistContext { public: template<class T> void Transfer(const char*, T&, const T&); };
template<> void CPersistContext::Transfer<long>(const char* name, long& value, const long& def) { ((void (__fastcall*)(void*, int, const char*, void*, const void*))M0_Transfer)(this, 0, name, &value, &def); }
template<> void CPersistContext::Transfer<unsigned long>(const char* name, unsigned long& value, const unsigned long& def) { ((void (__fastcall*)(void*, int, const char*, void*, const void*))M1_Transfer)(this, 0, name, &value, &def); }
template<> void CPersistContext::Transfer<float>(const char* name, float& value, const float& def) { ((void (__fastcall*)(void*, int, const char*, void*, const void*))M2_Transfer)(this, 0, name, &value, &def); }
template<> void CPersistContext::Transfer<double>(const char* name, double& value, const double& def) { ((void (__fastcall*)(void*, int, const char*, void*, const void*))M3_Transfer)(this, 0, name, &value, &def); }
template<> void CPersistContext::Transfer<C3DVector>(const char* name, C3DVector& value, const C3DVector& def) { ((void (__fastcall*)(void*, int, const char*, void*, const void*))M4_Transfer)(this, 0, name, &value, &def); }
template<> void CPersistContext::Transfer<CCharString>(const char* name, CCharString& value, const CCharString& def) { ((void (__fastcall*)(void*, int, const char*, void*, const void*))M5_Transfer)(this, 0, name, &value, &def); }
template<> void CPersistContext::Transfer<CWideString>(const char* name, CWideString& value, const CWideString& def) { ((void (__fastcall*)(void*, int, const char*, void*, const void*))M6_Transfer)(this, 0, name, &value, &def); }
template<> void CPersistContext::Transfer<CWorld::ESaveType>(const char* name, CWorld::ESaveType& value, const CWorld::ESaveType& def) { ((void (__fastcall*)(void*, int, const char*, void*, const void*))M7_Transfer)(this, 0, name, &value, &def); }
template<> void CPersistContext::Transfer<bool>(const char* name, bool& value, const bool& def) { ((void (__fastcall*)(void*, int, const char*, void*, const void*))M8_Transfer)(this, 0, name, &value, &def); }
#pragma comment(linker, "/alternatename:??0CBaseClass@@QAE@XZ=@M9_CBaseClass@4")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@M10_CCharString@12")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@M11_CCharString@16")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=@M12_CCharString@4")
#pragma comment(linker, "/alternatename:??0CDataInputStream@@QAE@XZ=@M13_CDataInputStream@4")
#pragma comment(linker, "/alternatename:??0CDiskFileWin32@@QAE@ABVCWideString@@W4FileAccessType@@K@Z=@M14_CDiskFileWin32@20")
#pragma comment(linker, "/alternatename:??0CFileDataInputStream@@QAE@AAVCAFile@@K@Z=@M15_CFileDataInputStream@16")
#pragma comment(linker, "/alternatename:??0CPersistContextReadSection@@QAE@XZ=@M16_CPersistContextReadSection@4")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@ABV0@@Z=@M17_CWideString@12")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@XZ=@M18_CWideString@4")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=@M19_CBaseClass@4")
#pragma comment(linker, "/alternatename:??1CBaseClassNonCopyable@@MAE@XZ=@M20_CBaseClassNonCopyable@4")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@M21_CCharString@4")
#pragma comment(linker, "/alternatename:??1CDataStream@@UAE@XZ=@M22_CDataStream@4")
#pragma comment(linker, "/alternatename:??1CFileDataInputStream@@UAE@XZ=@M23_CFileDataInputStream@4")
#pragma comment(linker, "/alternatename:??1CPersistContextReadSection@@QAE@XZ=@M24_CPersistContextReadSection@4")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=@M25_CWideString@4")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=@M27_operator@12")
#pragma comment(linker, "/alternatename:??H@YI?AVCWideString@@ABV0@0@Z=@M28_operator@12")
#pragma comment(linker, "/alternatename:??H@YI?AVCWideString@@ABV0@PBG@Z=@M29_operator@12")
#pragma comment(linker, "/alternatename:?ActivateWorld@CWorld@@QAEX_N@Z=@M30_ActivateWorld@12")
#pragma comment(linker, "/alternatename:?Close@CDiskFileWin32@@UAEXXZ=@M31_Close@8")
#pragma comment(linker, "/alternatename:?DeactivateAllQuests@CQuestManager@@QAEXXZ=@M32_DeactivateAllQuests@8")
#pragma comment(linker, "/alternatename:?DeleteFileW@CDriveManager@@QAE?AW4EDriveReturn@@ABVCWideString@@@Z=@M33_DeleteFileW@12")
#pragma comment(linker, "/alternatename:?Frame@CWorld@@0JA=_g_frame")
#pragma comment(linker, "/alternatename:?GFGetTime@@YINXZ=@M35_GFGetTime@0")
#pragma comment(linker, "/alternatename:?Get@CUserProfileManager@@SIAAV1@XZ=@M36_Get@0")
#pragma comment(linker, "/alternatename:?GetAutoSaveRegionLeavingPathName@CUserProfileManager@@QBE?AVCWideString@@XZ=@M37_GetAutoSaveRegionLeavingPathName@12")
#pragma comment(linker, "/alternatename:?GetLevelDir@NResourceDirectoryNames@@YI?AVCWideString@@XZ=@M38_GetLevelDir@4")
#pragma comment(linker, "/alternatename:?GetMainPlayer@CPlayerManager@@QAEAAVCPlayer@@XZ=@M39_GetMainPlayer@8")
#pragma comment(linker, "/alternatename:?GetPControlledCreature@CPlayer@@QBEPAVCThingPlayerCreature@@XZ=@M40_GetPControlledCreature@8")
#pragma comment(linker, "/alternatename:?Init@CPersistContext@@QAEXAAVCMemoryDataInputStream@@_N@Z=@M41_Init@16")
#pragma comment(linker, "/alternatename:?Init@CPersistContext@@QAEXAAVCStringParser@@P6IXABVCCharString@@@Z_NPBVCDefinitionManager@@PBVCSymbolMap@@PAV3@@Z=@M42_Init@32")
#pragma comment(linker, "/alternatename:?Init@CStringParser@@QAEXPBDP6IXABVCCharString@@@Z1J@Z=@M43_Init@24")
#pragma comment(linker, "/alternatename:?Load@CGameTimeManager@@QAEXAAVCPersistContext@@@Z=@M44_Load@12")
#pragma comment(linker, "/alternatename:?Load@CWorld@@QAEXABVCWideString@@@Z=@M45_Load@12")
#pragma comment(linker, "/alternatename:?LoadFromFile@CCharString@@QAEXAAVCAFile@@PAVCASuspendableProcess@@J@Z=@M46_LoadFromFile@20")
#pragma comment(linker, "/alternatename:?LoadGameState@CFactionManager@@QAEXAAVCPersistContext@@@Z=@M47_LoadGameState@12")
#pragma comment(linker, "/alternatename:?LoadGameState@CPlayerManager@@QAEXAAVCPersistContext@@@Z=@M48_LoadGameState@12")
#pragma comment(linker, "/alternatename:?LoadGameState@CQuestManager@@QAEXAAVCPersistContext@@@Z=@M49_LoadGameState@12")
#pragma comment(linker, "/alternatename:?LoadGameState@CThingManager@@QAEXAAVCPersistContext@@@Z=@M50_LoadGameState@12")
#pragma comment(linker, "/alternatename:?LoadGameState@CWorldMap@@QAEXAAVCPersistContext@@@Z=@M51_LoadGameState@12")
#pragma comment(linker, "/alternatename:?NullChar@CCharString@@1DB=_g_null")
#pragma comment(linker, "/alternatename:?OpenMemorySource@CMemoryDataInputStream@@QAEXPBXK@Z=@M53_OpenMemorySource@16")
#pragma comment(linker, "/alternatename:?PClass@?$CTBaseSingletonNoDefaultAlloc@VCDriveManager@@@@0V?$CCountedPointer@VCDriveManager@@@@A=_g_drives")
#pragma comment(linker, "/alternatename:?PClass@?$CTBaseSingletonNoDefaultAlloc@VCQuestManager@@@@0V?$CCountedPointer@VCQuestManager@@@@A=_g_quests")
#pragma comment(linker, "/alternatename:?PathExists@CAFile@@SI_NABVCWideString@@@Z=@M56_PathExists@4")
#pragma comment(linker, "/alternatename:?PrepareForLoad@CWorld@@QAEXXZ=@M57_PrepareForLoad@8")
#pragma comment(linker, "/alternatename:?Read@CDiskFileWin32@@UAEXPAXJPAVCASuspendableProcess@@@Z=@M58_Read@20")
#pragma comment(linker, "/alternatename:?ReadSection@CPersistContext@@QAE_NAAVCPersistContextReadSection@@ABVCCharString@@@Z=@M59_ReadSection@16")
#pragma comment(linker, "/alternatename:?ReadWithSrcChunkOverflow@CDataInputStream@@AAEXPAEJ@Z=@M60_ReadWithSrcChunkOverflow@16")
#pragma comment(linker, "/alternatename:?ReadZlibCompressed@CDataInputStream@@UAEXPAXJ@Z=@M61_ReadZlibCompressed@16")
#pragma comment(linker, "/alternatename:?SetPosition@CDiskFileWin32@@UAEXJ@Z=@M62_SetPosition@12")
#pragma comment(linker, "/alternatename:?StartProgress@NProgressDisplay@@YIX_N00000@Z=@M63_StartProgress@24")
#pragma comment(linker, "/alternatename:?ToWideString@CCharString@@QBE?AVCWideString@@XZ=@M64_ToWideString@12")
#pragma comment(linker, "/alternatename:?VerifySignature@CUserProfileManager@@SI_NABVCWideString@@@Z=@M65_VerifySignature@4")
#pragma comment(linker, "/alternatename:@LoadGameStateInternal@16=?LoadGameStateInternal@CWorld@@IAE_NABVCWideString@@_N@Z")
extern "C" bool __fastcall LoadGameStateInternal(void* self, int, const CWide& path, bool progress);
static long Answer(const char* call)
{
    if (strstr(call, "VerifySignature(")) return g_signed;
    if (strstr(call, "PathExists(")) return g_exists;
    if (strstr(call, "CUserProfileManager::Get(")) return (long)"profiles";
    if (strstr(call, "GetLevelDir(")) return (long)L"levels/";
    if (strstr(call, "GetAutoSaveRegionLeavingPathName(")) return (long)L"leaving";
    if (strstr(call, "GetMainPlayer(")) return (long)"player";
    if (strstr(call, "GetPControlledCreature(")) return g_noHero ? 0 : (long)g_creature;
    if (strstr(call, "GFGetTime(")) { static float t; t = (float)(500 * ++g_times); return *(long*)&t; }
    return 0;
}
static const char g_expected[] =
    "-- not signed\n"
    "CUserProfileManager::VerifySignature(L'SAVE')\n"
    "false\n"
    "   locked 0, frame 0, disabled groups 0, switches 0 0 0 0 0 0 0 0 0 0 0 0 0 0\n"
    "   saves 0 0, marker 0 0 0 0, seal 0 0 0 0\n"
    "   manual save(L'old')\n"
    "   start 0, played 0, paused time as it was\n"
    "-- packed\n"
    "CUserProfileManager::VerifySignature(L'SAVE')\n"
    "NProgressDisplay::StartProgress(1, 0, 0, 0, 0, 0)\n"
    "world.PrepareForLoad()\n"
    "GFGetTime()\n"
    "CDiskFileWin32(L'SAVE', 1, 2)\n"
    "quests.DeactivateAllQuests()\n"
    "file.Read(8, 0)\n"
    "CFileDataInputStream(file, 16384)\n"
    "stream.Read(4)\n"
    "stream.Read(4)\n"
    "stream.Read(4)\n"
    "stream.Read(4)\n"
    "stream.ReadZlibCompressed(40)\n"
    "stream.ReadZlibCompressed(77)\n"
    "OpenMemorySource(117 bytes, read, 117)\n"
    "context.Init(the memory, 1)\n"
    "~CFileDataInputStream()\n"
    "context.ReadSection(section, 'HEADER')\n"
    "Transfer(WorldName, '')\n"
    "Transfer(WorldFrame, 0)\n"
    "Transfer(TeleportingEnabled, 1)\n"
    "Transfer(SavingEnabled, 1)\n"
    "Transfer(ExperienceSpendingEnabled, 1)\n"
    "Transfer(CreatureGenerationEnabled, 1)\n"
    "Transfer(CreatureGenerationDisabledGroups, 0)\n"
    "Transfer(HeroSleepingEnabled, 1)\n"
    "Transfer(MapTableShowQuestCardsOnUsed, 1)\n"
    "Transfer(MiniMapEnabled, 1)\n"
    "Transfer(MiniMapActiveBeforeDisabled, 1)\n"
    "Transfer(GuildMasterMessagesEnabled, 0)\n"
    "Transfer(SummonerDeathExplosionAffectsHero, 0)\n"
    "Transfer(MostRecentSaveType, 2)\n"
    "Transfer(MostRecentSaveTypeBeforeManualSave, 2)\n"
    "Transfer(MostRecentManualSaveName, L'')\n"
    "Transfer(SaveGameMarkerPos, 0, 0, 0)\n"
    "Transfer(SaveGameMarkerAngleXY, 0)\n"
    "Transfer(GuildSealRecallPos, 0, 0, 0)\n"
    "Transfer(GuildSealRecallAngleXY, 0)\n"
    "Transfer(CurrentRegionName, '')\n"
    "Transfer(CurrentRegionMinimapGraphicName, '')\n"
    "Transfer(TotalTimePlayed, 0)\n"
    "NResourceDirectoryNames::GetLevelDir()\n"
    "world.Load(L'levels/the WorldName.wld')\n"
    "times.Load(context)\n"
    "context.ReadSection(section, 'ENTITIES')\n"
    "things.LoadGameState(section)\n"
    "context.ReadSection(section, 'PLAYER')\n"
    "players.LoadGameState(section)\n"
    "context.ReadSection(section, 'QUESTS')\n"
    "quests.LoadGameState(section)\n"
    "context.ReadSection(section, 'REGIONS')\n"
    "map.LoadGameState(section)\n"
    "context.ReadSection(section, 'FACTIONS')\n"
    "factions.LoadGameState(section)\n"
    "file.Close()\n"
    "GFGetTime()\n"
    "players.GetMainPlayer()\n"
    "?.GetPControlledCreature()\n"
    "world.ActivateWorld(1)\n"
    "GFGetTime()\n"
    "CUserProfileManager::Get()\n"
    "?.GetAutoSaveRegionLeavingPathName()\n"
    "CAFile::PathExists(L'leaving')\n"
    "drives.DeleteFileW(L'leaving')\n"
    "~CPersistContextReadSection()\n"
    "~CBaseClass()\n"
    "~CDataStream()\n"
    "file.Close()\n"
    "~CBaseClassNonCopyable()\n"
    "true\n"
    "   locked 0, frame 1001, disabled groups 1002, switches 0 0 0 0 0 0 0 0 0 0 0 0 1 1\n"
    "   saves 1003 1004, marker 1005 1005.25 1005.5 1006, seal 1007 1007.25 1007.5 1008\n"
    "   manual save(L'the name')\n"
    "   start -9, played 1009, paused time cleared\n"
    "-- too large\n"
    "CUserProfileManager::VerifySignature(L'SAVE')\n"
    "GFGetTime()\n"
    "CDiskFileWin32(L'SAVE', 1, 2)\n"
    "quests.DeactivateAllQuests()\n"
    "file.Read(8, 0)\n"
    "CFileDataInputStream(file, 16384)\n"
    "stream.Read(4)\n"
    "stream.Read(4)\n"
    "stream.Read(4)\n"
    "stream.Read(4)\n"
    "~CFileDataInputStream()\n"
    "~CBaseClass()\n"
    "~CDataStream()\n"
    "file.Close()\n"
    "~CBaseClassNonCopyable()\n"
    "false\n"
    "   locked 1, frame 1001, disabled groups 1002, switches 0 0 0 0 0 0 0 0 0 0 0 0 1 1\n"
    "   saves 1003 1004, marker 1005 1005.25 1005.5 1006, seal 1007 1007.25 1007.5 1008\n"
    "   manual save(L'the name')\n"
    "   start -9, played 1009, paused time as it was\n"
    "-- text without parts\n"
    "CUserProfileManager::VerifySignature(L'SAVE')\n"
    "GFGetTime()\n"
    "CDiskFileWin32(L'SAVE', 1, 2)\n"
    "quests.DeactivateAllQuests()\n"
    "file.Read(8, 0)\n"
    "file.SetPosition(0)\n"
    "LoadFromFile(file, 0, -1)\n"
    "parser.Init('the text', 0, '', 0)\n"
    "context.Init(parser, 0, 1, 0, 0, 0)\n"
    "context.ReadSection(section, 'HEADER')\n"
    "times.Load(context)\n"
    "context.ReadSection(section, 'ENTITIES')\n"
    "context.ReadSection(section, 'PLAYER')\n"
    "context.ReadSection(section, 'QUESTS')\n"
    "context.ReadSection(section, 'REGIONS')\n"
    "context.ReadSection(section, 'FACTIONS')\n"
    "file.Close()\n"
    "GFGetTime()\n"
    "players.GetMainPlayer()\n"
    "?.GetPControlledCreature()\n"
    "world.ActivateWorld(1)\n"
    "GFGetTime()\n"
    "CUserProfileManager::Get()\n"
    "?.GetAutoSaveRegionLeavingPathName()\n"
    "CAFile::PathExists(L'leaving')\n"
    "~CPersistContextReadSection()\n"
    "~CBaseClass()\n"
    "~CDataStream()\n"
    "file.Close()\n"
    "~CBaseClassNonCopyable()\n"
    "true\n"
    "   locked 0, frame 0, disabled groups 0, switches 0 0 0 0 0 0 0 0 0 0 0 0 0 0\n"
    "   saves 0 0, marker 0 0 0 0, seal 0 0 0 0\n"
    "   manual save(L'the name')\n"
    "   start 1000, played 0, paused time cleared\n"
    "-- hero state\n"
    "CUserProfileManager::VerifySignature(L'SAVE')\n"
    "GFGetTime()\n"
    "CDiskFileWin32(L'SAVE', 1, 2)\n"
    "file.Read(8, 0)\n"
    "file.SetPosition(0)\n"
    "LoadFromFile(file, 0, -1)\n"
    "parser.Init('the text', 0, '', 0)\n"
    "context.Init(parser, 0, 1, 0, 0, 0)\n"
    "context.ReadSection(section, 'HEADER')\n"
    "Transfer(WorldName, '')\n"
    "Transfer(WorldFrame, 0)\n"
    "context.ReadSection(section, 'ENTITIES')\n"
    "things.LoadGameState(section)\n"
    "file.Close()\n"
    "~CPersistContextReadSection()\n"
    "~CBaseClass()\n"
    "~CDataStream()\n"
    "file.Close()\n"
    "~CBaseClassNonCopyable()\n"
    "true\n"
    "   locked 0, frame 1001, disabled groups 0, switches 0 0 0 0 0 0 0 0 0 0 0 0 0 0\n"
    "   saves 0 0, marker 0 0 0 0, seal 0 0 0 0\n"
    "   manual save(L'the name')\n"
    "   start 0, played 0, paused time as it was\n"
    "-- dead hero\n"
    "CUserProfileManager::VerifySignature(L'SAVE')\n"
    "GFGetTime()\n"
    "CDiskFileWin32(L'SAVE', 1, 2)\n"
    "quests.DeactivateAllQuests()\n"
    "file.Read(8, 0)\n"
    "file.SetPosition(0)\n"
    "LoadFromFile(file, 0, -1)\n"
    "parser.Init('the text', 0, '', 0)\n"
    "context.Init(parser, 0, 1, 0, 0, 0)\n"
    "context.ReadSection(section, 'HEADER')\n"
    "times.Load(context)\n"
    "context.ReadSection(section, 'ENTITIES')\n"
    "things.LoadGameState(section)\n"
    "context.ReadSection(section, 'PLAYER')\n"
    "context.ReadSection(section, 'QUESTS')\n"
    "context.ReadSection(section, 'REGIONS')\n"
    "map.LoadGameState(section)\n"
    "context.ReadSection(section, 'FACTIONS')\n"
    "file.Close()\n"
    "GFGetTime()\n"
    "players.GetMainPlayer()\n"
    "?.GetPControlledCreature()\n"
    "world.ActivateWorld(1)\n"
    "GFGetTime()\n"
    "CUserProfileManager::Get()\n"
    "?.GetAutoSaveRegionLeavingPathName()\n"
    "CAFile::PathExists(L'leaving')\n"
    "~CPersistContextReadSection()\n"
    "~CBaseClass()\n"
    "~CDataStream()\n"
    "file.Close()\n"
    "~CBaseClassNonCopyable()\n"
    "true\n"
    "   locked 0, frame 0, disabled groups 0, switches 0 0 0 0 0 0 0 0 0 0 0 0 0 0\n"
    "   saves 0 0, marker 0 0 0 0, seal 0 0 0 0\n"
    "   manual save(L'the name')\n"
    "   start 1000, played 0, paused time as it was\n"
    "-- no hero\n"
    "CUserProfileManager::VerifySignature(L'SAVE')\n"
    "GFGetTime()\n"
    "CDiskFileWin32(L'SAVE', 1, 2)\n"
    "quests.DeactivateAllQuests()\n"
    "file.Read(8, 0)\n"
    "file.SetPosition(0)\n"
    "LoadFromFile(file, 0, -1)\n"
    "parser.Init('the text', 0, '', 0)\n"
    "context.Init(parser, 0, 1, 0, 0, 0)\n"
    "context.ReadSection(section, 'HEADER')\n"
    "times.Load(context)\n"
    "context.ReadSection(section, 'ENTITIES')\n"
    "things.LoadGameState(section)\n"
    "context.ReadSection(section, 'PLAYER')\n"
    "context.ReadSection(section, 'QUESTS')\n"
    "context.ReadSection(section, 'REGIONS')\n"
    "map.LoadGameState(section)\n"
    "context.ReadSection(section, 'FACTIONS')\n"
    "file.Close()\n"
    "GFGetTime()\n"
    "players.GetMainPlayer()\n"
    "?.GetPControlledCreature()\n"
    "world.ActivateWorld(1)\n"
    "GFGetTime()\n"
    "CUserProfileManager::Get()\n"
    "?.GetAutoSaveRegionLeavingPathName()\n"
    "CAFile::PathExists(L'leaving')\n"
    "~CPersistContextReadSection()\n"
    "~CBaseClass()\n"
    "~CDataStream()\n"
    "file.Close()\n"
    "~CBaseClassNonCopyable()\n"
    "true\n"
    "   locked 0, frame 0, disabled groups 0, switches 0 0 0 0 0 0 0 0 0 0 0 0 0 0\n"
    "   saves 0 0, marker 0 0 0 0, seal 0 0 0 0\n"
    "   manual save(L'the name')\n"
    "   start 1000, played 0, paused time as it was\n";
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
    Name(g_world, "world"); Name(g_things, "things"); Put(g_world, 0x1c, (void*)"times"); Put(g_world, 0x0c, (void*)"players"); Put(g_world, 0x14, (void*)"map"); Put(g_world, 0x54, (void*)"factions"); static const int at[4] = { 0x1c, 0x0c, 0x14, 0x54 }; for (int i = 0; i < 4; ++i) Name(AT(void*, g_world, at[i]), AT(char*, g_world, at[i]));
    static void* table[60]; for (int j = 0; j < 60; ++j) table[j] = (void*)UnusedSlot; table[3] = (void*)GetThingManager; Put(g_world, 0, (void*)table); static CWide old(L"old"); --g_live; Put(g_world, 0x13c, old.Data); g_quests.Data = (void*)"quests"; g_quests.Info = Count(g_quests.Data); Name(g_quests.Data, "quests"); g_drives.Data = (void*)"drives"; g_drives.Info = Count(g_drives.Data); Name(g_drives.Data, "drives");
    static SComponent map[1]; map[0].Type = 0xc6; map[0].Component = g_menu; Give(g_creature, 0xc6, map, 1);
    g_sizes[0] = 1; g_sizes[1] = 900; g_sizes[2] = 40; g_sizes[3] = 77; g_sections = "HEADER ENTITIES PLAYER QUESTS REGIONS FACTIONS"; g_binary = true;
    g_signed = false; Run("not signed", true); g_signed = true; Run("packed", true); g_sizes[2] = 0x7ffffff0; Run("too large", false); g_sizes[2] = 40; Clean(); g_exists = false; g_sections = ""; g_binary = false; Run("text without parts", false); Clean(); g_sections = "HEADER ENTITIES PLAYER QUESTS REGIONS FACTIONS"; g_world[0x102] = 1; Run("hero state", false); g_world[0x102] = 0; Clean(); g_sections = "ENTITIES REGIONS"; g_creature[0x91] = 1; Run("dead hero", false); g_noHero = true; Run("no hero", false);
    if (g_show) { printf("live %d\n", g_live); return 0; }                         // with an argument: only the list of the calls
    if (Compare()) return 1;
    if (g_live != -6) { printf("FAIL: %d strings are left\n", g_live); return 1; }
    puts("004a21f0_TEST PASS");
    return 0;
}
