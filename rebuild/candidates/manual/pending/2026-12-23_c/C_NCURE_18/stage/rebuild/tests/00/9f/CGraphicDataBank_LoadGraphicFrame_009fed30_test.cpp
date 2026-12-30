// Behaviour test for 0x009FED30 CGraphicDataBank::LoadGraphicFrame(...), linked with the row's object: a frame whose bytes fit the texture is read level by level (compressed and plain), one of another size or format goes over
// an image (compressed and plain) with the mipmaps made; the frame or the animated graphic gets the texture with the two transparency bits.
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

static char g_bank[0x2c0], g_frame[4], g_texture[4], g_managed[8], g_managedData[0x30], g_info[0x2c], g_data[0x48], g_rects[2][4]; static void* g_level[2]; static const void* g_source; static void* g_unpacked = 0; static bool g_same; static long g_length;
extern "C" bool __fastcall LoadGraphicFrame(void* self, int, void* frame, void* managed, void* data, void* info, bool, unsigned long mipmap, long type, bool);
static void Info(int width, int height, int frameWidth, int frameHeight, long size, long compressed, char transparency, bool animated)
{
    Put(g_info, 0, (unsigned short)width); Put(g_info, 2, (unsigned short)height); Put(g_info, 6, (unsigned short)frameWidth); Put(g_info, 8, (unsigned short)frameHeight); Put(g_info, 0x0c, 44L); g_info[0x10] = transparency; g_info[0x12] = animated; Put(g_info, 0x14, size); Put(g_info, 0x18, compressed);
}
static void Load(const char* what, unsigned long mipmap, long type) { char b[80]; sprintf(b, "-- %s", what); Say(b); Say(LoadGraphicFrame(g_bank, 0, g_frame, g_managed, g_data, g_info, false, mipmap, type, false) ? "true" : "false"); }
// stand-ins: outside functions first, then the class-table slots
extern "C" void* __fastcall M0_CMemoryDataInputStream(void* self, int, const void* source, unsigned long length) { memset(self, 0, 0x1c); B("stream"); I(source); N(length); E(); return self; }
extern "C" void __fastcall M1_CDataStream(void* self) { B("~stream"); E(); }
extern "C" void __fastcall M3_CopyFromMemory(void** self, int, const long* to, const void* source, const long* from, const long* format, long pitch, unsigned long colour) { B(self[1], "CopyFromMemory"); N(to[0]); N(to[1]); N(to[2]); N(to[3]); if (source == g_source) I(source); else { P(", "); P(source == g_unpacked && source ? "unpacked" : "FAIL"); } N(from[0]); N(from[1]); N(from[2]); N(from[3]); N(*format); N(pitch); X(colour); E(); }
extern "C" void __fastcall M4_CopyFromSurface(void* self, int, const long* a0, const void* a1, const long* a2, long a3) { B(AT(void*, self, 4), "CopyFromSurface"); N(a0[0]); N(a0[1]); N(a0[2]); N(a0[3]); I(AT(void*, a1, 4)); N(a2[0]); N(a2[1]); N(a2[2]); N(a2[3]); N(a3); E(); }
extern "C" void __fastcall M5_GenerateMipmaps(void* self, int, long a0, long a1) { B(self, "GenerateMipmaps"); N(a0); N(a1); E(); }
extern "C" long __fastcall M6_GetByteLength(void* self, int) { B(AT(void*, self, 4), "GetByteLength");  return E(); }
extern "C" long __fastcall M7_GetColourDepth(void* self, int) { B(self, "GetColourDepth");  return E(); }
extern "C" long __fastcall M8_GetNoLevels(void* self, int) { B(self, "GetNoLevels");  return E(); }
extern "C" void* __fastcall M9_GetSurfaceLevel(void* self, int, void** r, long level) { B(self, "GetSurfaceLevel"); N(level); E(); memset(r, 0, 16); r[1] = g_level[level]; return r; }
extern "C" bool __fastcall M10_InitialiseAsImage(void** self, int, const long* extents, const long* format, bool b) { self[1] = (void*)"image"; Name(self[1], "image"); B(self[1], "InitialiseAsImage"); N(extents[0]); N(extents[1]); N(*format); N(b); return E() != 0; }
extern "C" bool __fastcall M11_InitialiseAsSurface(void* self, int, void** a0, long a1, long a2, bool a3, bool a4) { B(self, "InitialiseAsSurface"); I(*a0); N(a1); N(a2); N(a3); N(a4); return E() != 0; }
extern "C" void __fastcall M12_InitialiseFramesAsSurfaceSections(void* self, int, void* a0, signed char a1, void** a2, bool a3, bool a4) { B(self, "InitialiseFramesAsSurfaceSections"); I(a0); N(a1); I(*a2); N(a3); N(a4); E(); }
extern "C" bool __fastcall M13_IsEquivalent(void* self, int, const long* a0) { B(self, "IsEquivalent"); N(*a0); return E() != 0; }
extern "C" void* __fastcall M14_Lock(void** self, int, void** r, unsigned long flags) { B(self[1], "Lock"); N(flags); E(); memset(r, 0, 16); r[3] = g_rects[self[1] == g_level[1]]; return r; }
extern "C" void* __fastcall M15_PeekData(void* self, int) { B(self, "PeekData");  return (void*)E(); }
extern "C" void __fastcall M16_ReadCompressed(void* self, int, void* to, long size) { B("ReadCompressed"); if (*Id(to) == 63) { g_unpacked = to; P("buffer"); memset(to, 1, size); } else I(to); N(size); E(); }
extern "C" void __fastcall M17_ReadWithSrcChunkOverflow(void* self, int, void* a0, long a1) { B(self, "ReadWithSrcChunkOverflow"); I(a0); N(a1); E(); }
extern "C" void __fastcall M18_Uninitialise(void* self, int) { B(AT(void*, self, 4), "Uninitialise");  E(); }
extern "C" void __fastcall M19_Unlock(void* self, int) { B(AT(void*, self, 4), "Unlock");  E(); }

