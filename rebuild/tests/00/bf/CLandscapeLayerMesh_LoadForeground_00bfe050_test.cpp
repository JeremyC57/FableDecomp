// Behaviour test for CLandscapeLayerMesh::LoadForeground (0x00BFE050), compiled from the row itself over the shared headers.
// Checked: the layer header fields are read in order (VertexCount, PolyCountIncDegenerates, MappingDirection, three palette-mapped texture
// indices, UsesSharedIndexBuffer, MinTextureMipMap, MinBumpMapMipMap, SelfIllumination); the palette maps an index through its entry table
// unless it is the retail version; the vertex buffer is allocated from the landscape memory manager (owner = layer, vertex type 0, count,
// stride 0x18, the resource manager's usage), locked, filled (X, Y, Z, SetTargetVertexNormal(vertex, packed normal), Blend, CliffLookupU,
// CliffLookupV) and unlocked; the three textures come from bank 0 (index 0 or out of range gives null); a shared layer takes the
// renderer's 16x16 shared index buffer, any other allocates (owner, (polys + 2) * 2 bytes, usage, 16-bit, triangle strip), locks it,
// reads the indices and unlocks; a failed vertex or index allocation returns false. Reads cross the source chunk through
// ReadWithSrcChunkOverflow in one case.
// The stream is a raw object with the CDataInputStream layout; the renderer, resource manager, memory manager, graphic bank and buffers
// are raw memory laid out as retail reads them.
#include <stdio.h>
#include <string.h>
#define private public
#define protected public
#include "../src/compiled/00/bf/CLandscapeLayerMesh_LoadForeground_00bfe050.cpp"
#undef private
#undef protected

namespace NEngineInternal { CEngineLandscapeRenderer* GPLandscapeRenderer; CEngineResourceManager* GPResourceManager; }

static unsigned char g_renderer[0x6b4], g_resource[0x31e0], g_manager[0x80], g_bank[0x200], g_vbObj[0x40], g_ibObj[0x20], g_sharedIb[0x20];
static unsigned char g_entries[3][0x2c];
static unsigned char g_frames[3][4];
static CTVertexLandscapeForeground g_vertices[4];
static unsigned char g_indices[64];
static unsigned char g_layerStore[0x4c];
static unsigned long g_paletteRaw[16];                  // 8 CPaletteEntry {Index, CCharString Name} records, raw (no CCharString built)
static bool g_failVb, g_failIb;
static int g_vbAlloc, g_vbLock, g_vbUnlock, g_ibAlloc, g_ibLock, g_ibUnlock, g_normalCalls, g_overflow;
static const void* g_vbOwner; static long g_vbType, g_vbCount, g_vbStride; static unsigned long g_vbUsage;
static const void* g_ibOwner; static long g_ibBytes; static unsigned long g_ibUsage; static long g_ibFormat, g_ibType;
static const void* g_normalThis; static const void* g_normalVertex[4]; static unsigned long g_normalValue[4];

unsigned long CEngineResourceManager::GetVertexBufferUsage() { return 0x208; }
unsigned long CEngineResourceManager::GetIndexBufferUsage() { return 0x308; }
CVertexBufferWin32* CEngineLandscapeMemoryManager::AllocateVertexBuffer(CMovableResource* owner, EVertexType type, long count, long stride, unsigned long usage)
{
    ++g_vbAlloc; g_vbOwner = owner; g_vbType = (long)type; g_vbCount = count; g_vbStride = stride; g_vbUsage = usage;
    return g_failVb ? 0 : (CVertexBufferWin32*)g_vbObj;
}
CIndexBuffer* CEngineLandscapeMemoryManager::AllocateIndexBuffer(CMovableResource* owner, long count, unsigned long usage, EIndexBufferFormat format, EPrimitiveType type)
{
    ++g_ibAlloc; g_ibOwner = owner; g_ibBytes = count; g_ibUsage = usage; g_ibFormat = (long)format; g_ibType = (long)type;
    return g_failIb ? 0 : (CIndexBuffer*)g_ibObj;
}
unsigned char* CVertexBufferBase::Lock(unsigned long, unsigned long, unsigned long) { ++g_vbLock; return (unsigned char*)g_vertices; }
void CVertexBufferBase::Unlock() { ++g_vbUnlock; }
unsigned char* CIndexBuffer::Lock(unsigned long, unsigned long, unsigned long) { ++g_ibLock; return g_indices; }
void CIndexBuffer::Unlock() { ++g_ibUnlock; }
void CLandscapeLayerMesh::SetTargetVertexNormal(CTVertexLandscapeForeground& vertex, unsigned long packed_normal)
{
    if (g_normalCalls < 4) { g_normalVertex[g_normalCalls] = &vertex; g_normalValue[g_normalCalls] = packed_normal; }
    ++g_normalCalls; g_normalThis = this;
}

