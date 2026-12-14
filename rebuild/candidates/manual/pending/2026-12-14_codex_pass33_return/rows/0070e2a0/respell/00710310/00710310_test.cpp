#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <string.h>
class CAnimSet {public:unsigned char prefix[0x4c]; long priority; unsigned tail;};
struct Node{Node* next;Node* prev;CAnimSet value;};
namespace std {
template<class T> struct _Const_traits {};
template<class T,class Traits> struct _List_iterator {Node* node;};
}
class CAnimSetItPriorityLessThan {};
typedef std::_List_iterator<CAnimSet,std::_Const_traits<CAnimSet> > Iter;
namespace std {
template<class I,class C> void __fastcall __insertion_sort(I,I,C);
template<class I1,class I2,class O,class C> O __fastcall merge(I1,I1,I2,I2,O,C);
}
static unsigned state=71355981;
static unsigned next(){state=state*1664525u+1013904223u;return state;}
int main(){
    Node node[98];Iter input[98],result[98],saved[98],expected[98];
    for(unsigned index=0;index<8192;++index){
        unsigned count=index%95,left=(index/95)%(count+1);
        for(unsigned i=0;i<count+2;++i){unsigned k=next();
            node[i].value.priority=(index&1)?long(k%11)-5:long(k);
            input[i].node=node+i;result[i].node=node+95;
        }
        for(unsigned side=0;side<2;++side){
            unsigned first=side?left:0,last=side?count:left;
            for(i=first+1;i<last;++i){
                Iter v=input[i];unsigned j=i;
                while(j>first && input[j-1].node->value.priority>v.node->value.priority){input[j]=input[j-1];--j;}
                input[j]=v;
            }
        }
        memcpy(saved,input,sizeof(input));unsigned l=0,r=left;
        for(i=0;i<count;++i)
            expected[i]=(l!=left && (r==count || input[l].node->value.priority<=input[r].node->value.priority))?input[l++]:input[r++];
        if(std::merge(input,input+left,input+left,input+count,result+1,CAnimSetItPriorityLessThan())!=result+1+count)return 1;
        if(memcmp(saved,input,(count+2)*sizeof(Iter))||memcmp(result+1,expected,count*sizeof(Iter))||
            result[0].node!=node+95||result[count+1].node!=node+95)return 2;
    }
    puts("00710310_TEST PASS 8192 stable iterator ordering and boundary cases");return 0;
}
