#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CWORLDMAP_NAVIGATION_AREA_UPDATE_PASS31
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_PEEKCLASSLIST
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_MINIMAP_AREA_FILTER_PASS31
#define FABLE_RETAIL_MAP_CACHED_VOLUMES_PASS26
#include "fable_string.h"
#include "engine/C2DBoxI.h"
#include "engine/CThingPhysical.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_OverlappingArea.h"
#include "engine/CThingFilter_HasNavigationInformation.h"
#include "engine/CThingFilter_IsInQuestOrNullQuest.h"
#include "engine/CFilter_Bind3.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <stdlib.h>
struct Text {char* chars;unsigned length,capacity,fast,ref;char storage[80];};
static Text strings[256];static unsigned top;
static Text*& text(CCharString& s){return reinterpret_cast<Text*&>(s);}
static const Text* text(const CCharString& s){return reinterpret_cast<Text* const&>(s);}
static const char* str(const CCharString& s){return text(s)?text(s)->chars:"";}
static void init(CCharString& s,const char* p,unsigned n){assert(n<80&&top<256);Text* t=strings+top++;memcpy(t->storage,p,n);t->storage[n]=0;t->chars=t->storage;t->length=n;t->ref=1;t->capacity=n+1;t->fast=0;text(s)=t;}
inline CCharString::CCharString(){text(*this)=0;}
inline CCharString::CCharString(const CCharString& s){text(*this)=const_cast<Text*>(text(s));}
inline CCharString::CCharString(const char* s,long n){init(*this,s,n<0?strlen(s):n);}
inline CCharString::~CCharString(){}
static unsigned actor[128],search[10],physics[4],seed,passMask;
static float boundX,boundY,boundRadius;
static unsigned navCalls,visits[3],actorSlots[80],physicsSlots[100];
inline void CTCPhysicsBase::GetBoundingInfo(C3DVector& pos,float& radius) const {
    assert((const void*)this==physics);++visits[0];pos.X=boundX;pos.Y=boundY;pos.Z=1;radius=boundRadius;
}
struct HasNavigationVirtual {
    virtual bool layers() const {assert((const void*)this==physics);++navCalls;return (seed&16)!=0;}
};
struct BlockNavigationVirtual {
    virtual bool canBlock() const {assert((const void*)this==actor);++visits[1];return (passMask&2)!=0;}
};
static HasNavigationVirtual hasNav;
static BlockNavigationVirtual canBlock;

static C2DBoxI requested,mapArea;
struct ClassNode{ClassNode* next,*prev;CClass* value;};
static ClassNode classHead,classEntry,classEntry2;
static ClassNode* headPtr=&classHead;
inline const std::list<CClass*>& CThingSearchTools::PeekClassList()const{assert(this==reinterpret_cast<CThingSearchTools*>(search));return reinterpret_cast<const std::list<CClass*>&>(headPtr);}
inline bool CThingFilter_IsInQuestOrNullQuest::operator()(const CThing& p)const{assert(&p==reinterpret_cast<CThing*>(actor));++visits[2];return (passMask&4)!=0;}

typedef CFilter_Bind3<CThingFilter_OverlappingArea,CThingFilter_HasNavigationInformation,CThingFilter_IsInQuestOrNullQuest> NavFilter;
typedef std::list<const CThingPhysical*> Results;
struct StandaloneSearch : CThingSearchTools { using CThingSearchTools::PeekClassList; };
int main() {
    unsigned saved=top;
    actorSlots[55]=(*reinterpret_cast<unsigned**>(&canBlock))[0];
    physicsSlots[42]=(*reinterpret_cast<unsigned**>(&hasNav))[0];
    physics[0]=reinterpret_cast<unsigned>(physicsSlots);
    assert(&reinterpret_cast<StandaloneSearch*>(search)->PeekClassList()==reinterpret_cast<std::list<CClass*>*>(&headPtr));
    C3DVector centre; float rho;
    reinterpret_cast<const CTCPhysicsBase*>(physics)->GetBoundingInfo(centre,rho);
    CThingPhysical& physical=*reinterpret_cast<CThingPhysical*>(actor);
    {
        CCharString name("Quest",-1);CThingFilter_IsInQuestOrNullQuest inQuest(name);
        passMask=4;assert(inQuest(physical));
    }
    for(seed=0;seed<8192;++seed) {
        top=saved;CCharString name("Quest",-1);C2DBoxI area;area.TLX=-2;area.TLY=-3;area.BRX=8;area.BRY=7;
        CThingFilter_OverlappingArea overlap(area);CThingFilter_HasNavigationInformation navigable;
        CThingFilter_IsInQuestOrNullQuest quest(name);NavFilter filter(overlap,navigable,quest);
        unsigned count=seed%3, visibility=(seed%7)?12u:seed&63, type=(seed/3)%5;
        actor[0]=reinterpret_cast<unsigned>(actorSlots);actor[0x6c/4]=type;
        reinterpret_cast<unsigned char*>(actor)[0x91]=static_cast<unsigned char>(visibility);
        bool hasPhysics=(seed%11!=0);actor[0x60/4]=hasPhysics?reinterpret_cast<unsigned>(physics):0;
        classHead.next=classHead.prev=count?&classEntry:&classHead;
        classEntry.next=classEntry.prev=&classHead;classEntry.value=reinterpret_cast<CClass*>(actor);
        if(count==2) {classEntry.next=&classEntry2;classHead.prev=&classEntry2;classEntry2.prev=&classEntry;classEntry2.next=&classHead;classEntry2.value=classEntry.value;}
        boundRadius=float(seed%4)+((seed&64)?0.25f:0);
        boundX=float(int((seed/13)%20)-7);boundY=float(int((seed/29)%18)-6);
        long grows=long(boundRadius)+unsigned((seed&64)!=0);
        passMask=seed/5;navCalls=0;memset(visits,0,sizeof(visits));
        Results output;output.push_back(0);
        reinterpret_cast<const CThingSearchTools*>(search)->GetAllThings<CThingPhysical>(filter,output);
        unsigned scanned=count*unsigned((visibility&0x2d)==0xc&&(type&3)==3&&hasPhysics);
        unsigned in=scanned*unsigned(long(boundX)>=-2-grows && long(boundX)<8+grows && long(boundY)>=-3-grows && long(boundY)<7+grows);
        unsigned accepted=in*unsigned((passMask&6)==6);
        assert(visits[0]==scanned && navCalls==in && visits[1]==in && visits[2]==in*unsigned((passMask&2)!=0));
        Results::const_iterator it=output.begin();assert(*it==0);++it;
        for(unsigned j=0;j<accepted;++j,++it)assert(it!=output.end()&&*it==&physical);
        assert(it==output.end());
    }
    puts("8192 native scans with type, bounds, physics and quest controls");puts("00516200_TEST PASS");return 0;
}
