#define FABLE_TEST_LINK_SUBJECT
#ifdef FABLE_TEST_LINK_SUBJECT
#ifndef FABLE_TRESPASSER_TEST_MARKER
#define FABLE_TRESPASSER_TEST_MARKER "007badd0_TEST PASS"
#endif
#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FABLE_TEST_TRESPASSER_DECLARATIONS
// The owner row's defines and includes (declarations only; the bodies come from the row object).
#define FABLE_RETAIL_GUARD_FRAMEUPDATE_PASS29
#define FABLE_RETAIL_TRESPASSER_CREATURE_POINTER_OWNER_PASS32
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY_EGOD
#define FABLE_RETAIL_CTHINGAICREATURE_STATTYPEFLAGS
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHINGAICREATURE_HOMEBUILDING
#define FABLE_RETAIL_CTHINGAICREATURE_WORKBUILDING
#define FABLE_RETAIL_CTHINGAICREATURE_BUILDING_GETTERS_PASS26
#define FABLE_RETAIL_CTHINGAICREATURE_SAVE
#define FABLE_RETAIL_STLP_LIST_PUSHBACK_DECL_PASS26
#define FABLE_RETAIL_VILLAGER_INTERACTION_EVENT
#define FABLE_RETAIL_TRESPASSER_ACCESSORS
#define FABLE_RETAIL_UPDATE_CURFEW_PASS29
#ifdef _DEBUG
#include <cassert>
#endif
#define FABLE_RETAIL_CTCENEMY_ISENEMYOF_PASS30
#include "engine/ETCInterfaceType.h"
#define FABLE_RETAIL_CTCBASE_ADDTOGLOBALTCS
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_SIMPLE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCTRESPASSER
#define FABLE_RETAIL_CTCTRESPASSER_FRAMEUPDATE
#define FABLE_RETAIL_CTCTRESPASSABLE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_GETFRAMESPERSECOND
#define FABLE_RETAIL_CWORLD_OPINIONREACTIONMANAGER
#define FABLE_RETAIL_COPINIONREACTIONMANAGER_ATTACHOPINIONSOURCE
#define FABLE_RETAIL_CTCHEROOPINIONDEEDLOG
#define FABLE_RETAIL_STLP_LIST
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingAICreature.h"
#include "engine/CTCVolumeContainmentTracker.h"
#include "engine/CTCTrespasser.h"
#include "engine/CTCTrespassable.h"
#include "engine/CTCHeroOpinionDeedLog.h"
#include "engine/CWorld.h"
#include "engine/COpinionReactionManager.h"
#include "engine/CThingSearchTools.h"
#include "engine/CMainGameComponent.h"
#include "engine/ThingAlive.h"
#include "engine/EOpinionDeedType.h"
#include "engine/EOpinionPostDeedType.h"
#include "engine/CThingFilter_HasBuildingAsHomeOrWork.h"
template<class T> static bool FixtureMember(T m){return m!=0;}
struct CTrespasserTest {
   static bool fixtureDeed(){return FixtureMember(&CTCTrespasser::SeeIfAnyOccupantsKnowAboutDeed);}
    static long deed(const CTCTrespasser& row,long index){return row.GetDeedType(index);}
};
typedef std::list<CIntelligentPointer<CThingAICreature> > CreatureList;
// Packed retail members are addressed in the linked object with unaligned x86 loads.
struct Component { unsigned char bytes[128]; };
struct Thing { unsigned char bytes[192]; };
struct Pair { long key; void* value; };
static Component subject, tracker;
static Thing parent, dead;
static Pair parentInterfaces[2];
static Thing building, fixtureWorld, opinionManager;
static Component trespassable,deedLog;
struct ObjectRecord { void* item; unsigned refs; };
static ObjectRecord recordPool[16];
static ObjectRecord* recordFor(void* item) {
    if(!item)return 0;
    for(unsigned i=0;i<16;++i) {
        if(!recordPool[i].item) {recordPool[i].item=item;recordPool[i].refs=100;}
        if(recordPool[i].item==item)return recordPool+i;
    }
    abort();return 0;
}
static unsigned queries,neutralPosts,posts,attachments;
static bool attachAnswer,opinionAnswer;
static const C3DVector position(4,7,-2);

static unsigned long frame;
static int leaves, sets, creates, destroys, clocks;

