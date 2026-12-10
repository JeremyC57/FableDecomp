// Behaviour test for CEngineLandscapePatch::LoadForegroundPatch (0x00BF3B60), compiled from the row itself over the shared headers.
// Checked: a patch that already has layer meshes returns SUCCESS untouched; an unfinished read returns LOADING after one
// BeginReadDataAutoAlloc(FilePos, FileDataSize, StaticMapLoadingPriority) and does not start a second one; a finished read is opened
// (GetData, FileDataSize), its two sizes read (in chunk and through ReadWithSrcChunkOverflow), the block decompressed into a temporary
// buffer of uncompressed + 3 bytes from the landscape virtual pool and the scratch buffer, the layer meshes created on the patch, loaded
// with the map's texture palette and chained, the fast-access ids allocated (4 bytes per counted id, owner = patch) and filled in list
// order, an old water patch deleted and the new one created from the stream offset, LoadingPatch reset and HasForegroundVB set; each
// FAILED exit (layer allocation, layer load with the layer deleted, id allocation, water allocation) keeps LoadingPatch, destroys both
// streams and the buffer, and every exit releases the by-value entry pointer exactly once.
// The streams are raw objects with the CMemoryDataInputStream layout whose vtable slot 2 is GetPosition; the CMemoryDataInputStream,
// CLandscapeLayerMesh and CWaterPatchMesh constructors and ~CDataStream are bound by /alternatename to recorders (their real bodies need
// the whole class vtables).
#include <new>
#include <stdio.h>
#include <string.h>
#define private public
#define protected public
#include "../src/compiled/00/bf/CEngineLandscapePatch_LoadForegroundPatch_00bf3b60.cpp"
#undef private
#undef protected

class CScratchBuffer { public: int Unused; };
CScratchBuffer GScratchBuffer;
long StaticMapLoadingPriority = 3;
namespace NEngineInternal { CEngineLandscapeRenderer* GPLandscapeRenderer; CEngineWaterRenderer* GPWaterRenderer; }

template <class T> CCountedPointer<T>& CCountedPointer<T>::operator=(const CCountedPointer& other)
{
    ShareData(other.Data, other.Info);
    return *this;
}

static unsigned char g_file[64], g_tempData[64], g_asyncObj[0x48], g_entryObj[0x10], g_map[0x60], g_renderer[0x700], g_manager[0x44], g_pool[0x464];
static unsigned char g_layerStore[4][0x4c], g_waterStore[2][0x20];
static bool g_finished;
static int g_begin, g_asyncDeletes, g_entryDeletes, g_getData, g_tempCtors, g_tempDtors, g_lzo, g_streamCtors, g_streamDtors, g_overflow,
    g_setPos, g_layerNew, g_layerCtor, g_layerLoad, g_layerDel, g_alloc, g_waterNew, g_waterCtor, g_waterDel;
static unsigned long g_beginOffset, g_beginSize, g_tempSize, g_lzoSeenOut, g_streamSize[2];
static long g_beginPriority, g_lzoLen, g_allocSize, g_chunkLimit, g_waterX, g_waterY;
static int g_failLayerNewAt, g_failLayerLoadAt;
static bool g_failAlloc, g_failWaterNew;
static const void* g_tempPool; static const void* g_tempScratch; static const void* g_lzoSrc; static const void* g_lzoDst;
static const void* g_streamData[2]; static const void* g_streamThis[2]; static const void* g_layerOwner; static const void* g_layerMap;
static const void* g_loadStream; static const void* g_loadPalette; static const void* g_allocOwner; static const void* g_waterOwner;
static const void* g_waterMap; static const void* g_waterStream; static const void* g_waterDeleted;
static unsigned short g_ids[8];
static long g_layerFg[4], g_layerBump[4];

static void FABLE_FASTCALL DeleteAsync(void*) { ++g_asyncDeletes; }
static void FABLE_FASTCALL DeleteEntry(void*) { ++g_entryDeletes; }

CCountedPointer<CBankFileAsyncData> CBankFileAsyncEntry::BeginReadDataAutoAlloc(unsigned long offset, unsigned long size, EThreadedFilePriority priority)
{
    ++g_begin; g_beginOffset = offset; g_beginSize = size; g_beginPriority = (long)priority;
    CCountedPointer<CBankFileAsyncData> result;
    result.Data = (CBankFileAsyncData*)g_asyncObj;
    result.Info = new CCPPointerInfo(1, DeleteAsync, g_asyncObj);
    return result;
}
bool CBankFileAsyncData::IsFinished() const { return g_finished; }
void* CBankFileAsyncData::GetData() { ++g_getData; return g_file; }

