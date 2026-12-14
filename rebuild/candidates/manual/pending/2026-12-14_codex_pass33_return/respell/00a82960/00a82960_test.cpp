#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <assert.h>
#define FABLE_RETAIL_STLP_LIST_ASSIGN_BODY
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/C2DLineF.h"
#include "engine/CVectorMap.h"

typedef std::pair<unsigned __int64,std::list<C2DLineF> > LineEntry;
typedef CKeyPairCompareLess<unsigned __int64,std::list<C2DLineF> > LineLess;

namespace std {
#ifndef FABLE_PASS33_NAV_SORT_NATIVE
template<>
inline list<C2DLineF>::iterator list<C2DLineF>::erase(iterator first,iterator last) {
    while (first!=last) first=erase(first);
    return last;
}
#endif
template<class I,class T,class C> void __fastcall __unguarded_insertion_sort_aux(I,I,T*,C);
}
#ifndef FABLE_PASS33_NAV_SORT_NATIVE
static LineEntry* base;
namespace std {
template<class I,class T,class C>
inline void __fastcall __unguarded_linear_insert(I pos,T value,C less) {
    while (pos>base && less(value,pos[-1])) { *pos=pos[-1]; --pos; }
    *pos=value;
}
template void __fastcall __unguarded_linear_insert(LineEntry*, LineEntry, LineLess);
}
#endif

int main()
{
    LineLess less;
    for (unsigned seed=0;seed<4096;++seed) {
        LineEntry entries[48];
        unsigned n=1+seed%48;
        unsigned __int64 keys[48];
        for (unsigned i=0;i<n;++i) {
            unsigned high=(seed*13+i*17)%7;
            unsigned low=(seed+13*i)%17;
            if (!i) high=low=0;

            keys[i]=(static_cast<unsigned __int64>(high)<<32)|low;
            entries[i].first=keys[i];
            for (unsigned j=0;j<=i%3;++j) {
                C2DLineF line;
                line.Point1.X=float(i); line.Point1.Y=float(j);
                line.Point2.X=-float(i); line.Point2.Y=-float(j);
                entries[i].second.push_back(line);
            }
        }
#ifndef FABLE_PASS33_NAV_SORT_NATIVE
        base=entries;
#endif
        std::__unguarded_insertion_sort_aux(entries+1,entries+n,(LineEntry*)0,less);

        bool seen[48]={false};
        for (unsigned k=0;k<n;++k) {
            assert(!k || entries[k-1].first<=entries[k].first);
            assert(entries[k].second.size());
            unsigned id=unsigned(entries[k].second.front().Point1.X);
            assert(id<n && !seen[id] && entries[k].first==keys[id]);
            seen[id]=true;
            unsigned row=0;
            for (std::list<C2DLineF>::iterator it=entries[k].second.begin();it!=entries[k].second.end();++it,++row) {
                assert((*it).Point1.X==float(id) && (*it).Point1.Y==float(row));
                assert((*it).Point2.X==-float(id) && (*it).Point2.Y==-float(row));
            }
            assert(row==1+id%3);
        }
    }
    puts("00a82960_TEST PASS 4096 keyed-list cases");
    return 0;
}
