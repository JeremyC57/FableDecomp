#define FABLE_RETAIL_STLP_LIST_INSERT_DISPATCH_DECL_PASS33
#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_STLP_LIST
#include "engine/CNavRegion.h"
#include <stdio.h>
#include <assert.h>
#include <new>

typedef std::list<CCountedPointer<CNavRegionConnection> > Connections;
int main()
{
    unsigned cases=0;
    for (unsigned i=0;i<4096;++i) {
        CCountedPointer<CNavRegionConnection> values[7];
        Connections source, dest;
        unsigned n=i%8;
        for (unsigned j=0;j<n;++j) source.push_back(values[j]);
        for (unsigned j=0;j<i/8%5;++j) dest.push_back(values[0]);
        Connections::iterator pos=dest.begin();
        if (!dest.empty() && (i&64)) ++pos;
        Connections::iterator before=pos;
        const Connections& input=source;
        unsigned skip=n?(i/128)%(n+1):0;
        Connections::const_iterator first=input.begin();
        for (unsigned j=0;j<skip;++j) ++first;
        dest._M_insert_dispatch(pos,first,input.end(),std::__false_type());
        assert(before==pos);
        unsigned visited=0;
        for (Connections::iterator it=dest.begin();it!=dest.end();++it) {
            assert((*it).IsNull() && ++visited<=11);
        }
        assert(visited==i/8%5+n-skip);
        ++cases;
    }
    printf("00a80e90_TEST PASS (%u ranges)\n",cases);
    return 0;
}
