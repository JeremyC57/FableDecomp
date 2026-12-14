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
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_MODE_DRAGON_LANDED_PASS33
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CMODESTANDBASE_ACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_DEACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_PASS22_VTABLE
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_PLAYERMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETPLAYERMANAGER
#include "engine/CThingPlayerCreature.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"
#include "engine/CMainGameComponent.h"
#include "engine/NCreatureMode_CModeDragonLanded.h"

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
    assert(PData->refcount>1);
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

#ifndef FABLE_TEST_POINTER_OWNERS
void CBaseIntelligentPointer::SetPItem(CBaseObject* item){
    if(PData && item && PData->object==item)return;
    if(PData)--PData->refcount;
    PData=item?readNode(item):0;
    if(PData){assert(PData->object==item);++PData->refcount;}
}
#endif

typedef NCreatureMode::CModeDragonLanded Mode;
static Image<Mode> owner;
static Image<CMainGameComponent> game;
static Image<CPlayerManager> manager;
static Image<CPlayer> players[2];
static Image<CThingPlayerCreature> characters[2];
CMainGameComponent* CMainGameComponent::PMainGameComponent=game.value();
static int calls;
static CBaseObjectPointer* before;
static const void* target(){return owner.data+0x74;}

void CModeStandBase::OnActivate()
{
    assert(this==owner.value() && calls++==0 && readNode(target())==before);
    putPointer(game.data,0x1c,manager.value());
}

#ifndef FABLE_TEST_POINTER_OWNERS
CBaseIntelligentPointer::CBaseIntelligentPointer() : PData(0) {}
CBaseIntelligentPointer::~CBaseIntelligentPointer(){if(PData)--PData->refcount;}
CPlayer& CPlayerManager::GetMainPlayer(){
    assert(this==manager.value() && calls==1);
    return *players[MainPlayer].value();
}
CThingPlayerCreature* CPlayer::GetPControlledCreature() const {
    return static_cast<CThingPlayerCreature*>(reinterpret_cast<const CBaseIntelligentPointer*>(
        reinterpret_cast<const unsigned char*>(this)+0x2c)->GetPItem());
}
#endif

int main(){
    int count=0;
    CPlayer* list[]={players[0].value(),players[1].value()};
    putPointer(manager.data,0x0c,list);
    putPointer(manager.data,0x10,list+2);
    putPointer(manager.data,0x14,list+2);
    for(int which=0;which<2;++which)
    for(int original=0;original<4;++original)
    for(int current=0;current<4;++current)
    for(int alternate=0;alternate<4;++alternate){
        CBaseObjectPointer nodes[4];
        for(int i=0;i<4;++i){
            nodes[i].object=i<2?0:characters[i-2].value();
            nodes[i].refcount=1;
            if(i>1)putPointer(characters[i-2].data,4,nodes+i);
        }
        manager.value()->MainPlayer=which;
        for(int j=0;j<2;++j){
            memcpy(players[j].data+0x28,&j,4);
            int k=j==which?current:alternate;
            putPointer(players[j].data,0x30,k?nodes+k:0);
            if(k)++nodes[k].refcount;
        }
        before=original?nodes+original:0;
        if(before)++before->refcount;
        memset(owner.data,0xe3,sizeof(owner.data));
        putPointer(owner.data,0x78,before);
        putPointer(game.data,0x1c,0);
        calls=0;
        owner.value()->Mode::OnActivate();
        assert(calls==1 && readNode(target())==(current>1?nodes+current:0));
        for(int l=0;l<4;++l){
            unsigned long expected=1+(l>0 && alternate==l)+(l>1 && current==l?2:0);
            assert(nodes[l].refcount==expected);
        }
        assert(readNode(players[which].data+0x2c)==(current>1?nodes+current:0));
        for(unsigned jx=0;jx<sizeof(Mode);++jx)
            if(jx<0x78 || jx>=0x7c) assert(owner.data[jx]==0xe3);
        ++count;
    }
    printf("008d74b0_TEST PASS %d player, activation order and target lifetime cases\n",count);
    return 0;
}
