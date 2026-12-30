#include <cstdio>
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
class CCombatActionBase { public:                       // 0x114 bytes
    virtual ~CCombatActionBase();
    unsigned char _body[0x110];
};
#define FABLE_RETAIL_CCREATUREACTION_SUMMONERLIGHTNINGORBINTO_CLASS
#define FABLE_RETAIL_CCREATUREACTION_SUMMONERLIGHTNINGORBINTO_DTOR_CALLED   // the destructor in the row's object is called
#include "engine/CCreatureAction_SummonerLightningOrbInto.h"
struct Obj { char pad[0x114]; char sub[8]; };
static int g_sub=0, g_fin=0; static void* g_subptr=0; static void* g_objptr=0;
CBaseIntelligentPointer::~CBaseIntelligentPointer() { g_sub++; g_subptr=this; }
CCombatActionBase::~CCombatActionBase() { g_fin++; g_objptr=this; }
int main(){
    Obj o;
    ((CCreatureAction_SummonerLightningOrbInto*)&o)->CCreatureAction_SummonerLightningOrbInto::~CCreatureAction_SummonerLightningOrbInto();
    int ok=1;
    if(g_sub!=1) ok=0;
    if(g_fin!=1) ok=0;
    if(g_subptr!=(void*)o.sub) ok=0;
    if(g_objptr!=(void*)&o) ok=0;
    if(sizeof(CCreatureAction_SummonerLightningOrbInto)!=0x11c) ok=0;
    if(ok) printf("OK_00719c30\n"); else printf("FAIL\n");
    return ok?0:1;
}
