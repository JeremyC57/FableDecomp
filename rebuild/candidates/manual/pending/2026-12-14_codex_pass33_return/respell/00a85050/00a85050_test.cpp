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
template<class I,class T,class D,class C> void __fastcall __introsort_loop(I,I,T*,D,C);
#ifndef FABLE_PASS33_NAV_SORT_NATIVE
template<class I,class T,class C>
inline I __fastcall __unguarded_partition(I first,I last,T pivot,C less) {
    for (;;) {
        while (less(*first,pivot)) ++first;
        do --last; while (less(pivot,*last));
        if (last<=first) return first;
        T temp=*first;
        *first=*last;
        *last=temp;
        ++first;
    }
}
template<class I,class T,class C>
inline void __fastcall __partial_sort(I first,I middle,I last,T* type,C less) {
    assert(last==middle && !type);
    for (I k=first;k<last;++k) {
        T temp=*k;
        I j=k;
        for (;j>first && less(temp,j[-1]);--j) *j=j[-1];
        *j=temp;
    }
}
template LineEntry* __fastcall __unguarded_partition(LineEntry*,LineEntry*,LineEntry,LineLess);
template void __fastcall __partial_sort(LineEntry*,LineEntry*,LineEntry*,LineEntry*,LineLess);
#endif
}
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

            keys[i]=(static_cast<unsigned __int64>(high)<<32)|low;
            entries[i].first=keys[i];
            for (unsigned j=0;j<=i%3;++j) {
                C2DLineF line;
                line.Point1.X=float(i); line.Point1.Y=float(j);
                line.Point2.X=-float(i); line.Point2.Y=-float(j);
                entries[i].second.push_back(line);
            }
        }

        int depth=int(seed%7);
        std::__introsort_loop(entries,entries+n,(LineEntry*)0,depth,less);
        bool seen[48]={false};
        for (unsigned k=0;k<n;++k) {
            assert(entries[k].second.size());
            unsigned id=unsigned(entries[k].second.front().Point1.X);
            assert(id<n && !seen[id] && entries[k].first==keys[id]);
            if (n<=16) assert(id==k);
            if (n>16 && !depth && k) assert(entries[k-1].first<=entries[k].first);
            for (unsigned earlier=0;earlier+16<=k;++earlier)
                assert(entries[earlier].first<=entries[k].first);
            seen[id]=true;
            unsigned row=0;
            for (std::list<C2DLineF>::iterator it=entries[k].second.begin();it!=entries[k].second.end();++it,++row) {
                assert((*it).Point1.X==float(id) && (*it).Point1.Y==float(row));
                assert((*it).Point2.X==-float(id) && (*it).Point2.Y==-float(row));
            }
            assert(row==1+id%3);
        }
    }
    puts("00a85050_TEST PASS 4096 keyed-list cases");
    return 0;
}
