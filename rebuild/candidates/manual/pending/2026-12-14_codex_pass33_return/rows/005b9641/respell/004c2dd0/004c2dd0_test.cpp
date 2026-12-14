#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
#include <new>
class C3DAnimationBlendState {
public:
    C3DAnimationBlendState();
    virtual ~C3DAnimationBlendState();
    void* data;
};
int main() {
    for(unsigned i=0;i<8192;++i) {
        unsigned memory[2]={i+1,0x76543210u};
        C3DAnimationBlendState* state=new(memory) C3DAnimationBlendState;
        assert(memory[0] && state->data==0);
        struct Resource {void* table;unsigned count;} resource={0,(i%11)+2};
        unsigned before=resource.count;
        if(i&1)state->data=&resource;
        state->C3DAnimationBlendState::~C3DAnimationBlendState();
        assert(resource.count==before-(i&1));
    }
    puts("004c2dd0_TEST PASS 8192 native blend-state constructions and releases");
}
