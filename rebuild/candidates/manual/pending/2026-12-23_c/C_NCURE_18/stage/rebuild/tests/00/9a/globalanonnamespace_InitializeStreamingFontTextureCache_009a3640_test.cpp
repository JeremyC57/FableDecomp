// Behaviour test for 0x009A3640 InitializeStreamingFontTextureCache(CStreamingFontDataBank*), one file with the row's own text (it names a variable of the unnamed namespace of its file): the texture in the first format, in the second and in the best the display has; the table of 256 pixel values, the
// numbers read from the bank, the four blocks with their sizes and places in the file; a second call does nothing.
// The row's own code, optimised as in the row (optimize("gty"), then the row's own pragmas) while the test is not. Its headers are read first: some end with optimize("", on).
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_CSTREAMINGFONTDATABANK
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_TRIVIAL_BACKWARD_PASS22
#include "stlport/fable_containers.h"
#include "engine/CDisplayManager.h"
#include "engine/CMemoryAllocator.h"
#include "engine/CSystemManager.h"
#include "engine/CStreamingFontDataBank.h"
#include "engine/CStreamingGlyphData.h"
#include "engine/CStreamingGlyphAdjustment.h"
#include "stlport/fable_vector_byte_size.h"
#pragma optimize("gty", on)
#include "../src/compiled/00/9a/globalanonnamespace_InitializeStreamingFontTextureCache_009a3640.cpp"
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

namespace {                                                                                                 // the variables of the row's file
unsigned char* textureCacheMem = 0; unsigned long textureCacheSize, glyphTextureCacheGlyphDataSize, glyphTextureCacheGlyphDataNumIndices, numTextureCacheGlyphDatasPerChunk, glyphTextureCacheGlyphDataCacheChunk, textureCacheNumGlyphs, textureCacheNumGlyphAdjustments, textureCacheMemOffset;
long GFontTextureBytesPerPixel; unsigned long* glyphTextureCacheGlyphDataIndices; void* glyphTextureCacheGlyphData; CStreamingGlyphData* glyphTextureCacheGlyphDataCache; CStreamingGlyphAdjustment* glyphTextureCacheGlyphAdjustment; CTexture GFontTextureCache; CArray<unsigned char> GFontPixelLookupTable;
}
extern "C" { long g_formats[9 * 30]; const char* g_allocator = "allocator"; }
static char g_system[0x180]; static int g_works, g_tries;
static void Run()
{
    char b[300]; sprintf(b, "-- format %d of 3 works", g_works); Say(b); InitializeStreamingFontTextureCache((CStreamingFontDataBank*)"bank"); long n = ((unsigned char**)&GFontPixelLookupTable)[1] - ((unsigned char**)&GFontPixelLookupTable)[0]; unsigned char* t = ((unsigned char**)&GFontPixelLookupTable)[0];
    sprintf(b, "   memory %s %ld, bytes %ld, table %ld:", textureCacheMem, textureCacheSize, GFontTextureBytesPerPixel, n); Say(b); for (int i = 0; i < 256; i += 15) { if (n == 256) sprintf(b, "   %3d %02x", i, t[i]); else if (n == 512) sprintf(b, "   %3d %04x", i, ((unsigned short*)t)[i]); else sprintf(b, "   %3d %08lx", i, ((unsigned long*)t)[i]); Say(b); }
    sprintf(b, "   glyphs %ld, adjustments %ld, offset %ld, data size %ld, per chunk %ld, indices %ld, chunk %ld", textureCacheNumGlyphs, textureCacheNumGlyphAdjustments, textureCacheMemOffset, glyphTextureCacheGlyphDataSize, numTextureCacheGlyphDatasPerChunk, glyphTextureCacheGlyphDataNumIndices, glyphTextureCacheGlyphDataCacheChunk); Say(b);
}
// stand-ins: outside functions first, then the class-table slots
extern "C" void* __cdecl M1_operatornew(size_t size) { B("new[]"); N((long)size); E(); return calloc(1, size); }
extern "C" void __fastcall M2_Create(void) { B("CMemoryAllocator::Create");  E(); }
extern "C" void __fastcall M3_EnterSynchronisation(void) { B("CMemoryAllocator::EnterSynchronisation");  E(); }
extern "C" void* __fastcall M5_GFGetSystemManager(void) { B("GFGetSystemManager");  return (void*)E(); }
extern "C" bool __fastcall M9_GetBestAlphaTextureFormat(void* self, int, unsigned long bits, long* format) { B(self, "GetBestAlphaTextureFormat"); N(bits); E(); *format = 21; return true; }
extern "C" void __fastcall M10_Initialise(long* self, int, long format) { B("CPixelFormat::Initialise"); N(format); E(); *self = format; }
extern "C" bool __fastcall M11_Initialise(void* self, int, const long* extents, long levels, const long* format, unsigned long usage, long pool, bool a, bool b) { B(self, "Initialise"); N(extents[0]); N(extents[1]); N(levels); N(*format); N(usage); N(pool); N(a); N(b); return E() != 0; }
extern "C" void* __fastcall M12_InternalAllocate(void* self, int, long a0, long a1, bool a2) { B(self, "InternalAllocate"); N(a0); N(a1); N(a2); return (void*)E(); }
extern "C" void __fastcall M13_LeaveSynchronisation(void) { B("CMemoryAllocator::LeaveSynchronisation");  E(); }
extern "C" void __fastcall M15_ReadData(const void* self, int, void* to, unsigned long at, unsigned long size) { B(self, "ReadData"); P(to == glyphTextureCacheGlyphData ? "data" : to == glyphTextureCacheGlyphDataIndices ? "indices" : to == glyphTextureCacheGlyphAdjustment ? "adjustments" : "?"); N(at); N(size); E(); memset(to, 1, size); }
extern "C" void* __fastcall M16_StreamGlyph(const void* self, int, Counted* r, long* to, unsigned long at, unsigned long size, bool wait) { B(self, "StreamGlyph"); P((void*)to == &textureCacheNumGlyphs ? "glyphs" : (void*)to == &textureCacheNumGlyphAdjustments ? "adjustments" : (void*)to == &textureCacheMemOffset ? "offset" : (void*)to == &glyphTextureCacheGlyphDataSize ? "data size" : (void*)to == &numTextureCacheGlyphDatasPerChunk ? "per chunk" : "?"); N(at); N(size); N(wait); E(); static const long v[5] = { 100, 20, 5000, 640, 32 }; *to = v[at / 4]; r->Data = 0; r->Info = 0; return r; }

