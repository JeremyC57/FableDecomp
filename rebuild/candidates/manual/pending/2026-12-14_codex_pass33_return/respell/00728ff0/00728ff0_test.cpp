#define FABLE_RETAIL_CREATURE_EXPRESSION_PASS33
#define FABLE_RETAIL_CTHINGCREATUREBASE_ANIMQUERY
#define FABLE_RETAIL_CTCBASE_COMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_SAMPLEBANK_WORLDSEED
#define FABLE_RETAIL_CANIMATIONENTRY_ACCESSORS
#define FABLE_RETAIL_CANIMATETHING_UPDATEANIMATION
#define FABLE_RETAIL_CANIMSET_TYPE
#define FABLE_RETAIL_CANIMSET_STRAFE_ACCESSORS_PASS24
#define FABLE_RETAIL_CTHING_PEEKWORLD_FRIEND_CREATUREACTIONBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_UPDATEANIMATION
#define FABLE_RETAIL_CANIMATETHING_REMOVE_COMBINATION_CALL_PASS24
#define FABLE_RETAIL_LOOK_HEAD_ANIM
#define FABLE_RETAIL_CANIMINIT_STRAFE_CALLED_PASS24
#define FABLE_RETAIL_CCHARSTRING_STARTSWITH
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CANIMATIONENTRY
#define FABLE_RETAIL_CANIMATIONENTRY_GETFLAGS
#define FABLE_RETAIL_CTHING_MANAGERACCESS
#define FABLE_RETAIL_CANIMATETHING_MAINANIM
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_CTHING_GETTC_DONOR_NAMES_PASS23
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CTHING_MOREACCESS
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CAnimationEntry.h"
#include "engine/CMainGameComponent.h"
#include "engine/CAnimInit.h"
#include "engine/CAnimSet.h"
#include "engine/CAnimateThing.h"
#include "engine/CTCCreatureExpression.h"
#include "engine/GFRandom.h"


#include <stdio.h>
#include <string.h>

template<class T> union Image {
    double align;
    unsigned char data[sizeof(T)];
    T* get() { memset(data,0,sizeof data); return reinterpret_cast<T*>(data); }
};
static Image<CMainGameComponent> world;
static Image<CAnimationEntry> record;
static Image<CThingCreatureBase> actor;
static Image<CAnimSet> clip;
static Image<CAnimateThing> player;
static Image<CTCCreatureExpression> expr;
static CMainGameComponent* game;
static CAnimationEntry* entry;
static CAnimSet* anim;
static CAnimateThing* animator;
static bool available,found,playing;
static unsigned adds,removes,queries,looks,creates,strings,destroys,flags,errors;
static void check(bool b) { if(!b) ++errors; }
static unsigned long rotate(unsigned long v) { return (v>>13)|(v<<19); }
#ifndef TEST_REAL_ROTATE
inline long __fastcall GFROR13(unsigned long v) { return (long)rotate(v); }
#endif
inline const CMainGameComponent& CTCBase::PeekComponent() const { return *game; }
inline CCharString::CCharString(const char* text,long length) : PStringData(0) {
    check(!strcmp(text,"ST_BLINK") && length==-1);
    ++strings;
}
inline CCharString::~CCharString() { ++destroys; }
struct ActorMethods {
    bool exists(const CCharString&,bool filter) const {
        check(!filter && (const void*)this==actor.data);
        ++queries;
        return available;
    }
};
inline const CAnimationEntry* CThingCreatureBase::GetRandomLoadedAnimFromName(const CCharString&,bool flag) const {
    check(!flag && (const void*)this==actor.data);
    ++looks;
    return found ? entry : 0;
}
inline unsigned long CAnimationEntry::GetAnimateThingFlags() const {
    check(this==entry);
    ++flags;
    return 721;
}
inline CAnimInit::CAnimInit(unsigned char type,unsigned long tf,long index,EAnimUpdateMode mode,bool loop,unsigned long bits,long priority) {
    check(type==13 && !tf && mode==ANIM_UPDATE_FROM_SPEED && !loop && priority==101);
    check(index==47 && bits==721);
    Type=type;
    Anim=index;
    ++creates;
}
inline void CAnimateThing::AddCombinationAnim(const CAnimInit& desc,long a,long b,bool c,bool d) {
    check(this==animator && !a && !b && !c && !d && desc.Anim==47 && desc.Type==13);
    ++adds;
}
static unsigned clipQueries;
inline CAnimSet* CAnimateThing::GetFirstCombinationAnimFromType(long type) {
    check(this==animator && type==13);
    ++clipQueries;
    return playing?anim:0;
}
inline void CAnimateThing::RemoveCombinationAnim(const CAnimSet* set) {
    check(this==animator && set==anim);
    ++removes;
}
struct Probe : CTCCreatureExpression {
    template<class T> static void require(T fn) { check(fn!=0); }
    static int exercise() {
        require(&GFROR13);
        require(&Probe::PeekComponent);
        require(&CThingCreatureBase::GetRandomLoadedAnimFromName);
        require(&CAnimationEntry::GetAnimateThingFlags);
        require(&CAnimateThing::AddCombinationAnim);
        require(&CAnimateThing::GetFirstCombinationAnimFromType);
        require(&CAnimateThing::RemoveCombinationAnim);
        { CCharString test("ST_BLINK"); CAnimInit init(13,0,47,ANIM_UPDATE_FROM_SPEED,false,721,101); }
        game=world.get();
        animator=player.get();
        entry=record.get();
        entry->BankIndex=47;
        CThingCreatureBase* creature=actor.get();
        anim=clip.get();
        void* table[74]={0};
        bool (ActorMethods::*fn)(const CCharString&,bool) const=&ActorMethods::exists;
        memcpy(&table[73],&fn,sizeof fn);
        void** vt=table;
        memcpy(actor.data,&vt,4);
        unsigned long hit=0;
        while(rotate(hit*0x24a1UL+0x24dfUL)%50) ++hit;
        CAnimateThingUpdate update;
        for(unsigned n=0;n<8192;++n) {
            Probe* probe=reinterpret_cast<Probe*>(expr.get());
            memcpy(expr.data+4,&creature,4);
            bool prior=(n&1)!=0,finished=(n&16)!=0;
            probe->Blinking=prior;
            available=(n&2)!=0;
            found=(n&4)!=0;
            playing=(n&8)!=0;
            clip.data[0x51]=finished?2:1;
            adds=removes=queries=looks=creates=strings=destroys=flags=clipQueries=0;
            unsigned long seed=(n&32)?hit:n;
            *game->GetWorldSeed()=seed;
            unsigned long next=rotate(seed*0x24a1UL+0x24dfUL);
            bool ask=!prior && !(next%50);
            bool load=ask && available;
            bool start=load && found;
            bool play=prior || start;
            probe->UpdateBlinking(*animator,update);
            check(*game->GetWorldSeed()==next);
            check(queries==unsigned(ask) && looks==unsigned(load) && creates==unsigned(start) && adds==unsigned(start) && flags==unsigned(start));
            check(strings==unsigned(ask)+unsigned(load) && destroys==strings);
            check(clipQueries==unsigned(play) && removes==unsigned(play && playing && finished));
            check(probe->Blinking==(play && playing && !finished));
        }
        if(errors) { printf("%u errors\n",errors);return 1; }
        puts("00728ff0_TEST PASS 8192 blink paths");
        return 0;
    }
};
int main() { return Probe::exercise(); }
