// Behaviour test for CLandscapeBackgroundPatch::Load (0x00BE7D70), compiled from the row itself over the shared headers. Cases: a full land
// patch (DXT1 texture, own index buffer whose compressed block is larger than the vertex one, water sub-patch), a water-only patch, a
// best-alpha texture with the renderer's shared index buffer, and each failure exit (texture, vertex buffer, index buffer, an edge strip,
// the water new, the water load). The streams are raw objects with the CDataInputStream layout; the CMemoryDataInputStream ctor,
// ~CDataStream and the water sub-patch ctor are bound by /alternatename to recorders (their real bodies need the whole class vtables).
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define private public
#define protected public
#include "../src/compiled/00/be/CLandscapeBackgroundPatch_Load_00be7d70.cpp"
#undef private
#undef protected

template<class T> union Store { double align; unsigned char data[sizeof(T)]; T* get() { return reinterpret_cast<T*>(data); } };
namespace NEngineInternal { CEngineLandscapeRenderer* GPLandscapeRenderer; CDisplayManager* GPDisplayManager; CEngineResourceManager* GPResourceManager; }

static int g_fail = 0;
#define CHECK(n, c) do { if (!(c)) { printf("LANDSCAPE_BACKGROUND_PATCH_LOAD_TEST FAIL %d (line %d)\n", n, __LINE__); g_fail = 1; } } while (0)

static Store<CTexture> g_texture; static Store<CVertexBufferWin32> g_vb; static Store<CIndexBuffer> g_ib, g_sharedIb;
static Store<CEngineWaterBackgroundSubPatch> g_water;
static unsigned char g_vertexMem[4 * 0x18]; static unsigned char g_indexMem[64];
static bool g_failTexture, g_failVb, g_failIb, g_failNew, g_failWaterLoad; static int g_failEdgeAt;
static int g_init, g_bestAlpha, g_texCalls, g_texLoads, g_vbCalls, g_ibCalls, g_vbLocks, g_vbUnlocks, g_ibLocks, g_ibUnlocks, g_decomp,
    g_normals, g_subCtors, g_subDtors, g_edges, g_news, g_waterCtors, g_waterLoads, g_overflows;
static unsigned long g_initFormat, g_bestUsage, g_texLevels, g_texUsage, g_ibUsageSeen; static long g_texW, g_texH; static bool g_texDynamic;
static long g_vbCount, g_vbStride, g_ibCount; static EIndexBufferFormat g_ibFormat; static EPrimitiveType g_ibPrim; static EVertexType g_vbType;
static unsigned long g_normalSeen[4]; static long g_decCount[2], g_decSize[2]; static void* g_decDest[2]; static unsigned char g_decFirst[2];
static long g_decSrcLen[2];
static const void* g_owner; static const void* g_edgeStream; static const void* g_edgeOwner; static unsigned int g_newSize;
static const void* g_newOwner; static const void* g_waterMap; static const void* g_waterStream;
static unsigned short g_waterW, g_waterH; static long g_waterX, g_waterY; static float g_waterMin, g_waterMax;
static unsigned char g_vertexPayload[64]; static long g_vertexPayloadLen;
static Store<CEngineLandscapeRenderer> g_renderer; static Store<CEngineLandscapeMemoryManager> g_manager;

