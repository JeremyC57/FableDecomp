#define FABLE_TEST_LINK_TYPE_LIST
#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <string.h>
#ifndef FABLE_TEST_LINK_SUBJECT
#include "004ad700.cpp"
#else
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHINGBUILDING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_None.h"
#include "engine/CThingBuilding.h"

#endif
struct TestNode { TestNode* next; TestNode* previous; CClass* value; };
static TestNode head, nodes[9];
static unsigned char list_bytes[sizeof(std::list<CClass*>)];
static unsigned char search_bytes[sizeof(CThingSearchTools)];
static unsigned char objects[9][sizeof(CThingBuilding)];
static int calls, checks, errors;
static void check(bool value) { ++checks; if (!value) ++errors; }
#ifndef FABLE_TEST_LINK_TYPE_LIST
inline const std::list<CClass*>& CThingSearchTools::PeekTypeList(long type) const
{
    ++calls;
    check(this==reinterpret_cast<CThingSearchTools*>(search_bytes) && type==3);
    return *reinterpret_cast<std::list<CClass*>*>(list_bytes);
}
#else
static unsigned char manager_storage[32], class_info[256][20];
#endif
struct WorldScanTestAccess:CThingSearchTools{using CThingSearchTools::PeekTypeList;};
int main()
{
    TestNode* anchor=&head;
    memcpy(list_bytes,&anchor,sizeof(anchor));
#ifndef FABLE_TEST_LINK_TYPE_LIST
    check(&reinterpret_cast<const WorldScanTestAccess*>(search_bytes)->PeekTypeList(3)==reinterpret_cast<const std::list<CClass*>*>(list_bytes));calls=0;
#endif
#ifdef FABLE_TEST_LINK_TYPE_LIST
    void* manager=manager_storage;
    void* types=class_info;
    memcpy(search_bytes+8,&manager,sizeof(manager));
    memcpy(manager_storage+4,&types,sizeof(types));
    memcpy(class_info[3],&anchor,sizeof(anchor));
#endif
    CThingSearchTools* search=reinterpret_cast<CThingSearchTools*>(search_bytes);
    for (unsigned pass=0;pass<2048;++pass) {
        const unsigned count=pass%10;
        CThingBuilding* expected[10];
        unsigned matches=0;
        std::vector<CThingBuilding*> result;
        if (pass & 1) {
            result.push_back(0);
            expected[matches++]=0;
        }
        head.next=count ? nodes : &head;
        head.previous=count ? nodes+count-1 : &head;
        for (unsigned n=0;n<count;++n) {
            unsigned char flags=static_cast<unsigned char>((pass/2+n*17)^((pass>>4)*3));
            objects[n][0x91]=flags;
            CThingBuilding* building=reinterpret_cast<CThingBuilding*>(objects[n]);
            nodes[n].value=static_cast<CClass*>(building);
            nodes[n].previous=n ? nodes+n-1 : &head;
            nodes[n].next=n+1<count ? nodes+n+1 : &head;
            if ((flags&4) && (flags&8) && !(flags&1) && !(flags&0x20))
                expected[matches++]=building;
        }
        calls=0;
        search->GetAllLeafThings<CThingBuilding>(CThingFilter_None(),result);
        #ifndef FABLE_TEST_LINK_TYPE_LIST
        check(calls==1 && result.size()==matches);
#else
        check(result.size()==matches);
#endif
        for (unsigned n=0;n<matches && n<result.size();++n)
            check(result[n]==expected[n]);
    }
    printf("004ad700_TEST %s: 2048 cases, %d checks, %d errors\n",errors ? "FAIL" : "PASS",checks,errors);
    return errors!=0;
}
