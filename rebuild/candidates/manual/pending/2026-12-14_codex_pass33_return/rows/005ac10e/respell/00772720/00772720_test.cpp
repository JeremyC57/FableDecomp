#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
#include <string.h>
class CTCShop { public:long GetMaxStock(long) const; };
struct StockEntry {
    unsigned colour; StockEntry* parent; StockEntry* left; StockEntry* right;
    long key; float quantity; float priceMultiplier; float maximum;
    long restockPeriod;float restockRandomness,salesPerDay,salesRandomness;
};

int main()
{
    StockEntry sentinel={0},entries[3]={{0}};unsigned shop[24]={0};
    StockEntry* end=&sentinel;memcpy((char*)shop+0x34,&end,4);
    CTCShop const* receiver=reinterpret_cast<const CTCShop*>(shop);
    entries[0].key=-7;entries[1].key=5;entries[2].key=91;
    entries[1].left=&entries[0];entries[1].right=&entries[2];
    for(unsigned i=0;i<8192;++i){
        sentinel.parent=(i&1)?entries+1:0;
        unsigned index=(i/2)%3;
        long floorValue=(long)((i/6)%101)-50;
        float fraction=(float)((i/606)%4)*.25f;
        entries[index].maximum=(float)floorValue+fraction;
        entries[index].quantity=8192;entries[index].priceMultiplier=100;
        assert(receiver->GetMaxStock(entries[index].key)==((i&1)?(floorValue+(fraction!=0.0f)):0));
        assert(receiver->GetMaxStock(1)==0&&receiver->GetMaxStock(106)==0);
    }
    puts("00772720_TEST PASS 8192 signed stock searches, absent keys and fractional ceilings");
}