void CDataInputStream::ReadWithSrcChunkOverflow(unsigned char* dst, long n)
{ ++g_overflows; memcpy(dst, CurrentSourcePtr, n); CurrentSourcePtr += n; StreamPos += n; SourceChunkBytesRemaining -= n; }
void CPixelFormat::Initialise(_D3DFORMAT format) { ++g_init; g_initFormat = (unsigned long)format; FormatIndex = 7; }
bool CDisplayManager::GetBestAlphaTextureFormat(unsigned long usage, CPixelFormat& format)
{ ++g_bestAlpha; g_bestUsage = usage; format.FormatIndex = 9; return true; }
CTexture* CEngineLandscapeMemoryManager::AllocateTexture(CMovableResource* owner, const C2DExtentsI& extents, long levels,
                                                         const CPixelFormat& format, unsigned long usage, bool dynamic)
{
    ++g_texCalls; g_owner = owner; g_texW = extents.X; g_texH = extents.Y; g_texLevels = levels; g_texUsage = usage; g_texDynamic = dynamic;
    g_initFormat = (g_initFormat & 0xffffff) | ((unsigned long)format.FormatIndex << 24);
    return g_failTexture ? 0 : g_texture.get();
}
void CTexture::LoadFromDataStreamToPreallocatedSurface(CDataInputStream&) { ++g_texLoads; }
unsigned long CEngineResourceManager::GetVertexBufferUsage() { return 17; }
unsigned long CEngineResourceManager::GetIndexBufferUsage() { return 19; }
CVertexBufferWin32* CEngineLandscapeMemoryManager::AllocateVertexBuffer(CMovableResource* owner, EVertexType type, long count, long stride,
                                                                        unsigned long usage)
{ ++g_vbCalls; g_vbType = type; g_vbCount = count; g_vbStride = stride; g_texUsage |= usage << 8; return g_failVb ? 0 : g_vb.get(); }
CIndexBuffer* CEngineLandscapeMemoryManager::AllocateIndexBuffer(CMovableResource* owner, long count, unsigned long usage, EIndexBufferFormat fmt,
                                                                 EPrimitiveType prim)
{ ++g_ibCalls; g_ibCount = count; g_ibUsageSeen = usage; g_ibFormat = fmt; g_ibPrim = prim; return g_failIb ? 0 : g_ib.get(); }
unsigned char* CVertexBufferBase::Lock(unsigned long a, unsigned long b, unsigned long c) { ++g_vbLocks; return (a || b || c) ? 0 : g_vertexMem; }
void CVertexBufferBase::Unlock() { ++g_vbUnlocks; }
unsigned char* CIndexBuffer::Lock(unsigned long a, unsigned long b, unsigned long c) { ++g_ibLocks; return (a || b || c) ? 0 : g_indexMem; }
void CIndexBuffer::Unlock() { ++g_ibUnlocks; }
void CRangeCompressor::Decompress(const unsigned char* src, long count, long size, void* dest)
{
    int k = g_decomp++ ? 1 : 0;
    g_decCount[k] = count; g_decSize[k] = size; g_decDest[k] = dest; g_decFirst[k] = src[0];
    if (dest != g_indexMem) memcpy(dest, g_vertexPayload, g_vertexPayloadLen);   // the uncompressed vertex records
}
template<> CArray<unsigned char>::CArray(unsigned int n) : std::vector<unsigned char>()
{ _M_start = (unsigned char*)malloc(n ? n : 1); _M_finish = _M_end_of_storage._M_data = _M_start + n; }
namespace std {
template<> void vector<unsigned char>::_M_fill_insert(iterator pos, size_type n, const unsigned char& x)
{
    if (pos != _M_finish || !n) return;
    size_type old = size(); _M_start = (unsigned char*)realloc(_M_start, old + n); memset(_M_start + old, x, n);
    _M_finish = _M_end_of_storage._M_data = _M_start + old + n;
}
}
void FABLE_FASTCALL CLandscapeBackgroundPatch::SetTargetVertexNormal(CTVertexLandscapeBackground& v, unsigned long normal)
{ g_normalSeen[g_normals++ & 3] = normal; v.NormalX = (float)(normal & 0xff); }
bool CPatchTesselationEdgeStrip::Load(CDataInputStream& stream, CMovableResource* owner)
{ g_edgeStream = &stream; g_edgeOwner = owner; return ++g_edges != g_failEdgeAt; }
void* FABLE_FASTCALL CEngineWaterBackgroundSubPatch::operator new(unsigned int size, CMovableResource* owner)
{ ++g_news; g_newSize = size; g_newOwner = owner; return g_failNew ? 0 : g_water.get(); }
bool CEngineWaterBackgroundSubPatch::Load(CDataInputStream& stream, unsigned short width, unsigned short height, long world_x, long world_y,
                                          float min_z, float max_z)
{
    ++g_waterLoads; g_waterStream = &stream; g_waterW = width; g_waterH = height; g_waterX = world_x; g_waterY = world_y;
    g_waterMin = min_z; g_waterMax = max_z; return !g_failWaterLoad;
}

