// Behaviour test for 0x009A4140: CFontBank::CFontBank() -- the compiler's constructor: an empty name; height and manager are left as they are
// It includes the row's source, because functions of its anonymous namespace are called. The functions that the row calls are stand-ins that note who was called and for which offset of the object;
// the expected values were read from the code of Fable.exe.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_STREAMING_FONT_CACHE_STORAGE_PASS31
#include "../src/compiled/00/9a/CFontBank_CFontBank_009a4140.cpp"

static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static unsigned char g_blob[0x400];
static char* g_obj; static char g_log[4096]; static const char* g_last; static bool g_quiet; static const void* g_whole;
static void Log(const char* what, const void* where)            // who ran, and for which offset of the object
{
    g_last = what; if (g_quiet) return;
    unsigned offset = (unsigned)((const char*)where - g_obj);
    if (offset < 0x400) sprintf(g_log + strlen(g_log), "%s%x ", what, offset); else sprintf(g_log + strlen(g_log), "%s- ", what);
}
// The stand-in of a constructor whose base classes noted themselves for the same place: their notes are taken out again.
static void Instead(const char* what, const void* where)
{
    static const char* const base[] = { "CBankFile::CBankFile", "CBaseClassNonCopyable::CBaseClassNonCopyable" }; char s[128];
    for (int i = 0; i < 2; ++i) { sprintf(s, "%s%x ", base[i], (unsigned)((const char*)where - g_obj)); size_t n = strlen(s), m = strlen(g_log); if (m >= n && strcmp(g_log + m - n, s) == 0) g_log[m - n] = 0; }
    Log(what, where);
}
static void Whole(const char* what, const void* where) { Log(what, where); if (!g_quiet) { g_quiet = true; g_whole = where; } }   // a destructor with base classes: they stay quiet up to the last one
template<class T> static T& At(void* p, int offset) { return *(T*)((char*)p + offset); }
void __cdecl operator delete(void* p) { if (!g_quiet) strcat(g_log, "delete "); if (p != g_obj) free(p); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static char* Memory(int fill) { static double block[0x400 / 8]; memset(block, fill, sizeof block); g_obj = (char*)block; g_log[0] = 0; g_quiet = false; return g_obj; }
class Any { };
static void __fastcall Release(void* data) { CHECK(data == g_blob); strcat(g_log, "Release "); }
static void* Info(long references) { void** p = (void**)malloc(12); p[0] = (void*)references; p[1] = (void*)Release; p[2] = g_blob; return p; }   // the count block of a counted pointer
// Calls one function of a class table with zeros for its arguments (the first one a place for a result).
static void CallSlot(void* object, int slot, int words)
{
    union { void* at; void (Any::*f0)(); void (Any::*f1)(void*); void (Any::*f2)(void*, int); void (Any::*f3)(void*, int, int); void (Any::*f4)(void*, int, int, int); void (Any::*f5)(void*, int, int, int, int); void (Any::*f6)(void*, int, int, int, int, int); void (Any::*f7)(void*, int, int, int, int, int, int); } u;
    u.at = (*(void***)object)[slot]; Any* any = (Any*)object; g_last = "";
    switch (words) {
    case 0: (any->*u.f0)(); break;
    case 1: (any->*u.f1)(g_blob); break;
    case 2: (any->*u.f2)(g_blob, 0); break;
    case 3: (any->*u.f3)(g_blob, 0, 0); break;
    case 4: (any->*u.f4)(g_blob, 0, 0, 0); break;
    case 5: (any->*u.f5)(g_blob, 0, 0, 0, 0); break;
    case 6: (any->*u.f6)(g_blob, 0, 0, 0, 0, 0); break;
    case 7: (any->*u.f7)(g_blob, 0, 0, 0, 0, 0, 0); break;
    }
}
extern "C" int __cdecl _purecall();
typedef void* (Any::*Deleting)(unsigned int);
static Deleting SlotOf(void** table, int slot) { union { void* at; Deleting call; } u; u.at = table[slot]; return u.call; }
// Notes the class table that the constructor of the row leaves: this second base class is built before the test class stores its own table.
struct Look { void** Table; Look(void* object) : Table(*(void***)object) { } };
// Stand-ins.
namespace {
StreamingFontCacheBufferData_static<32, 32> g_StreamingFontCacheBufferData(0, 0); StreamingFontCacheBufferData_static<64, 64> g_StreamingFontCacheBufferData2(0, 0);
CStreamingFontBank* streamingFontBankList[8];
void __fastcall InitializeStreamingFontTextureCache(CStreamingFontDataBank* bank) { CHECK((void*)bank == g_blob); strcat(g_log, "TextureCache "); }
void __fastcall InitializeStreamingFontCacheEntries(StreamingFontCacheBufferData& data) { strcat(g_log, &data == (void*)&g_StreamingFontCacheBufferData ? "Small " : &data == (void*)&g_StreamingFontCacheBufferData2 ? "Large " : "?? "); }
}
CBaseClass::CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { Log("CBaseClassNonCopyable::CBaseClassNonCopyable", this); }
CCharString::CCharString(const CCharString&) { *(void**)this = 0; }
CCharString::CCharString() { *(void**)this = 0; Log("CCharString::CCharString", this); }
CDataInputStream::CDataInputStream() { Log("CDataInputStream::CDataInputStream", this); }
CMemoryDataInputStream::CMemoryDataInputStream(void const *, unsigned long) { Log("CMemoryDataInputStream::CMemoryDataInputStream", this); }
CWideString::CWideString(const CWideString&) { *(void**)this = 0; }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { if (g_quiet) { if (this == g_whole) g_quiet = false; } else Log("CBaseClassNonCopyable::~CBaseClassNonCopyable", this); }
CCharString::~CCharString() { Log("CCharString::~CCharString", this); }
CDataStream::~CDataStream() { Log("CDataStream::~CDataStream", this); }
CStreamingFontBank::~CStreamingFontBank() { Log("CStreamingFontBank::~CStreamingFontBank", this); }
CCharString const & CCharString::operator=(CCharString const &) { Log("CCharString::operator=", this); return *(CCharString const*)g_blob; }
void* __cdecl operator new[](unsigned int bytes) { return malloc(bytes); }
void CDataInputStream::Close() { Log("CDataInputStream::Close", this); }
unsigned long CBankFile::GetEntryDataSize(unsigned long) const { Log("CBankFile::GetEntryDataSize", this); return 0; }
float CStreamingFontBank::GetFontMaxHeight() const { Log("CStreamingFontBank::GetFontMaxHeight", this); return 0.0f; }
C2DExtentsF CStreamingFontBank::GetStringExtents(unsigned short const *, bool) const { Log("CStreamingFontBank::GetStringExtents", this); return *(const C2DExtentsF*)g_blob; }
void CDataInputStream::InternalReadNextSourceChunk(unsigned char const *&, long &) { Log("CDataInputStream::InternalReadNextSourceChunk", this); }
void CDataInputStream::InternalReadUnbuffered(unsigned char *, long) { Log("CDataInputStream::InternalReadUnbuffered", this); }
bool CDataInputStream::NeedsBufferedRead(long) { Log("CDataInputStream::NeedsBufferedRead", this); return false; }
bool CFontBank::Preload(CWideString const &, bool) const { Log("CFontBank::Preload", this); return false; }
bool CStreamingFontBank::Preload(CWideString const &, bool) const { Log("CStreamingFontBank::Preload", this); return false; }
void CStreamingFontBank::PrepareToRender(bool) const { Log("CStreamingFontBank::PrepareToRender", this); }
void CDataInputStream::ReadCompressed(void *, long) { Log("CDataInputStream::ReadCompressed", this); }
void CMemoryDataInputStream::ReadCompressed(void *, long) { Log("CMemoryDataInputStream::ReadCompressed", this); }
void CBankFile::ReadEntryData(unsigned long, unsigned long, void *, unsigned long) { Log("CBankFile::ReadEntryData", this); }
CCharString CDataInputStream::ReadNullTerminatedString() { Log("CDataInputStream::ReadNullTerminatedString", this); return *(const CCharString*)g_blob; }
CCharString CMemoryDataInputStream::ReadNullTerminatedString() { Log("CMemoryDataInputStream::ReadNullTerminatedString", this); return *(const CCharString*)g_blob; }
CWideString CDataInputStream::ReadNullTerminatedWString() { Log("CDataInputStream::ReadNullTerminatedWString", this); return *(const CWideString*)g_blob; }
CWideString CMemoryDataInputStream::ReadNullTerminatedWString() { Log("CMemoryDataInputStream::ReadNullTerminatedWString", this); return *(const CWideString*)g_blob; }
void CDataInputStream::ReadWithSrcChunkOverflow(unsigned char *, long) { Log("CDataInputStream::ReadWithSrcChunkOverflow", this); }
void CDataInputStream::ReadZlibCompressed(void *, long) { Log("CDataInputStream::ReadZlibCompressed", this); }
void CStreamingFontBank::Render(CWideString const &, C3DVector const &, float, CRGBColour const &, unsigned long, CTexture const *) const { Log("CStreamingFontBank::Render", this); }
void CDataInputStream::SetPosition(unsigned long) { Log("CDataInputStream::SetPosition", this); }
extern "C" int __cdecl lzo1x_decompress_safe(const unsigned char*, unsigned int, unsigned char*, unsigned int*, void*) { return 0; }

struct Probe : CFontBank, Look {
    Probe() : Look((CFontBank*)this) { }
    virtual C2DExtentsF GetStringExtents(const FableFontWideChar*, bool) const { return *(C2DExtentsF*)g_blob; } virtual float GetFontMaxHeight() const { return 0; } virtual void PrepareToRender(bool) const { }
    virtual void Render(const CWideString&, const C3DVector&, float, const CRGBColour&, unsigned long, const CTexture*) const { }
};
static void Test()
{
    char* memory = Memory(0xAB); Probe* probe = new (memory) Probe; EXPECT("CBaseClassNonCopyable::CBaseClassNonCopyable0 CCharString::CCharString8 ");      // 0x009A4140
    CHECK(At<int>(memory, 4) == (int)0xABABABAB && At<int>(memory, 8) == 0 && At<int>(memory, 0xC) == (int)0xABABABAB);
    void** table = probe->Look::Table; for (int i = 1; i < 6; ++i) if (i != 4) CHECK(table[i] == (void*)_purecall);
    *(void***)memory = table; CallSlot(memory, 4, 2); CHECK(strcmp(g_last, "CFontBank::Preload") == 0); g_log[0] = 0;
    for (unsigned int flag = 0; flag < 2; ++flag) {                               // 0x009A0B30
        *(void***)memory = table; CHECK((((Any*)memory)->*SlotOf(table, 0))(flag) == memory);
        if (flag) EXPECT("CCharString::~CCharString8 CBaseClassNonCopyable::~CBaseClassNonCopyable0 delete "); else EXPECT("CCharString::~CCharString8 CBaseClassNonCopyable::~CBaseClassNonCopyable0 ");
    }
}

int main()
{
    Test();
    printf(g_fails ? "009a4140_TEST FAIL\n" : "009a4140_TEST PASS\n");
    return g_fails ? 1 : 0;
}
