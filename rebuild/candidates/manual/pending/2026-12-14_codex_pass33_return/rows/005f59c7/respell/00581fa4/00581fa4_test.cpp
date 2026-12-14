#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
extern bool testCache(long);
extern unsigned graphicRequests,graphicSeed;
class CTCInventory { public:long GetQuickAccessItemGraphicIndex(long) const; };
int main(){
    unsigned storage[160]={0};long slots[8];
    *reinterpret_cast<long**>(reinterpret_cast<char*>(storage)+0x148)=slots;
    assert(testCache(10));
    for(unsigned i=0;i<8192;++i){
        graphicSeed=i/16;long slot=i%8,id=(i/8)%19-4;slots[slot]=id;
        unsigned before=graphicRequests;
        long value=reinterpret_cast<const CTCInventory*>(storage)->GetQuickAccessItemGraphicIndex(slot);
        assert(value==(id>0 && (id+graphicSeed)%3?id+80:0));
        assert(graphicRequests-before==unsigned(id>0));
    }
    puts("00581fa4_TEST PASS 8192 native quick-access slot and graphic-cache cases");
}