struct RawStream {                                       // the CDataInputStream layout (0x18)
    virtual void Slot0() {}
    unsigned long        StreamPos;                      // +0x04
    long                 StreamSize;                     // +0x08
    const unsigned char* CurrentSourcePtr;               // +0x0c
    unsigned long        SourceChunkStreamPos;           // +0x10
    long                 SourceChunkBytesRemaining;      // +0x14
};
static const unsigned char* g_source;
void CDataInputStream::ReadWithSrcChunkOverflow(unsigned char* buffer, long size)
{
    RawStream* s = (RawStream*)this;
    ++g_overflow; memcpy(buffer, g_source + s->StreamPos, size); s->StreamPos += size; s->CurrentSourcePtr = g_source + s->StreamPos;
}

static unsigned char g_data[256];
static int g_len;
static void Put(const void* p, int n) { memcpy(g_data + g_len, p, n); g_len += n; }
static void U8(unsigned char v) { Put(&v, 1); }
static void U16(unsigned short v) { Put(&v, 2); }
static void U32(unsigned long v) { Put(&v, 4); }
static void F32(float v) { Put(&v, 4); }

static void Build(unsigned short vcount, unsigned short polys, unsigned long fg, unsigned long bg, unsigned long bump, unsigned char shared)
{
    g_len = 0;
    U16(vcount); U16(polys); U8(3); U32(fg); U32(bg); U32(bump); U8(shared); U32((unsigned long)-2); U32(7); F32(0.75f);
    for (int i = 0; i < vcount; ++i) {
        U16((unsigned short)(100 + i)); U16((unsigned short)(200 + i)); F32(1.5f * (i + 1)); U32(0x12340000u + i);
        U8((unsigned char)(10 + i)); U8((unsigned char)(20 + i)); U8((unsigned char)(30 + i));
    }
    if (!shared)
        for (int k = 0; k < (polys + 2) * 2; ++k) U8((unsigned char)(0x80 + k));
}
static RawStream g_stream;
static void Reset(long chunk)
{
    memset(&g_stream, 0, sizeof(g_stream));
    g_source = g_data; g_stream.StreamSize = g_len; g_stream.CurrentSourcePtr = g_data; g_stream.SourceChunkBytesRemaining = chunk < g_len ? chunk : g_len;
    memset(g_layerStore, 0xcd, sizeof(g_layerStore)); memset(g_vertices, 0, sizeof(g_vertices)); memset(g_indices, 0, sizeof(g_indices));
    g_failVb = g_failIb = false;
    g_vbAlloc = g_vbLock = g_vbUnlock = g_ibAlloc = g_ibLock = g_ibUnlock = g_normalCalls = g_overflow = 0;
}
static int Fail(int n) { printf("LANDSCAPE_LAYER_MESH_LOAD_FOREGROUND_TEST FAIL %d\n", n); return 1; }

