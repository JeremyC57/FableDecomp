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
#include "engine/CTCTurncoat.h"
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterface.h"

#include <assert.h>
#include <stdio.h>
static unsigned long target[128], component[20], definition[24];
static bool alive, turn;
static unsigned reads,checks;
static bool FABLE_FASTCALL live(const CScriptThing*,void*){return alive;}
static CThing* FABLE_FASTCALL get(const CScriptThing*,void*){
    ++reads;return reinterpret_cast<CThing*>(target);
}
#ifndef FABLE_TEST_WITH_TURN
inline bool CTCTurncoat::IsTurncoated() const{
    assert(this==reinterpret_cast<CTCTurncoat*>(component));
    ++checks;return turn;
}
#endif
template<class T> static void require(T p){assert(p!=0);}
int main(){
    require(&CTCTurncoat::IsTurncoated);
    unsigned long game[32]={0};
    void* methods[79]={0};
    methods[11]=reinterpret_cast<void*>(&get);
    methods[75]=reinterpret_cast<void*>(&live);
    void** vptr=methods;
    const CScriptThing& thing=*reinterpret_cast<CScriptThing*>(&vptr);
    const CGameScriptInterface* service=reinterpret_cast<CGameScriptInterface*>(game);
    struct Element {long key;void* value;} entries[16];
    reinterpret_cast<unsigned char*>(definition)[0x25]=1;
    component[0x14/4]=reinterpret_cast<unsigned long>(definition);
    for(unsigned n=0;n<8192;++n){
        alive=(n&1)!=0;turn=(n&2)!=0;
        bool has=(n&4)!=0;
        unsigned pos=(n>>3)&7, count=pos+1+((n>>6)&7);
        for(unsigned j=0;j<count;++j){
            entries[j].key=long(TCI_TURNCOAT)+long(j)-long(pos);
            entries[j].value=j==pos?component:0;
        }
        reinterpret_cast<unsigned char*>(component)[0x2c]=turn;
        target[0x30/4]=has?0x80000000:0;
        target[0x44/4]=reinterpret_cast<unsigned long>(entries);
        target[0x48/4]=reinterpret_cast<unsigned long>(entries+count);
        reads=checks=0;
        assert(service->CGameScriptInterface::IsThingTurncoated(thing)==(alive&&has&&turn));
        assert(reads==unsigned(alive));
#ifndef FABLE_TEST_WITH_TURN
        assert(checks==unsigned(alive&&has));
#endif
    }
    puts("8192 cases 008a19b0_TEST PASS");
    return 0;
}