CTemporaryBuffer::CTemporaryBuffer(unsigned long size, CHandleBasedMemoryPool* pool, CScratchBuffer* scratch)
{ ++g_tempCtors; g_tempSize = size; g_tempPool = pool; g_tempScratch = scratch; Data = g_tempData; }
CTemporaryBuffer::~CTemporaryBuffer() { ++g_tempDtors; }

extern "C" int lzo1x_decompress_asm_fast(const unsigned char* src, unsigned long src_len, unsigned char* dst, unsigned long* dst_len, void* wrkmem)
{
    ++g_lzo; g_lzoSrc = src; g_lzoLen = (long)src_len; g_lzoDst = dst; g_lzoSeenOut = *dst_len;
    if (src) memcpy(dst, src, src_len);                  // the test's "compression" is a plain copy
    *dst_len = src_len;
    return wrkmem ? -1 : 0;
}

struct RawStream {                                       // the CMemoryDataInputStream layout (0x1C), vtable slot 2 = GetPosition
    virtual void Slot0() {}
    virtual void Slot1() {}
    virtual unsigned long GetPosition() const { return StreamPos; }
    unsigned long        StreamPos;                      // +0x04
    long                 StreamSize;                     // +0x08
    const unsigned char* CurrentSourcePtr;               // +0x0c
    unsigned long        SourceChunkStreamPos;           // +0x10
    long                 SourceChunkBytesRemaining;      // +0x14
    const unsigned char* StreamSource;                   // +0x18
};
struct Recorder {
    Recorder* StreamCtor(const void* data, unsigned long size);
    void StreamDtor();
    Recorder* LayerCtor(const CEngineLandscapeMap* map);
    Recorder* WaterCtor(const CEngineLandscapeMap* map, CDataInputStream& stream, C2DCoordI& offset);
};
Recorder* Recorder::StreamCtor(const void* data, unsigned long size)
{
    RawStream* s = new (this) RawStream;
    s->StreamPos = 0; s->StreamSize = (long)size; s->CurrentSourcePtr = (const unsigned char*)data; s->SourceChunkStreamPos = 0;
    s->SourceChunkBytesRemaining = g_chunkLimit < (long)size ? g_chunkLimit : (long)size; s->StreamSource = (const unsigned char*)data;
    if (g_streamCtors < 2) { g_streamThis[g_streamCtors] = this; g_streamData[g_streamCtors] = data; g_streamSize[g_streamCtors] = size; }
    ++g_streamCtors;
    return this;
}
void Recorder::StreamDtor() { ++g_streamDtors; }
void CDataInputStream::ReadWithSrcChunkOverflow(unsigned char* buffer, long size)
{
    RawStream* s = (RawStream*)this;
    ++g_overflow; memcpy(buffer, s->StreamSource + s->StreamPos, size); s->StreamPos += size; s->CurrentSourcePtr = s->StreamSource + s->StreamPos;
}
void CDataInputStream::SetPositionAssumeWithinSourceChunk(unsigned long pos)
{ ++g_setPos; CurrentSourcePtr += (long)(pos - StreamPos); SourceChunkBytesRemaining += (long)(StreamPos - pos); StreamPos = pos; }

