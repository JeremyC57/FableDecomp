#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
#include <cstring>
namespace NUISystem {
class CUIState {
public:
    unsigned flags,mode;
    float position[2],zoom[2];
    unsigned char colour[4];
    float time;
    bool linear;
    explicit CUIState(unsigned s) {
        flags=s*2654435761u;mode=s%4;
        position[0]=float(int(s)-300);position[1]=float(int(s%397)-222);
        zoom[0]=s*.125f;zoom[1]=(s%43)*.25f;
        for(unsigned i=0;i<4;++i)colour[i]=static_cast<unsigned char>((s*(31+i))>>(i*2));
        time=float(int(s%31)-10);linear=(s&4)!=0;
    }
    CUIState(const CUIState&);
};
}
int main(){
    assert(sizeof(NUISystem::CUIState)==36);
    for(unsigned n=0;n<8192;++n){
        NUISystem::CUIState original(n),copy(original);
        assert(copy.flags==original.flags && copy.mode==original.mode && copy.time==original.time && copy.linear==original.linear);
        assert(!memcmp(copy.position,original.position,sizeof(copy.position)) && !memcmp(copy.zoom,original.zoom,sizeof(copy.zoom)));
        assert(!memcmp(copy.colour,original.colour,4));
        original.colour[0]^=255;assert(copy.colour[0]!=original.colour[0]);
    }
    puts("00429e29_TEST PASS 8192 UI state field copies");
}
