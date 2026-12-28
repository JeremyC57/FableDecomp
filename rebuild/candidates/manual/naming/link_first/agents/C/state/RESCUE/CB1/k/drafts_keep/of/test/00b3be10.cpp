// Behaviour test for 0x00B3BE10, CEngineResourceManager::BuildAlphaStippleTexture(size, buffer). It links the row's object.
// The order in which the points of a size * size tile (it repeats in both directions) are switched on: the points are shuffled with GFRandom, seed 0, and taken
// while the sum of 1 / distance^4 to the points already taken stays below a rising limit; the place in that order gives the value 1 to 255.
// The numbers are compared with the same rule written on its own. The buffer gets size * size bytes, whatever it held before.
// The heap of this test: every block is filled with 0xCD, has eight guard bytes in front and behind, and is counted. A block may be given back once and unspoiled.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Run@16=?BuildAlphaStippleTexture@CEngineResourceManager@@AAEXJAAV?$CArray@E@@@Z")
#pragma comment(linker, "/alternatename:?GFROR13@@YIJK@Z=@Rotate@4")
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
#pragma comment(linker, "/alternatename:?resize@?$vector@KV?$allocator@K@std@@@std@@QAEXIABK@Z=_Unexpected")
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
// The expected values are the model of the earlier test of this row, with the sums in double precision as in the function (with float sums 64 of the 256 values at size 16 would differ).
static unsigned int g_rounds, g_used;
static void expected(unsigned n,unsigned char*out){g_rounds=0;
 static double weight[256][256];unsigned count=n*n,permutation[256],order[256],used=0;bool accepted[256],section[256];unsigned state=0;
 memset(accepted,0,sizeof(accepted));memset(out,0,count);for(unsigned i=0;i<count;++i)permutation[i]=i;
 for(unsigned i=0;i<count;++i){unsigned x=state*0x24a1U+0x24dfU;state=(x>>13)|(x<<19);unsigned j=state%count,save=permutation[i];permutation[i]=permutation[j];permutation[j]=save;}
 for(unsigned a=0;a<count;++a)for(unsigned b=0;b<count;++b){unsigned dx=(a%n+n-b%n)%n,dy=(a/n+n-b/n)%n;if(dx>n-dx)dx=n-dx;if(dy>n-dy)dy=n-dy;unsigned square=dx*dx+dy*dy;weight[a][b]=square?1.0/(square*square):0.0;}
 double sum=0;for(unsigned b=1;b<count;++b){unsigned dx=b%n,dy=b/n;if(dx>n-dx)dx=n-dx;if(dy>n-dy)dy=n-dy;unsigned square=dx*dx+dy*dy;sum+=1.0/(square*square);}float maxDensity=(float)sum;
 float step=maxDensity*0.125f,limit=maxDensity+step*2;for(float threshold=step;threshold<limit;threshold+=step){
  ++g_rounds;memset(section,0,sizeof(section));for(unsigned repeat=0;repeat<8;++repeat)for(unsigned q=0;q<count;++q){unsigned a=permutation[q];if(accepted[a])continue;double total=0;for(unsigned b=0;b<count;++b)if(a!=b&&(accepted[b]||section[b])){total+=weight[a][b];if(total>threshold)break;}section[a]=total<threshold;}
  for(unsigned q=0;q<count;++q){unsigned a=permutation[q];if(section[a]){accepted[a]=true;order[used++]=a;}}
 }
 g_used=used;for(unsigned i=0;i<used;++i){unsigned alpha=i*255/used+1;out[order[i]]=(unsigned char)(alpha<255?alpha:255);}
}
struct Bytes { unsigned char* Start; unsigned char* Finish; unsigned char* End; };
extern "C" long __fastcall Rotate(unsigned long x) { return static_cast<long>((x >> 13) | (x << 19)); }
extern "C" void __fastcall Run(void* manager, int, long size, Bytes* buffer);
#define CHECK(x) if (!(x)) { std::printf("00b3be10_TEST FAIL line %d\n", __LINE__); return 1; }

// The bytes that a list asks for which gets n entries one after the other: 1, 2, 4, ... entries.
static unsigned int Grown(unsigned int n) { unsigned int sum = 0, room = 0; while (room < n) { room = room ? 2 * room : 1; sum += room; } return 4 * sum; }

int main()
{
    static const int sizes[] = { 0, 1, 2, 3, 4, 5, 6, 8, 16 }, before[][2] = { { 0, 0 }, { 3, 3 }, { 80, 80 }, { 3, 50 }, { 270, 300 } };      // entries and room of the buffer
    for (int s = 0; s < 9; ++s) for (int b = 0; b < 5; ++b) {
        int n = sizes[s], count = n * n, size = before[b][0], room = before[b][1]; unsigned char answer[256]; expected(n, answer); if (n == 1 && size) answer[0] = 0x9d;      // a single point has no density: nothing is written
        g_live = 0; unsigned char* old = room ? static_cast<unsigned char*>(std::malloc(room)) : 0; if (old) std::memset(old, 0x9d, room);
        Bytes v = { old, old + size, old + room };
        for (int again = 0; again < 2; ++again) {
            unsigned int want = Grown(count) + Grown(g_used) + (1 + g_rounds) * count; if (count > room) { room = size + (count - size > size ? count - size : size); want += room; }
            g_asked = 0; Run(0, 0, n, &v); CHECK(v.Finish - v.Start == count && v.End - v.Start == room); CHECK(!count || !std::memcmp(v.Start, answer, count));
            CHECK(g_asked == want && g_live == (room ? 1 : 0) && !g_spoiled); size = count;      // only the buffer is left; every other block went back once, with its guard bytes whole
        }
        std::free(v.Start); CHECK(!g_live && !g_spoiled);
    }
    std::printf("00b3be10_TEST PASS\n");
    return 0;
}