extern "C" void __fastcall M0_Uninitialise(void*) { }                                                       // CTexture::Uninitialise 0x009F9F70, at the end of the program
#pragma comment(linker, "/alternatename:?Uninitialise@CTexture@@QAEXXZ=@M0_Uninitialise@4")
#pragma comment(linker, "/alternatename:??_U@YAPAXI@Z=_M1_operatornew")
#pragma comment(linker, "/alternatename:?Create@CMemoryAllocator@@KIXXZ=@M2_Create@0")
#pragma comment(linker, "/alternatename:?EnterSynchronisation@CMemoryAllocator@@KIXXZ=@M3_EnterSynchronisation@0")
#pragma comment(linker, "/alternatename:?GD3DFormats@@3QBVCD3DFormatInfo@@B=_g_formats")
#pragma comment(linker, "/alternatename:?GFGetSystemManager@@YIPAVCSystemManager@@XZ=@M5_GFGetSystemManager@0")
#pragma comment(linker, "/alternatename:?GetBestAlphaTextureFormat@CDisplayManager@@QAE_NKAAVCPixelFormat@@@Z=@M9_GetBestAlphaTextureFormat@16")
#pragma comment(linker, "/alternatename:?Initialise@CPixelFormat@@QAEXW4_D3DFORMAT@@@Z=@M10_Initialise@12")
#pragma comment(linker, "/alternatename:?Initialise@CTexture@@QAE_NABVC2DExtentsI@@JABVCPixelFormat@@KW4ESurfacePool@@_N3@Z=@M11_Initialise@36")
#pragma comment(linker, "/alternatename:?InternalAllocate@CMemoryAllocator@@IAEPAXJK_N@Z=@M12_InternalAllocate@20")
#pragma comment(linker, "/alternatename:?LeaveSynchronisation@CMemoryAllocator@@KIXXZ=@M13_LeaveSynchronisation@0")
#pragma comment(linker, "/alternatename:?PMemoryAllocator@CMemoryAllocator@@1PAV1@A=_g_allocator")
#pragma comment(linker, "/alternatename:?ReadData@CStreamingFontDataBank@@QAEXPAXKK@Z=@M15_ReadData@20")
#pragma comment(linker, "/alternatename:?StreamGlyph@CStreamingFontDataBank@@QAE?AV?$CCountedPointer@VCBankFileAsyncData@@@@PAXKK_N@Z=@M16_StreamGlyph@28")
#pragma comment(linker, "/alternatename:@Initialize@4=?InitializeStreamingFontTextureCache@?A0xdc00e18c@@YIXPAVCStreamingFontDataBank@@@Z")
static long Answer(const char* call)
{
    if (strstr(call, "InternalAllocate(")) return (long)"memory";
    if (strstr(call, "GFGetSystemManager(")) return (long)g_system;
    if (strstr(call, "texture.Initialise(")) return ++g_tries >= g_works;
    return 0;
}
static const char g_expected[] =
    "-- format 1 of 3 works\n"
    "CMemoryAllocator::EnterSynchronisation()\n"
    "?.InternalAllocate(524288, 0, 0)\n"
    "CMemoryAllocator::LeaveSynchronisation()\n"
    "CPixelFormat::Initialise(28)\n"
    "texture.Initialise(1024, 512, 1, 28, 0, 1, 0, 1)\n"
    "?.StreamGlyph(glyphs, 0, 4, 1)\n"
    "?.StreamGlyph(adjustments, 4, 4, 1)\n"
    "?.StreamGlyph(offset, 8, 4, 1)\n"
    "?.StreamGlyph(data size, 12, 4, 1)\n"
    "?.StreamGlyph(per chunk, 16, 4, 1)\n"
    "new(256)\n"
    "new(640)\n"
    "new(20)\n"
    "new(40)\n"
    "?.ReadData(data, 20, 640)\n"
    "?.ReadData(indices, 660, 20)\n"
    "?.ReadData(adjustments, 680, 40)\n"
    "   memory memory 524288, bytes 1, table 256:\n"
    "     0 00\n"
    "    15 0f\n"
    "    30 1e\n"
    "    45 2d\n"
    "    60 3c\n"
    "    75 4b\n"
    "    90 5a\n"
    "   105 69\n"
    "   120 78\n"
    "   135 87\n"
    "   150 96\n"
    "   165 a5\n"
    "   180 b4\n"
    "   195 c3\n"
    "   210 d2\n"
    "   225 e1\n"
    "   240 f0\n"
    "   255 ff\n"
    "   glyphs 100, adjustments 20, offset 5000, data size 640, per chunk 32, indices 4, chunk -1\n"
    "-- format 2 of 3 works\n"
    "CMemoryAllocator::EnterSynchronisation()\n"
    "?.InternalAllocate(524288, 0, 0)\n"
    "CMemoryAllocator::LeaveSynchronisation()\n"
    "CPixelFormat::Initialise(28)\n"
    "texture.Initialise(1024, 512, 1, 28, 0, 1, 0, 1)\n"
    "CPixelFormat::Initialise(26)\n"
    "texture.Initialise(1024, 512, 1, 26, 0, 1, 0, 0)\n"
    "?.StreamGlyph(glyphs, 0, 4, 1)\n"
    "?.StreamGlyph(adjustments, 4, 4, 1)\n"
    "?.StreamGlyph(offset, 8, 4, 1)\n"
    "?.StreamGlyph(data size, 12, 4, 1)\n"
    "?.StreamGlyph(per chunk, 16, 4, 1)\n"
    "new(256)\n"
    "new(640)\n"
    "new(20)\n"
    "new(40)\n"
    "?.ReadData(data, 20, 640)\n"
    "?.ReadData(indices, 660, 20)\n"
    "?.ReadData(adjustments, 680, 40)\n"
    "   memory memory 524288, bytes 2, table 512:\n"
    "     0 0fff\n"
    "    15 0fff\n"
    "    30 1fff\n"
    "    45 2fff\n"
    "    60 3fff\n"
    "    75 4fff\n"
    "    90 5fff\n"
    "   105 6fff\n"
    "   120 7fff\n"
    "   135 8fff\n"
    "   150 9fff\n"
    "   165 afff\n"
    "   180 bfff\n"
    "   195 cfff\n"
    "   210 dfff\n"
    "   225 efff\n"
    "   240 ffff\n"
    "   255 ffff\n"
    "   glyphs 100, adjustments 20, offset 5000, data size 640, per chunk 32, indices 4, chunk -1\n"
    "-- format 3 of 3 works\n"
    "CMemoryAllocator::EnterSynchronisation()\n"
    "?.InternalAllocate(524288, 0, 0)\n"
    "CMemoryAllocator::LeaveSynchronisation()\n"
    "CPixelFormat::Initialise(28)\n"
    "texture.Initialise(1024, 512, 1, 28, 0, 1, 0, 1)\n"
    "CPixelFormat::Initialise(26)\n"
    "texture.Initialise(1024, 512, 1, 26, 0, 1, 0, 0)\n"
    "GFGetSystemManager()\n"
    "display.GetBestAlphaTextureFormat(32)\n"
    "texture.Initialise(1024, 512, 1, 21, 0, 1, 0, 0)\n"
    "?.StreamGlyph(glyphs, 0, 4, 1)\n"
    "?.StreamGlyph(adjustments, 4, 4, 1)\n"
    "?.StreamGlyph(offset, 8, 4, 1)\n"
    "?.StreamGlyph(data size, 12, 4, 1)\n"
    "?.StreamGlyph(per chunk, 16, 4, 1)\n"
    "new(256)\n"
    "new(640)\n"
    "new(20)\n"
    "new(40)\n"
    "?.ReadData(data, 20, 640)\n"
    "?.ReadData(indices, 660, 20)\n"
    "?.ReadData(adjustments, 680, 40)\n"
    "   memory memory 524288, bytes 4, table 1024:\n"
    "     0 fffff83f\n"
    "    15 fffffbff\n"
    "    30 ffffffbf\n"
    "    45 fffffb7f\n"
    "    60 ffffff3f\n"
    "    75 fffffaff\n"
    "    90 fffffebf\n"
    "   105 fffffa7f\n"
    "   120 fffffe3f\n"
    "   135 fffff9ff\n"
    "   150 fffffdbf\n"
    "   165 fffff97f\n"
    "   180 fffffd3f\n"
    "   195 fffff8ff\n"
    "   210 fffffcbf\n"
    "   225 fffff87f\n"
    "   240 fffffc3f\n"
    "   255 ffffffff\n"
    "   glyphs 100, adjustments 20, offset 5000, data size 640, per chunk 32, indices 4, chunk -1\n"
    "-- again\n";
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
    Name("bank", "bank"); Name(&GFontTextureCache, "texture"); Name(g_system, "system"); Put(g_system, 0x60, (void*)"display"); Name(AT(void*, g_system, 0x60), "display");
    for (int i = 0; i < 30; ++i) { static const long f[9] = { 0, 0, 32, 8, 8, 8, 8, 0, 0 }; memcpy(g_formats + 9 * i, f, 36); } g_formats[9 * 21 + 3] = 5; g_formats[9 * 21 + 4] = 1; g_formats[9 * 21 + 5] = 2; g_formats[9 * 21 + 6] = 3; void* again = 0;
    for (g_works = 1; g_works <= 3; ++g_works) { textureCacheMem = 0; g_tries = 0; Run(); } Say("-- again"); InitializeStreamingFontTextureCache((CStreamingFontDataBank*)"bank");
    if (g_show) { printf("live %d\n", g_live); return 0; }                         // with an argument: only the list of the calls
    if (Compare()) return 1;
    if (g_live != 0) { printf("FAIL: %d strings are left\n", g_live); return 1; }
    puts("009a3640_TEST PASS");
    return 0;
}
