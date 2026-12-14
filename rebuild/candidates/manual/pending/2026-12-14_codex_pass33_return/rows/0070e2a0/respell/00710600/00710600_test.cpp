#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
class C3DAnimationBlendState {public:C3DAnimationBlendState& operator=(const C3DAnimationBlendState&);};
struct Shared {virtual ~Shared(){}virtual void Delete()const;
    unsigned refs;mutable unsigned released;Shared** target;Shared* replacement;
};
inline void Shared::Delete()const {++released;if(target)*target=replacement;}
int main(){
    Shared items[3];unsigned dest[4],src[4];
    for(unsigned i=0;i<16384;++i){
        for(unsigned j=0;j<3;++j){items[j].refs=1+i%9;items[j].released=0;items[j].target=0;}
        Shared* a=(i&1)?items:0;Shared* b=(i&2)?items+1:0;
        if(i&4)b=a;bool change=(i&8)!=0;
        dest[0]=src[2]=i;src[0]=dest[2]=~i;dest[1]=reinterpret_cast<unsigned>(a);src[1]=reinterpret_cast<unsigned>(b);
        if(change && a){a->target=reinterpret_cast<Shared**>(src+1);a->replacement=items+2;}
        unsigned refs[3]={items[0].refs,items[1].refs,items[2].refs},del=0;
        Shared* after=b;if(a!=b){if(a && --refs[0]==0){++del;if(change)after=items+2;}if(after)++refs[after-items];}
        C3DAnimationBlendState& result=(*reinterpret_cast<C3DAnimationBlendState*>(dest)=*reinterpret_cast<const C3DAnimationBlendState*>(src));
        if(reinterpret_cast<unsigned*>(&result)!=dest||dest[0]!=i||dest[2]!=~i||dest[1]!=reinterpret_cast<unsigned>(after)||items[0].released!=del)return 1;
        for(j=0;j<3;++j)if(items[j].refs!=refs[j])return 2;
    }
    puts("00710600_TEST PASS 16384 typed blend assignments including aliasing and post-release source reload");return 0;
}
