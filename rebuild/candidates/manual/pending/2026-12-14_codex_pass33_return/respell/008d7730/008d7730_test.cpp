#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <assert.h>
#include <string.h>
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_GUARD_FRAMEUPDATE_PASS29
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_MODE_JACK_OF_BLADES_FLOAT_PASS33
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CMODESTANDBASE_ACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_DEACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_PASS22_VTABLE
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#include "engine/CThing.h"
#include "engine/ThingAlive.h"
#include "engine/NCreatureMode_CModeJackOfBladesFloat.h"

#include "engine/CBaseObjectPointer.h"

template<class T> union Image {
    double alignment;
    unsigned char data[sizeof(T)];
    T* value(){return reinterpret_cast<T*>(data);}
};

#ifndef FABLE_TEST_POINTER_OWNERS
CBaseObject* CBaseIntelligentPointer::GetPItem() const
{
    if (!PData) return 0;
    if (PData->object) return PData->object;
    assert(PData->refcount==2);
    --PData->refcount;
    PData=0;
    return 0;
}
#endif

static void putPointer(void* start,unsigned int offset,const void* value){
    memcpy(static_cast<unsigned char*>(start)+offset,&value,sizeof(value));
}
static CBaseObjectPointer* readNode(const void* start){
    CBaseObjectPointer* data;
    memcpy(&data,static_cast<const unsigned char*>(start)+4,sizeof(data));
    return data;
}

typedef NCreatureMode::CModeJackOfBladesFloat Mode;
static Image<CThing> emitters[2];
static Image<Mode> owner;
static CThing* killed[2];
static int count;
static bool mark;
void CThing::Kill(bool immediate){
    assert(immediate && count<2 && !IsDead());
    killed[count++]=this;
    if(mark)reinterpret_cast<unsigned char*>(this)[0x91]|=1;
}
int main(){
    int total=0;
    for(int mask=0;mask<256;++mask)
    for(int setting=0;setting<2;++setting)
    for(int left=0;left<4;++left)
    for(int right=0;right<4;++right){
        mark=setting!=0;
        int state[2]={left,right};
        bool dead[2];
        CBaseObjectPointer node[2];
        memset(owner.data,0x7d,sizeof(owner.data));
        for(int i=0;i<2;++i){
            emitters[i].data[0x91]=static_cast<unsigned char>(i? (mask<<1)|(mask>>7) : mask);
            dead[i]=(emitters[i].data[0x91]&1)!=0;
            node[i].object=state[i]>1?emitters[state[i]-2].value():0;
            node[i].refcount=2;
            putPointer(owner.data,0x78+8*i,state[i]?node+i:0);
        }
        count=0;
        owner.value()->Mode::OnDeactivate();
        int expected=0;
        for(int j=0;j<2;++j){
            int id=state[j]-2;
            if(id>=0 && !dead[id]){
                assert(expected<count && killed[expected++]==emitters[id].value());
                if(mark)dead[id]=true;
            }
            assert(readNode(owner.data+0x74+8*j)==(id>=0?node+j:0));
            assert(node[j].refcount==(state[j]==1?1:2));
        }
        assert(expected==count);
        for(int z=0;z<2;++z)assert(emitters[z].value()->IsDead()==dead[z]);
        ++total;
    }
    printf("008d7730_TEST PASS %d emitter, flag and shared-target cases\n",total);
    return 0;
}
