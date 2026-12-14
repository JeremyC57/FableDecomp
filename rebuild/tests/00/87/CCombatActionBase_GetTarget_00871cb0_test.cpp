#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_COMBAT_TARGET_PASS33
#define FABLE_RETAIL_GUARD_FRAMEUPDATE_PASS29
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CBASECLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCombatActionBase.h"
#include "engine/CBaseObjectPointer.h"
int main()
{
    unsigned long action[(sizeof(CCombatActionBase)+3)/4];
    unsigned long target[(sizeof(CThing)+3)/4];
    const CCombatActionBase* subject=reinterpret_cast<CCombatActionBase*>(action);
    for(int i=0;i<4096;++i) {
        memset(action,0,sizeof(action));
        CBaseObjectPointer record;
        CThing* thing=reinterpret_cast<CThing*>(target);
        record.object=i%3==1?thing:0;
        record.refcount=2+i;
        CBaseObjectPointer* observed=i%3?&record:0;
        memcpy(action+0xac/4,&observed,sizeof(observed));
        if(subject->GetTarget()!=(i%3==1?thing:0))return 1;
        CBaseObjectPointer* after;
        memcpy(&after,action+0xac/4,sizeof(after));
        if(after!=(i%3==1?&record:0))return 2;
        if(record.refcount!=unsigned(2+i-(i%3==2)))return 3;
        if(subject->GetTarget()!=(i%3==1?thing:0))return 4;
    }
    puts("00871cb0_TEST PASS");return 0;
}
