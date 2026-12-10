// Behaviour test for CLandscapeBackgroundPatch::LoadCompressed (0x00BE8920), compiled from the row itself over the shared headers: the two
// size reads (in-chunk and through ReadWithSrcChunkOverflow), the temporary buffer (uncompressed + 3 bytes, the landscape memory manager's
// virtual pool, the scratch buffer), the decompression call (ReadConstData source, compressed size, buffer, output size seeded with
// uncompressed + 3, no work memory), the sub-stream over the buffer (uncompressed size) handed to Load with minz / maxz, Load's result
// returned, both locals destroyed; a non-positive or out-of-range compressed size gives a null source and no reposition.
// The input stream is a raw object with the CDataInputStream layout and a vtable whose slot 2 is GetPosition; the CMemoryDataInputStream
// ctor and ~CDataStream are bound by /alternatename to recorders (their real bodies need the whole stream vtable).
#include <stdio.h>
#include <string.h>
#define private public
#define protected public
#include "../src/compiled/00/be/CLandscapeBackgroundPatch_LoadCompressed_00be8920.cpp"
#undef private
#undef protected

class CScratchBuffer { public: int Unused; };
CScratchBuffer g_ScratchBuffer;
namespace NEngineInternal { CEngineLandscapeRenderer* GPLandscapeRenderer; }

static unsigned char g_tempData[64];
static unsigned long g_tempSize, g_tempCtors, g_tempDtors, g_lzoCalls, g_lzoSeenOut, g_setPosCalls, g_setPos, g_subCtors, g_subDtors,
    g_subSize, g_loadCalls, g_overflowCalls;
static long g_lzoLen;
static const unsigned char* g_lzoSrc;
static unsigned char* g_lzoDst;
static const void* g_tempPool;
static const void* g_tempScratch;
static const void* g_subData;
static const void* g_subThis;
static const void* g_loadStream;
static float g_loadMin, g_loadMax;
static bool g_loadResult;
static long g_overflowValues[2];

CTemporaryBuffer::CTemporaryBuffer(unsigned long size, CHandleBasedMemoryPool* pool, CScratchBuffer* scratch)
{ ++g_tempCtors; g_tempSize = size; g_tempPool = pool; g_tempScratch = scratch; Data = g_tempData; }
CTemporaryBuffer::~CTemporaryBuffer() { ++g_tempDtors; }

extern "C" int lzo1x_decompress_asm_fast(const unsigned char* src, unsigned long src_len, unsigned char* dst, unsigned long* dst_len, void* wrkmem)
{ ++g_lzoCalls; g_lzoSrc = src; g_lzoLen = (long)src_len; g_lzoDst = dst; g_lzoSeenOut = *dst_len; return wrkmem ? -1 : 0; }

void CDataInputStream::ReadWithSrcChunkOverflow(unsigned char* buffer, long size)
{ memcpy(buffer, &g_overflowValues[g_overflowCalls++], size); StreamPos += size; }
void CDataInputStream::SetPositionAssumeWithinSourceChunk(unsigned long pos)
{ ++g_setPosCalls; g_setPos = pos; CurrentSourcePtr += (long)(pos - StreamPos); SourceChunkBytesRemaining += (long)(StreamPos - pos); StreamPos = pos; }

bool CLandscapeBackgroundPatch::Load(CDataInputStream& stream, float minz, float maxz)
{ ++g_loadCalls; g_loadStream = &stream; g_loadMin = minz; g_loadMax = maxz; return g_loadResult; }

struct Recorder {
    Recorder* Ctor(const void* data, unsigned long size);
    void Dtor();
};
Recorder* Recorder::Ctor(const void* data, unsigned long size) { ++g_subCtors; g_subThis = this; g_subData = data; g_subSize = size; return this; }
void Recorder::Dtor() { ++g_subDtors; }
#pragma comment(linker, "/alternatename:??0CMemoryDataInputStream@@QAE@PBXK@Z=?Ctor@Recorder@@QAEPAU1@PBXK@Z")
#pragma comment(linker, "/alternatename:??1CDataStream@@UAE@XZ=?Dtor@Recorder@@QAEXXZ")

struct RawStream {                                  // the CMemoryDataInputStream layout (0x1C), vtable slot 2 = GetPosition
    virtual void Slot0() {}
    virtual void Slot1() {}
    virtual unsigned long GetPosition() const { return StreamPos; }
    unsigned long        StreamPos;                 // +0x04
    long                 StreamSize;                // +0x08
    const unsigned char* CurrentSourcePtr;          // +0x0c
    unsigned long        SourceChunkStreamPos;      // +0x10
    long                 SourceChunkBytesRemaining; // +0x14
    const unsigned char* StreamSource;              // +0x18
};

