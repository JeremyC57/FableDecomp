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
typedef CNavigationAreaUpdate::CNavigationLayerUpdate Layer;
typedef CNavigationAreaUpdate::CSwitchableBlockage Block;
namespace std {
template<> inline list<C2DLineF>::iterator list<C2DLineF>::erase(iterator first,iterator last) {
    while(first!=last) erase(first++);
    return last;
}
}
namespace std {template<> Layer* __fastcall __uninitialized_copy(Layer*,Layer*,Layer*,const __false_type&);}
namespace std {template list<C2DLineF>& list<C2DLineF>::operator=(const list<C2DLineF>&); }
namespace std {
template vector<C2DLineF>& vector<C2DLineF>::operator=(const vector<C2DLineF>&);
template vector<Block>& vector<Block>::operator=(const vector<Block>&);
}
static void fillLayer(Layer& layer,unsigned seed) {
    unsigned n=seed%5,m=(seed/3)%4;
    for(unsigned i=0;i<n;++i) {
        C2DLineF l;l.Point1.X=float(seed);l.Point1.Y=float(i);l.Point2=l.Point1;push(layer.LineList,l);
    }
    for(i=0;i<m;++i) {
        Block block;block.UniqueID=0x457100000000ui64+seed+i;
        C2DLineF l;l.Point1.X=float(seed+i);l.Point1.Y=float(i);l.Point2=l.Point1;block.LineList.push_back(l);push(layer.SwitchableBlockages,block);
    }
}
static void check(const Layer& layer,unsigned seed) {
    assert(layer.LineList.size()==seed%5 && layer.SwitchableBlockages.size()==(seed/3)%4);
    for(unsigned i=0;i<layer.LineList.size();++i) assert(layer.LineList[i].Point2.X==float(seed)&&layer.LineList[i].Point1.Y==float(i));
    for(i=0;i<layer.SwitchableBlockages.size();++i) {
        const Block& block=layer.SwitchableBlockages[i];assert(block.UniqueID==0x457100000000ui64+seed+i);
        std::list<C2DLineF>::const_iterator it=block.LineList.begin();assert(it->Point1.X==float(seed+i));++it;assert(it==block.LineList.end());
    }
}
int main(){
    for(unsigned n=0;n<8192;++n){
        Layer value[5];unsigned count=n%6;
        for(unsigned i=0;i<5;++i)fillLayer(value[i],n+i);
        Layer* dst=static_cast<Layer*>(malloc(5*sizeof(Layer)));
        assert(std::__uninitialized_copy(value,value+count,dst,std::__false_type())==dst+count);
        for(i=0;i<count;++i){check(dst[i],n+i);if(dst[i].LineList.size())dst[i].LineList[0].Point1.Y=9999;check(value[i],n+i);dst[i].~Layer();}
        free(dst);
    } puts("8192 native navigation-layer storage scenarios");puts("0051c590_TEST PASS");return 0;
}