template<class T> static T& field(void* base, int offset) {
    return *reinterpret_cast<T*>(static_cast<unsigned char*>(base) + offset);
}
long CMainGameComponent::ConstantFPS = 10;
inline long FABLE_FASTCALL CWorld::GetFrame() { ++clocks; return frame; }
inline void CBaseIntelligentPointer::SetPItem(CBaseObject* item){++sets;field<ObjectRecord*>(this,4)=recordFor(item);}
inline CBaseIntelligentPointer::CBaseIntelligentPointer(){++creates;field<void*>(this,4)=0;}
inline CBaseIntelligentPointer::~CBaseIntelligentPointer(){++destroys;}
extern "C" void __fastcall Leave(void* self, void*) { assert(self==&subject); ++leaves; }
inline bool CTCTrespasser::SeeIfAnyOccupantsKnowAboutDeed(long i,EOpinionDeedType deed){
    assert(this==reinterpret_cast<CTCTrespasser*>(&subject) && i>=0 && i<2 && deed==(i==0?10:11));
    ++queries;return opinionAnswer;
}
inline long CTCHeroOpinionDeedLog::PostDeed(EOpinionDeedType deed,const C3DVector& pos,const CThing* thing,CThingAICreature* other,EOpinionPostDeedType mode,bool targeted,bool witnesses,const CFaction* faction,bool flag,long last){
    assert(this==reinterpret_cast<CTCHeroOpinionDeedLog*>(&deedLog) && &pos==&position && !other && mode==OPINION_POST_DEED_TYPE_WITNESSES && witnesses && !faction && !flag && !last);
    if(!targeted){assert(!thing && deed==OPINION_DEED_TYPE_INDOORS_GREETING);++neutralPosts;return 99;}
    assert(thing==reinterpret_cast<CThing*>(&building) && (deed==10||deed==11||deed==2));
    ++posts;return deed==10?100:deed==11?101:102;
}
inline const C3DVector& CThing::GetPos()const{ assert(this==reinterpret_cast<CThing*>(&parent));return position; }
inline CCharString::~CCharString(){}
inline CCharString::CCharString(const char* s,long count){ assert(count==-1 && !strcmp(s,"OPINION_SOURCE_TRESPASSER")); }
bool COpinionReactionManager::AttachOpinionSource(CThing& owner,const CCharString&,CTCOpinionSource** out)const{
    assert(this==reinterpret_cast<COpinionReactionManager*>(&opinionManager) && &owner==reinterpret_cast<CThing*>(&parent) && !out);
    ++attachments;return attachAnswer;
}
inline CWorld& CTCBase::GetWorld()const{assert(this==reinterpret_cast<CTCBase*>(&subject));return *reinterpret_cast<CWorld*>(&fixtureWorld);}
static unsigned long table[32];
static void reset() {
    memset(&subject,0,sizeof(subject));
    memset(&parent,0,sizeof(parent));
    memset(&tracker,0,sizeof(tracker));
    memset(&dead,0,sizeof(dead));
    sets=creates=destroys=clocks=leaves=0;
    field<void*>(&subject,0)=table;
    table[0x70/4]=reinterpret_cast<unsigned long>(&Leave);
    field<void*>(&subject,4)=&parent;
    field<unsigned char>(&dead,0x91)=1;
    parentInterfaces[0].key=117;
    parentInterfaces[0].value=&tracker;
    field<Pair*>(&parent,0x44)=parentInterfaces;
    field<Pair*>(&parent,0x48)=parentInterfaces+1;
}
struct ScanNode { ScanNode* next; ScanNode* prev; void* value; };
struct ScanList { ScanNode* head; };
struct ScanResult { int count; void* items[4]; };
struct Creature { unsigned char bytes[0x190]; };
static ScanNode scanNodes[5];
static ScanList scanList;
static ScanResult scanResult;
inline const CThingSearchTools& CTCBase::PeekThingSearchTools()const{assert(this==reinterpret_cast<CTCBase*>(&subject));return *reinterpret_cast<CThingSearchTools*>(&scanList);}
static Creature creatures[4];
static void* filterBuilding;
inline const std::list<CClass*>& CThingSearchTools::PeekClassList()const{
    assert(this==reinterpret_cast<CThingSearchTools*>(&scanList));
    return *reinterpret_cast<const std::list<CClass*>*>(&scanList);
}
template<> inline void std::list<CIntelligentPointer<CThingAICreature> >::push_back(const CIntelligentPointer<CThingAICreature>& pointer){
    ScanResult* result=reinterpret_cast<ScanResult*>(this);
    assert(result==&scanResult && result->count<4);
    result->items[result->count++]=field<ObjectRecord*>(const_cast<CIntelligentPointer<CThingAICreature>*>(&pointer),4)->item;
}
static unsigned long testSearch() {
    unsigned long cases=0;
    scanList.head=scanNodes;
    filterBuilding=&parent;
    for(int state=0;state<64;++state)
    for(int type=0;type<64;++type)
    for(int rel=0;rel<4;++rel) {
        const int length=(state+type+rel)%5;
        scanNodes[0].next=length ? &scanNodes[1] : scanNodes;
        scanNodes[0].prev=&scanNodes[length];
        void* expected[4];
        int count=0;
        for(int i=0;i<length;++i) {
            const int flags=(state+i)&63, mask=(type+i)&63, relation=(rel+i)&3;
            Creature& c=creatures[i];
            field<unsigned char>(&c,0x91)=static_cast<unsigned char>(flags);
            field<unsigned long>(&c,0x6c)=mask;
            field<void*>(&c,0x168+4)=recordFor(relation&1 ? &parent : &dead);
            field<void*>(&c,0x170+4)=recordFor(relation&2 ? &parent : &dead);
            ScanNode& node=scanNodes[i+1];
            node.prev=&scanNodes[i];
            node.next=i+1==length ? scanNodes : &scanNodes[i+2];
            node.value=&c;
            if((flags&45)==12 && (mask&31)==31 && relation)
                expected[count++]=&c;
        }
        scanResult.count=0;
        reinterpret_cast<CThingSearchTools*>(&scanList)->GetAllThings<CThingAICreature>(CThingFilter_HasBuildingAsHomeOrWork(*reinterpret_cast<CThing*>(filterBuilding)),*reinterpret_cast<CreatureList*>(&scanResult));
        assert(scanResult.count==count);
        for(int j=0;j<count;++j) assert(scanResult.items[j]==expected[j]);
        ++cases;
    }
    return cases;
}

