#ifdef FABLE_RETAIL_PASS22_STREAMING_FONT_CTOR
#ifndef FABLE_ENGINE_STREAMINGFONT_CACHE_H
#define FABLE_ENGINE_STREAMINGFONT_CACHE_H
#include "fable_compiler.h"
// Retail opt-in (Codex pass22): original module1059 anonymous-namespace cache types and actual private identifiers.
class CStreamingFontBank;class CStreamingFontDataBank;
namespace {
struct StreamingFontCacheEntry {unsigned short older,newer;long lastUseTime;unsigned long glyphIndex:24;unsigned long loading:1;unsigned long cacheIndex;};
struct StreamingFontCacheBufferData {
 const unsigned long width,height,numEntries,entryWidth,entryHeight,entrySize;
#ifdef FABLE_RETAIL_STREAMING_FONT_CACHE_STORAGE_PASS31
 StreamingFontCacheBufferData(unsigned long EW, unsigned long EH, StreamingFontCacheEntry* entries_,
                              StreamingFontCacheBufferData* nextSmaller_, StreamingFontCacheBufferData* nextBigger_)
     : width(1024 / EW), height(512 / EH), numEntries(width * height), entryWidth(EW), entryHeight(EH),
       entrySize(EW * EH), entries(entries_), newestEntry(0), oldestEntry(0),
       nextSmaller(nextSmaller_), nextBigger(nextBigger_) {}
#endif
 StreamingFontCacheEntry* const entries;
 unsigned long newestEntry,oldestEntry;
 StreamingFontCacheBufferData* const nextSmaller;
 StreamingFontCacheBufferData* const nextBigger;
};
template<unsigned long W,unsigned long H>struct StreamingFontCacheBufferData_static:StreamingFontCacheBufferData {
 StreamingFontCacheEntry entries[(1024/W)*(512/H)];
#ifdef FABLE_RETAIL_STREAMING_FONT_CACHE_STORAGE_PASS31
 StreamingFontCacheBufferData_static(StreamingFontCacheBufferData* nextSmaller_, StreamingFontCacheBufferData* nextBigger_)
     : StreamingFontCacheBufferData(W, H, entries, nextSmaller_, nextBigger_) {}
#endif
};
void FABLE_FASTCALL InitializeStreamingFontTextureCache(CStreamingFontDataBank*);
void FABLE_FASTCALL InitializeStreamingFontCacheEntries(StreamingFontCacheBufferData&);
extern StreamingFontCacheBufferData_static<32,32> g_StreamingFontCacheBufferData;
extern StreamingFontCacheBufferData_static<64,64> g_StreamingFontCacheBufferData2;
extern CStreamingFontBank* streamingFontBankList[8];
}
#ifdef FABLE_RETAIL_STREAMING_FONT_CACHE_LRU_PASS31
#include "engine/CSystemManager.h"
#include "engine/CDisplayManager.h"
CSystemManager* FABLE_FASTCALL GFGetSystemManager();
namespace {


inline unsigned short FABLE_FASTCALL InsertNewStreamingFontCacheEntry(StreamingFontCacheBufferData& data)
{
    unsigned short index = (unsigned short)data.oldestEntry;
    StreamingFontCacheEntry& entry = data.entries[index];
    entry.lastUseTime = GFGetSystemManager()->GetDisplayManager()->GetFrameCounter();
    data.entries[entry.newer].older = (unsigned short)data.numEntries;
    data.oldestEntry = entry.newer;
    entry.newer = (unsigned short)data.numEntries;
    entry.older = (unsigned short)data.newestEntry;
    data.entries[entry.older].newer = index;
    data.newestEntry = index;
    return index;
}
inline void FABLE_FASTCALL UpdateUseStreamingFontCacheEntry(StreamingFontCacheBufferData& data, unsigned short index)
{
    StreamingFontCacheEntry& entry = data.entries[index];
    long frame = GFGetSystemManager()->GetDisplayManager()->GetFrameCounter();
    if (entry.lastUseTime != frame) {
        entry.lastUseTime = frame;
        if (entry.newer < data.numEntries)
            data.entries[entry.newer].older = entry.older;
        else
            data.newestEntry = entry.older;
        if (entry.older < data.numEntries)
            data.entries[entry.older].newer = entry.newer;
        else
            data.oldestEntry = entry.newer;
        entry.newer = (unsigned short)data.numEntries;
        entry.older = (unsigned short)data.newestEntry;
        data.entries[entry.older].newer = index;
        data.newestEntry = index;
    }
}
}
#endif
#ifdef FABLE_RETAIL_STREAMING_FONT_CACHE_PRELOAD
// Retail opt-in (B12B, row 0x009A2000 CStreamingFontBank::Preload): the module's anonymous-namespace texture-cache statics and
// cache helpers the row reads. Names: Ego_d.pdb PUB32 ?GFontTextureCacheUpdateFlag@?A0xfe46a155@@3_NA /
// ?GFontTextureCacheUpdateMask@?A0xfe46a155@@3PAEA and FableWin.pdb module lib_streaming_font_bank.obj S_LDATA32 (same names; flag
// 0x013C5A70 precedes the pending ring head / tail 0x013C5A74 / 0x013C5A78 as GFontTextureCacheUpdateFlag precedes
// g_HeadPendingLoadedGlyphs / g_TailPendingLoadedGlyphs in FableWin; mask 0x013BD808 lies 0x21C before textureCacheMem 0x013BDA24 as in
// FableWin); textureCacheMem / textureCacheMemOffset as the landed 0x009A3640 / 0x009A1660 bind them. Helpers: FableWin
// ?GetCacheMemoryOffset@?A0xfe46a155@@YIPAEAAUStreamingFontCacheBufferData@1@G@Z (0x02FB4670: cacheIndex * entrySize + textureCacheMem),
// ?GetCacheEntryCoordX@...@@YIKAAUStreamingFontCacheBufferData@1@G@Z (0x02FB83E0: cacheIndex % width) and ...CoordY (cacheIndex / width),
// parameters `data`, `cacheIndex` (FableWin S_BPREL32); inline in retail (no out-of-line copy; Preload computes them in place).
namespace {
extern unsigned char* textureCacheMem;                                   // 0x013BDA24
extern unsigned long textureCacheMemOffset;                              // 0x013BDA4C
extern bool GFontTextureCacheUpdateFlag;                                 // 0x013C5A70
extern unsigned char GFontTextureCacheUpdateMask[];                      // 0x013BD808
inline unsigned char* FABLE_FASTCALL GetCacheMemoryOffset(StreamingFontCacheBufferData& data, unsigned short cacheIndex)
{
    return textureCacheMem + data.entrySize * cacheIndex;
}
inline unsigned long FABLE_FASTCALL GetCacheEntryCoordX(StreamingFontCacheBufferData& data, unsigned short cacheIndex)
{
    return cacheIndex % data.width;
}
inline unsigned long FABLE_FASTCALL GetCacheEntryCoordY(StreamingFontCacheBufferData& data, unsigned short cacheIndex)
{
    return cacheIndex / data.width;
}
}
#endif
#endif
#endif