#pragma comment(linker, "/alternatename:??0CMemoryDataInputStream@@QAE@PBXK@Z=@M0_CMemoryDataInputStream@16")
#pragma comment(linker, "/alternatename:??1CDataStream@@UAE@XZ=@M1_CDataStream@4")
#pragma comment(linker, "/alternatename:?CopyFromMemory@CSurface@@QAEXPBVC2DBoxI@@PBX0ABVCPixelFormat@@JK@Z=@M3_CopyFromMemory@32")
#pragma comment(linker, "/alternatename:?CopyFromSurface@CSurface@@QAEXPBVC2DBoxI@@ABV1@0K@Z=@M4_CopyFromSurface@24")
#pragma comment(linker, "/alternatename:?GenerateMipmaps@CTexture@@QAEXKK@Z=@M5_GenerateMipmaps@16")
#pragma comment(linker, "/alternatename:?GetByteLength@CSurface@@QBEKXZ=@M6_GetByteLength@8")
#pragma comment(linker, "/alternatename:?GetColourDepth@CPixelFormat@@QBEKXZ=@M7_GetColourDepth@8")
#pragma comment(linker, "/alternatename:?GetNoLevels@CTexture@@QBEJXZ=@M8_GetNoLevels@8")
#pragma comment(linker, "/alternatename:?GetSurfaceLevel@CTexture@@QBE?AVCSurface@@J@Z=@M9_GetSurfaceLevel@16")
#pragma comment(linker, "/alternatename:?InitialiseAsImage@CSurface@@QAE_NABVC2DExtentsI@@ABVCPixelFormat@@_N@Z=@M10_InitialiseAsImage@20")
#pragma comment(linker, "/alternatename:?InitialiseAsSurface@CGraphicFrame@@QAE_NABV?$CCountedPointer@VCTexture@@@@JJ_N1@Z=@M11_InitialiseAsSurface@28")
#pragma comment(linker, "/alternatename:?InitialiseFramesAsSurfaceSections@CGraphicInfo@@AAEXAAVCManagedTexture@@CAAV?$CCountedPointer@VCTexture@@@@_N2@Z=@M12_InitialiseFramesAsSurfaceSections@28")
#pragma comment(linker, "/alternatename:?IsEquivalent@CPixelFormat@@QBE_NABV1@@Z=@M13_IsEquivalent@12")
#pragma comment(linker, "/alternatename:?Lock@CSurface@@QAE?AVCSurfaceLockedRect@@K@Z=@M14_Lock@16")
#pragma comment(linker, "/alternatename:?PeekData@CBankFileAsyncData@@QBEPBXXZ=@M15_PeekData@8")
#pragma comment(linker, "/alternatename:?ReadCompressed@CMemoryDataInputStream@@UAEXPAXJ@Z=@M16_ReadCompressed@16")
#pragma comment(linker, "/alternatename:?ReadWithSrcChunkOverflow@CDataInputStream@@AAEXPAEJ@Z=@M17_ReadWithSrcChunkOverflow@16")
#pragma comment(linker, "/alternatename:?Uninitialise@CSurface@@QAEXXZ=@M18_Uninitialise@8")
#pragma comment(linker, "/alternatename:?Unlock@CSurface@@QBEXXZ=@M19_Unlock@8")
#pragma comment(linker, "/alternatename:@LoadGraphicFrame@40=?LoadGraphicFrame@CGraphicDataBank@@AAE_NAAVCGraphicFrame@@AAVCManagedTexture@@AAVCBankFileAsyncData@@PAVCGraphicInfo@@_NKW4ETextureType@1@4@Z")
extern "C" bool __fastcall LoadGraphicFrame(void* self, int, void* frame, void* managed, void* data, void* info, bool, unsigned long mipmap, long type, bool);
static long Answer(const char* call)
{
    if (strstr(call, "GetColourDepth(")) return 16;
    if (strstr(call, "IsEquivalent(")) return g_same;
    if (strstr(call, "GetByteLength(")) return g_length;
    if (strstr(call, "GetNoLevels(")) return 2;
    if (strstr(call, "PeekData(")) return (long)g_source;
    return 1;
}
static const char g_expected[] =
    "-- fits, first level compressed\n"
    "?.GetColourDepth()\n"
    "?.IsEquivalent(44)\n"
    "texture.GetSurfaceLevel(0)\n"
    "level0.GetByteLength()\n"
    "level0.Uninitialise()\n"
    "data.PeekData()\n"
    "stream(bytes, 777)\n"
    "texture.GetNoLevels()\n"
    "texture.GetSurfaceLevel(0)\n"
    "level0.GetByteLength()\n"
    "level0.Lock(0)\n"
    "ReadCompressed(memory0, 4096)\n"
    "level0.Unlock()\n"
    "level0.Uninitialise()\n"
    "texture.GetSurfaceLevel(1)\n"
    "level1.GetByteLength()\n"
    "level1.Lock(0)\n"
    "?.ReadWithSrcChunkOverflow(memory1, 4096)\n"
    "level1.Unlock()\n"
    "level1.Uninitialise()\n"
    "~stream()\n"
    "frame.InitialiseAsSurface(texture, 16, 8, 1, 1)\n"
    "true\n"
    "-- animated, two mipmap levels down\n"
    "?.GetColourDepth()\n"
    "?.IsEquivalent(44)\n"
    "texture.GetSurfaceLevel(0)\n"
    "level0.GetByteLength()\n"
    "level0.Uninitialise()\n"
    "data.PeekData()\n"
    "stream(bytes, 777)\n"
    "texture.GetNoLevels()\n"
    "texture.GetSurfaceLevel(0)\n"
    "level0.GetByteLength()\n"
    "level0.Lock(0)\n"
    "?.ReadWithSrcChunkOverflow(memory0, 256)\n"
    "level0.Unlock()\n"
    "level0.Uninitialise()\n"
    "texture.GetSurfaceLevel(1)\n"
    "level1.GetByteLength()\n"
    "level1.Lock(0)\n"
    "?.ReadWithSrcChunkOverflow(memory1, 256)\n"
    "level1.Unlock()\n"
    "level1.Uninitialise()\n"
    "~stream()\n"
    "info.InitialiseFramesAsSurfaceSections(managed, 2, texture, 1, 0)\n"
    "true\n"
    "-- one level down\n"
    "?.GetColourDepth()\n"
    "?.IsEquivalent(44)\n"
    "texture.GetSurfaceLevel(0)\n"
    "level0.GetByteLength()\n"
    "level0.Uninitialise()\n"
    "data.PeekData()\n"
    "stream(bytes, 777)\n"
    "texture.GetNoLevels()\n"
    "texture.GetSurfaceLevel(0)\n"
    "level0.GetByteLength()\n"
    "level0.Lock(0)\n"
    "?.ReadWithSrcChunkOverflow(memory0, 1024)\n"
    "level0.Unlock()\n"
    "level0.Uninitialise()\n"
    "texture.GetSurfaceLevel(1)\n"
    "level1.GetByteLength()\n"
    "level1.Lock(0)\n"
    "?.ReadWithSrcChunkOverflow(memory1, 1024)\n"
    "level1.Unlock()\n"
    "level1.Uninitialise()\n"
    "~stream()\n"
    "frame.InitialiseAsSurface(texture, 8, 4, 0, 0)\n"
    "true\n"
    "-- another format, compressed\n"
    "?.GetColourDepth()\n"
    "?.IsEquivalent(44)\n"
    "texture.GetSurfaceLevel(0)\n"
    "level0.GetByteLength()\n"
    "level0.Uninitialise()\n"
    "data.PeekData()\n"
    "stream(bytes, 777)\n"
    "?.GetColourDepth()\n"
    "ReadCompressed(buffer, 4096)\n"
    "~stream()\n"
    "?.GetColourDepth()\n"
    "image.InitialiseAsImage(64, 32, 44, 0)\n"
    "image.CopyFromMemory(0, 0, 64, 32, unpacked, 0, 0, 64, 32, 44, 128, #ffffffff)\n"
    "texture.GetSurfaceLevel(0)\n"
    "level0.CopyFromSurface(0, 0, 64, 32, image, 0, 0, 64, 32, -1)\n"
    "level0.Uninitialise()\n"
    "texture.GenerateMipmaps(-1, 0)\n"
    "image.Uninitialise()\n"
    "frame.InitialiseAsSurface(texture, 16, 8, 1, 1)\n"
    "true\n"
    "-- another format, plain\n"
    "?.GetColourDepth()\n"
    "?.IsEquivalent(44)\n"
    "texture.GetSurfaceLevel(0)\n"
    "level0.GetByteLength()\n"
    "level0.Uninitialise()\n"
    "data.PeekData()\n"
    "?.GetColourDepth()\n"
    "image.InitialiseAsImage(64, 32, 44, 0)\n"
    "image.CopyFromMemory(0, 0, 64, 32, bytes, 0, 0, 64, 32, 44, 128, #ffffffff)\n"
    "texture.GetSurfaceLevel(0)\n"
    "level0.CopyFromSurface(0, 0, 64, 32, image, 0, 0, 64, 32, -1)\n"
    "level0.Uninitialise()\n"
    "texture.GenerateMipmaps(-1, 0)\n"
    "image.Uninitialise()\n"
    "frame.InitialiseAsSurface(texture, 16, 8, 0, 0)\n"
    "true\n"
    "-- another size, one level down\n"
    "?.GetColourDepth()\n"
    "?.IsEquivalent(44)\n"
    "texture.GetSurfaceLevel(0)\n"
    "level0.GetByteLength()\n"
    "level0.Uninitialise()\n"
    "data.PeekData()\n"
    "?.GetColourDepth()\n"
    "image.InitialiseAsImage(32, 16, 44, 0)\n"
    "image.CopyFromMemory(0, 0, 32, 16, bytes, 0, 0, 32, 16, 44, 64, #ffffffff)\n"
    "texture.GetSurfaceLevel(0)\n"
    "level0.CopyFromSurface(0, 0, 32, 16, image, 0, 0, 32, 16, -1)\n"
    "level0.Uninitialise()\n"
    "texture.GenerateMipmaps(-1, 0)\n"
    "image.Uninitialise()\n"
    "info.InitialiseFramesAsSurfaceSections(managed, 1, texture, 0, 0)\n"
    "true\n";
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
    Name(g_bank, "bank"); Name(g_frame, "frame"); Name(g_texture, "texture"); Name(g_managed, "managed"); Name(g_info, "info"); Name(g_data, "data"); static char bytes[4]; g_source = bytes; Name(bytes, "bytes"); Name(g_rects[0], "memory0"); Name(g_rects[1], "memory1");
    static const char* level[2] = { "level0", "level1" }; Name(level[0], "level0"); Name(level[1], "level1"); g_level[0] = (void*)level[0]; g_level[1] = (void*)level[1];
    for (int i = 0; i < 11; ++i) Put(g_bank, 0x288 + 4 * i, 100L + i); Put(g_managed, 4, (void*)g_managedData); Put(g_managedData, 0x20, (void*)g_texture); Put(g_managedData, 0x24, Count(g_texture)); Put(g_data, 0x10, 777L);
    Info(64, 32, 16, 8, 4096, 50, 2, false); g_length = 4096; g_same = true; Load("fits, first level compressed", 0, 3);
    Info(64, 32, 16, 8, 4096, 50, 1, true); g_length = 256; Load("animated, two mipmap levels down", 2, 5);
    Info(64, 32, 16, 8, 4096, 50, 0, false); g_length = 1024; Load("one level down", 1, 2);
    g_length = 4096; g_same = false; Info(64, 32, 16, 8, 4096, 50, 4, false); Load("another format, compressed", 0, 0); Info(64, 32, 16, 8, 4096, 0, 0, false); Load("another format, plain", 0, 1);
    g_same = true; g_length = 5; Info(64, 32, 16, 8, 4096, 50, 0, true); Load("another size, one level down", 1, 1);
    if (g_show) { printf("live %d\n", g_live); return 0; }                         // with an argument: only the list of the calls
    if (Compare()) return 1;
    if (g_live != 0) { printf("FAIL: %d strings are left\n", g_live); return 1; }
    puts("009fed30_TEST PASS");
    return 0;
}
