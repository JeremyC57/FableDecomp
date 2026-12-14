#define FONT_FIXTURE_ACK "01223f00_TEST PASS"
#include <stdio.h>
#define FABLE_TEST_LINK_SUBJECT
#include "01223f00.cpp"
static const void* ObserveFontCache(int index)
{
    return index ? static_cast<const void*>(&g_StreamingFontCacheBufferData2)
                 : static_cast<const void*>(&g_StreamingFontCacheBufferData);
}
inline void CTexture::Uninitialise() {}
static bool CheckCache(const StreamingFontCacheBufferData& data, unsigned long side,
                       const StreamingFontCacheBufferData* smaller, const StreamingFontCacheBufferData* bigger)
{
    if (data.entryWidth!=side || data.entryHeight!=side || data.entrySize!=side*side ||
        data.width!=1024/side || data.height!=512/side || data.numEntries!=data.width*data.height ||
        data.nextSmaller!=smaller || data.nextBigger!=bigger || data.oldestEntry || data.newestEntry)
        return false;
    const unsigned char* first=reinterpret_cast<const unsigned char*>(&data)+sizeof(data);
    if (reinterpret_cast<const unsigned char*>(data.entries)!=first) return false;
    for (unsigned int i=0;i<data.numEntries;++i) {
        const StreamingFontCacheEntry& e=data.entries[i];
        if (e.older || e.newer || e.lastUseTime || e.glyphIndex || e.loading || e.cacheIndex) return false;
    }
    return true;
}
int main()
{
    const StreamingFontCacheBufferData* small=static_cast<const StreamingFontCacheBufferData*>(ObserveFontCache(0));
    const StreamingFontCacheBufferData* large=static_cast<const StreamingFontCacheBufferData*>(ObserveFontCache(1));
    if (small==large || !CheckCache(*small,32,0,large) || !CheckCache(*large,64,small,0)) return 1;
    puts(FONT_FIXTURE_ACK);
    return 0;
}
