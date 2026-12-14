#include <assert.h>
#include <stdio.h>
#include <string.h>
struct SpellFixture;
#define private private: friend struct ::SpellFixture; private
#define FABLE_RETAIL_CTCTURNCOAT
#define FABLE_RETAIL_CTCTURNCOATSPELL
#define FABLE_RETAIL_CTCSPECIALABILITIES_FULL
#define FABLE_RETAIL_CTCSPECIALABILITIES_USE
#define FABLE_RETAIL_CTCENEMY_ARETHINGSENEMIES
#define FABLE_RETAIL_UPDATE_NEAREST_INTERESTING
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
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
#include "engine/CTCTurncoatSpell.h"
#include "engine/CTCSpecialAbilities.h"
#include "engine/CTCTargetingBase.h"
#include "engine/CTCEnemy.h"
#include "engine/ThingAlive.h"

#undef private
static unsigned long owner[64],target[128],hero[128],turncoat[20],definition[24],spell[48];
static int castCount,assigned;
static unsigned trial;
inline CCharString::CCharString(const char* label,long size) {
    assert(!strcmp(label,"CTCTurncoatSpell")&&size==-1);
    PStringData=0;
}
inline CCharString::~CCharString(){}
inline bool FABLE_FASTCALL CTCEnemy::AreThingsEnemies(const CThing& from,const CThing& to) {
    assert(&from==reinterpret_cast<CThing*>(hero)&&&to==reinterpret_cast<CThing*>(target));
    return (trial&16)!=0;
}
#ifndef FABLE_TEST_WITH_TURN
inline bool CTCTurncoat::IsTurncoatable()const{
    assert(this==reinterpret_cast<CTCTurncoat*>(turncoat));return (trial&64)!=0;
}
inline bool CTCTurncoat::IsTurncoated()const{
    assert(this==reinterpret_cast<CTCTurncoat*>(turncoat));return (trial&128)!=0;
}
#endif
inline CTCBase* CThing::AddTC(const CCharString&,bool active,const CTCParamsBase* params){
    assert(this==reinterpret_cast<CThing*>(hero)&&active&&!params);++castCount;
    return reinterpret_cast<CTCBase*>(spell);
}
inline void CTCTurncoatSpell::SetPTarget(CThingCreatureBase* p){
    assert(this==reinterpret_cast<CTCTurncoatSpell*>(spell)&&p==reinterpret_cast<CThingCreatureBase*>(target));++assigned;
}
static CThing* FABLE_FASTCALL selectTarget(const CTCTargetingBase*,void*) {
    return (trial&2)?reinterpret_cast<CThing*>(target):0;
}
struct SpellFixture {
    template<class T> static void require(T p){assert(p!=0);}
    static bool run(){return reinterpret_cast<CTCSpecialAbilities*>(owner)->SetupTurncoatSpell();}
    static void prepare(){
        require(&CTCEnemy::AreThingsEnemies);
        require(&CTCTurncoat::IsTurncoatable);
        require(&CTCTurncoat::IsTurncoated);
        require(&CThing::AddTC);
        require(&CTCTurncoatSpell::SetPTarget);
        CCharString name("CTCTurncoatSpell",-1);
    }
};
struct Entry{long type;void* address;};
static void install(unsigned long* storage,Entry* entries,unsigned index,long key,void* p){
    for(unsigned k=0;k<16;++k) {
        entries[k].type=key+long(k)-long(index);
        entries[k].address=k==index?p:0;
    }
    storage[0x44/4]=reinterpret_cast<unsigned long>(entries);
    storage[0x48/4]=reinterpret_cast<unsigned long>(entries+16);
}
int main(){
    SpellFixture::prepare();
    Entry playerList[16],targetList[16];
    void* table[34]={0};table[33]=reinterpret_cast<void*>(&selectTarget);
    void** targeting=table;
    owner[1]=owner[6]=reinterpret_cast<unsigned long>(hero);
    turncoat[5]=reinterpret_cast<unsigned long>(definition);
    reinterpret_cast<unsigned char*>(definition)[0x25]=1;
    reinterpret_cast<float*>(turncoat)[0x48/4]=1;
    for(trial=0;trial<16384;++trial) {
        install(hero,playerList,(trial>>8)&15,TCI_TARGETING,&targeting);
        install(target,targetList,(trial>>10)&15,TCI_TURNCOAT,turncoat);
        hero[0x20/4]=(trial&1)?1u<<8:0;
        reinterpret_cast<unsigned char*>(target)[0x91]=(trial&4)?12:13;
        target[0x6c/4]=trial&8;
        target[0x30/4]=(trial&32)?0x80000000:0;
        reinterpret_cast<unsigned char*>(turncoat)[0x2c]=(trial&64)!=0;
        reinterpret_cast<float*>(turncoat)[0x10/4]=(trial&128)?1.0f:0.75f;
        castCount=assigned=0;
        assert(!SpellFixture::run());
        assert(castCount==int((trial&255)==127)&&assigned==castCount);
    }
    puts("16384 cases 0072b160_TEST PASS");
    return 0;
}
