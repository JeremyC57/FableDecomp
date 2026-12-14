#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <string.h>
#ifndef FABLE_TEST_LINK_SUBJECT
#include "0049c780.cpp"
#else
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CCLASSFACTORY_TYPEACCESSORS
#define FABLE_RETAIL_CTHINGMANAGER
#define FABLE_RETAIL_CTHINGMANAGER_FILLRENDERLISTS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#include "engine/CThingManager.h"
#include "engine/CThingSearchTools.h"


#endif
class TestSearchTools : public CThingSearchTools {
public:
    using CThingSearchTools::PeekTypeList;
};
static unsigned char search[sizeof(CThingSearchTools)], manager[sizeof(CThingManager)];
static unsigned char class_types[256][20];
int main()
{
    void* ptr=manager;
    memcpy(search+8,&ptr,4);
    ptr=class_types;
    memcpy(manager+4,&ptr,4);
    const TestSearchTools* tools=reinterpret_cast<const TestSearchTools*>(search);
    int errors=0;
    for (long i=-1024;i<1024;++i)
        errors += static_cast<const void*>(&tools->PeekTypeList(i))!=class_types[static_cast<unsigned char>(i)];
    printf("0049c780_TEST %s: 2048 checks, %d errors\n",errors ? "FAIL" : "PASS",errors);
    return errors!=0;
}
