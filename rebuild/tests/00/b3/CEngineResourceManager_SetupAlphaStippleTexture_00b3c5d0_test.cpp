// Behaviour test for 0x00B3C5D0, CEngineResourceManager::SetupAlphaStippleTexture(rebuild). It links the row's object.
// The 32 x 32 texture and four 2 x 2 dither textures are made and the dither patterns written, row by row of the locked pitch. A cache file of version 8
// fills texture and masks. Without one, or with another version: rebuild false calls the error callback and builds nothing; rebuild true writes version,
// the 0x1000 bytes of the texture (each value four times) and the 0x8000 bytes of the masks to the file, and the same bytes go to the texture.
// The file is closed and both paths are given back on every way.
// The heap of this test: every block is filled with 0xCD, has eight guard bytes in front and behind, and is counted. A block may be given back once and unspoiled.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Run@12=?SetupAlphaStippleTexture@CEngineResourceManager@@AAEX_N@Z")
#pragma comment(linker, "/alternatename:@Build@16=?BuildAlphaStippleTexture@CEngineResourceManager@@AAEXJAAV?$CArray@E@@@Z")
#pragma comment(linker, "/alternatename:?m_errorCallback@CAFile@@0P6IXXZA=_g_callback")
#pragma comment(linker, "/alternatename:??0CBaseClassNonCopyable@@IAE@XZ=@BaseMade@4")
#pragma comment(linker, "/alternatename:??1CBaseClassNonCopyable@@MAE@XZ=@BaseGone@4")
#pragma comment(linker, "/alternatename:?ReadWithSrcChunkOverflow@CDataInputStream@@AAEXPAEJ@Z=@ReadMore@16")
#pragma comment(linker, "/alternatename:?Initialise@CPixelFormat@@QAEXJJJJ_N@Z=@Pixel@28")
#pragma comment(linker, "/alternatename:?Uninitialise@CSurface@@QAEXXZ=@SurfaceGone@4")
#pragma comment(linker, "/alternatename:?GFROR13@@YIJK@Z=@Rotate@4")
#pragma comment(linker, "/alternatename:?Close@CDiskFileWin32@@UAEXXZ=@Close@4")
#pragma comment(linker, "/alternatename:?Open@CDiskFileWin32@@UAEXABVCWideString@@W4FileAccessType@@K@Z=@Open@20")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@XZ=@StringMade@4")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=@StringGone@4")
#pragma comment(linker, "/alternatename:?resize@?$vector@KV?$allocator@K@std@@@std@@QAEXIABK@Z=@Masks@16")
#pragma comment(linker, "/alternatename:??1CFileDataOutputStream@@UAE@XZ=@OutGone@4")
#pragma comment(linker, "/alternatename:?Write@CFileDataOutputStream@@UAEXPBXJ@Z=@Write@16")
#pragma comment(linker, "/alternatename:?WriteSLONG@CDataOutputStream@@QAEXJ@Z=@WriteLong@12")
#pragma comment(linker, "/alternatename:??0CFileDataOutputStream@@QAE@AAVCAFile@@@Z=@OutMade@12")
#pragma comment(linker, "/alternatename:??1CFileDataInputStream@@UAE@XZ=@InGone@4")
#pragma comment(linker, "/alternatename:?CopyFromMemoryAutoSwizzle@CSurface@@QAEXPAXJ@Z=@Swizzle@16")
#pragma comment(linker, "/alternatename:?GetSurfaceLevel@CTexture@@QBE?AVCSurface@@J@Z=@Level@16")
#pragma comment(linker, "/alternatename:??0CFileDataInputStream@@QAE@AAVCAFile@@K@Z=@InMade@16")
#pragma comment(linker, "/alternatename:?PathExists@CAFile@@SI_NABVCWideString@@@Z=@Exists@4")
#pragma comment(linker, "/alternatename:??H@YI?AVCWideString@@ABV0@PBG@Z=@Add@12")
#pragma comment(linker, "/alternatename:?Unlock@CTexture@@QAEXK@Z=@Unlock@12")
#pragma comment(linker, "/alternatename:?Lock@CTexture@@QAE?AVCSurfaceLockedRect@@KK@Z=@Lock@20")
#pragma comment(linker, "/alternatename:?resize@?$vector@VCTexture@@V?$allocator@VCTexture@@@std@@@std@@QAEXI@Z=@Textures@12")
#pragma comment(linker, "/alternatename:?Initialise@CTexture@@QAE_NABVC2DExtentsI@@JABVCPixelFormat@@KW4ESurfacePool@@_N3@Z=@TextureMade@36")
#pragma comment(linker, "/alternatename:?GetFileInformation@CAFile@@UAE?AVCFileInformation@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetAlignment@CAFile@@UBEJXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsIOFinished@CAFile@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCAFile@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCSurface@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetFileInformation@CDiskFileWin32@@UAE?AVCFileInformation@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Clone@CDiskFileWin32@@UBEPAVCAFile@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetPathname@CDiskFileWin32@@UBE?AVCWideString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsOpen@CDiskFileWin32@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?SetLength@CDiskFileWin32@@UAEXJ@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetPosition@CDiskFileWin32@@UBEJXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MovePosition@CDiskFileWin32@@UAEXJ@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?SetPosition@CDiskFileWin32@@UAEXJ@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?Write@CDiskFileWin32@@UAEXPBXJPAVCASuspendableProcess@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?Read@CDiskFileWin32@@UAEXPAXJPAVCASuspendableProcess@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCDiskFileWin32@@UAEPAXI@Z=_Unexpected")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
struct Block { unsigned int Size; unsigned int Live; unsigned char Before[8]; };
static int g_live, g_spoiled; static unsigned int g_asked;
extern "C" void* __cdecl malloc(unsigned int size)
{
    static unsigned char store[0x400000]; static unsigned int used; unsigned int whole = (sizeof(Block) + size + 8 + 15) & ~15u; if (used + whole > sizeof store) used = 0;      // the blocks go round; far more room than ever lives
    Block* b = reinterpret_cast<Block*>(store + used); used += whole; if (b->Live) g_spoiled = 1; b->Size = size; b->Live = 0x4C495645; std::memset(b + 1, 0xCD, size); for (int i = 0; i < 8; ++i) b->Before[i] = reinterpret_cast<unsigned char*>(b + 1)[size + i] = static_cast<unsigned char>(0xA0 + i);
    ++g_live; g_asked += size; return b + 1;
}
extern "C" void __cdecl free(void* p)
{
    if (!p) return; if (reinterpret_cast<unsigned int>(p) < 0x10000) { g_spoiled = 1; return; }
    Block* b = static_cast<Block*>(p) - 1; const unsigned char* after = static_cast<unsigned char*>(p) + b->Size; if (b->Live != 0x4C495645) { g_spoiled = 1; return; }
    for (int i = 0; i < 8; ++i) if (b->Before[i] != 0xA0 + i || after[i] != 0xA0 + i) g_spoiled = 1;
    b->Live = 0; --g_live;
}
struct Texture { int Made; int Locks; };
struct Pointers { char* Start; char* Finish; char* End; };
struct Rect { long X, Y, Pitch; unsigned char* PMem; };
struct InStream { void* VTable; unsigned long Pos; long Size; const unsigned char* Current; unsigned long ChunkPos; long Left; };
static char g_manager[0x2B00]; static Texture g_dither[4]; static unsigned char g_pixels[4][2 * 24]; static unsigned long g_masks[0x2000];
static unsigned char g_file[0x9004], g_out[0x9100], g_texture[0x1000]; static long g_written;
static unsigned long g_from; static int g_bad, g_exists, g_open, g_mode, g_ins, g_outs, g_strings, g_bases, g_errors, g_copies, g_surfaces, g_more, g_piece; static const void* g_disk;
struct Bytes { unsigned char* Start; unsigned char* Finish; unsigned char* End; };
static Texture* Stipple() { return reinterpret_cast<Texture*>(g_manager + 0x2AAC); }
extern "C" {
static void __fastcall Fails() { ++g_errors; }
extern void (__fastcall* g_callback)(); void (__fastcall* g_callback)() = &Fails;
void __fastcall BaseMade(void*) { ++g_bases; }
void __fastcall BaseGone(void*) { --g_bases; }
void __fastcall ReadMore(InStream* s, int, unsigned char* to, long n) { ++g_more; std::memcpy(to, s->Current, n); s->Current += n; s->Pos += n; s->Left = g_piece ? 0 : 0x20000; }
void __fastcall Pixel(void*, int, long r, long g, long b, long a, long x) { if (r != 8 || g != 8 || b != 8 || a != 8 || (x & 0xff)) g_bad = 1; }
void __fastcall SurfaceGone(void*) { --g_surfaces; }
long __fastcall Rotate(unsigned long x) { return static_cast<long>((x >> 13) | (x << 19)); }
void __fastcall Close(void* file) { if (file != g_disk && g_disk) g_bad = 1; g_open = 0; }
void __fastcall Open(void* file, int, const int* path, long access, unsigned long share) { if (*path != 77 || share != 2 || g_open || static_cast<char*>(file)[0x14]) g_bad = 1; g_disk = file; g_open = 1; g_mode = access; }
void __fastcall StringMade(int* s) { *s = 0; ++g_strings; }
void __fastcall StringGone(int*) { --g_strings; }
void __fastcall Masks(Pointers* v, int, unsigned int n, const unsigned long* value) { if (n != 0x2000 || *value || reinterpret_cast<char*>(v) != g_manager + 0x2AB4) g_bad = 1; v->Start = reinterpret_cast<char*>(g_masks); v->Finish = v->End = v->Start + 0x8000; }
void __fastcall OutMade(void*, int, void* file) { if (file != g_disk || g_mode != 4) g_bad = 1; ++g_outs; }
void __fastcall OutGone(void*) { --g_outs; }
void __fastcall Write(void*, int, const void* from, long n) { if (!g_open || g_written + n > 0x9004) { g_bad = 1; return; } std::memcpy(g_out + g_written, from, n); g_written += n; }
void __fastcall WriteLong(void* s, int, long v) { Write(s, 0, &v, 4); }
void __fastcall InMade(InStream* s, int, void* file, unsigned long size) { if (file != g_disk || g_mode != 1 || size != 0x4000) g_bad = 1; ++g_ins; s->Pos = g_from; s->Size = 0x9004; s->Current = g_file; s->ChunkPos = 0; s->Left = g_piece ? 2 : 0x20000; }
void __fastcall InGone(void*) { --g_ins; }
void* __fastcall Level(Texture* t, int, long* surface, long level) { if (t != Stipple() || level) g_bad = 1; std::memset(surface, 0, 16); ++g_surfaces; return surface; }
void __fastcall Swizzle(void*, int, const void* from, long pitch) { if (pitch != 0x80) g_bad = 1; ++g_copies; std::memcpy(g_texture, from, 0x1000); }
bool __fastcall Exists(const int* path) { if (*path != 77) g_bad = 1; return g_exists != 0; }
int* __fastcall Add(int* to, const int* path, const unsigned short* name) { const char* want = "StippleAlphaTexture.dat"; int i = 0; for (; want[i]; ++i) if (name[i] != want[i]) g_bad = 1; if (name[i] || path != reinterpret_cast<int*>(g_manager + 0x2ACC)) g_bad = 1; *to = 77; ++g_strings; return to; }
Rect* __fastcall Lock(Texture* t, int, Rect* to, unsigned long level, unsigned long flags) { int i = static_cast<int>(t - g_dither); if (i < 0 || i > 3 || level || flags) { g_bad = 1; i = 0; } ++g_dither[i].Locks; to->X = to->Y = 2; to->Pitch = 24; to->PMem = g_pixels[i]; return to; }
void __fastcall Unlock(Texture* t, int, unsigned long level) { if (level) g_bad = 1; t->Locks += 10; }
void __fastcall Textures(Pointers* v, int, unsigned int n) { if (n != 4 || reinterpret_cast<char*>(v) != g_manager + 0x2AC0) g_bad = 1; v->Start = reinterpret_cast<char*>(g_dither); v->Finish = v->Start + sizeof g_dither; v->End = v->Finish + 24; }
bool __fastcall TextureMade(Texture* t, int, const long* size, long levels, const void*, unsigned long usage, long pool, long a, long b) { long n = t == Stipple() ? 32 : 2; if (size[0] != n || size[1] != n || levels != 1 || usage || pool != 1 || (a & 0xff) || (b & 0xff)) g_bad = 1; ++t->Made; return true; }
void __fastcall Run(void* manager, int, long rebuild);
void __fastcall Build(void* manager, int, long size, Bytes* buffer);
}
#define CHECK(x) if (!(x)) { std::printf("00b3c5d0_TEST FAIL line %d\n", __LINE__); return 1; }
static void Clear() { std::memset(g_dither, 0, sizeof g_dither); std::memset(g_manager, 0, sizeof g_manager); std::memset(g_pixels, 0x33, sizeof g_pixels); std::memset(g_masks, 0, sizeof g_masks); std::memset(g_texture, 0, sizeof g_texture); std::memset(g_out, 0, sizeof g_out); g_written = 0; g_live = 0; g_asked = 0; g_disk = 0; g_errors = g_copies = g_more = 0; }
static bool Even() { return !g_bad && !g_open && !g_ins && !g_outs && !g_strings && !g_bases && !g_surfaces && !g_live && !g_spoiled && Stipple()->Made == 1; }
static bool Dithered()
{
    static const unsigned char want[4][4] = { { 6, 2, 0, 4 }, { 2, 6, 4, 0 }, { 0, 4, 6, 2 }, { 4, 0, 2, 6 } };
    for (int i = 0; i < 4; ++i) { if (g_dither[i].Made != 1 || g_dither[i].Locks != 11) return false; for (int y = 0; y < 2; ++y) for (int b = 0; b < 24; ++b) if (g_pixels[i][y * 24 + b] != (b < 8 ? want[i][y * 2 + b / 4] : 0x33)) return false; }
    return true;
}

