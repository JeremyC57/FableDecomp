#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CQ_NewOakValeIntroScript.h"
#include "engine/CPersistContext.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef NScript::CQ_NewOakValeIntroScript Quest;
static bool* field;
static bool oldValue, loaded;
static int calls;
static CPersistContext* current;
template<> inline void CPersistContext::Transfer<bool>(const char* key, bool& value, const bool& initial)
{
    if (this!=current || &value!=field || value!=oldValue || initial || strcmp(key,"AttackOver")) abort();
    ++calls;
    value=loaded;
}
int main()
{
    union { double align; unsigned char bytes[sizeof(Quest)]; } q;
    union { double align; unsigned char bytes[sizeof(CPersistContext)]; } ctx;
    current=reinterpret_cast<CPersistContext*>(&ctx);
    Quest* script=reinterpret_cast<Quest*>(&q);
    field=&script->AttackOver;
    if (q.bytes+0x50!=reinterpret_cast<unsigned char*>(field)) return 1;
    *field=oldValue=loaded=false;
    current->Transfer("AttackOver",*field,false);
    for (int i=0; i<1024; ++i) {
        memset(&q,i>>2,sizeof q);
        calls=0;
        *field=oldValue=(i&1)!=0;
        loaded=(i&2)!=0;
        script->Quest::OnPersist(*current);
        if (calls!=1 || *field!=loaded) return 2;
        for (unsigned j=0; j<sizeof q; ++j)
            if (j!=0x50 && q.bytes[j]!=(i>>2)) return 3;
    }
    printf("00daada0_TEST PASS 1024 cases\n");
    return 0;
}
