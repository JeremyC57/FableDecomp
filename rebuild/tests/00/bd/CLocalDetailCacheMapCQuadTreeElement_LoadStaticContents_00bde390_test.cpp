// Behaviour test for CLocalDetailCacheMap::CQuadTreeElement::LoadStaticContents (0x00BDE390), compiled from the row itself.
// Checked: an element already loaded returns false and requests nothing; the first call requests its file block once (pos, size, not low
// priority) and returns true while the block is not in memory; once loaded it opens a memory stream at block data + OffsetIntoFileBlock
// (FileBlockSize - OffsetIntoFileBlock bytes), reads the group count, allocates each 0x38-byte group from the landscape memory manager
// (owner = the element) constructed with Map, CacheGroupIndex 0xFFFF and the rest zero, pushed on the list front, reads each group's
// header in list order, then four child flags (one read through ReadWithSrcChunkOverflow), each set flag allocating a 0x4C-byte child
// (ctor with Map, 0, 0, 0, 0) that loads its header; it then marks the element loaded, releases the request and destroys the stream.
// A failed allocation marks the element loaded, unloads it and returns false.
#include <stdio.h>
#include <string.h>
#define private public
#define protected public
#include "../src/compiled/00/bd/CLocalDetailCacheMapCQuadTreeElement_LoadStaticContents_00bde390.cpp"
#undef private
#undef protected

namespace NEngineInternal { CEngineLandscapeRenderer* GPLandscapeRenderer; }
typedef CLocalDetailCacheMap::CQuadTreeElement Element;
typedef CLocalDetailCacheMap::CObjectCacheGroupCollection Group;

static int g_addReq, g_release, g_isLoadedCalls, g_allocs, g_allocBudget, g_ctors, g_streamCtors, g_streamDtors, g_unloads, g_groupHeaders,
    g_childHeaders, g_overflow;
static long g_addPos, g_addSize, g_relPos, g_dataPos, g_streamSize, g_allocSizes[16];
static bool g_addLow, g_blockLoaded;
static const void* g_streamData;
static const void* g_allocOwner;
static Group* g_headerOrder[8];
static long g_childArgs[5];
static CLocalDetailCacheMap* g_childMap;
static unsigned char g_heap[16][0x60];
static long g_blockWords[16];

void CEngineStaticMapFileBlockManager::AddRequest(long block, long size, bool low) { ++g_addReq; g_addPos = block; g_addSize = size; g_addLow = low; }
void CEngineStaticMapFileBlockManager::ReleaseRequest(long block) { ++g_release; g_relPos = block; }
bool CEngineStaticMapFileBlockManager::IsBlockLoaded(long block) const { ++g_isLoadedCalls; return g_blockLoaded; }
const unsigned char* CEngineStaticMapFileBlockManager::GetBlockData(long block) const { g_dataPos = block; return (const unsigned char*)g_blockWords; }
void* CEngineLandscapeMemoryManager::AllocVirtual(long size, CMovableResource* owner)
{
    if (g_allocBudget-- <= 0) return 0;
    g_allocSizes[g_allocs] = size; g_allocOwner = owner; memset(g_heap[g_allocs], 0xCD, sizeof(g_heap[0])); return g_heap[g_allocs++];
}
static int g_frees;
void CEngineLandscapeMemoryManager::FreeVirtual(void*) { ++g_frees; }   // called by the operator delete of both classes; no path of this test frees an object
void CDataInputStream::ReadWithSrcChunkOverflow(unsigned char* buffer, long size) { ++g_overflow; memset(buffer, 0, size); buffer[0] = 1; StreamPos += size; }
bool CMovableResource::CanRelocateData(long) const { return true; }
unsigned long CMovableResource::Verify() const { return 0x7B; }
Group::~CObjectCacheGroupCollection() {}
void Group::RelocateData(long, void*, void*, long) {}
bool Group::CanRelocateData(long) const { return true; }
void Group::LoadHeader(CMemoryDataInputStream& stream) { g_headerOrder[g_groupHeaders++] = this; stream.ReadSLONG(); }
Element::CQuadTreeElement(CLocalDetailCacheMap* map, long x, long y, long w, long h)
{ ++g_ctors; g_childMap = map; g_childArgs[0] = x; g_childArgs[1] = y; g_childArgs[2] = w; g_childArgs[3] = h; ObjectCacheGroupCollections = 0; }
Element::~CQuadTreeElement() {}
void Element::RelocateData(long, void*, void*, long) {}
bool Element::CanRelocateData(long) const { return true; }
void Element::LoadHeader(CDataInputStream& stream) { ++g_childHeaders; stream.ReadSLONG(); }
void Element::UnloadStaticContents(CEngineStaticMapFileBlockManager*) { ++g_unloads; }

