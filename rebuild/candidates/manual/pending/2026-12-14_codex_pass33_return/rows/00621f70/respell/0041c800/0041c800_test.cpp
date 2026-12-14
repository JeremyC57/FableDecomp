#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_STLP_TREE_NODES_ONLY_PASS32
#define FABLE_RETAIL_STLP_TREE_COPY_CTOR_SMINMAX
#include "stlport/fable_map.h"
#include <cstdio>
#include <cassert>
#include <cstring>
int main(){
    unsigned cases=0;
    for(unsigned layout=0;layout<512;++layout){
        std::_Rb_tree_node_base nodes[10];memset(nodes,0,sizeof(nodes));
        for(unsigned i=0;i<10;++i){
            if(i>0)nodes[i]._M_left=&nodes[i-1];
            if(i<9&&(layout&(1u<<i)))nodes[i]._M_right=&nodes[i+1];
        }
        for(unsigned start=0;start<10;++start){
            unsigned last=start;
            while(last<9&&(layout&(1u<<last)))++last;
            assert(std::_Rb_tree_node_base::_S_maximum(nodes+start)==nodes+last);++cases;
        }
    }
    printf("0041c800_TEST PASS %u rightmost subtree lookups\n",cases);return 0;
}
