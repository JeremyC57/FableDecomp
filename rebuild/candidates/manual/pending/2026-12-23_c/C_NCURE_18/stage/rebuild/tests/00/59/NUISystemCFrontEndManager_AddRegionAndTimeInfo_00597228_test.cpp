// Behaviour test for 0x00597228 NUISystem::CFrontEndManager::AddRegionAndTimeInfo(const CWideString&), linked with the row's object: header file and save file both packed, both plain text, no header file, no header part in either, a
// signature that does not hold for the header, for the save file and for both; the calls, the names and times added.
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

static void* g_memory; struct Vector { float V[3]; };
#pragma comment(linker, "/alternatename:?InternalReadUnbuffered@CDataInputStream@@EAEXPAEJ@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?NeedsBufferedRead@CDataInputStream@@EAE_NJ@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?InternalReadNextSourceChunk@CDataInputStream@@EAEXAAPBEAAJ@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?ReadNullTerminatedWString@CMemoryDataInputStream@@UAE?AVCWideString@@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?ReadNullTerminatedString@CMemoryDataInputStream@@UAE?AVCCharString@@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?ReadCompressed@CMemoryDataInputStream@@UAEXPAXJ@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?Close@CDataInputStream@@UAEXXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?SetPosition@CDataInputStream@@UAEXK@Z=_UnusedSlot")
#define AS(T, p, at) (*(T*)((char*)(p) + (at)))
extern "C" { char g_null = 0; }
static bool g_binary; static long g_sizes[4]; static int g_read; static const char* g_sections; static long g_value;
static void Clear(void* self, int n) { memset((char*)self + 4, 0, n - 4); }                                       // an object without its class table
static const char* Bytes(const unsigned char* p, long n) { static char b[80]; bool same = true; for (long i = 1; i < n; ++i) if (p[i] != p[0]) same = false; sprintf(b, "%ld bytes, %s", n, !n ? "none" : !same ? "mixed" : p[0] ? "read" : "empty"); return b; }
static char g_x[0xe0]; static const char* g_missing = ""; static const char* g_unsigned = ""; extern "C" void __fastcall AddRegionAndTimeInfo(void* self, int, const CWide& file);
static void Run(const char* what) { char b[60]; sprintf(b, "-- %s", what); Say(b); g_value = 1000; { CWide f(L"SAVE"); AddRegionAndTimeInfo(g_x, 0, f); } B("added"); Q(AT(CStr*, g_x, 0x78)[-1]); Q(AT(CStr*, g_x, 0x84)[-1]); N(AT(long*, g_x, 0x90)[-1]); N(AT(CStr*, g_x, 0x78) - AT(CStr*, g_x, 0x74)); E(); }
// stand-ins: outside functions first, then the class-table slots
extern "C" void __fastcall M0_Transfer(void*, int, const char* name, long& value, const long& def) { B("Transfer"); P(name); N(def); value = ++g_value; E(); }
extern "C" void __fastcall M1_Transfer(void*, int, const char* name, unsigned long& value, const unsigned long& def) { B("Transfer"); P(name); N((long)def); value = ++g_value; E(); }
extern "C" void __fastcall M2_Transfer(void*, int, const char* name, float& value, const float& def) { B("Transfer"); P(name); F(def); value = (float)++g_value; E(); }
extern "C" void __fastcall M3_Transfer(void*, int, const char* name, Vector& value, const Vector& def) { B("Transfer"); P(name); F(def.V[0]); F(def.V[1]); F(def.V[2]); ++g_value; for (int i = 0; i < 3; ++i) value.V[i] = g_value + 0.25f * i; E(); }
extern "C" void __fastcall M4_Transfer(void*, int, const char* name, CStr& value, const CStr& def) { B("Transfer"); P(name); Q(def); char t[80]; sprintf(t, "the %s", name); { CStr v(t); value.Data = v.Data; } E(); }
extern "C" void __fastcall M5_Transfer(void*, int, const char* name, CWide& value, const CWide& def) { B("Transfer"); P(name); Q(def); { CWide v(L"the name"); value.Data = v.Data; } E(); }
extern "C" void __fastcall M6_Transfer(void*, int, const char* name, bool& value, const bool& def) { B("Transfer"); P(name); N(def); value = !def; E(); }
extern "C" void* __fastcall M7_CCharString(CStr* self, int, const CStr& other) { new (self) CStr(other); return self; }
extern "C" void* __fastcall M8_CCharString(CStr* self, int, const char* text, long length) { new (self) CStr(text, length); return self; }
extern "C" void* __fastcall M9_CCharString(CStr* self) { new (self) CStr(""); return self; }
extern "C" void* __fastcall M10_CDataInputStream(void* self) { Clear(self, 0x18); return self; }
extern "C" void* __fastcall M11_CDiskFileWin32(void* self, int, const CWide& path, long access, unsigned long share) { static int n = 0; static const char* names[2] = { "file", "file2" }; Clear(self, 0x1c); Name(self, names[0]); B("CDiskFileWin32"); Q(path); N(access); N(share); E(); return self; }
extern "C" void* __fastcall M12_CFileDataInputStream(void* self, int, void* file, unsigned long size) { Clear(self, 0x24); Name(self, "stream"); B("CFileDataInputStream"); I(file); N(size); E(); g_read = 0; return self; }
extern "C" void* __fastcall M13_CPersistContextReadSection(void* self) { memset(self, 0, 0x74); Name(self, "section"); return self; }
extern "C" void* __fastcall M14_CStringParser(void* self) { Clear(self, 0x28); Name(self, "parser"); return self; }
extern "C" void* __fastcall M15_CWideString(CWide* self, int, const CWide& other) { new (self) CWide(other); return self; }
extern "C" void* __fastcall M16_CWideString(CWide* self) { new (self) CWide(L""); return self; }
extern "C" void __fastcall M17_CCharString(CStr* self) { self->~CStr(); }
extern "C" void __fastcall M18_CDataStream(void* self) { B("~CDataStream"); E(); }
extern "C" void __fastcall M19_CDiskFileWin32(void* self) { B("~CDiskFileWin32"); E(); }
extern "C" void __fastcall M20_CFileDataInputStream(void* self) { B("~CFileDataInputStream"); E(); }
extern "C" void __fastcall M21_CPersistContextReadSection(void* self) { B("~CPersistContextReadSection"); E(); }
extern "C" void __fastcall M22_CStringParser(void* self) { B("~CStringParser"); E(); }
extern "C" void __fastcall M23_CWideString(CWide* self) { self->~CWide(); }
extern "C" void* __fastcall M25_operator(void* r, const CWide& a, const wchar_t* b) { wchar_t t[200]; wcscpy(t, Text(a)); wcscat(t, b); new (r) CWide(t); return r; }
extern "C" void __fastcall M26_Close(void* self, int) { B(self, "Close");  E(); }
extern "C" void __fastcall M27_Init(void* self, int, void* stream, bool load) { Name(self, "context"); B(self, "Init"); P(stream == g_memory ? "the memory" : "FAIL"); N(load); E(); }
extern "C" void __fastcall M28_Init(void* self, int, void* parser, void* message, bool load, void* defs, void* symbols, void* other) { Name(self, "context"); B(self, "Init"); I(parser); I(message); N(load); I(defs); I(symbols); I(other); E(); }
extern "C" void __fastcall M29_Init(void* self, int, const CStr& text, void* message, const CStr& name, long line) { B(self, "Init"); Q(text); I(message); Q(name); N(line); E(); }
extern "C" void __fastcall M30_LoadFromFile(CStr* self, int, void* file, void* process, long length) { B("LoadFromFile"); I(file); I(process); N(length); E(); CStr t("the text"); self->Data = t.Data; }
extern "C" void __fastcall M31_OpenMemorySource(void* self, int, const unsigned char* data, unsigned long size) { g_memory = self; B("OpenMemorySource"); C(); P(Bytes(data, size)); N((long)size); E(); }
extern "C" bool __fastcall M32_PathExists(const CWide& a0) { B("CAFile::PathExists"); Q(a0); return E() != 0; }
extern "C" void __fastcall M33_Read(void* self, int, char* to, long size, void* process) { B(self, "Read"); N(size); I(process); E(); memcpy(to, g_binary ? "FableSav" : "START   ", 8); }
extern "C" bool __fastcall M34_ReadSection(void* self, int, void* section, const CStr& name) { B(self, "ReadSection"); I(section); Q(name); E(); return strstr(g_sections, Text(name)) != 0; }
extern "C" void __fastcall M35_ReadWithSrcChunkOverflow(void* self, int, long* to, long size) { B(self, "Read"); N(size); E(); *to = g_sizes[g_read++]; }
extern "C" void __fastcall M36_ReadZlibCompressed(void* self, int, char* to, long size) { B(self, "ReadZlibCompressed"); N(size); E(); memset(to, 7, size); }
extern "C" void __fastcall M37_SetPosition(void* self, int, long a0) { B(self, "SetPosition"); N(a0); E(); }
extern "C" bool __fastcall M38_VerifySignatureCached(void* self, int, const CWide& a0) { B(self, "VerifySignatureCached"); Q(a0); return E() != 0; }
extern "C" void __fastcall M39__M_fill_insert(char** self, int, char* at, unsigned int count, const char& value) { if (self[0] != self[1] || at != self[0] || value) Say("FAIL: not a new array"); self[0] = (char*)calloc(count + 1, 1); self[1] = self[2] = self[0] + count; }

