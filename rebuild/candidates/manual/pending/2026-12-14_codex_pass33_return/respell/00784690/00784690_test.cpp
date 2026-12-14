#include <cassert>
#include <cstdio>
#include <cstring>
#include <stddef.h>
#define FABLE_RETAIL_CROWD_STATE_PASS33
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBOASTINGCROWDCONTROL
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_PODIUM
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCENEMY_ISENEMYOF_PASS30
#define FABLE_RETAIL_CWORLD_OPINIONREACTIONMANAGER
#define FABLE_RETAIL_COPINIONREACTIONMANAGER_ATTACHOPINIONSOURCE
#define FABLE_RETAIL_BERSERK_CLEANUP_PASS29
#define FABLE_RETAIL_CTCHEROOPINIONDEEDLOG
#define FABLE_RETAIL_DEED_FRAME_PASS29
#include "engine/CThing.h"
#include "engine/CWorld.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/EOpinionPostDeedType.h"
#include "engine/CTCHeroOpinionDeedLog.h"
#include "engine/COpinionReactionManager.h"
#include "engine/CTCCreatureGroupBoastingCrowd.h"


namespace {
typedef CTCCreatureGroupBoastingCrowd Crowd;
typedef Crowd::EBoastingCrowdState State;
typedef void(Crowd::*Method)(State);
Method transition;
template<Method M> struct Remember {
    Remember() {transition=M;}
    static Remember instance;
};
template<Method M> Remember<M> Remember<M>::instance;
template struct Remember<&Crowd::EnterCrowdState>;
template<class M> void require(M method) {assert(method!=0);}
template<class T> void field(void* dest,unsigned offset,T value) {
    memcpy(static_cast<unsigned char*>(dest)+offset,&value,sizeof(value));
}
template<class T> T read(const void* ptr,unsigned offset) {
    T value;
    memcpy(&value,static_cast<const unsigned char*>(ptr)+offset,sizeof(value));
    return value;
}
Crowd* group;
unsigned entries;
State result;
}
inline void CTCCreatureGroupBoastingCrowd::EnterCrowdState(State next)
{
    assert(this==group);
    result=next; ++entries;
}

namespace {
unsigned long questStorage[sizeof(CQuestManager)/4+1]={0};
void* head[2];
void* item[2];
CCountedPointer<CQuestManager> singleton() {
    CCountedPointer<CQuestManager> pointer;
    field(&pointer,0,reinterpret_cast<CQuestManager*>(questStorage));
    return pointer;
}
void available(bool value) {
    field(questStorage,0x68,head);
    head[0]=head[1]=value ? item : head;
    item[0]=item[1]=head;
}
}
template<> CCountedPointer<CQuestManager> CTBaseSingletonNoDefaultAlloc<CQuestManager>::PClass=singleton();

int main()
{
    unsigned long block[sizeof(Crowd)/4]={0};
    group=reinterpret_cast<Crowd*>(block);
    assert(transition);
    for (unsigned i=0;i<8192;++i) {
        available((i&1)!=0);
        block[11]=(i/2)%11;
        block[12]=2+(i/22)%3;
        entries=0;
        group->OnHeroEnterBoastingArea();
        assert(entries==(i&1) && (!entries || result==block[12]));
        assert(block[11]==(i/2)%11 && block[12]==2+(i/22)%3);
    }
    puts("00784690_TEST PASS 8192 empty and populated quest boast lists");
    return 0;
}
