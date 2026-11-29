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
#endif
#endif
