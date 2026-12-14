#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DHELPERPOINT_LAYOUT_PASS27
#include "engine/C3DHelperPoint.h"
#include "engine/C3DDummyObject.h"
#include "engine/CPreAllocVectorMap.h"

typedef CPreAllocVectorMap<unsigned long,C3DHelperPoint> Map;
#include <stdio.h>
#include <assert.h>
int main() {
    unsigned storage[20*14];
    Map map;
    for(unsigned sample=0;sample<8192;++sample) {
        unsigned count=sample%20,search=sample%13;Map::value_type* entries=reinterpret_cast<Map::value_type*>(storage);
        for(unsigned i=0;i<count;++i)entries[i].first=(i+sample%4)/2;
        map.Initialise(entries,count);unsigned expect=0;
        while(expect<count && entries[expect].first <= search)++expect;
        assert(map.UpperBound(search)==entries+expect);
    }
    puts("00a31700_TEST PASS 8192 empty, duplicate, boundary and missing packed-map keys");
}
