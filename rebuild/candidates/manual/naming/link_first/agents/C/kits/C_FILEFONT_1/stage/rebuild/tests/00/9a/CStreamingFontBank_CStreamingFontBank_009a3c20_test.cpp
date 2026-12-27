// Behaviour test for 0x009A3C20: CStreamingFontBank::CStreamingFontBank(CStreamingFontDataBank*, unsigned long) -- load font metadata and glyph banks, initialize glyph presence and caches.
// It includes the row's source, because functions of its anonymous namespace are called. The functions that the row calls are stand-ins that note who was called and for which offset of the object;
// the expected values were read from the code of Fable.exe.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_STREAMING_FONT_CACHE_STORAGE_PASS31
#include "../src/compiled/00/9a/CStreamingFontBank_CStreamingFontBank_009a3c20.cpp"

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
static char g_big[0x3034]; static char* Big(int fill) { memset(g_big, fill, sizeof g_big); g_obj = g_big; g_log[0] = 0; g_quiet = false; return g_big; }
static char g_entry[0x3000]; static long g_size, g_left; static const char* g_name = "Courier";
static void Put(const void* data, long size) { memcpy(g_entry + g_size, data, size); g_size += size; }
static void PutLong(long value) { Put(&value, 4); }
// Stand-ins.
namespace {
StreamingFontCacheBufferData_static<32, 32> g_StreamingFontCacheBufferData(0, 0); StreamingFontCacheBufferData_static<64, 64> g_StreamingFontCacheBufferData2(0, 0);
CStreamingFontBank* streamingFontBankList[8];
void __fastcall InitializeStreamingFontTextureCache(CStreamingFontDataBank* bank) { CHECK((void*)bank == g_blob); strcat(g_log, "TextureCache "); }
void __fastcall InitializeStreamingFontCacheEntries(StreamingFontCacheBufferData& data) { strcat(g_log, &data == (void*)&g_StreamingFontCacheBufferData ? "Small " : &data == (void*)&g_StreamingFontCacheBufferData2 ? "Large " : "?? "); }
}
CBaseClass::CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { Log("CBaseClassNonCopyable::CBaseClassNonCopyable", this); }
CCharString::CCharString(const CCharString& other) { *(void**)this = *(void* const*)&other; }
CCharString::CCharString() { *(void**)this = 0; }
// A stream over one block: position, length, next byte, start of the block, bytes left, block.
CDataInputStream::CDataInputStream() { }
CMemoryDataInputStream::CMemoryDataInputStream(const void* data, unsigned long size) { long* raw = (long*)this; raw[1] = 0; raw[2] = size; raw[3] = (long)data; raw[4] = 0; raw[5] = size; raw[6] = (long)data; strcat(g_log, "Stream "); }
static const char* Take(void* stream, long bytes) { long* raw = (long*)stream; CHECK(bytes <= raw[5]); const char* at = (const char*)raw[3]; raw[1] += bytes; raw[3] += bytes; raw[5] -= bytes; g_left = raw[5]; return at; }
CWideString::CWideString(const CWideString&) { *(void**)this = 0; }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { if (g_quiet) { if (this == g_whole) g_quiet = false; } else Log("CBaseClassNonCopyable::~CBaseClassNonCopyable", this); }
CCharString::~CCharString() { }
CDataStream::~CDataStream() { strcat(g_log, "~Stream "); }
CStreamingFontBank::~CStreamingFontBank() { Log("CStreamingFontBank::~CStreamingFontBank", this); }
const CCharString& CCharString::operator=(const CCharString& other) { *(void**)this = *(void* const*)&other; Log("Name", this); return *this; }
void* __cdecl operator new[](unsigned int bytes) { return malloc(bytes); }
void CDataInputStream::Close() { Log("CDataInputStream::Close", this); }
unsigned long CBankFile::GetEntryDataSize(unsigned long index) const { CHECK((void*)this == g_blob && index == 5); strcat(g_log, "Size "); return g_size; }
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
void CBankFile::ReadEntryData(unsigned long index, unsigned long offset, void* buffer, unsigned long size) { CHECK((void*)this == g_blob && index == 5 && offset == 0 && size == (unsigned long)g_size); memcpy(buffer, g_entry, size); strcat(g_log, "Data "); }
CCharString CDataInputStream::ReadNullTerminatedString() { Log("CDataInputStream::ReadNullTerminatedString", this); return *(const CCharString*)g_blob; }
CCharString CMemoryDataInputStream::ReadNullTerminatedString() { const char* text = (const char*)((long*)this)[3]; Take(this, strlen(text) + 1); return *(const CCharString*)&g_name; }
CWideString CDataInputStream::ReadNullTerminatedWString() { Log("CDataInputStream::ReadNullTerminatedWString", this); return *(const CWideString*)g_blob; }
CWideString CMemoryDataInputStream::ReadNullTerminatedWString() { Log("CMemoryDataInputStream::ReadNullTerminatedWString", this); return *(const CWideString*)g_blob; }
void CDataInputStream::ReadWithSrcChunkOverflow(unsigned char*, long) { CHECK(!"the entry is read past its end"); }
void CDataInputStream::ReadZlibCompressed(void *, long) { Log("CDataInputStream::ReadZlibCompressed", this); }
void CStreamingFontBank::Render(CWideString const &, C3DVector const &, float, CRGBColour const &, unsigned long, CTexture const *) const { Log("CStreamingFontBank::Render", this); }
void CDataInputStream::SetPosition(unsigned long) { Log("CDataInputStream::SetPosition", this); }
extern "C" int __cdecl lzo1x_decompress_safe(const unsigned char* from, unsigned int size, unsigned char* to, unsigned int* length, void* work)   // the packed bank holds its text as it is here
{ CHECK(size == 260 && *length == 260 && work == 0); memcpy(to, from, size); strcat(g_log, "Unpack "); return 0; }

