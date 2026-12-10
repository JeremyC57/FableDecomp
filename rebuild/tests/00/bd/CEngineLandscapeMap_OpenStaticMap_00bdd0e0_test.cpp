// Behaviour test for CEngineLandscapeMap::OpenStaticMap (0x00BDD0E0), compiled from the row itself.
// Checked: the map keeps the block manager; the 20-byte map file header is read from the stream (in the current source chunk: copied and
// the stream advanced by 20; else through ReadWithSrcChunkOverflow with the header address and 20); MapFileEntry then shares the manager's
// bank entry (the old entry released, and deleted when its count reaches zero; sharing the same entry leaves the count unchanged); the
// stream is positioned at TexturePaletteFilePointer (virtual SetPosition) and the texture palette (+0x40) loads from it.
// The input stream is a raw object with the CDataInputStream layout and a vtable whose slot 1 is SetPosition.
#include <stdio.h>
#include <string.h>
#define private public
#define protected public
#include "../src/compiled/00/bd/CEngineLandscapeMap_OpenStaticMap_00bdd0e0.cpp"
#undef private
#undef protected

static int g_loadCalls, g_overflowCalls, g_deleteCalls, g_setPosCalls;
static const void* g_loadThis;
static const void* g_loadStream;
static const void* g_overflowDst;
static long g_overflowSize, g_setPos;
static void* g_deleted;
static long g_overflowHeader[5] = { 0x700, 0, 0x900, 0xA00, 0xB00 };

void CEngineTexturePalette::Load(CDataInputStream& stream) { ++g_loadCalls; g_loadThis = this; g_loadStream = &stream; }
void CDataInputStream::ReadWithSrcChunkOverflow(unsigned char* buffer, long size)
{ ++g_overflowCalls; g_overflowDst = buffer; g_overflowSize = size; memcpy(buffer, g_overflowHeader, size); StreamPos += size; }
static void __fastcall DeleteEntry(void* data) { ++g_deleteCalls; g_deleted = data; }

struct RawStream {                                  // the CDataInputStream layout, vtable slot 1 = SetPosition
    virtual void Slot0() {}
    virtual void SetPosition(unsigned long pos) { ++g_setPosCalls; g_setPos = (long)pos; }
    unsigned long        StreamPos;                 // +0x04
    long                 StreamSize;                // +0x08
    const unsigned char* CurrentSourcePtr;          // +0x0c
    unsigned long        SourceChunkStreamPos;      // +0x10
    long                 SourceChunkBytesRemaining; // +0x14
};

static int Fail(int n) { printf("LANDSCAPE_MAP_OPEN_STATIC_MAP_TEST FAIL %d\n", n); return 1; }
static void Reset() { g_loadCalls = g_overflowCalls = g_deleteCalls = g_setPosCalls = 0; g_loadThis = g_loadStream = g_overflowDst = 0; g_deleted = 0; }

int main()
{
    static unsigned char mapMem[0x80], managerMem[0x40];
    CEngineLandscapeMap* map = (CEngineLandscapeMap*)mapMem;
    CEngineStaticMapFileBlockManager* manager = (CEngineStaticMapFileBlockManager*)managerMem;
    int entryObject = 0, oldObject = 0;
    CCPPointerInfo* entryInfo = new CCPPointerInfo(1, DeleteEntry, &entryObject);
    CCPPointerInfo* oldInfo = new CCPPointerInfo(1, DeleteEntry, &oldObject);
    manager->AsyncBankEntry.Data = (CBankFileAsyncEntry*)&entryObject;
    manager->AsyncBankEntry.Info = entryInfo;
    map->MapFileEntry.Data = (CBankFileAsyncEntry*)&oldObject;
    map->MapFileEntry.Info = oldInfo;

    // header in the current chunk; the old entry (count 1) is released and deleted
    long words[6] = { 0x123, 16, 0x456, 0x789, 0xABC, 0x55 };
    RawStream s; s.StreamPos = 8; s.StreamSize = 64; s.CurrentSourcePtr = (const unsigned char*)words; s.SourceChunkStreamPos = 8;
    s.SourceChunkBytesRemaining = 24;
    Reset();
    map->OpenStaticMap(manager, *(CDataInputStream*)&s);
    if (map->FileBlockManager != manager) return Fail(1);
    if (map->MapFileHeader.TexturePaletteFilePointer != 0x123 || map->MapFileHeader.TexturePaletteSize != 16 || map->MapFileHeader.PatchesFilePointer != 0x456
        || map->MapFileHeader.PatchTreeFileBlockPos != 0x789 || map->MapFileHeader.PatchTreeFileBlockSize != 0xABC) return Fail(2);
    if (s.StreamPos != 28 || s.SourceChunkBytesRemaining != 4 || s.CurrentSourcePtr != (const unsigned char*)(words + 5) || g_overflowCalls) return Fail(3);
    if (map->MapFileEntry.Data != (CBankFileAsyncEntry*)&entryObject || map->MapFileEntry.Info != entryInfo || entryInfo->RefCount != 2) return Fail(4);
    if (g_deleteCalls != 1 || g_deleted != &oldObject) return Fail(5);
    if (g_setPosCalls != 1 || g_setPos != 0x123 || g_loadCalls != 1 || g_loadThis != mapMem + 0x40 || g_loadStream != &s) return Fail(6);

    // header through ReadWithSrcChunkOverflow; the same entry again: its count is unchanged; a zero palette size allocates nothing
    RawStream t; t.StreamPos = 0; t.StreamSize = 64; t.CurrentSourcePtr = (const unsigned char*)words; t.SourceChunkStreamPos = 0;
    t.SourceChunkBytesRemaining = 12;
    Reset();
    map->OpenStaticMap(manager, *(CDataInputStream*)&t);
    if (g_overflowCalls != 1 || g_overflowDst != mapMem + 0x24 || g_overflowSize != 20 || t.StreamPos != 20) return Fail(7);
    if (map->MapFileHeader.TexturePaletteFilePointer != 0x700 || map->MapFileHeader.TexturePaletteSize != 0) return Fail(8);
    if (entryInfo->RefCount != 2 || g_deleteCalls || map->MapFileEntry.Info != entryInfo) return Fail(9);
    if (g_setPosCalls != 1 || g_setPos != 0x700 || g_loadCalls != 1) return Fail(10);

    // a manager without a bank entry: the map's entry is dropped (count 2 -> 1, not deleted)
    manager->AsyncBankEntry.Data = 0; manager->AsyncBankEntry.Info = 0;
    RawStream u = s; u.StreamPos = 0; u.CurrentSourcePtr = (const unsigned char*)words; u.SourceChunkBytesRemaining = 24;
    Reset();
    map->OpenStaticMap(manager, *(CDataInputStream*)&u);
    if (map->MapFileEntry.Data || map->MapFileEntry.Info || entryInfo->RefCount != 1 || g_deleteCalls) return Fail(11);

    printf("LANDSCAPE_MAP_OPEN_STATIC_MAP_TEST PASS\n");
    return 0;
}