static unsigned long testLiveBuildings()
{
    unsigned long cases=0;
    for(unsigned bits=0;bits<1024;++bits) for(int initial=0;initial<=3;++initial)
    for(int age=0;age<3;++age) {
        reset();
        const bool oldLive=(bits&1)!=0, hasRegion=(bits&2)!=0, canTrespass=(bits&4)!=0;
        const bool already=(bits&8)!=0, hasLog=(bits&16)!=0, shop=(bits&32)!=0;
        const bool hasHandle=(bits&64)!=0, knowsLast=(bits&128)!=0;
        opinionAnswer=(bits&256)!=0; attachAnswer=(bits&512)!=0;
        field<unsigned long>(&parent,0x2c)=1ul<<(117%32);
        if(hasLog) {
            field<unsigned long>(&parent,0x28)=1ul<<(81%32);
            parentInterfaces[0].key=81;parentInterfaces[0].value=&deedLog;
            parentInterfaces[1].key=117;parentInterfaces[1].value=&tracker;
            field<Pair*>(&parent,0x48)=parentInterfaces+2;
        }
        field<void*>(&subject,0x2d+4)=oldLive?recordFor(&building):0;
        field<void*>(&tracker,0xc+4)=recordFor(&building);
        field<unsigned char>(&trespassable,12)=canTrespass;
        field<unsigned char>(&trespassable,13)=already;
        Pair region={189,&trespassable};
        field<Pair*>(&building,0x44)=&region;field<Pair*>(&building,0x48)=&region+(hasRegion?1:0);
        field<unsigned long>(&building,0x34)=hasRegion?1ul<<(189%32):0;
        field<unsigned long>(&building,0x28)=shop?1ul<<(83%32):0;
        field<long>(&subject,0xc)=-1;field<long>(&subject,0x1c)=initial;
        for(int j=0;j<3;++j) field<long>(&subject,0x10+4*j)=hasHandle&&j==initial-1?16:-1;
        field<long>(&subject,0x20)=knowsLast?initial-1:-2;
        const unsigned long informed=27;
        field<unsigned long>(&subject,0x24)=informed;
        field<unsigned long>(&subject,0x28)=10;
        frame=informed+(age==0?49:age==1?50:51);
        scanList.head=scanNodes;scanNodes[0].next=scanNodes[0].prev=scanNodes;
        field<void*>(&fixtureWorld,0x74)=&opinionManager;
        queries=neutralPosts=posts=attachments=0;
        bool change=!oldLive || (hasRegion&&canTrespass&&!already);
        bool entering=change&&hasRegion&&canTrespass;
        bool active=hasRegion&&(already||entering);
        bool query=active&&initial<3&&initial>0&&hasHandle&&!knowsLast;
        int projected=initial;
        if(active&&initial<3) {
            if(query&&!opinionAnswer) { if(shop) projected=3; }
            else if(frame-(entering?0:informed)>50) ++projected;
        }
        reinterpret_cast<CTCTrespasser*>(&subject)->CTCTrespasser::FrameUpdate();
        assert(leaves==int(change) && attachments==unsigned(entering));
        assert(field<bool>(&subject,0x2c)==(entering&&attachAnswer));
        assert(field<bool>(&trespassable,13)==(already||entering));
        assert(field<long>(&subject,0x1c)==projected && field<unsigned long>(&subject,0x28)==10);
        assert(field<unsigned long>(&subject,0x24)==(entering?0:informed));
        assert(queries==unsigned(query) && neutralPosts==unsigned(change&&hasRegion&&!canTrespass&&hasLog));
        assert(field<long>(&subject,0xc)==(neutralPosts?99:-1));
        unsigned posted=0;
        for(int j=0;j<3;++j) {
            long expected=hasHandle&&j==initial-1?16:-1;
            if(active&&hasLog&&j<projected&&expected<0) { expected=100+j; ++posted; }
            assert(field<long>(&subject,0x10+4*j)==expected);
        }
        assert(posts==posted);
        assert(field<void*>(&subject,0x2d+4)==recordFor(&building));
        ++cases;
    }
    return cases;
}