struct Recorder {
    unsigned long Vf, StreamPos; long StreamSize; const unsigned char* CurrentSourcePtr; unsigned long SourceChunkStreamPos;
    long SourceChunkBytesRemaining; const unsigned char* StreamSource;
    Recorder* Ctor(const void* data, unsigned long size);
    void Dtor();
};
Recorder* Recorder::Ctor(const void* data, unsigned long size)
{
    ++g_streamCtors; g_streamData = data; g_streamSize = (long)size; Vf = 0; StreamPos = 0; StreamSize = (long)size;
    CurrentSourcePtr = (const unsigned char*)data; SourceChunkStreamPos = 0; SourceChunkBytesRemaining = (long)size; StreamSource = CurrentSourcePtr;
    return this;
}
void Recorder::Dtor() { ++g_streamDtors; }
#pragma comment(linker, "/alternatename:??0CMemoryDataInputStream@@QAE@PBXK@Z=?Ctor@Recorder@@QAEPAU1@PBXK@Z")
#pragma comment(linker, "/alternatename:??1CDataStream@@UAE@XZ=?Dtor@Recorder@@QAEXXZ")

static unsigned char g_renderer[0x700], g_manager[0x80], g_elemMem[sizeof(Element)];
static CEngineStaticMapFileBlockManager* g_bm = (CEngineStaticMapFileBlockManager*)g_manager;
static int Fail(int n) { printf("00bde390_TEST FAIL %d\n", n); return 1; }
static void Reset()
{
    g_addReq = g_release = g_isLoadedCalls = g_allocs = g_ctors = g_streamCtors = g_streamDtors = g_unloads = g_groupHeaders = g_childHeaders = 0;
    g_overflow = 0; g_allocBudget = 100; g_blockLoaded = false; g_streamData = 0; g_allocOwner = 0;
}
static Element* NewElement(CLocalDetailCacheMap* map)
{
    memset(g_elemMem, 0, sizeof(g_elemMem));
    Element* e = (Element*)g_elemMem;
    e->Map = map; e->FileBlockPos = 0x300; e->FileBlockSize = 0x40 + 8 * 4; e->OffsetIntoFileBlock = 8;
    return e;
}