static void Test()
{
    unsigned long bank[65]; long offsets[0x401];                                  // two banks of glyphs: number 0 as it is, number 7 packed
    static char glyphs[2 * 262]; memset(bank, 0, sizeof bank); bank[0] = 3 << 16; bank[1] = 1; bank[3] = 0xFFFFFF; memcpy(glyphs + 2, bank, 260);
    memset(bank, 0, sizeof bank); bank[0] = 10 | 2 << 16; bank[1] = 5; bank[2] = 6; *(unsigned short*)(glyphs + 262) = 0x8000; memcpy(glyphs + 264, bank, 260);
    for (int i = 0; i <= 0x400; ++i) offsets[i] = i == 0 ? 0 : i <= 7 ? 262 : 524;
    g_size = 0; Put(g_name, 8); PutLong(21); PutLong(-400); Put("\1", 1); PutLong(33); Put(offsets, sizeof offsets); Put(glyphs, sizeof glyphs);
    for (int run = 0; run < 3; ++run) {                                           // the list of fonts: empty; one place free; this font is in the list already
        char* memory = Big(0xAB); for (int i = 0; i < 8; ++i) streamingFontBankList[i] = run ? (CStreamingFontBank*)(0x1000 + i) : 0; if (run) streamingFontBankList[3] = 0; if (run == 2) streamingFontBankList[6] = (CStreamingFontBank*)memory;
        g_left = -1; new (memory) CStreamingFontBank((CStreamingFontDataBank*)g_blob, 5); unsigned long place = run == 0 ? 0 : run == 1 ? 3 : 6;
        EXPECT("CBaseClassNonCopyable::CBaseClassNonCopyable0 TextureCache Small Large Size Data CBaseClassNonCopyable::CBaseClassNonCopyable- Stream Name8 Unpack ~Stream CBaseClassNonCopyable::~CBaseClassNonCopyable- ");
        for (int i = 0; i < 8; ++i) CHECK(streamingFontBankList[i] == (i == (int)place ? (CStreamingFontBank*)memory : run == 0 || i == 3 ? 0 : (CStreamingFontBank*)(0x1000 + i)));
        CHECK(At<int>(memory, 4) == 21 && At<const char*>(memory, 8) == g_name && At<int>(memory, 0xC) == (int)0xABABABAB && At<void*>(memory, 0x10) == g_blob && At<int>(memory, 0x18) == 7 && At<int>(memory, 0x1C) == 33 && At<int>(memory, 0x20) == -400 && At<unsigned char>(memory, 0x24) == 1);
        char* own = At<char*>(memory, 0x28); CHECK(memcmp(own, glyphs, sizeof glyphs) == 0 && memcmp(At<void*>(memory, 0x14), glyphs + 264, 260) == 0 && At<unsigned long>(memory, 0x302C) == place);
        for (int i = 0; i < 0x400; ++i) CHECK(At<char*>(memory, 0x2C + 4 * i) == (i == 0 ? own : i == 7 ? own + 262 : 0));
        for (int i = 0; i < 0x800; ++i) CHECK(At<unsigned long>(memory, 0x102C + 4 * i) == (i == 0 ? 5 : i == 14 ? 0xC00 : 0));      // characters 0 and 2; 458 and 459
        int* texture = At<int*>(memory, 0x3030); CHECK(texture && texture[0] == 0 && texture[1] == 0 && texture[2] == 0);
    }
}

int main()
{
    Test();
    printf(g_fails ? "009a3c20_TEST FAIL\n" : "009a3c20_TEST PASS\n");
    return g_fails ? 1 : 0;
}
