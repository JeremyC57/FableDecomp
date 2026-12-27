// Behaviour test for 0x00AB8E10: CStaticFontBank::CStaticFontBank(CFontDataBank* bank, unsigned long index) -- read a static font from its bank entry: name, height, weight, italics, max height, texture size, character range, the glyph banks (each glyph read by CGlyph::Read), then the Targa glyph image, copied into a new compressed-alpha texture
// It links the row's own object. The functions that the row calls are stand-ins that note who was called and for which offset of the object;
// the expected values were read from the code of Fable.exe.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CSYSTEMMANAGER
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_CDISPLAYMANAGER_TEXTUREFORMATS
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CTEXTURE_SIZED
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_CSURFACE_COPYFROMMEMORY
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DBOXI_CTORS
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CDATASTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CFONTBANK
#define FABLE_RETAIL_CFONTBANK_BASE
#define FABLE_RETAIL_CFONTBANK_DTOR_INLINE
#define FABLE_RETAIL_CSTATICFONTBANK
#define FABLE_RETAIL_CSTATICFONTBANK_CTOR
#define FABLE_RETAIL_CBANKFILE_READENTRYDATA
#define FABLE_RETAIL_CBANKFILE_ENTRYDATASIZE
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILE_CTOR_DECL
#define FABLE_RETAIL_CFONTBANKSTATEBLOCK
#define FABLE_RETAIL_VT_CFONTDATABANK
#include "engine/CSystemManager.h"
#include "engine/CDisplayManager.h"
#include "engine/CPixelFormat.h"
#include "engine/CTexture.h"
#include "engine/CSurface.h"
#include "engine/C2DBoxI.h"
#include "engine/CArray.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CStaticFontBank.h"
#include "engine/CFontDataBank.h"
#include "engine/CDateAndTime.h"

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
static char g_big[0x2034]; static char* Big(int fill) { memset(g_big, fill, sizeof g_big); g_obj = g_big; g_log[0] = 0; g_quiet = false; return g_big; }
static char g_entry[0x3000]; static long g_size, g_left; static const char* g_name = "Courier";
static void Put(const void* data, long size) { memcpy(g_entry + g_size, data, size); g_size += size; }
static void PutLong(long value) { Put(&value, 4); }
static CSystemManager* g_system; static const void* g_texture;
// Stand-ins.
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
CStaticFontBank::~CStaticFontBank() { Log("CStaticFontBank::~CStaticFontBank", this); }
const CCharString& CCharString::operator=(const CCharString& other) { *(void**)this = *(void* const*)&other; Log("Name", this); return *this; }
void* __cdecl operator new[](unsigned int bytes) { return malloc(bytes); }
void CDataInputStream::Close() { Log("CDataInputStream::Close", this); }
void CSurface::CopyFromMemory(const C2DBoxI* to, const void* source, const C2DBoxI* from, const CPixelFormat& format, long pitch, unsigned long key)
{
    static const long box[4] = { 0, 0, 256, 128 }; CHECK(memcmp(to, box, 16) == 0 && memcmp(from, box, 16) == 0 && to != from && memcmp(source, "Image", 5) == 0 && *(const long*)&format == 9 && pitch == 1024 && key == 0xFFFFFFFF); strcat(g_log, "Image ");
}
CSystemManager* __fastcall GFGetSystemManager() { return g_system; }
bool CDisplayManager::GetBestCompressedAlphaTextureFormat(unsigned long bits, CPixelFormat& format) { CHECK((void*)this == g_blob + 0x40 && bits == 16 && *(long*)&format == -1); *(long*)&format = 4; strcat(g_log, "Best16 "); return true; }
unsigned long CBankFile::GetEntryDataSize(unsigned long index) const { CHECK((void*)this == g_blob && index == 5); strcat(g_log, "Size "); return g_size; }
float CStaticFontBank::GetFontMaxHeight() const { Log("CStaticFontBank::GetFontMaxHeight", this); return 0.0f; }
C2DExtentsF CStaticFontBank::GetStringExtents(unsigned short const *, bool) const { Log("CStaticFontBank::GetStringExtents", this); return *(const C2DExtentsF*)g_blob; }
CSurface CTexture::GetSurfaceLevel(long level) const { CHECK(this == g_texture && level == 0); strcat(g_log, "Level "); return CSurface(); }
void CPixelFormat::Initialise(long r, long g, long b, long a, bool last) { CHECK(r == 8 && g == 8 && b == 8 && a == 8 && !last); FormatIndex = 9; strcat(g_log, "Format8 "); }
bool CTexture::Initialise(const C2DExtentsI& size, long levels, const CPixelFormat& format, unsigned long usage, ESurfacePool pool, bool a, bool b) { CHECK(size.X == 256 && size.Y == 128 && levels == 1 && *(const long*)&format == 4 && usage == 0 && pool == SURFACE_POOL_MANAGED && !a && !b); g_texture = this; strcat(g_log, "Texture "); return true; }
void CDataInputStream::InternalReadNextSourceChunk(unsigned char const *&, long &) { Log("CDataInputStream::InternalReadNextSourceChunk", this); }
void CDataInputStream::InternalReadUnbuffered(unsigned char *, long) { Log("CDataInputStream::InternalReadUnbuffered", this); }
bool CDataInputStream::NeedsBufferedRead(long) { Log("CDataInputStream::NeedsBufferedRead", this); return false; }
bool CFontBank::Preload(CWideString const &, bool) const { Log("CFontBank::Preload", this); return false; }
void CStaticFontBank::PrepareToRender(bool) const { Log("CStaticFontBank::PrepareToRender", this); }
void CGlyph::Read(CDataInputStream& stream) { memcpy(this, Take(&stream, 22), 22); strcat(g_log, "Glyph "); }
void CDataInputStream::ReadCompressed(void *, long) { Log("CDataInputStream::ReadCompressed", this); }
void CMemoryDataInputStream::ReadCompressed(void *, long) { Log("CMemoryDataInputStream::ReadCompressed", this); }
void CBankFile::ReadEntryData(unsigned long index, unsigned long offset, void* buffer, unsigned long size) { CHECK((void*)this == g_blob && index == 5 && offset == 0 && size == (unsigned long)g_size); memcpy(buffer, g_entry, size); strcat(g_log, "Data "); }
CCharString CDataInputStream::ReadNullTerminatedString() { Log("CDataInputStream::ReadNullTerminatedString", this); return *(const CCharString*)g_blob; }
CCharString CMemoryDataInputStream::ReadNullTerminatedString() { const char* text = (const char*)((long*)this)[3]; Take(this, strlen(text) + 1); return *(const CCharString*)&g_name; }
CWideString CDataInputStream::ReadNullTerminatedWString() { Log("CDataInputStream::ReadNullTerminatedWString", this); return *(const CWideString*)g_blob; }
CWideString CMemoryDataInputStream::ReadNullTerminatedWString() { Log("CMemoryDataInputStream::ReadNullTerminatedWString", this); return *(const CWideString*)g_blob; }
void CDataInputStream::ReadWithSrcChunkOverflow(unsigned char*, long) { CHECK(!"the entry is read past its end"); }
void CDataInputStream::ReadZlibCompressed(void *, long) { Log("CDataInputStream::ReadZlibCompressed", this); }
void CStaticFontBank::Render(CWideString const &, C3DVector const &, float, CRGBColour const &, unsigned long, CTexture const *) const { Log("CStaticFontBank::Render", this); }
void CDataInputStream::SetPosition(unsigned long) { Log("CDataInputStream::SetPosition", this); }
void CSurface::Uninitialise() { }