struct RawStream {                                   // the CDataInputStream / CMemoryDataInputStream layout (0x1C)
    void*                Vptr;                       // +0x00
    unsigned long        StreamPos;                  // +0x04
    long                 StreamSize;                 // +0x08
    const unsigned char* CurrentSourcePtr;           // +0x0c
    unsigned long        SourceChunkStreamPos;       // +0x10
    long                 SourceChunkBytesRemaining;  // +0x14
    const unsigned char* StreamSource;               // +0x18
    RawStream* Ctor(const void* data, unsigned long size);
    void Dtor();
    RawStream* WaterCtor(const CEngineLandscapeMap* map);
};
RawStream* RawStream::Ctor(const void* data, unsigned long size)
{
    ++g_subCtors; Vptr = 0; StreamPos = 0; StreamSize = (long)size; CurrentSourcePtr = (const unsigned char*)data; SourceChunkStreamPos = 0;
    SourceChunkBytesRemaining = (long)size; StreamSource = (const unsigned char*)data; return this;
}
void RawStream::Dtor() { ++g_subDtors; }
RawStream* RawStream::WaterCtor(const CEngineLandscapeMap* map) { ++g_waterCtors; g_waterMap = map; return this; }
#pragma comment(linker, "/alternatename:??0CMemoryDataInputStream@@QAE@PBXK@Z=?Ctor@RawStream@@QAEPAU1@PBXK@Z")
#pragma comment(linker, "/alternatename:??1CDataStream@@UAE@XZ=?Dtor@RawStream@@QAEXXZ")
#pragma comment(linker, "/alternatename:??0CEngineWaterBackgroundSubPatch@@QAE@PBVCEngineLandscapeMap@@@Z=?WaterCtor@RawStream@@QAEPAU1@PBVCEngineLandscapeMap@@@Z")

static unsigned char g_buf[256]; static unsigned char* g_p;
template<class T> static void Put(T v) { memcpy(g_p, &v, sizeof(T)); g_p += sizeof(T); }
static void PutBytes(int n, unsigned char first) { for (int i = 0; i < n; ++i) *g_p++ = (unsigned char)(first + i); }
static void Open(RawStream& s, bool overflow_all)
{
    s.Vptr = 0; s.StreamPos = 0; s.StreamSize = (long)(g_p - g_buf); s.CurrentSourcePtr = g_buf; s.SourceChunkStreamPos = 0;
    s.SourceChunkBytesRemaining = overflow_all ? 0 : s.StreamSize; s.StreamSource = g_buf;
}
static void Reset()
{
    g_failTexture = g_failVb = g_failIb = g_failNew = g_failWaterLoad = false; g_failEdgeAt = 0;
    g_init = g_bestAlpha = g_texCalls = g_texLoads = g_vbCalls = g_ibCalls = g_vbLocks = g_vbUnlocks = g_ibLocks = g_ibUnlocks = g_decomp = 0;
    g_normals = g_subCtors = g_subDtors = g_edges = g_news = g_waterCtors = g_waterLoads = g_overflows = 0;
    g_initFormat = g_bestUsage = g_texLevels = g_texUsage = g_ibUsageSeen = 0; g_texW = g_texH = 0; g_vbCount = g_vbStride = g_ibCount = 0;
    memset(g_vertexMem, 0, sizeof(g_vertexMem)); g_p = g_buf; g_newSize = 0; g_owner = g_edgeStream = g_edgeOwner = g_newOwner = 0;
    g_waterMap = g_waterStream = 0;
}
// header: Width, Height, MapX, MapY, water-only, LOD band
static void PutHeader(unsigned short w, unsigned short h, unsigned short mx, unsigned short my, unsigned char water_only, unsigned char lod)
{ Put(w); Put(h); Put(mx); Put(my); Put(water_only); Put(lod); }
// land block up to the vertex records: counts, texture extents, DXT flag, compressed vertex block
static void PutLand(unsigned short polys, unsigned short verts, unsigned char tw, unsigned char th, unsigned char dxt, long comp)
{ Put(polys); Put(verts); Put(tw); Put(th); Put(dxt); Put(comp); PutBytes((int)comp, 0x40); }
static void PrepareVertices(int n)
{
    unsigned char* save = g_p; g_p = g_vertexPayload;
    for (int i = 0; i < n; ++i) {
        Put((unsigned short)(100 + i)); Put((unsigned short)(200 + i)); Put(1.5f + i); Put((unsigned long)(0xABC00 + i));
        Put((unsigned short)(0x10 + i)); Put((unsigned short)(0x20 + i));
    }
    g_vertexPayloadLen = (long)(g_p - g_vertexPayload); g_p = save;
}

