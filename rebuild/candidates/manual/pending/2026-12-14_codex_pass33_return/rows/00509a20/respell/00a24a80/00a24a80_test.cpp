#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
class C3DMeshInfo {public:void BeginLoadingStats(bool) const;};
extern long MeshLoadingPriority;
extern unsigned bank[300], entry[4], context[28], dataState[8], oldStats[13], emptyLOD[13];
extern unsigned sizes[64][3], pendingBytes[18];
extern unsigned index, end, offsetTotal, expectedPriority, reportBytes, fileCalls, openCalls, oldDeleted;
extern unsigned upstream[3], pending[3];
extern void __fastcall destroyCounted(void*);
struct Previous {
    virtual void destroy() const { abort(); }
    virtual void releaseOld() const { assert(this == (void*)oldStats); ++oldDeleted; }
};

#include <stdio.h>
void TestLoadingStats(unsigned scenario)
{
    static Previous prior;
    static unsigned nextID=1;
    bool fresh = (scenario & 1) != 0;
    bool old = !fresh && (scenario & 2) != 0;
    bool release = (scenario & 4) != 0;
    unsigned lods = (scenario >> 3) % 5;
    unsigned loadedIndex = (scenario >> 6) % 5;
    bool skip = !fresh && loadedIndex < lods;
    reportBytes = scenario & 256;
    expectedPriority = (scenario >> 7) % 6 + 1;
    MeshLoadingPriority = expectedPriority;
    memset(bank,0,sizeof(bank)); memset(context,0,sizeof(context)); memset(dataState,0,sizeof(dataState));
    oldStats[0]=*(unsigned*)&prior; oldStats[1]=release ? 1 : 3;
    context[1]=(unsigned)bank; context[2]=index=(scenario*13u)%62u+1;
    bank[0x20/4]=(unsigned)sizes;
    unsigned* queue=bank+(0x170+0x40)/4;
    unsigned* sentinel=queue+1;
    queue[0x10/4]=(unsigned)sentinel; queue[0x14/4]=(unsigned)sentinel; queue[0x2c/4]=scenario*271;
    entry[1]=(unsigned)bank; entry[2]=index;
    sizes[index][1]=end=130000+scenario;
    pendingBytes[9]=scenario*31;
    upstream[0]=pending[0]=4; upstream[1]=pending[1]=(unsigned)destroyCounted;
    offsetTotal=0;
    for (unsigned i=0;i<4;++i) {
        context[20+i]=i<lods?50+((scenario*31+i*17)%10000):0;
        offsetTotal+=context[20+i];
    }
    if (!fresh) {
        context[3]=(unsigned)dataState;
        if (loadedIndex < 4) dataState[2+loadedIndex]=(unsigned)emptyLOD;
        if (old) dataState[6]=(unsigned)oldStats;
    }
    fileCalls=openCalls=oldDeleted=0;
    ((const C3DMeshInfo*)context)->BeginLoadingStats((scenario & 512)!=0);
    assert(upstream[0]==4 && fileCalls==!skip && openCalls==!skip);
    if (skip) {
        assert(context[3]==(unsigned)dataState && dataState[6]==(old?(unsigned)oldStats:0) && queue[8]==0);
        assert(oldDeleted==0 && pending[0]==4);
        return;
    }
    unsigned* data=(unsigned*)context[3];
    if (fresh) {
        assert(data!=dataState && data[1]==1 && data[7]==nextID++);
        for(unsigned lod=0;lod<4;++lod) assert(data[2+lod]==0);
    } else assert(data==dataState);
    unsigned* stats=(unsigned*)data[6];
    assert(stats && stats!=oldStats && stats[1]==1 && stats[2]==(unsigned)queue);
    assert(stats[3]==(unsigned)sentinel && stats[4]==(unsigned)sentinel);
    assert(sentinel[3]==(unsigned)stats && sentinel[4]==(unsigned)stats);
    assert(queue[8]==1 && stats[6]==scenario*271 && stats[5]==queue[9]);
    assert(stats[5]==0x44+(reportBytes?0x48+scenario*31:0));
    assert(stats[7]==0 && stats[8]==0 && stats[9]==(reportBytes?(unsigned)pendingBytes:0));
    assert(pending[0]==(reportBytes?5u:4u));
    assert(stats[11]==(unsigned)context && ((unsigned char*)stats)[0x30]==4 && ((unsigned char*)stats)[0x31]==0);
    assert(oldDeleted==(old && release));
    if (old) assert(oldStats[1]==(release?0u:2u));
    ::operator delete(stats);
    if(fresh) ::operator delete(data);
}

int main()
{
    for(unsigned i=0;i<8192;++i) TestLoadingStats(i);
    puts("00a24a80_TEST PASS 8192 native allocation, resident LOD, priority, offset, replacement and loading queue cases");
}
