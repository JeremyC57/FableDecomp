#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <assert.h>
#include <string.h>
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_GUARD_FRAMEUPDATE_PASS29
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_HOMEBUILDING
#define FABLE_RETAIL_CTHINGAICREATURE_SAVE
#define FABLE_RETAIL_CTHINGAICREATURE_WORKBUILDING
#define FABLE_RETAIL_CTHINGAICREATURE_BUILDING_GETTERS_PASS26
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_UPDATE_CURFEW_PASS29
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_IS_THING_ALIVE_NOINLINE
#include "engine/CThingAICreature.h"
struct VillageProbe;
#define private private: friend struct ::VillageProbe; private
#include "engine/CTCVillage.h"
#undef private
#include "engine/ThingAlive.h"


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
template<class Node>
static void circular(Image<Node>* nodes,int count){
    for(int i=0;i<=count;++i){
        Node* node=nodes[i].value();
        node->_M_next=nodes[i==count?0:i+1].value();
        node->_M_prev=nodes[i==0?count:i-1].value();
    }
}

struct VillageProbe {
    static bool run(CTCVillage& village,CThingBuilding* building){
        return village.BuildingContainsCorrectVillagers(building);
    }
};
typedef std::_List_node<CIntelligentPointer<CThingAICreature> > Node;
static Image<CThingBuilding> site,other;
static Image<CThingAICreature> actors[4];
static union {double align; unsigned char data[2048];} physics[4];
static C3DVector* location(int i){return reinterpret_cast<C3DVector*>(physics[i].data+12);}
static int count,expected[4],checks;
#ifndef FABLE_TEST_POINTER_OWNERS
const C3DVector& CThing::GetPos() const{
    assert(checks<count && this==actors[expected[checks]].value());
    return *location(expected[checks]);
}
#endif
bool CThingBuilding::IsPointInside(const C3DVector& point)const{
    assert(this==site.value() && checks<count);
    int index=expected[checks++];
    assert(&point==location(index) && point.Y==index && point.Z==-5.0f);
    return point.X>0;
}
int main(){
    Image<CTCVillage> village;
    Image<Node> nodes[5];
    CBaseObjectPointer actor[4],home[4];
    int cases=0;
    for(int kind=0;kind<3;++kind){
        CThingBuilding* building=kind ? site.value() : 0;
        site.data[0x91]=kind==1 ? 1:0;
        for(int n=0;n<=4;++n){
            for(int mask=0;mask<4096;++mask){
                circular(nodes,n);
                putPointer(village.data,0x2c,nodes[0].value());
                int states[4],visited=0;
                bool result=kind==2;
                count=checks=0;
                for(int i=0;i<n;++i){
                    int state=states[i]=(mask>>(3*i))&7;
                    bool resident=state==3 || state==4;
                    bool inside=state==3 || state==6;
                    Node* node=nodes[i+1].value();
                    actor[i].refcount=2;
                    actor[i].object=state==1 ? 0 : actors[i].value();
                    putPointer(&node->_M_data,4,state==0 ? 0 : actor+i);
                    actors[i].data[0x91]=state==2 ? 1:0;
                    home[i].refcount=2;
                    home[i].object=resident ? site.value() : state==7 ? 0 : other.value();
                    putPointer(actors[i].data,0x168+4,home+i);
                    putPointer(actors[i].data,0x60,physics[i].data);
                    C3DVector* point=location(i);
                    point->X=inside ? 1.0f:-1.0f;point->Y=float(i);point->Z=-5.0f;
                    if(result){
                        ++visited;
                        if(state>=3){
                            expected[count++]=i;
                            result=resident==inside;
                        }
                    }
                }
                assert(VillageProbe::run(*village.value(),building)==result && count==checks);
                for(int i=0;i<n;++i){
                    bool expired=i<visited && states[i]==1;
                    bool lost=i<visited && states[i]==7;
                    assert(actor[i].refcount==(expired?1:2) && home[i].refcount==(lost?1:2));
                    assert(readNode(&nodes[i+1].value()->_M_data)==((expired||!states[i]) ? 0:actor+i));
                    assert(readNode(actors[i].data+0x168)==(lost ? 0:home+i));
                }
                ++cases;
            }
        }
    }
    printf("00658ec3_TEST PASS %d villagers, containment and lifetime paths\n",cases);
    return 0;
}
