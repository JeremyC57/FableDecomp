#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <string.h>
class C3DAnimationStateAlpha {public:unsigned storage[5];};
namespace std {
template<class T> class allocator{};
template<class T,class A=allocator<T> > class vector {public:void push_back(const T&);};
}
class C3DAnimationBlendState {
public:void AddCombinationBlend(const C3DAnimationStateAlpha&);
    void checkOwn(){MakeOwnCopyOfData();}
private:void MakeOwnCopyOfData();
};
static unsigned data[12],state[2],calls,copies,errors;static C3DAnimationStateAlpha alpha;
inline void C3DAnimationBlendState::MakeOwnCopyOfData(){
    if(this!=reinterpret_cast<C3DAnimationBlendState*>(state))++errors;
    ++copies;state[1]=reinterpret_cast<unsigned>(data);
}
namespace std {
template<> inline void vector<C3DAnimationStateAlpha>::push_back(const C3DAnimationStateAlpha& x){
    if(this!=reinterpret_cast<vector<C3DAnimationStateAlpha>*>(data+3)||&x!=&alpha||calls!=0||copies!=1)++errors;
    ++calls;memcpy(data+6,x.storage,sizeof(x.storage));
}
}
int main(){C3DAnimationBlendState* blend=reinterpret_cast<C3DAnimationBlendState*>(state);
    blend->checkOwn();reinterpret_cast<std::vector<C3DAnimationStateAlpha>*>(data+3)->push_back(alpha);
    for(unsigned i=0;i<8192;++i){
        calls=copies=errors=0;state[1]=i;for(unsigned k=0;k<5;++k)alpha.storage[k]=i*137+k;
        blend->AddCombinationBlend(alpha);
        if(copies!=1||calls!=1||errors||memcmp(alpha.storage,data+6,sizeof(alpha.storage)))return 1;
    }
    puts("00a3c310_TEST PASS 8192 copy-on-write and vector-target cases");return 0;
}
