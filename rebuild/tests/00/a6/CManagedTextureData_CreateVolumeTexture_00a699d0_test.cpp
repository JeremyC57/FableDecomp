// Links the row's object: CManagedTextureData::CreateVolumeTexture(width, height, depth, levels, format). The size is rounded by CTexture::GetNextValidDimensions, a new CVolumeTexture takes the place of the old one (whose last user ends it), width and
// height are kept as words, and what Initialise({width, height, depth}, 1, format, 0, 1, false) says is kept and given back. The base constructor and the two functions are bound here.
// malloc and free of this program: every block is written down, a wrong free is counted
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct Block { char* at; size_t size; bool live; };
static Block g_blocks[8192]; static int g_count = 0, g_wrong = 0; static double g_room[65536], g_first[65536]; static size_t g_used = 0, g_first_used = 0; static bool g_on = false;
extern "C" void* __cdecl malloc(size_t size)
{
    if (!g_on) { char* p = (char*)g_first + g_first_used; g_first_used += (size + 15) & ~15u; return p; }   // the C library's own, before the first NewHeap
    char* at = (char*)g_room + g_used; g_used += (size + 31) & ~15u; std::memset(at, 0xCD, size);
    Block b = { at, size, true }; g_blocks[g_count++] = b; return at;
}
extern "C" void __cdecl free(void* p)
{
    int i; if (!p || !g_on) return; for (i = 0; i < g_count; ++i) if (g_blocks[i].at == p && g_blocks[i].live) { g_blocks[i].live = false; std::memset(p, 0xDD, g_blocks[i].size); return; }
    ++g_wrong;
}
static int Live() { int i, n = 0; for (i = 0; i < g_count; ++i) n += g_blocks[i].live; return n; }
static size_t SizeOf(const void* p) { int i; for (i = 0; i < g_count; ++i) if (g_blocks[i].at == p && g_blocks[i].live) return g_blocks[i].size; return 0; }
static void NewHeap() { if (!g_on) std::setvbuf(stdout, 0, _IONBF, 0); g_on = true; g_count = g_wrong = 0; g_used = 0; }
struct Count { long Refs; void (__fastcall* Gone)(void*); void* Object; }; struct Texture { const void* Table; void* D3d; unsigned long Mid; unsigned long Last; };
struct Data { unsigned char A[0x1C]; unsigned short Width, Height; unsigned char B[8]; Texture* Volume; Count* Info; unsigned char C[0x18]; unsigned char Allocated, D[7]; };
extern "C" void* const OwnTable[]; extern "C" void __fastcall GoneOfT(void*);             // the texture's table and DeleteData, in the row's object
static int g_gone = 0, g_bases = 0, g_nexts = 0, g_inits = 0, g_say = 0; static void* g_what = 0; static void __fastcall Gone(void* object) { ++g_gone; g_what = object; } static char g_format; static unsigned long g_w, g_h, g_d; static Data* g_self = 0;
void* __cdecl operator new(size_t size) { return malloc(size); } void __cdecl operator delete(void* p) { free(p); }
extern "C" void* __fastcall BaseMake(void* self, int) { ++g_bases; std::memset(self, 0x33, 4); return self; }
extern "C" unsigned long* __fastcall NextDimensions(unsigned long* result, const unsigned long* size, const void* format) { ++g_nexts; CHECK(size[0] == g_w && size[1] == g_h && format == &g_format); result[0] = g_w * 2 + 1; result[1] = g_h * 4 + 3; return result; }
extern "C" int __fastcall Initialise(Texture* self, int, const unsigned long* size, long levels, const void* format, unsigned long flags, int pool, int lockable)
{
    ++g_inits; CHECK(self == g_self->Volume && self->Table == OwnTable && self->D3d == 0 && self->Mid == 0xCDCDCDCD && self->Last == 0); CHECK(size[0] == g_w * 2 + 1 && size[1] == g_h * 4 + 3 && size[2] == g_d && levels == 1 && format == &g_format && flags == 0 && pool == 1 && (lockable & 255) == 0); return 0x4400 | g_say;
}
extern "C" int __fastcall Row(Data* self, int, unsigned long width, unsigned long height, unsigned long depth, long levels, const void* format);
#pragma comment(linker, "/alternatename:@Row@28=?CreateVolumeTexture@CManagedTextureData@@QAE_NKKKJABVCPixelFormat@@@Z")
#pragma comment(linker, "/alternatename:_OwnTable=??_7CVolumeTexture@@6B@")
#pragma comment(linker, "/alternatename:@GoneOfT@4=?DeleteData@?$CCountedPointer@VCVolumeTexture@@@@SIXPAX@Z")
#pragma comment(linker, "/alternatename:??0CBaseClass@@QAE@XZ=@BaseMake@8")
#pragma comment(linker, "/alternatename:?GetNextValidDimensions@CTexture@@SI?AVC2DExtentsI@@ABV2@ABVCPixelFormat@@@Z=@NextDimensions@12")
#pragma comment(linker, "/alternatename:?Initialise@CVolumeTexture@@QAE_NABVC3DExtentsI@@JABVCPixelFormat@@KW4EVolumePool@@_N@Z=@Initialise@32")
// what the object names beside, for other functions and copies in it; the row does not get there
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }
#pragma comment(linker, "/alternatename:??_GCVolumeTexture@@UAEPAXI@Z=_Never")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=_Never")
#pragma comment(linker, "/alternatename:?Uninitialise@CVolumeTexture@@QAEXXZ=_Never")
int main()
{
    int refs, thing, i;
    for (refs = 0; refs < 4; ++refs) for (g_say = 0; g_say < 2; ++g_say) for (i = 0; i < 3; ++i) {                    // refs 0: no texture before
        NewHeap(); Data d, want; std::memset(&d, 0x5A, sizeof(d)); g_gone = g_bases = g_nexts = g_inits = 0; g_w = 5 + i; g_h = 0x7001 * i + 1; g_d = 9 - i; g_self = &d; Count* old = 0; if (refs) { old = (Count*)malloc(12); old->Refs = refs; old->Gone = Gone; old->Object = &thing; }
        d.Volume = (Texture*)&thing; d.Info = old; want = d; CHECK((Row(&d, 0, g_w, g_h, g_d, 77, &g_format) & 255) == g_say); CHECK(g_bases == 1 && g_nexts == 1 && g_inits == 1 && g_gone == (refs == 1)); if (refs == 1) CHECK(g_what == &thing); if (refs > 1) CHECK(old->Refs == refs - 1);
        CHECK(SizeOf(d.Volume) == 16 && SizeOf(d.Info) == 12 && d.Info->Refs == 1 && d.Info->Gone == GoneOfT && d.Info->Object == d.Volume && g_wrong == 0 && Live() == 2 + (refs > 1));
        want.Volume = d.Volume; want.Info = d.Info; want.Width = (unsigned short)(g_w * 2 + 1); want.Height = (unsigned short)(g_h * 4 + 3); want.Allocated = (unsigned char)g_say; CHECK(std::memcmp(&d, &want, sizeof(d)) == 0);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00a699d0_TEST PASS\n");
    return 0;
}
