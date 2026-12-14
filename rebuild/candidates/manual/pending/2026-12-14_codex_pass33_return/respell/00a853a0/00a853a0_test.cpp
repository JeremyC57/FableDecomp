#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <assert.h>
#define FABLE_RETAIL_STLP_SORT_FASTCALL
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
template<class I,class C> void __fastcall sort(I,I,C);
}

#ifndef FABLE_PASS33_NAV_SORT_NATIVE
static LineEntry* base;
static unsigned depth_calls, prefix_calls, tail_calls;
static void shift(LineEntry* first,LineEntry* pos,LineLess less) {
    LineEntry x(*pos);
    while (pos>first && less(x,pos[-1])) { *pos=pos[-1]; --pos; }
    *pos=x;
}
namespace std {
template<class I,class T,class D,class C>
inline void __fastcall __introsort_loop(I first,I last,T* type,D depth,C less) {
    assert(first==base && last>first && !type);
    int expected=0;
    for (int n=last-first;n>1;n>>=1) expected+=2;
    assert(depth==expected);
    ++depth_calls;
    // Satisfy the sentinel precondition without sorting the range.
    for (I it=first+1;it!=last;++it) if (less(*it,*first)) {
        T temp(*it); *it=*first; *first=temp;
    }
}
template<class I,class C> inline void __fastcall __insertion_sort(I first,I last,C less) {
    ++prefix_calls;
    assert(first==base && last-first<=16);
    for (I it=first+1;it<last;++it) shift(first,it,less);
}
template<class I,class T,class C>
inline void __fastcall __unguarded_insertion_sort_aux(I first,I last,T* type,C less) {
    ++tail_calls;
    assert(first==base+16 && first<last && !type);
    for (;first!=last;++first) shift(base,first,less);
}
template void __fastcall __introsort_loop(LineEntry*,LineEntry*,LineEntry*,int,LineLess);
template void __fastcall __insertion_sort(LineEntry*,LineEntry*,LineLess);
template void __fastcall __unguarded_insertion_sort_aux(LineEntry*,LineEntry*,LineEntry*,LineLess);
}
#endif

int main()
{
    LineLess less;
    for (unsigned seed=0;seed<4096;++seed) {
        LineEntry entries[48];
        unsigned n=0+seed%49;
        unsigned __int64 keys[48];
        for (unsigned i=0;i<n;++i) {
            unsigned high=(seed*13+i*17)%7;
            unsigned low=(seed+13*i)%17;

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
        depth_calls=prefix_calls=tail_calls=0;
#endif
        std::sort(entries,entries+n,less);
#ifndef FABLE_PASS33_NAV_SORT_NATIVE
        assert(depth_calls==unsigned(n>0) && prefix_calls==depth_calls && tail_calls==unsigned(n>16));
#endif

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
    puts("00a853a0_TEST PASS 4096 keyed-list cases");
    return 0;
}
