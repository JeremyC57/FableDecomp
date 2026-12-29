// Behaviour test for 0x00B3C4B0, CEngineResourceManager::BuildHWStipplePatterns(stipple). It links the row's object.
// For each of 256 levels and 32 rows a 32-bit mask: bit 31 - column is set where the value is at most level + 1. The mask is stored with its bytes turned round,
// the last row first, at +0x2AB4 of the manager, which gets 0x2000 entries first.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Run@12=?BuildHWStipplePatterns@CEngineResourceManager@@AAEXABV?$CArray@E@@@Z")
#pragma comment(linker, "/alternatename:?resize@?$vector@KV?$allocator@K@std@@@std@@QAEXIABK@Z=@Resize@16")
#pragma comment(linker, "/alternatename:?m_errorCallback@CAFile@@0P6IXXZA=_Unexpected")
#pragma comment(linker, "/alternatename:?GetFileInformation@CAFile@@UAE?AVCFileInformation@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetAlignment@CAFile@@UBEJXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsIOFinished@CAFile@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCAFile@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CBaseClassNonCopyable@@IAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??1CBaseClassNonCopyable@@MAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?ReadWithSrcChunkOverflow@CDataInputStream@@AAEXPAEJ@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?Initialise@CPixelFormat@@QAEXJJJJ_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCSurface@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?Uninitialise@CSurface@@QAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GFROR13@@YIJK@Z=_Unexpected")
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
#pragma comment(linker, "/alternatename:?Close@CDiskFileWin32@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Open@CDiskFileWin32@@UAEXABVCWideString@@W4FileAccessType@@K@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCDiskFileWin32@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??1CFileDataOutputStream@@UAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Write@CFileDataOutputStream@@UAEXPBXJ@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?WriteSLONG@CDataOutputStream@@QAEXJ@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CFileDataOutputStream@@QAE@AAVCAFile@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??1CFileDataInputStream@@UAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?CopyFromMemoryAutoSwizzle@CSurface@@QAEXPAXJ@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetSurfaceLevel@CTexture@@QBE?AVCSurface@@J@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CFileDataInputStream@@QAE@AAVCAFile@@K@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?PathExists@CAFile@@SI_NABVCWideString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??H@YI?AVCWideString@@ABV0@PBG@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?Unlock@CTexture@@QAEXK@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?Lock@CTexture@@QAE?AVCSurfaceLockedRect@@KK@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?resize@?$vector@VCTexture@@V?$allocator@VCTexture@@@std@@@std@@QAEXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?Initialise@CTexture@@QAE_NABVC2DExtentsI@@JABVCPixelFormat@@KW4ESurfacePool@@_N3@Z=_Unexpected")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
struct Longs { unsigned long* Start; unsigned long* Finish; unsigned long* End; };
struct Bytes { unsigned char* Start; unsigned char* Finish; unsigned char* End; };
static unsigned long g_masks[0x2002]; static int g_resizes; static char g_manager[0x2B00];
extern "C" void __fastcall Resize(Longs* v, int, unsigned int n, const unsigned long* value)
{
    ++g_resizes; if (n != 0x2000 || *value || v != reinterpret_cast<Longs*>(g_manager + 0x2AB4)) { std::printf("FAIL resize\n"); std::exit(2); }
    v->Start = g_masks + 1; v->Finish = v->End = v->Start + n;
}
extern "C" void __fastcall Run(void* manager, int, const Bytes* stipple);
#define CHECK(x) if (!(x)) { std::printf("00b3c4b0_TEST FAIL line %d\n", __LINE__); return 1; }

int main()
{
    static unsigned char value[0x400], kept[0x400]; unsigned long x = 12345; for (int i = 0; i < 0x400; ++i) { x = x * 1103515245ul + 12345; value[i] = static_cast<unsigned char>(x >> 16); }
    value[5] = 0; value[6] = 1; value[7] = 2; value[32 * 31] = 255; std::memcpy(kept, value, sizeof value); std::memset(g_masks, 0x5A, sizeof g_masks);
    Bytes b = { value, value + 0x400, value + 0x400 }; Run(g_manager, 0, &b); CHECK(g_resizes == 1 && !std::memcmp(kept, value, sizeof value) && g_masks[0] == 0x5A5A5A5Aul && g_masks[0x2001] == 0x5A5A5A5Aul);
    for (int level = 0; level < 256; ++level) for (int row = 0; row < 32; ++row) {
        const unsigned char* m = reinterpret_cast<unsigned char*>(&g_masks[1 + level * 32 + 31 - row]);
        for (int column = 0; column < 32; ++column) CHECK(((m[column / 8] >> (7 - column % 8)) & 1) == (value[row * 32 + column] <= level + 1 ? 1 : 0));      // byte 0 holds columns 0 to 7
    }
    std::printf("00b3c4b0_TEST PASS\n");
    return 0;
}
