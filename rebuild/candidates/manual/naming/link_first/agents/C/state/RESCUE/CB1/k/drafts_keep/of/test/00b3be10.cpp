// Behaviour test for 0x00B3BE10, CEngineResourceManager::BuildAlphaStippleTexture(size, buffer). It links the row's object.
// The order in which the points of a size * size tile (it repeats in both directions) are switched on: the points are shuffled with GFRandom, seed 0, and taken
// while the sum of 1 / distance^4 to the points already taken stays below a rising limit; the place in that order gives the value 1 to 255.
// The numbers are compared with the same rule written on its own. The buffer gets size * size bytes, whatever it held before.
// The expected values are the model of the earlier test of this row.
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
static void expected(unsigned n,unsigned char*out){
 unsigned count=n*n,permutation[64],order[64],used=0;bool accepted[64],section[64];float weight[64][64];unsigned state=0;
 memset(accepted,0,sizeof(accepted));memset(out,0,count);for(unsigned i=0;i<count;++i)permutation[i]=i;
 for(unsigned i=0;i<count;++i){unsigned x=state*0x24a1U+0x24dfU;state=(x>>13)|(x<<19);unsigned j=state%count,save=permutation[i];permutation[i]=permutation[j];permutation[j]=save;}
 for(unsigned a=0;a<count;++a)for(unsigned b=0;b<count;++b){unsigned dx=(a%n+n-b%n)%n,dy=(a/n+n-b/n)%n;if(dx>n-dx)dx=n-dx;if(dy>n-dy)dy=n-dy;unsigned square=dx*dx+dy*dy;weight[a][b]=square?(float)(1.0/(square*square)):0.0f;}
 float maxDensity=0;for(unsigned b=1;b<count;++b){unsigned dx=b%n,dy=b/n;if(dx>n-dx)dx=n-dx;if(dy>n-dy)dy=n-dy;unsigned square=dx*dx+dy*dy;maxDensity=(float)(maxDensity+1.0/(square*square));}
 float step=maxDensity*0.125f;for(float threshold=step;threshold<maxDensity+step*2;threshold+=step){
  memset(section,0,sizeof(section));for(unsigned repeat=0;repeat<8;++repeat)for(unsigned q=0;q<count;++q){unsigned a=permutation[q];if(accepted[a])continue;float total=0;for(unsigned b=0;b<count;++b)if(a!=b&&(accepted[b]||section[b])){total+=weight[a][b];if(total>threshold)break;}section[a]=total<threshold;}
  for(unsigned q=0;q<count;++q){unsigned a=permutation[q];if(section[a]){accepted[a]=true;order[used++]=a;}}
 }
 for(unsigned i=0;i<used;++i){unsigned alpha=i*255/used+1;out[order[i]]=(unsigned char)(alpha<255?alpha:255);}
}
struct Bytes { unsigned char* Start; unsigned char* Finish; unsigned char* End; };
extern "C" long __fastcall Rotate(unsigned long x) { return static_cast<long>((x >> 13) | (x << 19)); }
extern "C" void __fastcall Run(void* manager, int, long size, Bytes* buffer);
#define CHECK(x) if (!(x)) { std::printf("00b3be10_TEST FAIL line %d\n", __LINE__); return 1; }

int main()
{
    static const int sizes[] = { 0, 1, 2, 3, 4, 5, 6, 8 }, before[] = { 0, 3, 80 };
    for (int s = 0; s < 8; ++s) for (int b = 0; b < 3; ++b) {
        int n = sizes[s], count = n * n; unsigned char answer[64]; expected(n, answer); if (n == 1 && before[b]) answer[0] = 0x9d;      // a single point has no density: nothing is written
        unsigned char* old = before[b] ? static_cast<unsigned char*>(std::malloc(before[b])) : 0; if (old) std::memset(old, 0x9d, before[b]);
        Bytes v = { old, old + before[b], old + before[b] };
        for (int again = 0; again < 2; ++again) { Run(0, 0, n, &v); CHECK(v.Finish - v.Start == count && v.End >= v.Finish); CHECK(!count || !std::memcmp(v.Start, answer, count)); }
        std::free(v.Start);
    }
    std::printf("00b3be10_TEST PASS\n");
    return 0;
}