struct BaseFixtureAccess:CTCBase {static bool valid(){return FixtureMember(&BaseFixtureAccess::GetWorld) && FixtureMember(&BaseFixtureAccess::PeekThingSearchTools); }};
struct SearchFixtureAccess:CThingSearchTools {static bool valid(){return FixtureMember(&SearchFixtureAccess::PeekClassList); }};
static bool fixtureServices() {
    int originalCreates=creates,originalDestroys=destroys,originalSets=sets;
    {
        CBaseIntelligentPointer item;
        item.SetPItem(0);
        CCharString name("OPINION_SOURCE_TRESPASSER");
    }
    assert(creates==originalCreates+1 && destroys==originalDestroys+1 && sets==originalSets+1);
    return CTrespasserTest::fixtureDeed() && FixtureMember(&CTCHeroOpinionDeedLog::PostDeed) &&
           FixtureMember(&CThing::GetPos) && FixtureMember(&CWorld::GetFrame) &&
           BaseFixtureAccess::valid() && SearchFixtureAccess::valid() && FixtureMember(&CreatureList::push_back);
}
int main() {
    assert(fixtureServices());
    unsigned long cases=0;
    for(long index=-32768;index<=32767;++index) {
        assert(CTrespasserTest::deed(*reinterpret_cast<const CTCTrespasser*>(&subject),index)==(index==0?10:index==1?11:index==2?2:0));
        ++cases;
    }
    assert(CTrespasserTest::deed(*reinterpret_cast<const CTCTrespasser*>(&subject),LONG_MIN)==0 && CTrespasserTest::deed(*reinterpret_cast<const CTCTrespasser*>(&subject),LONG_MAX)==0);
    cases+=2;
    for(unsigned long mask=1;mask;mask<<=1) {
        if(mask==0x200000) continue;
        reset();
        field<unsigned long>(&parent,0x2c)=mask;
        field<long>(&subject,0x1c)=3;
        Component before=subject;
        reinterpret_cast<CTCTrespasser*>(&subject)->CTCTrespasser::FrameUpdate();
        assert(!memcmp(&before,&subject,sizeof(subject)) && !leaves && !sets && !clocks);
        ++cases;
    }
    // Distinct and unchanged null/dead occupants. Exercise retirement at, below,
    // and beyond the 10-second threshold, including the frame counter wrapping.
    const unsigned long departures[]={0,13,0xfffffff0UL};
    const unsigned long ages[]={0,1,99,100,101,199,200,201,0xffffffffUL};
    for(int oldDead=0;oldDead<=1;++oldDead)
    for(int newDead=0;newDead<=1;++newDead)
    for(int index=-1;index<=3;++index)
    for(int start=0;start<3;++start)
    for(int age=0;age<9;++age) {
        reset();
        field<unsigned long>(&parent,0x2c)=0x200000UL;
        field<void*>(&subject,0x2d+4)=recordFor(oldDead?&dead:0);
        field<void*>(&tracker,0xc+4)=recordFor(newDead?&dead:0);
        field<long>(&subject,0x1c)=index;
        field<unsigned long>(&subject,0x28)=departures[start];
        frame=departures[start]+ages[age];
        reinterpret_cast<CTCTrespasser*>(&subject)->CTCTrespasser::FrameUpdate();
        const bool forget=index>0 && ages[age]>100;
        assert(field<long>(&subject,0x1c)==index-(forget?1:0));
        assert(field<unsigned long>(&subject,0x28)==departures[start]+(forget?100UL:0UL));
        assert(field<void*>(&subject,0x2d+4)==(recordFor(newDead?&dead:0)));
        assert(leaves==(oldDead!=newDead) && clocks==(index>0));
        assert(sets==2 && creates==1 && destroys==1);
        ++cases;
    }
    cases+=testSearch();
    cases+=testLiveBuildings();
    printf("%lu optimized object cases\n",cases);
    puts(FABLE_TRESPASSER_TEST_MARKER);
}



#endif