struct RawLayer { virtual void* Delete(unsigned int flags) { ++g_layerDel; return flags == 1 ? this : 0; } };
struct RawWater { virtual void* Delete(unsigned int flags) { ++g_waterDel; g_waterDeleted = flags == 1 ? this : 0; return this; } };
void* FABLE_FASTCALL CLandscapeLayerMesh::operator new(unsigned int size, CMovableResource* owner)
{
    int index = g_layerNew++; g_layerOwner = owner;
    if (size != 0x4c || index == g_failLayerNewAt) return 0;
    memset(g_layerStore[index], 0, 0x4c);
    return g_layerStore[index];
}
Recorder* Recorder::LayerCtor(const CEngineLandscapeMap* map) { ++g_layerCtor; g_layerMap = map; new (this) RawLayer; return this; }
bool CLandscapeLayerMesh::LoadForeground(CDataInputStream& stream, CEngineTexturePalette& palette)
{
    int index = g_layerLoad++; g_loadStream = &stream; g_loadPalette = &palette;
    if (index == g_failLayerLoadAt) return false;
    ForegroundTextureIndex = g_layerFg[index]; BumpMapTextureIndex = g_layerBump[index];
    return true;
}
void* CEngineLandscapeMemoryManager::AllocVirtual(long size, CMovableResource* owner)
{ ++g_alloc; g_allocSize = size; g_allocOwner = owner; memset(g_ids, 0xEE, sizeof(g_ids)); return g_failAlloc ? 0 : (void*)g_ids; }
void* FABLE_FASTCALL CWaterPatchMesh::operator new(unsigned int size, CMovableResource* owner)
{ int index = g_waterNew++; g_waterOwner = owner; return (size != 0x20 || g_failWaterNew) ? 0 : (void*)g_waterStore[index & 1]; }
Recorder* Recorder::WaterCtor(const CEngineLandscapeMap* map, CDataInputStream& stream, C2DCoordI& offset)
{ ++g_waterCtor; g_waterMap = map; g_waterStream = &stream; g_waterX = offset.X; g_waterY = offset.Y; new (this) RawWater; return this; }
#pragma comment(linker, "/alternatename:??0CMemoryDataInputStream@@QAE@PBXK@Z=?StreamCtor@Recorder@@QAEPAU1@PBXK@Z")
#pragma comment(linker, "/alternatename:??1CDataStream@@UAE@XZ=?StreamDtor@Recorder@@QAEXXZ")
#pragma comment(linker, "/alternatename:??0CLandscapeLayerMesh@@QAE@PBVCEngineLandscapeMap@@@Z=?LayerCtor@Recorder@@QAEPAU1@PBVCEngineLandscapeMap@@@Z")
#pragma comment(linker, "/alternatename:??0CWaterPatchMesh@@QAE@PBVCEngineLandscapeMap@@AAVCDataInputStream@@AAVC2DCoordI@@@Z=?WaterCtor@Recorder@@QAEPAU1@PBVCEngineLandscapeMap@@AAVCDataInputStream@@AAVC2DCoordI@@@Z")

static unsigned char g_patchStore[72];
static CCPPointerInfo* g_entryInfo;
static CEngineLandscapePatch* Setup(int layers, bool water, long x, long y)
{
    g_begin = g_asyncDeletes = g_entryDeletes = g_getData = g_tempCtors = g_tempDtors = g_lzo = g_streamCtors = g_streamDtors = g_overflow = 0;
    g_setPos = g_layerNew = g_layerCtor = g_layerLoad = g_layerDel = g_alloc = g_waterNew = g_waterCtor = g_waterDel = 0;
    g_failLayerNewAt = g_failLayerLoadAt = -1; g_failAlloc = g_failWaterNew = false; g_finished = true; g_chunkLimit = 0x1000;
    g_waterDeleted = 0; g_waterX = g_waterY = 0; g_allocSize = -1;
    unsigned char block[16]; unsigned char* b = block;
    unsigned short n = (unsigned short)layers; memcpy(b, &n, 2); b += 2;
    *b++ = water ? 1 : 0;
    if (water) { memcpy(b, &x, 4); b += 4; memcpy(b, &y, 4); b += 4; }
    long size = (long)(b - block);
    memset(g_file, 0, sizeof(g_file)); memcpy(g_file, &size, 4); memcpy(g_file + 4, &size, 4); memcpy(g_file + 8, block, size);
    memset(g_renderer, 0, sizeof(g_renderer));
    CEngineLandscapeRenderer* renderer = (CEngineLandscapeRenderer*)g_renderer;
    renderer->MemoryManager = (CEngineLandscapeMemoryManager*)g_manager;
    ((CEngineLandscapeMemoryManager*)g_manager)->VirtualMemPool = (CMovableResourceMemoryPool*)g_pool;
    NEngineInternal::GPLandscapeRenderer = renderer; NEngineInternal::GPWaterRenderer = 0;
    memset(g_patchStore, 0, sizeof(g_patchStore));
    CEngineLandscapePatch* patch = (CEngineLandscapePatch*)g_patchStore;
    patch->Map = (CEngineLandscapeMap*)g_map; patch->FilePos = 0x1234; patch->FileDataSize = 8 + size;
    ((unsigned char*)patch)[0x3C] = 0x15;
    return patch;
}
static LS_LOADING_STATUS Run(CEngineLandscapePatch* patch)
{
    CCountedPointer<CBankFileAsyncEntry> entry;
    entry.Data = (CBankFileAsyncEntry*)g_entryObj;
    entry.Info = g_entryInfo = new CCPPointerInfo(1, DeleteEntry, g_entryObj);
    int deletes = g_entryDeletes;
    LS_LOADING_STATUS status = patch->LoadForegroundPatch(entry);
    if (g_entryInfo->RefCount != 1 || g_entryDeletes != deletes) status = (LS_LOADING_STATUS)99;   // the by-value copy released exactly once
    return status;
}
static int Fail(int n) { printf("LANDSCAPE_PATCH_LOAD_FOREGROUND_TEST FAIL %d\n", n); return 1; }
static bool Cleaned(int streams) { return g_streamCtors == streams && g_streamDtors == streams && g_tempCtors == g_tempDtors; }