class C3DVector;
class CCharString;
class CWideString;
class CPersistContext { public: template<class T> void Transfer(const char*, T&, const T&); };
template<> void CPersistContext::Transfer<long>(const char* name, long& value, const long& def) { ((void (__fastcall*)(void*, int, const char*, void*, const void*))M0_Transfer)(this, 0, name, &value, &def); }
template<> void CPersistContext::Transfer<unsigned long>(const char* name, unsigned long& value, const unsigned long& def) { ((void (__fastcall*)(void*, int, const char*, void*, const void*))M1_Transfer)(this, 0, name, &value, &def); }
template<> void CPersistContext::Transfer<float>(const char* name, float& value, const float& def) { ((void (__fastcall*)(void*, int, const char*, void*, const void*))M2_Transfer)(this, 0, name, &value, &def); }
template<> void CPersistContext::Transfer<C3DVector>(const char* name, C3DVector& value, const C3DVector& def) { ((void (__fastcall*)(void*, int, const char*, void*, const void*))M3_Transfer)(this, 0, name, &value, &def); }
template<> void CPersistContext::Transfer<CCharString>(const char* name, CCharString& value, const CCharString& def) { ((void (__fastcall*)(void*, int, const char*, void*, const void*))M4_Transfer)(this, 0, name, &value, &def); }
template<> void CPersistContext::Transfer<CWideString>(const char* name, CWideString& value, const CWideString& def) { ((void (__fastcall*)(void*, int, const char*, void*, const void*))M5_Transfer)(this, 0, name, &value, &def); }
template<> void CPersistContext::Transfer<bool>(const char* name, bool& value, const bool& def) { ((void (__fastcall*)(void*, int, const char*, void*, const void*))M6_Transfer)(this, 0, name, &value, &def); }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@M7_CCharString@12")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@M8_CCharString@16")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=@M9_CCharString@4")
#pragma comment(linker, "/alternatename:??0CDataInputStream@@QAE@XZ=@M10_CDataInputStream@4")
#pragma comment(linker, "/alternatename:??0CDiskFileWin32@@QAE@ABVCWideString@@W4FileAccessType@@K@Z=@M11_CDiskFileWin32@20")
#pragma comment(linker, "/alternatename:??0CFileDataInputStream@@QAE@AAVCAFile@@K@Z=@M12_CFileDataInputStream@16")
#pragma comment(linker, "/alternatename:??0CPersistContextReadSection@@QAE@XZ=@M13_CPersistContextReadSection@4")
#pragma comment(linker, "/alternatename:??0CStringParser@@QAE@XZ=@M14_CStringParser@4")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@ABV0@@Z=@M15_CWideString@12")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@XZ=@M16_CWideString@4")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@M17_CCharString@4")
#pragma comment(linker, "/alternatename:??1CDataStream@@UAE@XZ=@M18_CDataStream@4")
#pragma comment(linker, "/alternatename:??1CDiskFileWin32@@UAE@XZ=@M19_CDiskFileWin32@4")
#pragma comment(linker, "/alternatename:??1CFileDataInputStream@@UAE@XZ=@M20_CFileDataInputStream@4")
#pragma comment(linker, "/alternatename:??1CPersistContextReadSection@@QAE@XZ=@M21_CPersistContextReadSection@4")
#pragma comment(linker, "/alternatename:??1CStringParser@@UAE@XZ=@M22_CStringParser@4")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=@M23_CWideString@4")
#pragma comment(linker, "/alternatename:??H@YI?AVCWideString@@ABV0@PBG@Z=@M25_operator@12")
#pragma comment(linker, "/alternatename:?Close@CDiskFileWin32@@UAEXXZ=@M26_Close@8")
#pragma comment(linker, "/alternatename:?Init@CPersistContext@@QAEXAAVCMemoryDataInputStream@@_N@Z=@M27_Init@16")
#pragma comment(linker, "/alternatename:?Init@CPersistContext@@QAEXAAVCStringParser@@P6IXABVCCharString@@@Z_NPBVCDefinitionManager@@PBVCSymbolMap@@PAV3@@Z=@M28_Init@32")
#pragma comment(linker, "/alternatename:?Init@CStringParser@@QAEXABVCCharString@@P6IX0@Z0J@Z=@M29_Init@24")
#pragma comment(linker, "/alternatename:?LoadFromFile@CCharString@@QAEXAAVCAFile@@PAVCASuspendableProcess@@J@Z=@M30_LoadFromFile@20")
#pragma comment(linker, "/alternatename:?OpenMemorySource@CMemoryDataInputStream@@QAEXPBXK@Z=@M31_OpenMemorySource@16")
#pragma comment(linker, "/alternatename:?PathExists@CAFile@@SI_NABVCWideString@@@Z=@M32_PathExists@4")
#pragma comment(linker, "/alternatename:?Read@CDiskFileWin32@@UAEXPAXJPAVCASuspendableProcess@@@Z=@M33_Read@20")
#pragma comment(linker, "/alternatename:?ReadSection@CPersistContext@@QAE_NAAVCPersistContextReadSection@@ABVCCharString@@@Z=@M34_ReadSection@16")
#pragma comment(linker, "/alternatename:?ReadWithSrcChunkOverflow@CDataInputStream@@AAEXPAEJ@Z=@M35_ReadWithSrcChunkOverflow@16")
#pragma comment(linker, "/alternatename:?ReadZlibCompressed@CDataInputStream@@UAEXPAXJ@Z=@M36_ReadZlibCompressed@16")
#pragma comment(linker, "/alternatename:?SetPosition@CDiskFileWin32@@UAEXJ@Z=@M37_SetPosition@12")
#pragma comment(linker, "/alternatename:?VerifySignatureCached@CFrontEndManager@NUISystem@@QAE_NABVCWideString@@@Z=@M38_VerifySignatureCached@12")
#pragma comment(linker, "/alternatename:?_M_fill_insert@?$vector@EV?$allocator@E@std@@@std@@QAEXPAEIABE@Z=@M39__M_fill_insert@20")
#pragma comment(linker, "/alternatename:@AddRegionAndTimeInfo@12=?AddRegionAndTimeInfo@CFrontEndManager@NUISystem@@IAEXABVCWideString@@@Z")
extern "C" void __fastcall AddRegionAndTimeInfo(void* self, int, const CWide& file);
static long Answer(const char* call)
{
    if (strstr(call, "PathExists(")) return !*g_missing || !strstr(call, g_missing);
    if (strstr(call, "VerifySignatureCached(")) return !*g_unsigned || !strstr(call, g_unsigned);
    return 0;
}
static const char g_expected[] =
    "-- packed\n"
    "manager.VerifySignatureCached(L'SAVE.hs')\n"
    "CAFile::PathExists(L'SAVE.hs')\n"
    "CDiskFileWin32(L'SAVE.hs', 1, 2)\n"
    "file.Read(8, 0)\n"
    "CFileDataInputStream(file, 16384)\n"
    "stream.Read(4)\n"
    "stream.Read(4)\n"
    "stream.Read(4)\n"
    "stream.Read(4)\n"
    "stream.ReadZlibCompressed(40)\n"
    "OpenMemorySource(40 bytes, read, 40)\n"
    "context.Init(the memory, 1)\n"
    "~CFileDataInputStream()\n"
    "context.ReadSection(section, 'HEADER')\n"
    "Transfer(WorldName, '')\n"
    "Transfer(WorldFrame, 0)\n"
    "file.Close()\n"
    "~CPersistContextReadSection()\n"
    "~CStringParser()\n"
    "~CDataStream()\n"
    "~CDiskFileWin32()\n"
    "manager.VerifySignatureCached(L'SAVE')\n"
    "CAFile::PathExists(L'SAVE')\n"
    "CDiskFileWin32(L'SAVE', 1, 2)\n"
    "file.Read(8, 0)\n"
    "CFileDataInputStream(file, 16384)\n"
    "stream.Read(4)\n"
    "stream.Read(4)\n"
    "stream.Read(4)\n"
    "stream.Read(4)\n"
    "stream.ReadZlibCompressed(40)\n"
    "OpenMemorySource(40 bytes, read, 40)\n"
    "context.Init(the memory, 1)\n"
    "~CFileDataInputStream()\n"
    "context.ReadSection(section, 'HEADER')\n"
    "Transfer(WorldName, '')\n"
    "Transfer(WorldFrame, 0)\n"
    "Transfer(TeleportingEnabled, 0)\n"
    "Transfer(SavingEnabled, 0)\n"
    "Transfer(ExperienceSpendingEnabled, 0)\n"
    "Transfer(CreatureGenerationEnabled, 0)\n"
    "Transfer(CreatureGenerationDisabledGroups, 0)\n"
    "Transfer(HeroSleepingEnabled, 0)\n"
    "Transfer(MapTableShowQuestCardsOnUsed, 0)\n"
    "Transfer(MiniMapEnabled, 0)\n"
    "Transfer(MiniMapActiveBeforeDisabled, 0)\n"
    "Transfer(GuildMasterMessagesEnabled, 0)\n"
    "Transfer(SummonerDeathExplosionAffectsHero, 0)\n"
    "Transfer(MostRecentSaveType, 0)\n"
    "Transfer(MostRecentSaveTypeBeforeManualSave, 0)\n"
    "Transfer(MostRecentManualSaveName, L'')\n"
    "Transfer(SaveGameMarkerPos, 0, 0, 0)\n"
    "Transfer(SaveGameMarkerAngleXY, 0)\n"
    "Transfer(GuildSealRecallPos, 0, 0, 0)\n"
    "Transfer(GuildSealRecallAngleXY, 0)\n"
    "Transfer(CurrentRegionName, '')\n"
    "Transfer(CurrentRegionMinimapGraphicName, '')\n"
    "file.Close()\n"
    "~CPersistContextReadSection()\n"
    "~CStringParser()\n"
    "~CDataStream()\n"
    "~CDiskFileWin32()\n"
    "added('the CurrentRegionName', 'the CurrentRegionMinimapGraphicName', 1001, 1)\n"
    "-- text\n"
    "manager.VerifySignatureCached(L'SAVE.hs')\n"
    "CAFile::PathExists(L'SAVE.hs')\n"
    "CDiskFileWin32(L'SAVE.hs', 1, 2)\n"
    "file.Read(8, 0)\n"
    "file.SetPosition(0)\n"
    "LoadFromFile(file, 0, -1)\n"
    "parser.Init('the text', 0, '', 0)\n"
    "context.Init(parser, 0, 1, 0, 0, 0)\n"
    "context.ReadSection(section, 'HEADER')\n"
    "Transfer(WorldName, '')\n"
    "Transfer(WorldFrame, 0)\n"
    "file.Close()\n"
    "~CPersistContextReadSection()\n"
    "~CStringParser()\n"
    "~CDataStream()\n"
    "~CDiskFileWin32()\n"
    "manager.VerifySignatureCached(L'SAVE')\n"
    "CAFile::PathExists(L'SAVE')\n"
    "CDiskFileWin32(L'SAVE', 1, 2)\n"
    "file.Read(8, 0)\n"
    "file.SetPosition(0)\n"
    "LoadFromFile(file, 0, -1)\n"
    "parser.Init('the text', 0, '', 0)\n"
    "context.Init(parser, 0, 1, 0, 0, 0)\n"
    "context.ReadSection(section, 'HEADER')\n"
    "Transfer(WorldName, '')\n"
    "Transfer(WorldFrame, 0)\n"
    "Transfer(TeleportingEnabled, 0)\n"
    "Transfer(SavingEnabled, 0)\n"
    "Transfer(ExperienceSpendingEnabled, 0)\n"
    "Transfer(CreatureGenerationEnabled, 0)\n"
    "Transfer(CreatureGenerationDisabledGroups, 0)\n"
    "Transfer(HeroSleepingEnabled, 0)\n"
    "Transfer(MapTableShowQuestCardsOnUsed, 0)\n"
    "Transfer(MiniMapEnabled, 0)\n"
    "Transfer(MiniMapActiveBeforeDisabled, 0)\n"
    "Transfer(GuildMasterMessagesEnabled, 0)\n"
    "Transfer(SummonerDeathExplosionAffectsHero, 0)\n"
    "Transfer(MostRecentSaveType, 0)\n"
    "Transfer(MostRecentSaveTypeBeforeManualSave, 0)\n"
    "Transfer(MostRecentManualSaveName, L'')\n"
    "Transfer(SaveGameMarkerPos, 0, 0, 0)\n"
    "Transfer(SaveGameMarkerAngleXY, 0)\n"
    "Transfer(GuildSealRecallPos, 0, 0, 0)\n"
    "Transfer(GuildSealRecallAngleXY, 0)\n"
    "Transfer(CurrentRegionName, '')\n"
    "Transfer(CurrentRegionMinimapGraphicName, '')\n"
    "file.Close()\n"
    "~CPersistContextReadSection()\n"
    "~CStringParser()\n"
    "~CDataStream()\n"
    "~CDiskFileWin32()\n"
    "added('the CurrentRegionName', 'the CurrentRegionMinimapGraphicName', 1001, 2)\n"
    "-- no header file\n"
    "manager.VerifySignatureCached(L'SAVE.hs')\n"
    "CAFile::PathExists(L'SAVE.hs')\n"
    "manager.VerifySignatureCached(L'SAVE')\n"
    "CAFile::PathExists(L'SAVE')\n"
    "CDiskFileWin32(L'SAVE', 1, 2)\n"
    "file.Read(8, 0)\n"
    "file.SetPosition(0)\n"
    "LoadFromFile(file, 0, -1)\n"
    "parser.Init('the text', 0, '', 0)\n"
    "context.Init(parser, 0, 1, 0, 0, 0)\n"
    "context.ReadSection(section, 'HEADER')\n"
    "Transfer(WorldName, '')\n"
    "Transfer(WorldFrame, 0)\n"
    "Transfer(TeleportingEnabled, 0)\n"
    "Transfer(SavingEnabled, 0)\n"
    "Transfer(ExperienceSpendingEnabled, 0)\n"
    "Transfer(CreatureGenerationEnabled, 0)\n"
    "Transfer(CreatureGenerationDisabledGroups, 0)\n"
    "Transfer(HeroSleepingEnabled, 0)\n"
    "Transfer(MapTableShowQuestCardsOnUsed, 0)\n"
    "Transfer(MiniMapEnabled, 0)\n"
    "Transfer(MiniMapActiveBeforeDisabled, 0)\n"
    "Transfer(GuildMasterMessagesEnabled, 0)\n"
    "Transfer(SummonerDeathExplosionAffectsHero, 0)\n"
    "Transfer(MostRecentSaveType, 0)\n"
    "Transfer(MostRecentSaveTypeBeforeManualSave, 0)\n"
    "Transfer(MostRecentManualSaveName, L'')\n"
    "Transfer(SaveGameMarkerPos, 0, 0, 0)\n"
    "Transfer(SaveGameMarkerAngleXY, 0)\n"
    "Transfer(GuildSealRecallPos, 0, 0, 0)\n"
    "Transfer(GuildSealRecallAngleXY, 0)\n"
    "Transfer(CurrentRegionName, '')\n"
    "Transfer(CurrentRegionMinimapGraphicName, '')\n"
    "file.Close()\n"
    "~CPersistContextReadSection()\n"
    "~CStringParser()\n"
    "~CDataStream()\n"
    "~CDiskFileWin32()\n"
    "added('the CurrentRegionName', 'the CurrentRegionMinimapGraphicName', 1001, 3)\n"
    "-- no header part\n"
    "manager.VerifySignatureCached(L'SAVE.hs')\n"
    "CAFile::PathExists(L'SAVE.hs')\n"
    "CDiskFileWin32(L'SAVE.hs', 1, 2)\n"
    "file.Read(8, 0)\n"
    "file.SetPosition(0)\n"
    "LoadFromFile(file, 0, -1)\n"
    "parser.Init('the text', 0, '', 0)\n"
    "context.Init(parser, 0, 1, 0, 0, 0)\n"
    "context.ReadSection(section, 'HEADER')\n"
    "file.Close()\n"
    "~CPersistContextReadSection()\n"
    "~CStringParser()\n"
    "~CDataStream()\n"
    "~CDiskFileWin32()\n"
    "manager.VerifySignatureCached(L'SAVE')\n"
    "CAFile::PathExists(L'SAVE')\n"
    "CDiskFileWin32(L'SAVE', 1, 2)\n"
    "file.Read(8, 0)\n"
    "file.SetPosition(0)\n"
    "LoadFromFile(file, 0, -1)\n"
    "parser.Init('the text', 0, '', 0)\n"
    "context.Init(parser, 0, 1, 0, 0, 0)\n"
    "context.ReadSection(section, 'HEADER')\n"
    "file.Close()\n"
    "~CPersistContextReadSection()\n"
    "~CStringParser()\n"
    "~CDataStream()\n"
    "~CDiskFileWin32()\n"
    "added('', '', 0, 4)\n"
    "-- header not signed\n"
    "manager.VerifySignatureCached(L'SAVE.hs')\n"
    "manager.VerifySignatureCached(L'SAVE')\n"
    "CAFile::PathExists(L'SAVE')\n"
    "CDiskFileWin32(L'SAVE', 1, 2)\n"
    "file.Read(8, 0)\n"
    "file.SetPosition(0)\n"
    "LoadFromFile(file, 0, -1)\n"
    "parser.Init('the text', 0, '', 0)\n"
    "context.Init(parser, 0, 1, 0, 0, 0)\n"
    "context.ReadSection(section, 'HEADER')\n"
    "Transfer(WorldName, '')\n"
    "Transfer(WorldFrame, 0)\n"
    "Transfer(TeleportingEnabled, 0)\n"
    "Transfer(SavingEnabled, 0)\n"
    "Transfer(ExperienceSpendingEnabled, 0)\n"
    "Transfer(CreatureGenerationEnabled, 0)\n"
    "Transfer(CreatureGenerationDisabledGroups, 0)\n"
    "Transfer(HeroSleepingEnabled, 0)\n"
    "Transfer(MapTableShowQuestCardsOnUsed, 0)\n"
    "Transfer(MiniMapEnabled, 0)\n"
    "Transfer(MiniMapActiveBeforeDisabled, 0)\n"
    "Transfer(GuildMasterMessagesEnabled, 0)\n"
    "Transfer(SummonerDeathExplosionAffectsHero, 0)\n"
    "Transfer(MostRecentSaveType, 0)\n"
    "Transfer(MostRecentSaveTypeBeforeManualSave, 0)\n"
    "Transfer(MostRecentManualSaveName, L'')\n"
    "Transfer(SaveGameMarkerPos, 0, 0, 0)\n"
    "Transfer(SaveGameMarkerAngleXY, 0)\n"
    "Transfer(GuildSealRecallPos, 0, 0, 0)\n"
    "Transfer(GuildSealRecallAngleXY, 0)\n"
    "Transfer(CurrentRegionName, '')\n"
    "Transfer(CurrentRegionMinimapGraphicName, '')\n"
    "file.Close()\n"
    "~CPersistContextReadSection()\n"
    "~CStringParser()\n"
    "~CDataStream()\n"
    "~CDiskFileWin32()\n"
    "added('the CurrentRegionName', 'the CurrentRegionMinimapGraphicName', 1001, 5)\n"
    "-- save not signed\n"
    "manager.VerifySignatureCached(L'SAVE.hs')\n"
    "CAFile::PathExists(L'SAVE.hs')\n"
    "CDiskFileWin32(L'SAVE.hs', 1, 2)\n"
    "file.Read(8, 0)\n"
    "file.SetPosition(0)\n"
    "LoadFromFile(file, 0, -1)\n"
    "parser.Init('the text', 0, '', 0)\n"
    "context.Init(parser, 0, 1, 0, 0, 0)\n"
    "context.ReadSection(section, 'HEADER')\n"
    "Transfer(WorldName, '')\n"
    "Transfer(WorldFrame, 0)\n"
    "file.Close()\n"
    "~CPersistContextReadSection()\n"
    "~CStringParser()\n"
    "~CDataStream()\n"
    "~CDiskFileWin32()\n"
    "manager.VerifySignatureCached(L'SAVE')\n"
    "added('', '', 1001, 6)\n"
    "-- neither signed\n"
    "manager.VerifySignatureCached(L'SAVE.hs')\n"
    "manager.VerifySignatureCached(L'SAVE')\n"
    "added('', '', 0, 7)\n";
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
    g_sizes[0] = 1; g_sizes[1] = 900; g_sizes[2] = 40; g_sizes[3] = 77; Name(g_x, "manager"); g_sections = "HEADER";
    g_binary = true; Run("packed"); g_binary = false; Run("text"); g_missing = "SAVE.hs"; Run("no header file"); g_missing = ""; g_sections = ""; Run("no header part"); g_sections = "HEADER"; g_unsigned = "SAVE.hs"; Run("header not signed"); g_unsigned = "SAVE'"; Run("save not signed"); g_unsigned = "SAVE"; Run("neither signed");
    if (g_show) { printf("live %d\n", g_live); return 0; }                         // with an argument: only the list of the calls
    if (Compare()) return 1;
    if (g_live != 14) { printf("FAIL: %d strings are left\n", g_live); return 1; }
    puts("00597228_TEST PASS");
    return 0;
}
