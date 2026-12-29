// Behaviour test for 0x00BE3110, CEngineLandscapeMeshBuilder::BuildSharedIndexBuffers(). It links the row's object.
// For the sizes 2, 4, 8 and 16 in both directions one index buffer: 16-bit indices, a triangle strip, usage and pool as the resource manager says, filled with
// the strip that BuildSharedIndexBufferGenerationTables gives, and kept in its place of the 17 x 17 table at +4. The table keeps every other place.
// The heap of this test: every block is filled with 0xCD, has eight guard bytes in front and behind, and is counted. A block may be given back once and unspoiled.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Run@4=?BuildSharedIndexBuffers@CEngineLandscapeMeshBuilder@@AAEXXZ")
#pragma comment(linker, "/alternatename:@Tables@32=?BuildSharedIndexBufferGenerationTables@CEngineLandscapeMeshBuilder@@QAEXPAVC2DCoordI@@PAG1JJAAJ@Z")
#pragma comment(linker, "/alternatename:??0CIndexBuffer@@QAE@KKW4EIndexBufferFormat@@W4EIndexBufferPool@@W4EPrimitiveType@@@Z=@Made@28")
#pragma comment(linker, "/alternatename:?Lock@CIndexBuffer@@QAEPAEKKK@Z=@Lock@20")
#pragma comment(linker, "/alternatename:?Unlock@CIndexBuffer@@QAEXXZ=@Unlock@4")
#pragma comment(linker, "/alternatename:?GetIndexBufferUsage@CEngineResourceManager@@QAEKXZ=@Usage@4")
#pragma comment(linker, "/alternatename:?GetIndexBufferMemPool@CEngineResourceManager@@QAE?AW4EIndexBufferPool@@XZ=@Pool@4")
#pragma comment(linker, "/alternatename:?GPResourceManager@NEngineInternal@@3PAVCEngineResourceManager@@A=_g_manager")
#pragma comment(linker, "/alternatename:?_M_fill_insert@?$vector@GV?$allocator@G@std@@@std@@QAEXPAGIABG@Z=_Unexpected")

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
void* __cdecl operator new(unsigned int size) { return malloc(size); }
struct Buffer { unsigned long Size; int Locks; unsigned char* Bytes; unsigned long Raw[2]; };      // 0x14 bytes, as the class
struct Builder { void* VTable; Buffer* Shared[17][17]; };
static int g_bad, g_made, g_here;
extern "C" {
extern int* g_manager; int* g_manager = &g_here;
Buffer* __fastcall Made(Buffer* b, int, unsigned long size, unsigned long usage, long format, long pool, long type)
{
    if (usage != 0x208 || format != 101 || pool != 2 || type != 5) g_bad = 1;
    ++g_made; b->Size = size; b->Locks = 0; b->Bytes = static_cast<unsigned char*>(std::malloc(size + 4)); std::memset(b->Bytes, 0xEE, size + 4); return b;
}
unsigned char* __fastcall Lock(Buffer* b, int, unsigned long from, unsigned long size, unsigned long flags) { if (from || size || flags) g_bad = 1; ++b->Locks; return b->Bytes; }
void __fastcall Unlock(Buffer* b) { b->Locks += 10; }
unsigned long __fastcall Usage(int* m) { if (m != &g_here) g_bad = 1; return 0x208; }
long __fastcall Pool(int* m) { if (m != &g_here) g_bad = 1; return 2; }
void __fastcall Run(Builder* builder);
void __fastcall Tables(Builder* builder, int, long* corners, unsigned short* strip, unsigned short* list, long width, long height, long* count);
}
#define CHECK(x) if (!(x)) { std::printf("00be3110_TEST FAIL line %d\n", __LINE__); return 1; }

int main()
{
    static Builder b; static long corners[2 * 289]; static unsigned short strip[16 * 16 * 12]; Buffer* const none = reinterpret_cast<Buffer*>(&g_bad);
    for (int x = 0; x < 17; ++x) for (int y = 0; y < 17; ++y) b.Shared[x][y] = none;
    g_live = 0; g_asked = 0; Run(&b); CHECK(!g_bad && g_made == 16 && g_live == 32 && !g_spoiled); unsigned int want = 0;      // an object and its bytes for each buffer; the index lists went back
    for (int x = 0; x < 17; ++x) for (int y = 0; y < 17; ++y) {
        bool mine = (x == 2 || x == 4 || x == 8 || x == 16) && (y == 2 || y == 4 || y == 8 || y == 16); Buffer* i = b.Shared[x][y]; CHECK(mine == (i != none)); if (!mine) continue;
        long count = 0; Tables(&b, 0, corners, strip, 0, x, y, &count); CHECK(count > x * y * 2 && i->Size == static_cast<unsigned long>(count) * 2 && i->Locks == 11); want += x * y * 24 + 0x14 + i->Size + 4;
        CHECK(!std::memcmp(i->Bytes, strip, i->Size) && i->Bytes[i->Size] == 0xEE);
    }
    CHECK(g_asked == want);
    std::printf("00be3110_TEST PASS\n");
    return 0;
}