static unsigned char g_renderer[0x700], g_manager[0x44], g_pool[0x464];
static void Reset()
{
    g_tempSize = g_tempCtors = g_tempDtors = g_lzoCalls = g_lzoSeenOut = g_setPosCalls = g_setPos = g_subCtors = g_subDtors = g_subSize = 0;
    g_loadCalls = g_overflowCalls = 0; g_lzoLen = 0; g_lzoSrc = 0; g_lzoDst = 0; g_tempPool = g_tempScratch = g_subData = g_subThis = 0;
    g_loadStream = 0; g_loadMin = g_loadMax = 0.0f; g_loadResult = true;
}
static int Fail(int n) { printf("LANDSCAPE_BACKGROUND_PATCH_COMPRESSED_TEST FAIL %d\n", n); return 1; }

int main()
{
    if (sizeof(RawStream) != 0x1C || sizeof(CMemoryDataInputStream) != 0x1C || sizeof(CTemporaryBuffer) != 0x18) return Fail(100);
    CEngineLandscapeRenderer* renderer = (CEngineLandscapeRenderer*)g_renderer;
    CEngineLandscapeMemoryManager* manager = (CEngineLandscapeMemoryManager*)g_manager;
    renderer->MemoryManager = manager;
    manager->VirtualMemPool = (CMovableResourceMemoryPool*)g_pool;
    NEngineInternal::GPLandscapeRenderer = renderer;
    static unsigned char storage[sizeof(CLandscapeBackgroundPatch)];   // Load is a recorder; LoadCompressed only passes `this` on
    CLandscapeBackgroundPatch* patch = (CLandscapeBackgroundPatch*)storage;

    // 1: both sizes in the source chunk, compressed data in place
    Reset();
    unsigned long words[4] = { 8, 4, 0x11223344, 0 };
    RawStream in; in.StreamPos = 0; in.StreamSize = 16; in.CurrentSourcePtr = (const unsigned char*)words; in.SourceChunkStreamPos = 0;
    in.SourceChunkBytesRemaining = 16; in.StreamSource = (const unsigned char*)words;
    if (!patch->LoadCompressed(*(CMemoryDataInputStream*)&in, 1.25f, -2.5f)) return Fail(1);
    if (g_overflowCalls != 0 || g_tempCtors != 1 || g_tempSize != 11) return Fail(2);
    if (g_tempPool != g_pool || g_tempScratch != &g_ScratchBuffer) return Fail(3);
    if (g_lzoCalls != 1 || g_lzoSrc != (const unsigned char*)words + 8 || g_lzoLen != 4 || g_lzoDst != g_tempData || g_lzoSeenOut != 11) return Fail(4);
    if (g_setPosCalls != 1 || g_setPos != 12 || in.StreamPos != 12) return Fail(5);
    if (g_subCtors != 1 || g_subData != g_tempData || g_subSize != 8) return Fail(6);
    if (g_loadCalls != 1 || g_loadStream != g_subThis || g_loadMin != 1.25f || g_loadMax != -2.5f) return Fail(7);
    if (g_subDtors != 1 || g_tempDtors != 1) return Fail(8);

    // 2: sizes through the chunk overflow, zero compressed size: null source, no reposition, Load's false returned
    Reset(); g_loadResult = false; g_overflowValues[0] = 5; g_overflowValues[1] = 0;
    RawStream empty; empty.StreamPos = 0; empty.StreamSize = 0; empty.CurrentSourcePtr = 0; empty.SourceChunkStreamPos = 0;
    empty.SourceChunkBytesRemaining = 0; empty.StreamSource = 0;
    if (patch->LoadCompressed(*(CMemoryDataInputStream*)&empty, 3.0f, 4.0f)) return Fail(9);
    if (g_overflowCalls != 2 || g_tempSize != 8 || g_lzoSeenOut != 8 || g_lzoSrc != 0 || g_lzoLen != 0 || g_setPosCalls != 0) return Fail(10);
    if (g_subSize != 5 || g_loadMin != 3.0f || g_loadMax != 4.0f || g_subDtors != 1 || g_tempDtors != 1) return Fail(11);

    // 3: compressed size runs past 0x7FFFFFFF: null source, no reposition, the size still passed
    Reset();
    unsigned long far_words[2] = { 16, 0x1000 };
    RawStream far; far.StreamPos = 0x7FFFFF00; far.StreamSize = 8; far.CurrentSourcePtr = (const unsigned char*)far_words; far.SourceChunkStreamPos = 0x7FFFFF00;
    far.SourceChunkBytesRemaining = 8; far.StreamSource = (const unsigned char*)far_words;
    if (!patch->LoadCompressed(*(CMemoryDataInputStream*)&far, 0.0f, 1.0f)) return Fail(12);
    if (g_overflowCalls != 0 || far.StreamPos != 0x7FFFFF08 || g_tempSize != 19) return Fail(13);
    if (g_lzoSrc != 0 || g_lzoLen != 0x1000 || g_setPosCalls != 0 || g_subSize != 16) return Fail(14);

    printf("LANDSCAPE_BACKGROUND_PATCH_COMPRESSED_TEST PASS\n");
    return 0;
}
