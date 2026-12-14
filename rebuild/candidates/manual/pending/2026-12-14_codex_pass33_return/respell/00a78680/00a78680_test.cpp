#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_STLP_LIST
#include "engine/CNavRegion.h"
#include <stdio.h>
#include <assert.h>
#include <new>

int main()
{
    const long fields[]={0,1,-1,65535,65536,-65537,0x12345678};
    for (unsigned i=0;i<4096;++i) {
        long map=i<49?fields[i/7]:long(i*41971);
        long id=i<49?fields[i%7]:-long(i*2399);
        CNavRegion region(map,id);
        assert(region.Connections.empty() && !region.MostRecentSearchID);
        assert((unsigned long)region.RegionID==(((unsigned long)map<<16)|(id&65535UL)));
    }
    puts("00a78680_TEST PASS (4096 packed identifiers)");
    return 0;
}
