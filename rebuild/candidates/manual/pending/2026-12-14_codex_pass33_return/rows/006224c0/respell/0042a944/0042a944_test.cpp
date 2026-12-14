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

#ifndef FABLE_TEST_LINK_REAL_UI_STATE
inline NUISystem::CUIState::CUIState(const CUIState& other)
    : flags(other.flags), mode(other.mode), time(other.time), linear(other.linear)
{
    memcpy(position,other.position,sizeof position);
    memcpy(zoom,other.zoom,sizeof zoom);
    memcpy(colour,other.colour,sizeof colour);
}
#endif
namespace std {
template<class K,class V> struct pair {
    K first;
    V second;
    pair(const K& key,unsigned seed) : first(key),second(seed) {}
    pair(const pair&);
};
}
int main() {
    typedef std::pair<const unsigned long,NUISystem::CUIState> UIStateRecord;
    assert(sizeof(UIStateRecord)==40);
#ifndef FABLE_TEST_LINK_REAL_UI_STATE
    NUISystem::CUIState a(41),b(a);
    assert(b.flags==a.flags && b.mode==a.mode);
#endif
    for(unsigned n=0;n<8192;++n) {
        unsigned long key=n*7907UL ^ 0x80000000UL;
        UIStateRecord original(key,n),copy(original);
        assert(copy.first==key);
        assert(copy.second.flags==original.second.flags);
        assert(copy.second.mode==original.second.mode);
        assert(copy.second.time==original.second.time);
        assert(copy.second.linear==original.second.linear);
        assert(!memcmp(copy.second.position,original.second.position,sizeof(copy.second.position)));
        assert(!memcmp(copy.second.zoom,original.second.zoom,sizeof(copy.second.zoom)));
        assert(!memcmp(copy.second.colour,original.second.colour,sizeof(copy.second.colour)));
        ++copy.second.flags;
        assert(copy.second.flags!=original.second.flags);
    }
    puts("0042a944_TEST PASS 8192 UI-state pair copies");
}
