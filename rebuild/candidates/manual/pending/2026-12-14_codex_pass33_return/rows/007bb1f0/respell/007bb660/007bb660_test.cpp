#define FABLE_TEST_LINK_SUBJECT
#define FABLE_TEST_TRESPASSER_DECLARATIONS
#include "007bb660.cpp"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
typedef std::list<CIntelligentPointer<CThingAICreature> > CreatureList;
struct Thing { unsigned char bytes[192]; };
static Thing parent,dead;
static int creates,sets,destroys;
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
template<class T> static T& field(void* base, int offset) {
    return *reinterpret_cast<T*>(static_cast<unsigned char*>(base) + offset);
}
CBaseIntelligentPointer::CBaseIntelligentPointer(){++creates;field<void*>(this,4)=0;}
CBaseIntelligentPointer::~CBaseIntelligentPointer(){ObjectRecord* r=field<ObjectRecord*>(this,4);if(r)--r->refs;++destroys;}
struct ScanNode { ScanNode* next; ScanNode* prev; void* value; };
struct ScanList { ScanNode* head; };
struct ScanResult { int count; void* items[4]; };
struct Creature { unsigned char bytes[0x190]; };
static ScanNode scanNodes[5];
static ScanList scanList;
static unsigned long managerStorage[8],searchStorage[3];
static ScanResult scanResult;
static Creature creatures[4];
static void* filterBuilding;
template<> void std::list<CIntelligentPointer<CThingAICreature> >::push_back(const CIntelligentPointer<CThingAICreature>& pointer){
    ScanResult* result=reinterpret_cast<ScanResult*>(this);
    assert(result==&scanResult && result->count<4);
    result->items[result->count++]=field<ObjectRecord*>(const_cast<CIntelligentPointer<CThingAICreature>*>(&pointer),4)->item;
}
static unsigned long testSearch() {
    unsigned long cases=0;
    scanList.head=scanNodes;
    field<void*>(managerStorage,24)=scanNodes;field<void*>(searchStorage,8)=managerStorage;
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
            Creature& c=creatures[i];field<ObjectRecord*>(&c,4)=recordFor(&c);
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
        reinterpret_cast<CThingSearchTools*>(searchStorage)->GetAllThings<CThingAICreature>(CThingFilter_HasBuildingAsHomeOrWork(*reinterpret_cast<CThing*>(filterBuilding)),*reinterpret_cast<CreatureList*>(&scanResult));
        assert(scanResult.count==count);
        for(int j=0;j<count;++j) assert(scanResult.items[j]==expected[j]);
        for(int owner=0;owner<4;++owner)assert(recordFor(creatures+owner)->refs==100);
        ++cases;
    }
    return cases;
}

int main(){unsigned long cases=testSearch();assert(cases==16384 && creates==destroys);printf("%lu native list/filter cases, %d temporary handles\n",cases,creates);puts("007bb660_TEST PASS");}
