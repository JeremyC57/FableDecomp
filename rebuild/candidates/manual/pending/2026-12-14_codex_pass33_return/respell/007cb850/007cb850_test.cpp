#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
#include <cstdlib>

class CTCHeroReceiveItems {
public:
    unsigned base[4];
    long *first, *last, *limit;
    void SetItemAsPickedUp(long);
};

int main()
{
    for (unsigned sample=0;sample<16384;++sample) {
        CTCHeroReceiveItems items;
        unsigned n=sample%19, cap=n+((sample/19)%3);
        items.first=cap?static_cast<long*>(malloc(cap*sizeof(long))):0;
        items.last=cap?items.first+n:0;
        items.limit=cap?items.first+cap:0;
        long expected[20];
        for (unsigned i=0;i<n;++i) expected[i]=items.first[i]=long(i)*5-27;
        unsigned chosen=(sample/57)%(n+1);
        long value=chosen<n?expected[chosen]:long(sample)+100;
        bool newItem=chosen==n;
        if(newItem) expected[n]=value;
        long* before=items.first;
        items.SetItemAsPickedUp(value);
        unsigned total=n+(newItem?1:0);
        assert(items.last==items.first+total);
        if (!newItem || n<cap) assert(items.first==before);
        for(unsigned j=0;j<total;++j) assert(items.first[j]==expected[j]);
        before=items.first;
        items.SetItemAsPickedUp(value);
        assert(items.first==before && items.last==before+total);
        free(items.first);
    }
    std::puts("007cb850_TEST PASS 16384 first, repeated and absent items with native search and growth");
    return 0;
}
