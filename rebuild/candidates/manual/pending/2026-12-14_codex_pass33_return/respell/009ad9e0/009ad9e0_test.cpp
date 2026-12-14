#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_INSTANTIATEDEF
#define FABLE_RETAIL_CDEFINITIONMANAGER_INSTANTIATESUBDEF
#include "fable_string.h"
#include "engine/CDefString.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefinitionManager.h"

#include <stdio.h>
#include <string.h>

struct DefinitionAccess : CDefinitionManager { typedef CInstantiatedDefInfo Entry; };
typedef DefinitionAccess::Entry Entry;
static const CDefinitionManager* manager;
static Entry* table[33];
static CDefClassBase* value;
static unsigned int calls, failures, expected;
void CDefinitionManager::LoadDef(unsigned long index) const
{
    ++calls;
    if (this!=manager || index!=expected || index>=33) { ++failures; return; }
    table[index]->PDef.Object=value;
}
int main()
{
    unsigned long self[(sizeof(CDefinitionManager)+3)/4]={0};
    unsigned long entries[33][(sizeof(Entry)+3)/4]={0};
    unsigned long body[(sizeof(CDefClassBase)+3)/4]={0};
    manager=reinterpret_cast<const CDefinitionManager*>(self);
    *reinterpret_cast<Entry***>(self+0xa4/4)=table;
    CDefClassBase* record=reinterpret_cast<CDefClassBase*>(body);
    for (unsigned n=0;n<33;++n) table[n]=reinterpret_cast<Entry*>(entries[n]);
    for (unsigned i=0;i<4096;++i) {
        expected=(i*17)%33;
        record->IVRefCount=i+2;
        value=(i&2)?record:0;
        table[expected]->PDef.Object=value?0:record;
        {
            CDefPointer<const CDefClassBase> result=manager->GetPDefFromGlobalIndex(expected);
            if(result.Get()!=value || calls!=i+1 || record->IVRefCount!=i+2+(value!=0)) ++failures;
        }
        if(record->IVRefCount!=i+2) ++failures;
    }
    printf("4096 lookups, %u failures\n",failures);
    if(!failures) puts("009ad9e0_TEST PASS");
    return failures!=0;
}