int main()
{
    NEngineInternal::GPLandscapeRenderer = (CEngineLandscapeRenderer*)g_renderer;
    NEngineInternal::GPResourceManager = (CEngineResourceManager*)g_resource;
    *(void**)(g_renderer + 0x6b0) = g_manager;
    *(void**)(g_renderer + 0x494) = g_sharedIb;
    *(void**)(g_resource + 0x954) = g_bank;
    *(void**)(g_bank + 0x1e0) = g_entries;
    *(void**)(g_bank + 0x1e4) = g_entries[3];
    for (int e = 0; e < 3; ++e) *(void**)(g_entries[e] + 0x28) = g_frames[e];
    for (int p = 0; p < 8; ++p) g_paletteRaw[2 * p] = 100 + p;
    CEngineTexturePalette::CPaletteEntry* entries = (CEngineTexturePalette::CPaletteEntry*)g_paletteRaw;
    CEngineTexturePalette palette;
    memset(&palette, 0, sizeof(palette));
    palette.Palette._M_start = entries; palette.Palette._M_finish = entries + 8; palette.Palette._M_end_of_storage = entries + 8;
    CLandscapeLayerMesh* layer = (CLandscapeLayerMesh*)g_layerStore;
    CDataInputStream& stream = *(CDataInputStream*)&g_stream;

    // 1: retail palette, own index buffer, everything in the source chunk.
    palette.RetailVersion = true;
    Build(3, 4, 1, 0, 9, 0); Reset(1000);
    if (!layer->LoadForeground(stream, palette)) return Fail(1);
    if (layer->VertexCount != 3 || layer->PolyCountIncDegenerates != 4 || (long)layer->MappingDirection != 3) return Fail(2);
    if (layer->ForegroundTextureIndex != 1 || layer->BackgroundTextureIndex != 0 || layer->BumpMapTextureIndex != 9) return Fail(3);
    if (layer->UsesSharedIndexBuffer || layer->MinTextureMipMap != -2 || layer->MinBumpMapMipMap != 7 || layer->SelfIllumination != 0.75f) return Fail(4);
    if (g_vbAlloc != 1 || g_vbOwner != layer || g_vbType != 0 || g_vbCount != 3 || g_vbStride != 0x18 || g_vbUsage != 0x208) return Fail(5);
    if ((void*)layer->ForegroundVertexBuffer != g_vbObj || g_vbLock != 1 || g_vbUnlock != 1) return Fail(6);
    for (int i = 0; i < 3; ++i) {
        const CTVertexLandscapeForeground& v = g_vertices[i];
        if (v.X != 100 + i || v.Y != 200 + i || v.Z != 1.5f * (i + 1)) return Fail(7);
        if (v.Blend != 10 + i || v.CliffLookupU != 20 + i || v.CliffLookupV != 30 + i) return Fail(8);
        if (g_normalVertex[i] != &g_vertices[i] || g_normalValue[i] != 0x12340000u + i) return Fail(9);
    }
    if (g_normalCalls != 3 || g_normalThis != layer || g_vertices[3].X != 0) return Fail(10);
    if ((const void*)layer->ForegroundTexture != g_frames[1] || layer->BackgroundTexture != 0 || layer->BumpMap != 0) return Fail(11);
    if (g_ibAlloc != 1 || g_ibOwner != layer || g_ibBytes != 12 || g_ibUsage != 0x308 || g_ibFormat != 101 || g_ibType != 5) return Fail(12);
    if ((void*)layer->IndexBuffer != g_ibObj || g_ibLock != 1 || g_ibUnlock != 1) return Fail(13);
    for (int k = 0; k < 12; ++k) if (g_indices[k] != 0x80 + k) return Fail(14);
    if (g_indices[12] != 0 || g_stream.StreamPos != (unsigned long)g_len || g_overflow != 0) return Fail(15);

    // 2: mapped palette, shared index buffer: no index buffer allocated.
    palette.RetailVersion = false;
    Build(2, 6, 2, 1, 0, 1); Reset(1000);
    if (!layer->LoadForeground(stream, palette)) return Fail(16);
    if (layer->ForegroundTextureIndex != 102 || layer->BackgroundTextureIndex != 101 || layer->BumpMapTextureIndex != 100) return Fail(17);
    if (!layer->UsesSharedIndexBuffer || (void*)layer->IndexBuffer != g_sharedIb || g_ibAlloc != 0 || g_ibLock != 0) return Fail(18);
    if (layer->ForegroundTexture != 0 || layer->BackgroundTexture != 0 || layer->BumpMap != 0) return Fail(19);   // 100.. out of range
    if (g_vbUnlock != 1 || g_normalCalls != 2 || g_stream.StreamPos != (unsigned long)g_len) return Fail(20);

    // 3: textures in range through the retail palette, reads crossing the chunk end.
    palette.RetailVersion = true;
    Build(2, 1, 2, 1, 2, 0); Reset(7);
    if (!layer->LoadForeground(stream, palette)) return Fail(21);
    if ((const void*)layer->ForegroundTexture != g_frames[2] || (const void*)layer->BackgroundTexture != g_frames[1] ||
        (const void*)layer->BumpMap != g_frames[2]) return Fail(22);
    if (g_overflow == 0 || g_stream.StreamPos != (unsigned long)g_len || layer->MinBumpMapMipMap != 7) return Fail(23);
    if (g_vertices[1].X != 101 || g_vertices[1].CliffLookupV != 31 || g_indices[5] != 0x85 || g_ibBytes != 6) return Fail(24);

    // 4: vertex buffer allocation fails: false, nothing locked.
    Build(2, 1, 0, 0, 0, 0); Reset(1000); g_failVb = true;
    if (layer->LoadForeground(stream, palette) || layer->ForegroundVertexBuffer != 0 || g_vbLock != 0 || g_ibAlloc != 0) return Fail(25);

    // 5: index buffer allocation fails: false after the vertices were loaded and unlocked.
    Build(2, 1, 0, 0, 0, 0); Reset(1000); g_failIb = true;
    if (layer->LoadForeground(stream, palette) || layer->IndexBuffer != 0 || g_vbUnlock != 1 || g_ibLock != 0 || g_normalCalls != 2) return Fail(26);

    printf("LANDSCAPE_LAYER_MESH_LOAD_FOREGROUND_TEST PASS\n");
    return 0;
}
