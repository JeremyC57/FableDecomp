#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_ASSIGN_BODY
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_DISPATCH_PASS22
#define FABLE_RETAIL_C2DVECTOR
#include "engine/CNavigationAreaUpdate.h"
#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <string.h>
template<class T>struct Vec{T *first,*last,*end;};
template<class T>static void push(std::vector<T>& dst,const T& val){Vec<T>& v=reinterpret_cast<Vec<T>&>(dst);unsigned n=v.last-v.first;if(v.last==v.end){unsigned capacity=2*n+1;T* p=static_cast<T*>(malloc(capacity*sizeof(T)));if(n)memcpy(p,v.first,n*sizeof(T));free(v.first);v.first=p;v.last=p+n;v.end=p+capacity;}new(v.last++) T(val);}
namespace std {
template<> inline list<C2DLineF>::iterator list<C2DLineF>::erase(iterator first,iterator last) {
    while(first!=last) erase(first++);
    return last;
}
typedef CNavigationAreaUpdate::CNavigationLayerUpdate TestedLayer;
template<> TestedLayer* __fastcall __copy(TestedLayer*, TestedLayer*, TestedLayer*,const random_access_iterator_tag&,int*);
template vector<C2DLineF>& vector<C2DLineF>::operator=(const vector<C2DLineF>&);
template vector<CNavigationAreaUpdate::CSwitchableBlockage>& vector<CNavigationAreaUpdate::CSwitchableBlockage>::operator=(const vector<CNavigationAreaUpdate::CSwitchableBlockage>&);
}
static void checkLayerCopies(unsigned scenario) {
    typedef CNavigationAreaUpdate::CNavigationLayerUpdate Layer;
    typedef CNavigationAreaUpdate::CSwitchableBlockage Block;
    Layer source[2], destination[2];
    unsigned count=scenario%3;
    for(unsigned i=0;i<2;++i) {
        for(unsigned k=0;k<(scenario+i)%6;++k) {
            C2DLineF line;
            line.Point1.X=float(k+13*i);
            line.Point1.Y=float(scenario);
            line.Point2=line.Point1;
            push(source[i].LineList,line);
        }
        for(k=0;k<(scenario/5+i)%4;++k) {
            Block block;
            block.UniqueID=0x1122334400000000ui64+scenario+k;
            for(unsigned n=0;n<(scenario+k)%4;++n) {
                C2DLineF line;
                line.Point1.X=float(n+k);
                line.Point1.Y=float(scenario);
                line.Point2=line.Point1;
                block.LineList.push_back(line);
            }
            push(source[i].SwitchableBlockages,block);
        }
        if(scenario&4) destination[i]=source[i];
        if(scenario&8) destination[i]=source[0];
    }
    Layer* end=std::__copy(source,source+count,destination,std::random_access_iterator_tag(),(int*)0);
    assert(end==destination+count);
    for(i=0;i<count;++i) {
        const Layer& src=source[i];
        Layer& out=destination[i];
        assert(out.LineList.size()==src.LineList.size());
        for(unsigned k=0;k<out.LineList.size();++k) {
            assert(out.LineList[k].Point1.X==src.LineList[k].Point1.X);
            out.LineList[k].Point1.X+=31;
            assert(out.LineList[k].Point1.X!=src.LineList[k].Point1.X);
        }
        assert(out.SwitchableBlockages.size()==src.SwitchableBlockages.size());
        for(k=0;k<out.SwitchableBlockages.size();++k) {
            Block& left=out.SwitchableBlockages[k];
            const Block& right=src.SwitchableBlockages[k];
            assert(left.UniqueID==right.UniqueID);
            std::list<C2DLineF>::iterator l=left.LineList.begin();
            std::list<C2DLineF>::const_iterator v=right.LineList.begin();
            for(;l!=left.LineList.end() && v!=right.LineList.end();++l,++v) {
                assert(l->Point1.X==v->Point1.X);
                l->Point1.X+=27;
                assert(l->Point1.X!=v->Point1.X);
            }
            assert(l==left.LineList.end() && v==right.LineList.end());
        }
    }
}
int main(){for(unsigned i=0;i<8192;++i)checkLayerCopies(i);puts("8192 deep layer range copies");puts("0051cae0_TEST PASS");return 0;}