static void Test()
{
    static void* manager[0x180 / 4]; manager[0x60 / 4] = g_blob + 0x40; g_system = (CSystemManager*)manager; char glyph[22], header[18]; memset(header, 0x77, sizeof header);
    g_size = 0; Put(g_name, 8); PutLong(21); PutLong(-400); Put("\1", 1); PutLong(33); PutLong(256); PutLong(128); PutLong(32); PutLong(255); PutLong(2);
    for (int bank = 3; bank <= 1023; bank += 1020) { PutLong(bank); PutLong(bank * 64); PutLong(2); for (int i = 0; i < 2; ++i) { memset(glyph, bank + i, 22); Put(glyph, 22); } }
    PutLong(18 + 5); Put(header, 18); Put("Image", 5);
    char* memory = Big(0xAB); new (memory) CStaticFontBank((CFontDataBank*)g_blob, 5);
    EXPECT("CBaseClassNonCopyable::CBaseClassNonCopyable0 Size Data CBaseClassNonCopyable::CBaseClassNonCopyable- Stream Name8 Glyph Glyph Glyph Glyph Format8 Best16 Texture Level Image ~Stream CBaseClassNonCopyable::~CBaseClassNonCopyable- "); CHECK(g_left == 27);   // after the last glyph only the image is left
    CHECK(At<int>(memory, 4) == 21 && At<const char*>(memory, 8) == g_name && At<int>(memory, 0xC) == (int)0xABABABAB && At<int>(memory, 0x10) == 33 && At<int>(memory, 0x14) == -400 && At<unsigned char>(memory, 0x18) == 1);
    CHECK(At<int>(memory, 0x1C) == 256 && At<int>(memory, 0x20) == 128 && At<int>(memory, 0x24) == 32 && At<int>(memory, 0x28) == 255 && At<int>(memory, 0x2C) == (int)0xABABABAB && At<void*>(memory, 0x2030) == g_texture);
    for (int i = 0; i < 1024; ++i) {
        unsigned short* own = (unsigned short*)(memory + 0x30 + 8 * i); char* glyphs = *(char**)(own + 2);
        if (i != 3 && i != 1023) { CHECK(own[0] == 0 && own[1] == 0 && glyphs == 0); continue; }
        CHECK(own[0] == (unsigned short)(i * 64) && own[1] == 2); for (int k = 0; k < 2; ++k) { memset(glyph, i + k, 22); CHECK(memcmp(glyphs + 24 * k, glyph, 22) == 0); }
    }
}

int main()
{
    Test();
    printf(g_fails ? "00ab8e10_TEST FAIL\n" : "00ab8e10_TEST PASS\n");
    return g_fails ? 1 : 0;
}
