#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
#include <cmath>
#include <cstring>
namespace NUISystem {
class CUIStateDef {
public:
    unsigned char base[0x3c];unsigned graphic,flags,mode;
    float pos[2],zoom[2],rgba[4],time;
    unsigned array[3];bool linear;
};
class CUIState {
public:
    unsigned flags,mode;float pos[2],zoom[2];unsigned char bgra[4];float time;bool linear;
    CUIState(const CUIStateDef&);
};
}
static unsigned char channel(float x) {
    const float scaled=x*255.0f;const float low=static_cast<float>(floor(scaled));
    int i=static_cast<int>(low);const float delta=scaled-low;
    if(delta>0.5f || (delta==0.5f && (i&1)))++i;
    return static_cast<unsigned char>(i);
}
int main(){
    using namespace NUISystem;
    assert(sizeof(CUIState)==36 && sizeof(CUIStateDef)==124);
    for(unsigned k=0;k<8192;++k){
        CUIStateDef def;
        memset(&def,0,sizeof(def));def.flags=k*313u;def.mode=k%4;
        def.pos[0]=float(int(k)-400);def.pos[1]=-def.pos[0];
        def.zoom[0]=(k%127)*0.125f;def.zoom[1]=(k%33)*0.03125f;
        for(unsigned i=0;i<4;++i)def.rgba[i]=(float((k*(i+5)+i*61)%300)-17.0f+((k>>i)&1)*0.5f)/255.0f;
        def.time=float(int(k%65)-17);def.linear=(k&16)!=0;
        CUIState state(def);
        assert(state.flags==def.flags && state.mode==def.mode && state.time==def.time && state.linear==def.linear);
        assert(!memcmp(state.pos,def.pos,8) && !memcmp(state.zoom,def.zoom,8));
        assert(state.bgra[2]==channel(def.rgba[0]) && state.bgra[1]==channel(def.rgba[1]) && state.bgra[0]==channel(def.rgba[2]) && state.bgra[3]==channel(def.rgba[3]));
    }
    puts("0052f440_TEST PASS 8192 UI state conversions and rounded BGRA channels");
}
