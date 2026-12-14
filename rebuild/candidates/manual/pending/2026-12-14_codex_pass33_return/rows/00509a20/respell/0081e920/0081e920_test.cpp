#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_MAP_LAYER_QUERY_PASS33
#define FABLE_RETAIL_CMAP_NAVIGATIONLAYER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_MAP_CACHED_VOLUMES_PASS26
#include "engine/C3DVector.h"
#include "engine/CMap.h"
#include <assert.h>
#include <stdio.h>
static const C3DVector* expected;
static const CCachedVolumes* cache;
static long response;
inline long CCachedVolumes::GetNavigationLayerAt(const C3DVector& point) const {
    assert(this==cache && &point==expected);return response;
}
int main(){
    unsigned map[8]={0}, records[32]={0};C3DVector points[4];
    for(unsigned i=0;i<8192;++i) {
        cache=reinterpret_cast<const CCachedVolumes*>(records+4*(i%8));map[2]=(unsigned)cache;
        expected=points+(i%4);response=long(i%83)-41;
        assert(cache->GetNavigationLayerAt(*expected)==response);
        assert(reinterpret_cast<const CMap*>(map)->GetNavigationLayerAt(*expected)==response);
    }
    puts("0081e920_TEST PASS 8192 original cached-volume lookups with signed layers and position identity");
}
