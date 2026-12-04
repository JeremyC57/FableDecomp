// Leaf: ?OnCleanup@CActionBase@CTCScriptedControl@@UAEXXZ
#define FABLE_RETAIL_CACTIONMOVETO_CONSTRUCTORS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ACTIONBASE
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ACTIONBASE_INLINE_CTOR
#define FABLE_RETAIL_CACTIONMOVETO_ONACTIVATE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/NTCScriptedControl_CActionMoveTo.h"

#include <stdio.h>
#include <string.h>
int main()
{
    typedef CTCScriptedControl::CActionBase Action;
    unsigned long storage[(sizeof(Action)+3)/4+2], before[sizeof(storage)/sizeof(unsigned long)];
    for(unsigned mask=0;mask<128;++mask){
        memset(storage,mask,sizeof(storage));
        memcpy(before,storage,sizeof(storage));
        reinterpret_cast<Action*>(storage+1)->Action::OnCleanup();
        if(memcmp(before,storage,sizeof(storage)))return 1;
    }
    puts("PASS_00712000 128");return 0;
}
