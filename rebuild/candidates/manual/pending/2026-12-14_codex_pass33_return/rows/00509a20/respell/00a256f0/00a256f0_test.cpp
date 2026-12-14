#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
class C3DMeshInfo {public:void BeginLoading(unsigned long,bool,bool) const;};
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

int main()
{
    static Previous prior;
    unsigned nextID=1;
    for (unsigned sample=0;sample<8192;++sample) {
        unsigned lods=1+sample%4;
        unsigned requested=(sample>>2)%8;
        unsigned chosen=requested<lods?requested:lods-1;
        bool resident=(sample&32)!=0;
        bool fresh=(sample&64)!=0;
        bool urgent=(sample&128)!=0;
        reportBytes=sample&256;
        memset(bank,0,sizeof(bank)); memset(context,0,sizeof(context)); memset(dataState,0,sizeof(dataState));
        memset(emptyLOD,0,sizeof(emptyLOD));
        context[1]=(unsigned)bank; context[2]=index=(sample*13u)%62u+1;
        bank[0x20/4]=(unsigned)sizes;
        unsigned* queue=bank+(0x170+0x40)/4;
        unsigned* sentinel=queue+1; queue[4]=queue[5]=(unsigned)sentinel; queue[11]=sample*17;
        entry[1]=(unsigned)bank; entry[2]=index;
        unsigned size=0; offsetTotal=0;
        for(unsigned i=0;i<lods;++i) {
            context[20+i]=10+((sample*13+i*47)%16789);
            if(i<chosen)offsetTotal+=context[20+i];
            if(i==chosen)size=context[20+i];
        }
        end=offsetTotal+size;
        MeshLoadingPriority=1+(sample%6);
        expectedPriority=urgent?4:MeshLoadingPriority;
        pendingBytes[9]=sample*31;
        upstream[0]=pending[0]=4; upstream[1]=pending[1]=(unsigned)destroyCounted;
        if(!fresh) {
            context[3]=(unsigned)dataState;
            if(resident) dataState[2+chosen]=(unsigned)emptyLOD;
        }
        fileCalls=openCalls=0;
        ((C3DMeshInfo*)context)->BeginLoading(requested,(sample&512)!=0,urgent);
        if(resident&&!fresh) {
            assert(openCalls==0&&fileCalls==0&&queue[8]==0&&context[3]==(unsigned)dataState);
            continue;
        }
        assert(openCalls==1&&fileCalls==1&&upstream[0]==4);
        unsigned* data=(unsigned*)context[3];
        if(fresh)assert(data[7]==nextID++&&data[1]==1);
        unsigned* mesh=(unsigned*)data[2+chosen];
        assert(mesh&&mesh[11]==(unsigned)context&&((unsigned char*)mesh)[0x30]==chosen);
        assert(mesh[2]==(unsigned)queue&&mesh[3]==(unsigned)sentinel&&mesh[4]==(unsigned)sentinel);
        assert(queue[8]==1&&queue[9]==mesh[5]&&mesh[5]==0x44+(reportBytes?0x48+sample*31:0));
        assert(pending[0]==(reportBytes?5u:4u)&&data[6]==0);
        ::operator delete(mesh);
        if(fresh)::operator delete(data);
    }
    puts("00a256f0_TEST PASS 8192 native LOD bounds, fallback, resident paths, urgent reads, offsets and loading queues");
}
