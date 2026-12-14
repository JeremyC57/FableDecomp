#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <string.h>
class CRenderStateManager {
public:
    struct State {
        unsigned long current,desired,mask,param;
        bool dirty;
        unsigned char type,stage;
    };
    struct Entry { State* state; unsigned long value; };
    void* prefix[2];
    Entry stack[1024];
    State* updates[256];
    State* all[256];
    long size,queued,total;
    unsigned long bit;
    void RestoreCaptureBlock();
};
int main()
{
    typedef CRenderStateManager::State State;
    CRenderStateManager m;
    State state[129];
    for(int i=0;i<8192;++i) {
        memset(&m,0,sizeof m); memset(state,0,sizeof state);
        int n=i%129;
        int base=i%24;
        m.size=base+n+1;
        m.bit=2ul<<(i%28);
        m.stack[base].state=state;
        state[0].type=4;
        for(int k=1;k<=n;++k) {
            State& s=state[k];
            m.stack[base+k].state=&s;
            m.stack[base+k].value=123*i+k;
            s.mask=m.bit+1;
            s.type=(unsigned char)(k%4);
            s.dirty=((k+i)&1)!=0;
            if(s.dirty) m.updates[m.queued++]=&s;
        }
        long count=m.queued;
        m.RestoreCaptureBlock();
        if(m.size!=base || m.queued!=n || m.bit!=(1ul<<(i%28)) || state[0].dirty) return 1;
        int prior=0;
        for(int k=1;k<=n;++k) {
            State& s=state[k];
            if(!s.dirty || s.mask!=1 || s.current || s.desired!=(unsigned long)(123*i+k)) return 1;
            if(((k+i)&1) && m.updates[prior++]!=&s) return 1;
        }
        for(int k=n;k>=1;--k)
            if(!((k+i)&1) && m.updates[count++]!=&state[k]) return 1;
        if(count!=n) return 1;
    }
    puts("00a05840_TEST PASS 8192 capture stacks");
    return 0;
}