int main()
{
    Clear(); g_exists = 0; Run(g_manager, 0, 0); CHECK(Even()); CHECK(Dithered()); CHECK(g_errors == 1 && !g_copies && !g_written && !g_disk && g_asked == 0x1000);
    g_callback = 0; Clear(); Run(g_manager, 0, 0); CHECK(Even() && !g_errors && !g_copies); g_callback = &Fails;
    Clear(); Run(g_manager, 0, 1); CHECK(Even()); CHECK(Dithered()); CHECK(!g_errors && g_copies == 1 && g_mode == 4 && g_written == 4 + 0x1000 + 0x8000);
    static const unsigned char eight[4] = { 8, 0, 0, 0 }; CHECK(!std::memcmp(g_out, eight, 4) && !std::memcmp(g_out + 4, g_texture, 0x1000) && !std::memcmp(g_out + 0x1004, g_masks, 0x8000));
    Bytes pattern = { 0, 0, 0 }; Build(0, 0, 32, &pattern); CHECK(pattern.Finish - pattern.Start == 0x400); for (int i = 0; i < 0x400; ++i) CHECK(pattern.Start[i] == g_texture[4 * i]); std::free(pattern.Start);      // the pattern of 0x00B3BE10 for 32
    int seen[256] = { 0 }; for (int i = 0; i < 0x400; ++i) { const unsigned char* t = g_texture + 4 * i; CHECK(t[0] && t[0] == t[1] && t[0] == t[2] && t[0] == t[3]); ++seen[t[0]]; }
    for (int v = 1; v < 256; ++v) CHECK(seen[v] >= 1 && seen[v] <= 6);      // 1024 points spread over the 255 values
    for (int l = 0; l < 256; l += 15) for (int y = 0; y < 32; ++y) for (int x = 0; x < 32; ++x) CHECK(((reinterpret_cast<unsigned char*>(&g_masks[l * 32 + 31 - y])[x / 8] >> (7 - x % 8)) & 1) == (g_texture[4 * (y * 32 + x)] <= l + 1 ? 1 : 0));
    std::memcpy(g_file, g_out, sizeof g_file); g_file[4] ^= 0x40; g_file[0x1004] ^= 0x40; g_exists = 1;
    for (g_piece = 0; g_piece < 2; ++g_piece) for (long again = 0; again < 2; ++again) {      // a file of version 8, in one piece and in three
        Clear(); Run(g_manager, 0, again); CHECK(Even()); CHECK(Dithered()); CHECK(!g_errors && g_copies == 1 && !g_written && g_mode == 1 && g_more == (g_piece ? 3 : 0));
        CHECK(!std::memcmp(g_texture, g_file + 4, 0x1000) && !std::memcmp(g_masks, g_file + 0x1004, 0x8000));
    }
    g_piece = 0;
    // A read whose end lies above 0x7FFFFFFF is left out. The places are 4, 0x1004 and 0x9004 bytes below that border, and one byte further.
    static const unsigned long below[3] = { 4, 0x1004, 0x9004 };
    for (int k = 0; k < 6; ++k) {
        int parts = k / 2 + (k % 2 ? 0 : 1);      // how many of the three reads take place
        g_from = 0x7ffffffful - below[k / 2] + k % 2; Clear(); Run(g_manager, 0, 0); CHECK(Even() && !g_written && g_mode == 1); if (!parts) { CHECK(!g_copies && g_errors == 1); continue; }
        CHECK(!g_errors && g_copies == 1);
        for (int i = 0; i < 0x1000; ++i) CHECK(g_texture[i] == (parts > 1 ? g_file[4 + i] : 0)); for (int i = 0; i < 0x8000; ++i) CHECK(reinterpret_cast<unsigned char*>(g_masks)[i] == (parts > 2 ? g_file[0x1004 + i] : 0));
    }
    g_from = 0; g_file[0] = 7; Clear(); Run(g_manager, 0, 0); CHECK(Even() && g_errors == 1 && !g_copies && !g_written && g_mode == 1);
    Clear(); Run(g_manager, 0, 1); CHECK(Even() && !g_errors && g_copies == 1 && g_written == 0x9004 && !std::memcmp(g_out, eight, 4) && !std::memcmp(g_out + 5, g_file + 5, 0xFFF));
    std::printf("00b3c5d0_TEST PASS\n");
    return 0;
}