int main()
{
    if (sizeof(RawStream) != 0x1C || sizeof(CMemoryDataInputStream) != 0x1C || sizeof(CTVertexLandscapeBackground) != 0x18) { printf("LANDSCAPE_BACKGROUND_PATCH_LOAD_TEST FAIL 100\n"); return 1; }
    CEngineLandscapeRenderer* renderer = g_renderer.get(); memset(renderer, 0, sizeof(*renderer));
    renderer->MemoryManager = g_manager.get(); renderer->MeshBuilder.SharedIndexBuffers[3][5] = g_sharedIb.get();
    NEngineInternal::GPLandscapeRenderer = renderer;
    static Store<CDisplayManager> display; static Store<CEngineResourceManager> resources;
    NEngineInternal::GPDisplayManager = display.get(); NEngineInternal::GPResourceManager = resources.get();
    static Store<CEngineMap> emap; memset(emap.get(), 0, sizeof(CEngineMap)); emap.get()->WorldPosX = 1000; emap.get()->WorldPosY = 2000;
    static CEngineLandscapeMap lmap; memset(&lmap, 0, sizeof(lmap)); lmap.Map = emap.get();
    static Store<CLandscapeBackgroundTreeNode> tree; memset(tree.get(), 0, sizeof(CLandscapeBackgroundTreeNode)); tree.get()->Map = &lmap;
    static Store<CLandscapeBackgroundPatch> store; CLandscapeBackgroundPatch* patch = store.get();
    RawStream in;

    // 1: full land patch: DXT1 texture, own index buffer (compressed index block 6 > vertex block 4: resize grows), water sub-patch
    Reset(); memset(patch, 0, sizeof(*patch)); patch->Parent = tree.get(); PrepareVertices(2);
    PutHeader(16, 8, 32, 48, 0, 2); PutLand(5, 2, 64, 32, 1, 4); Put((long)6); PutBytes(6, 0x70);
    Put((unsigned char)1); Open(in, false);
    CHECK(1, patch->Load(*(CDataInputStream*)&in, 1.25f, 9.5f));
    CHECK(2, patch->Width == 16 && patch->Height == 8 && patch->MapX == 32 && patch->MapY == 48 && !patch->WaterOnlyPatch && patch->LODBand == 2);
    CHECK(3, patch->MinZ == 1.25f && patch->MaxZ == 9.5f && patch->PolyCountIncDegenerates == 5 && patch->VertexCount == 2);
    CHECK(4, patch->TextureWidthNeeded == 64 && patch->TextureHeightNeeded == 32 && g_init == 1 && (g_initFormat & 0xffffff) == 0x545844 &&
             g_bestAlpha == 0 && (g_initFormat >> 24) == 7);
    CHECK(5, g_texCalls == 1 && g_owner == patch && g_texW == 64 && g_texH == 32 && g_texLevels == 1 && (g_texUsage & 0xff) == 0 && !g_texDynamic &&
             g_texLoads == 1 && patch->Texture == g_texture.get());
    CHECK(6, g_vbCalls == 1 && g_vbType == VERTEX_NULL && g_vbCount == 2 && g_vbStride == 0x18 && (g_texUsage >> 8) == 17 && patch->VertexBuffer == g_vb.get());
    CHECK(7, g_decomp == 2 && g_decCount[0] == 2 && g_decSize[0] == 16 && g_decFirst[0] == 0x40 && g_subCtors == 1 && g_subDtors == 1);
    CTVertexLandscapeBackground* v = (CTVertexLandscapeBackground*)g_vertexMem;
    CHECK(8, v[0].X == 100 && v[0].Y == 200 && v[0].Z == 1.5f && v[1].X == 101 && v[1].Y == 201 && v[1].Z == 2.5f);
    CHECK(9, g_normals == 2 && g_normalSeen[0] == 0xABC00 && g_normalSeen[1] == 0xABC01 && v[1].NormalX == 1.0f);
    CHECK(10, v[0].U1 == 0x10 && v[0].V1 == 0x20 && v[1].U1 == 0x11 && v[1].V1 == 0x21 && g_vbLocks == 1 && g_vbUnlocks == 1);
    CHECK(11, !patch->SharedIndexBuffer && g_ibCalls == 1 && g_ibCount == 30 && g_ibUsageSeen == 19 && g_ibFormat == IB_FORMAT_16 &&
              g_ibPrim == PT_TRIANGLE_LIST && patch->IndexBuffer == g_ib.get());
    CHECK(12, g_ibLocks == 1 && g_ibUnlocks == 1 && g_decCount[1] == 15 && g_decSize[1] == 2 && g_decDest[1] == g_indexMem && g_decFirst[1] == 0x70);
    CHECK(13, g_edges == 4 && g_edgeStream == &in && g_edgeOwner == patch && in.StreamPos == (unsigned long)in.StreamSize && g_overflows == 0);
    CHECK(14, g_news == 1 && g_newSize == 0x60 && g_newOwner == patch && g_waterCtors == 1 && g_waterMap == &lmap && patch->WaterSubPatch == g_water.get());
    CHECK(15, g_waterLoads == 1 && g_waterStream == &in && g_waterW == 16 && g_waterH == 8 && g_waterX == 1032 && g_waterY == 2048 &&
              g_waterMin == 1.25f && g_waterMax == 9.5f);

    // 2: water-only patch, no water: only the header, the edge strips and the flag are read; every read through the chunk overflow
    Reset(); memset(patch, 0, sizeof(*patch)); patch->Parent = tree.get();
    PutHeader(4, 4, 1, 2, 1, 3); Put((unsigned char)0); Open(in, true);
    CHECK(20, patch->Load(*(CDataInputStream*)&in, 0.0f, 1.0f));
    CHECK(21, patch->WaterOnlyPatch && patch->LODBand == 3 && g_texCalls == 0 && g_vbCalls == 0 && g_edges == 4 && g_news == 0 && g_overflows == 7);
    CHECK(22, in.StreamPos == 11 && patch->Texture == 0 && patch->IndexBuffer == 0 && patch->WaterSubPatch == 0);

    // 3: best-alpha texture, LOD band 1: the renderer's shared index buffer [Width][Height], no index allocation or second decompress
    Reset(); memset(patch, 0, sizeof(*patch)); patch->Parent = tree.get(); PrepareVertices(1);
    PutHeader(3, 5, 0, 0, 0, 1); PutLand(2, 1, 8, 8, 0, 3); Put((unsigned char)0); Open(in, false);
    CHECK(30, patch->Load(*(CDataInputStream*)&in, 2.0f, 3.0f));
    CHECK(31, g_init == 0 && g_bestAlpha == 1 && g_bestUsage == 16 && (g_initFormat >> 24) == 9);
    CHECK(32, patch->SharedIndexBuffer && patch->IndexBuffer == g_sharedIb.get() && g_ibCalls == 0 && g_decomp == 1 && g_subDtors == 1);

    // 4: texture allocation fails: false before the texture load or any vertex work
    Reset(); memset(patch, 0, sizeof(*patch)); patch->Parent = tree.get(); g_failTexture = true;
    PutHeader(3, 5, 0, 0, 0, 1); PutLand(2, 1, 8, 8, 0, 3); Open(in, false);
    CHECK(40, !patch->Load(*(CDataInputStream*)&in, 0.0f, 0.0f));
    CHECK(41, g_texCalls == 1 && g_texLoads == 0 && g_vbCalls == 0 && g_edges == 0);

    // 5: vertex buffer allocation fails
    Reset(); memset(patch, 0, sizeof(*patch)); patch->Parent = tree.get(); g_failVb = true;
    PutHeader(3, 5, 0, 0, 0, 1); PutLand(2, 1, 8, 8, 0, 3); Open(in, false);
    CHECK(50, !patch->Load(*(CDataInputStream*)&in, 0.0f, 0.0f));
    CHECK(51, g_texLoads == 1 && g_vbCalls == 1 && g_decomp == 0 && g_subCtors == 0 && g_edges == 0);

    // 6: index buffer allocation fails: false after the vertex stream is destroyed, no index lock
    Reset(); memset(patch, 0, sizeof(*patch)); patch->Parent = tree.get(); g_failIb = true; PrepareVertices(1);
    PutHeader(3, 5, 0, 0, 0, 2); PutLand(2, 1, 8, 8, 0, 3); Open(in, false);
    CHECK(60, !patch->Load(*(CDataInputStream*)&in, 0.0f, 0.0f));
    CHECK(61, g_ibCalls == 1 && g_ibLocks == 0 && g_subCtors == 1 && g_subDtors == 1 && g_vbUnlocks == 1 && g_edges == 0);

    // 7: the third edge strip fails: false, the water flag is not read
    Reset(); memset(patch, 0, sizeof(*patch)); patch->Parent = tree.get(); g_failEdgeAt = 3;
    PutHeader(4, 4, 1, 2, 1, 3); Put((unsigned char)1); Open(in, false);
    CHECK(70, !patch->Load(*(CDataInputStream*)&in, 0.0f, 0.0f));
    CHECK(71, g_edges == 3 && g_news == 0 && in.StreamPos == 10);

    // 8: the water sub-patch new fails: no ctor, false
    Reset(); memset(patch, 0, sizeof(*patch)); patch->Parent = tree.get(); g_failNew = true;
    PutHeader(4, 4, 1, 2, 1, 3); Put((unsigned char)1); Open(in, false);
    CHECK(80, !patch->Load(*(CDataInputStream*)&in, 0.0f, 0.0f));
    CHECK(81, g_news == 1 && g_waterCtors == 0 && patch->WaterSubPatch == 0 && g_waterLoads == 0);

    // 9: the water sub-patch load fails: false, the sub-patch stays attached
    Reset(); memset(patch, 0, sizeof(*patch)); patch->Parent = tree.get(); g_failWaterLoad = true;
    PutHeader(4, 4, 1, 2, 1, 3); Put((unsigned char)1); Open(in, false);
    CHECK(90, !patch->Load(*(CDataInputStream*)&in, 0.5f, 0.75f));
    CHECK(91, g_waterLoads == 1 && patch->WaterSubPatch == g_water.get() && g_waterX == 1001 && g_waterY == 2002 && g_waterMax == 0.75f);

    if (g_fail) return 1;
    printf("LANDSCAPE_BACKGROUND_PATCH_LOAD_TEST PASS\n");
    return 0;
}
