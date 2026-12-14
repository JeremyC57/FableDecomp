#include <stdio.h>
#define FABLE_RETAIL_CTCTURNCOAT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTurncoatDef.h"
#include "engine/CTCTurncoat.h"

int main(){
    unsigned long object[sizeof(CTCTurncoat)/4]={0};
    unsigned long definition[sizeof(CTurncoatDef)/4]={0};
    const CTCTurncoat* controller=reinterpret_cast<const CTCTurncoat*>(object);
    for(unsigned trial=0;trial<16384;++trial){
        const bool enabled=(trial&1)!=0, allowed=(trial&2)!=0;
        const float level=float(int((trial>>2)&63)-32)*0.25f;
        const float resistance=float(int((trial>>8)&63)-32)*0.25f;
        reinterpret_cast<unsigned char*>(definition)[0x25]=allowed;
        object[0x14/4]=enabled?reinterpret_cast<unsigned long>(definition):0;
        reinterpret_cast<unsigned char*>(object)[0x2c]=enabled;
        reinterpret_cast<float*>(object)[0x10/4]=level;
        reinterpret_cast<float*>(object)[0x48/4]=resistance;
        if(controller->IsTurncoated()!=(enabled&&allowed&&level>=resistance))return 1;
    }
    puts("16384 cases 007c7890_TEST PASS");
    return 0;
}