int main()
{
    if (sizeof(RawStream) != 0x1C || sizeof(CMemoryDataInputStream) != 0x1C || sizeof(CTemporaryBuffer) != 0x18) return Fail(100);
    CEngineLandscapePatch* p;
    // 1: layer meshes already there
    p = Setup(1, false, 0, 0); p->LayerMeshList = (CLandscapeLayerMesh*)g_layerStore[3];
    if (Run(p) != LS_LOADING_STATUS_SUCCESS || g_begin || g_streamCtors || g_alloc || ((unsigned char*)p)[0x3C] != 0x15) return Fail(1);
    // 2: read not finished: one BeginReadDataAutoAlloc, LOADING; a second call starts no second read
    p = Setup(1, false, 0, 0); g_finished = false;
    if (Run(p) != LS_LOADING_STATUS_LOADING || g_begin != 1 || g_beginOffset != 0x1234 || g_beginSize != 11 || g_beginPriority != 3) return Fail(2);
    if (p->LoadingPatch.Data != (CBankFileAsyncData*)g_asyncObj || p->LoadingPatch.Info->RefCount != 1 || g_asyncDeletes || g_streamCtors) return Fail(3);
    if (Run(p) != LS_LOADING_STATUS_LOADING || g_begin != 1 || g_streamCtors || g_getData) return Fail(4);
    // 3: the read finishes on the same patch: two layers, three ids, no water
    g_finished = true; g_layerFg[0] = 5; g_layerBump[0] = 0; g_layerFg[1] = 3; g_layerBump[1] = 7;
    {
        long size = 3; unsigned short n = 2;
        memcpy(g_file, &size, 4); memcpy(g_file + 4, &size, 4); memcpy(g_file + 8, &n, 2); g_file[10] = 0;
    }
    if (Run(p) != LS_LOADING_STATUS_SUCCESS || g_begin != 1 || g_getData != 1) return Fail(5);
    if (g_streamData[0] != g_file || g_streamSize[0] != 11 || g_overflow) return Fail(6);
    if (g_tempCtors != 1 || g_tempSize != 6 || g_tempPool != g_pool || g_tempScratch != &GScratchBuffer) return Fail(7);
    if (g_lzo != 1 || g_lzoSrc != g_file + 8 || g_lzoLen != 3 || g_lzoDst != g_tempData || g_lzoSeenOut != 6 || g_setPos != 1) return Fail(8);
    if (g_streamData[1] != g_tempData || g_streamSize[1] != 3) return Fail(9);
    if (g_layerNew != 2 || g_layerCtor != 2 || g_layerOwner != p || g_layerMap != g_map || g_layerLoad != 2) return Fail(10);
    if (g_loadStream != g_streamThis[1] || g_loadPalette != g_map + 0x40 || g_layerDel) return Fail(11);
    if (p->LayerMeshList != (CLandscapeLayerMesh*)g_layerStore[0] || p->LayerMeshList->Next != (CLandscapeLayerMesh*)g_layerStore[1]
        || p->LayerMeshList->Next->Next != 0) return Fail(12);
    if (p->FastAccessTextureIDCount != 3 || g_alloc != 1 || g_allocSize != 12 || g_allocOwner != p || p->FastAccessTextureIDs != g_ids) return Fail(13);
    if (g_ids[0] != 5 || g_ids[1] != 3 || g_ids[2] != 7 || g_ids[3] != 0xEEEE) return Fail(14);
    if (p->LoadingPatch.Data != 0 || p->LoadingPatch.Info != 0 || g_asyncDeletes != 1) return Fail(15);
    if (((unsigned char*)p)[0x3C] != 0x17 || p->WaterPatch != 0 || g_waterNew || !Cleaned(2)) return Fail(16);
    // 4: no layers, water over an old water patch; every read through the chunk overflow
    p = Setup(0, true, -7, 0x12345); g_chunkLimit = 0;
    new (g_waterStore[1]) RawWater; p->WaterPatch = (CWaterPatchMesh*)g_waterStore[1];
    if (Run(p) != LS_LOADING_STATUS_SUCCESS || g_overflow != 6 || g_tempSize != 14 || g_lzoLen != 11) return Fail(17);
    if (g_layerNew || g_alloc != 1 || g_allocSize != 0 || p->FastAccessTextureIDCount != 0 || p->LayerMeshList != 0) return Fail(18);
    if (g_waterDel != 1 || g_waterDeleted != g_waterStore[1]) return Fail(19);
    if (g_waterNew != 1 || g_waterOwner != p || g_waterCtor != 1 || g_waterMap != g_map || g_waterStream != g_streamThis[1]) return Fail(20);
    if (g_waterX != -7 || g_waterY != 0x12345 || p->WaterPatch != (CWaterPatchMesh*)g_waterStore[0]) return Fail(21);
    if (((unsigned char*)p)[0x3C] != 0x17 || g_asyncDeletes != 1 || !Cleaned(2)) return Fail(22);
    // 5: the second layer cannot be allocated
    p = Setup(2, false, 0, 0); g_failLayerNewAt = 1; g_layerFg[0] = 1; g_layerBump[0] = 1;
    if (Run(p) != LS_LOADING_STATUS_FAILED || g_layerNew != 2 || g_layerCtor != 1 || g_layerLoad != 1 || g_layerDel || g_alloc) return Fail(23);
    if (p->LayerMeshList != (CLandscapeLayerMesh*)g_layerStore[0] || p->FastAccessTextureIDCount != 2) return Fail(24);
    if (p->LoadingPatch.Data == 0 || g_asyncDeletes || ((unsigned char*)p)[0x3C] != 0x15 || !Cleaned(2)) return Fail(25);
    // 6: the first layer fails to load: it is deleted
    p = Setup(2, false, 0, 0); g_failLayerLoadAt = 0;
    if (Run(p) != LS_LOADING_STATUS_FAILED || g_layerNew != 1 || g_layerLoad != 1 || g_layerDel != 1 || g_alloc || p->LayerMeshList != 0) return Fail(26);
    if (p->LoadingPatch.Data == 0 || g_asyncDeletes || !Cleaned(2)) return Fail(27);
    // 7: the id block cannot be allocated
    p = Setup(1, true, 1, 2); g_layerFg[0] = 0; g_layerBump[0] = 9; g_failAlloc = true;
    if (Run(p) != LS_LOADING_STATUS_FAILED || g_alloc != 1 || g_allocSize != 4 || p->FastAccessTextureIDs != 0 || g_waterNew) return Fail(28);
    if (p->LoadingPatch.Data == 0 || g_asyncDeletes || g_layerDel || ((unsigned char*)p)[0x3C] != 0x15 || !Cleaned(2)) return Fail(29);
    // 8: the water patch cannot be allocated
    p = Setup(1, true, 1, 2); g_layerFg[0] = 4; g_layerBump[0] = 0; g_failWaterNew = true;
    if (Run(p) != LS_LOADING_STATUS_FAILED || g_alloc != 1 || g_ids[0] != 4 || g_waterNew != 1 || g_waterCtor || p->WaterPatch != 0) return Fail(30);
    if (p->LoadingPatch.Data == 0 || g_asyncDeletes || ((unsigned char*)p)[0x3C] != 0x15 || !Cleaned(2)) return Fail(31);
    printf("LANDSCAPE_PATCH_LOAD_FOREGROUND_TEST PASS\n");
    return 0;
}
