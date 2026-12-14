#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_TUTORIAL_CATEGORIES_PASS26
#define FABLE_RETAIL_CACTIONUSEDEF_VIRTUAL_MODEL
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCACTIONUSEBASE_TUTORIAL_PASS24
#define FABLE_RETAIL_CACTIONUSEDEF_TUTORIAL_CATEGORY_PASS33
#include "engine/CActionUseDef.h"
#include "engine/CTCActionUseBase.h"
#include <cstdio>
#include <cassert>
#include <cstring>
int main() {
    unsigned long state[5], defs[4][13];
    for(unsigned i=0;i<8192;++i) {
        memset(state,0xcd,sizeof(state));memset(defs,0x5a,sizeof(defs));
        unsigned n=i%4, value=(i%149);
        state[3]=reinterpret_cast<unsigned long>(defs[n]);defs[n][12]=value;
        const CTCActionUseBase* action=reinterpret_cast<const CTCActionUseBase*>(state);
        assert(action->GetTutorialCategory()==static_cast<ETutorialCategory>(value));
        assert(state[3]==reinterpret_cast<unsigned long>(defs[n])&&defs[n][12]==value);
    }
    printf("007eac00_TEST PASS 8192 action definition lookups\n");return 0;
}
