// behaviour test for 0x00BDF010 CLocalDetailCacheMap::OpenStaticMap: stores the block manager, reads the 12-byte CFileHeader
// (direct copy while the source chunk holds it, else through ReadWithSrcChunkOverflow), seeks the stream to DataFilePos through
// the virtual SetPosition, then calls QuadTree.LoadHeader and CollectionTypePalette.Load with the same stream, in that order.
#include <stdio.h>
#include <string.h>
#include "../src/compiled/00/bd/CLocalDetailCacheMap_OpenStaticMap_00bdf010.cpp"

static int g_Order;
static int g_OverflowCalls;
static void* g_QuadThis; static void* g_QuadStream; static int g_QuadOrder;
static void* g_PaletteThis; static void* g_PaletteStream; static int g_PaletteOrder;
static long g_OverflowWords[3];

// Raw stand-in with the retail CDataInputStream layout: vptr (slot 1 = SetPosition), StreamPos +4, StreamSize +8,
// CurrentSourcePtr +0xC, SourceChunkStreamPos +0x10, SourceChunkBytesRemaining +0x14.
class CFakeStream {
public:
    virtual ~CFakeStream() {}
    virtual void SetPosition(unsigned long position) { Seek = position; SeekOrder = ++g_Order; }
    unsigned long StreamPos;
    long StreamSize;
    const unsigned char* CurrentSourcePtr;
    unsigned long SourceChunkStreamPos;
    long SourceChunkBytesRemaining;
    unsigned long Seek;
    int SeekOrder;
};

void CDataInputStream::ReadWithSrcChunkOverflow(unsigned char* buffer, long size)
{
    ++g_OverflowCalls;
    memcpy(buffer, g_OverflowWords, size);
    StreamPos += size;
}
void CLocalDetailCacheMap::CQuadTreeElement::LoadHeader(CDataInputStream& stream) { g_QuadThis = this; g_QuadStream = &stream; g_QuadOrder = ++g_Order; }
void CLocalDetailCacheMap::CObjectTypeCollectionPalette::Load(CDataInputStream& stream) { g_PaletteThis = this; g_PaletteStream = &stream; g_PaletteOrder = ++g_Order; }

static unsigned char g_Map[sizeof(CLocalDetailCacheMap)];

static int Run(CFakeStream& fake, unsigned long want_seek)
{
    CLocalDetailCacheMap* map = reinterpret_cast<CLocalDetailCacheMap*>(g_Map);
    CEngineStaticMapFileBlockManager* manager = reinterpret_cast<CEngineStaticMapFileBlockManager*>(0x1234);
    memset(g_Map, 0, sizeof(g_Map));
    g_Order = 0; g_QuadThis = g_QuadStream = g_PaletteThis = g_PaletteStream = 0;
    map->OpenStaticMap(manager, reinterpret_cast<CDataInputStream&>(fake));
    if (*reinterpret_cast<CEngineStaticMapFileBlockManager**>(g_Map + 4) != manager) return 1;
    if (fake.Seek != want_seek || fake.SeekOrder != 1) return 2;
    if (g_QuadThis != g_Map + 0xc || g_QuadStream != &fake || g_QuadOrder != 2) return 3;
    if (g_PaletteThis != g_Map + 0x64 || g_PaletteStream != &fake || g_PaletteOrder != 3) return 4;
    return 0;
}

int main()
{
    long words[4] = { 0x2468, 77, 1, 0x5a5a };
    CFakeStream fake;
    fake.StreamPos = 10; fake.StreamSize = 100; fake.CurrentSourcePtr = reinterpret_cast<const unsigned char*>(words);
    fake.SourceChunkStreamPos = 0; fake.SourceChunkBytesRemaining = 16; fake.Seek = 0; fake.SeekOrder = 0;
    g_OverflowCalls = 0;
    int r = Run(fake, 0x2468);
    if (r) { printf("FAIL buffered %d\n", r); return r; }
    if (g_OverflowCalls != 0 || fake.CurrentSourcePtr != reinterpret_cast<const unsigned char*>(words + 3)
        || fake.SourceChunkBytesRemaining != 4 || fake.StreamPos != 22) { printf("FAIL buffered stream\n"); return 5; }

    g_OverflowWords[0] = 0x13579; g_OverflowWords[1] = 5; g_OverflowWords[2] = 0;
    fake.StreamPos = 0; fake.CurrentSourcePtr = 0; fake.SourceChunkBytesRemaining = 8; fake.Seek = 0; fake.SeekOrder = 0;
    r = Run(fake, 0x13579);
    if (r) { printf("FAIL overflow %d\n", r + 10); return r + 10; }
    if (g_OverflowCalls != 1 || fake.StreamPos != 12 || fake.SourceChunkBytesRemaining != 8) { printf("FAIL overflow stream\n"); return 16; }

    // an out-of-range position skips the read: the zero-initialised header seeks to 0
    fake.StreamPos = 0x7ffffffa; fake.SourceChunkBytesRemaining = 100; fake.CurrentSourcePtr = reinterpret_cast<const unsigned char*>(words);
    fake.Seek = 99; fake.SeekOrder = 0;
    r = Run(fake, 0);
    if (r) { printf("FAIL range %d\n", r + 20); return r + 20; }
    if (g_OverflowCalls != 1 || fake.StreamPos != 0x7ffffffa) { printf("FAIL range stream\n"); return 26; }
    printf("LOCAL_DETAIL_OPEN_STATIC_MAP_TEST PASS\n");
    return 0;
}
