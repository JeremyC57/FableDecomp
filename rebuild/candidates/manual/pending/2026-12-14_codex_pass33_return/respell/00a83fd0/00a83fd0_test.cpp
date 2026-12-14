#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <assert.h>
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_CVECTORMAP_DEALLOCATEMEMORY
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#include "engine/CVectorMap.h"
#include "engine/CCountedPointer.h"
namespace {int freed;}
class CNavConnectorNode {
public:
    ~CNavConnectorNode(){ ++freed; }
};
typedef CCountedPointer<CNavConnectorNode> Pointer;
typedef CVectorMap<long, Pointer> Connectors;
typedef std::pair<long, Pointer> Item;
int main(){
    Connectors c;
#ifndef NAV_TEST_ALGORITHMS
    Item sample;
    assert(std::__copy(&sample,&sample,&sample,std::random_access_iterator_tag(),(int*)0)==&sample);
    std::__destroy_aux(&sample,&sample,std::__false_type());
#endif
    for(int i=0;i<4096;++i){
        int n=i%49;
        freed=0;
        for(int j=0;j<n;++j) {
            Pointer p(new CNavConnectorNode);
            c.push_back(Item(j,p));
            if(j%3==0)c.push_back(Item(-j,p));
        }
        assert(freed==0);
        c.DeallocateMemory();
        assert(c.empty() && !c.capacity() && freed==n);
        c.DeallocateMemory();
        assert(c.empty() && !c.capacity() && freed==n);
    }
    printf("00a83fd0_TEST PASS 4096 cases\n");
    return 0;
}