int main()
{
    if (sizeof(Group) != 0x38 || sizeof(Element) != 0x4C) return Fail(100);
    ((CEngineLandscapeRenderer*)g_renderer)->MemoryManager = (CEngineLandscapeMemoryManager*)g_manager;
    NEngineInternal::GPLandscapeRenderer = (CEngineLandscapeRenderer*)g_renderer;
    CLocalDetailCacheMap* map = (CLocalDetailCacheMap*)(g_renderer + 0x10);
    static unsigned char palette_mem[16];
    CLocalDetailCacheMap::CObjectTypeCollectionPalette* palette = (CLocalDetailCacheMap::CObjectTypeCollectionPalette*)palette_mem;

    // block words from OffsetIntoFileBlock (8 bytes = 2 words): count 2, two group headers, flags 1 0 0 1 with a header after each set one
    long words[] = { 0, 0, 2, 70, 71, 1, 90, 0, 0, 1, 91 };
    memcpy(g_blockWords, words, sizeof(words));

    Reset();
    Element* e = NewElement(map);
    e->StaticContentsLoaded = true;
    if (e->LoadStaticContents(g_bm, *palette) || g_addReq || g_isLoadedCalls) return Fail(1);

    Reset();
    e = NewElement(map);
    if (!e->LoadStaticContents(g_bm, *palette)) return Fail(2);
    if (g_addReq != 1 || g_addPos != 0x300 || g_addSize != 0x60 || g_addLow || !e->Loading || e->StaticContentsLoaded || g_streamCtors) return Fail(3);
    if (!e->LoadStaticContents(g_bm, *palette) || g_addReq != 1 || g_isLoadedCalls != 2) return Fail(4);

    g_blockLoaded = true;
    if (!e->LoadStaticContents(g_bm, *palette)) return Fail(5);
    if (g_streamCtors != 1 || g_streamDtors != 1 || g_streamData != (const unsigned char*)g_blockWords + 8 || g_streamSize != 0x58 || g_dataPos != 0x300) return Fail(6);
    if (g_allocs != 4 || g_allocSizes[0] != 0x38 || g_allocSizes[1] != 0x38 || g_allocSizes[2] != 0x4C || g_allocSizes[3] != 0x4C || g_allocOwner != e) return Fail(7);
    Group* g0 = (Group*)g_heap[0]; Group* g1 = (Group*)g_heap[1];
    if (e->ObjectCacheGroupCollections != g1 || g1->Next != g0 || g0->Next != 0) return Fail(8);
    if (g0->Map != map || g0->CacheGroupIndex != 0xFFFF || g0->PrimitiveTypeMask || g0->ObjectTypeCollections || g0->FileBlockPos || g0->FileBlockSize
        || g0->OffsetIntoFileBlock || g0->RenderUpdateNeeded || g0->Loading || g0->BoundingSphere.Radius != 0.0f) return Fail(9);
    if (g_groupHeaders != 2 || g_headerOrder[0] != g1 || g_headerOrder[1] != g0) return Fail(10);
    if (e->Children[0] != (Element*)g_heap[2] || e->Children[1] || e->Children[2] || e->Children[3] != (Element*)g_heap[3]) return Fail(11);
    if (g_ctors != 2 || g_childMap != map || g_childArgs[0] || g_childArgs[1] || g_childArgs[2] || g_childArgs[3] || g_childHeaders != 2) return Fail(12);
    if (!e->StaticContentsLoaded || e->Loading || g_release != 1 || g_relPos != 0x300 || g_unloads) return Fail(13);
    if (e->LoadStaticContents(g_bm, *palette)) return Fail(14);

    // group allocation failure: marked loaded, unloaded, false, stream destroyed
    Reset(); g_blockLoaded = true; g_allocBudget = 1;
    e = NewElement(map);
    if (e->LoadStaticContents(g_bm, *palette) || !e->StaticContentsLoaded || g_unloads != 1 || g_streamDtors != 1 || g_release) return Fail(15);

    // child allocation failure
    Reset(); g_blockLoaded = true; g_allocBudget = 2;
    e = NewElement(map);
    if (e->LoadStaticContents(g_bm, *palette) || g_unloads != 1 || g_ctors != 0 || e->Children[0] != 0 || g_groupHeaders != 2) return Fail(16);

    // a child flag read through ReadWithSrcChunkOverflow (stream ends early): the stub supplies 1, so a child is created (its header read overflows too)
    Reset(); g_blockLoaded = true;
    e = NewElement(map); e->FileBlockSize = 8 + 4 * 4;      // count 0 + three flags in the chunk, the fourth overflows
    long w2[] = { 0, 0, 0, 0, 0, 0, 7 };
    memcpy(g_blockWords, w2, sizeof(w2));
    if (!e->LoadStaticContents(g_bm, *palette) || g_overflow != 2 || e->Children[3] == 0 || e->Children[0] || g_allocs != 1) return Fail(17);

    if (g_frees) return Fail(18);
    printf("00bde390_TEST PASS\n");
    return 0;
}
