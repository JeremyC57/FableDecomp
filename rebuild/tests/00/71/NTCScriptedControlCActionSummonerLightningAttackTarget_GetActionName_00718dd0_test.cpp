// Leaf: ?GetActionName@CActionSummonerLightningAttackTarget@NTCScriptedControl@@UBE?AVCCharString@@XZ
#define FABLE_RETAIL_CACTIONSUMMONERLIGHTNINGATTACKTARGET_PTARGET
#define FABLE_RETAIL_STLP_LIST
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
#include "engine/NTCScriptedControl_CActionSummonerLightningAttackTarget.h"

#include <stdio.h>
#include <string.h>
static const char* reported;
static const CCharString* destination;
static unsigned constructions,destructions;
static long lengthArg;
CCharString::CCharString(const char* text,long length):PStringData(0) {
    reported=text;destination=this;lengthArg=length;++constructions;
}
CCharString::~CCharString(){++destructions;}
int main(){
    typedef NTCScriptedControl::CActionSummonerLightningAttackTarget Action;
    unsigned long memory[(sizeof(Action)+3)/4 + 2];
    for(unsigned i=0;i<16;++i){
        memset(memory,17+i,sizeof(memory));
        const Action* action=reinterpret_cast<const Action*>(memory+1);
        {
            CCharString name=action->Action::GetActionName();
            if(!reported || strcmp(reported,"CActionSummonerLightningAttackTarget") || destination!=&name || lengthArg!=-1 || constructions!=i+1 || destructions!=i)return 1;
        }
        if(destructions!=i+1)return 2;
    }
    puts("00718dd0_TEST PASS");return 0;
}
