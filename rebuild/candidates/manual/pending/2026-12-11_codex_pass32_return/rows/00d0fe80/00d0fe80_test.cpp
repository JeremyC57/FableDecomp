
// Native test for ProcessHostageCutscenes. Link the separately compiled /O2 object.
// Unreached engine dependencies lead to a terminating test double.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct Thing { void** table; void* data; void* info; };
struct Actor { void** table; int id; };
struct State {
    int frames, regions, checks, lookups, killedChecks, livingChecks, moralityCalls, creates, drops, baseDrops;
    int loadAt, stop, victim, living, movie, movieDrops, pauseFlag, fades, pauses, scenes, removed, actorsStarted, banditQueries, createdLeader, assignedLeader;
    float morality;
};
static State run;
static unsigned long script[32], def[1024];
extern "C" void* testDef=def;
static void* gs[500];
static void* thingSlots[100];
static void* game=gs;
static Actor actors[5];
static Thing hero;
static float pos[3]={1,2,3};
static int errors;
static unsigned long nodes[3][10];
static int inserts,cameras,banditCount,assignedBandits;
static bool rescue,initialGate;
static void check(bool state) { if (!state) ++errors; }
extern "C" void unobservedCall() { puts("unobserved engine call"); exit(3); }
extern "C" void __fastcall runHostage(void*,void*);
extern "C" void* __fastcall makeText(const char** out,void*,const char* text,long length)
{
    check(length==-1); ++run.creates; *out=text; return out;
}
extern "C" void __fastcall dropText(void*,void*) { ++run.drops; }
extern "C" void __fastcall dropBase(void*,void*) { ++run.baseDrops; }
extern "C" bool __fastcall checkStop(void* self,void*) { check(self==script); return ++run.checks==run.stop; }
extern "C" bool __fastcall isAlive(Thing* self,void*) { ++run.livingChecks; return static_cast<Actor*>(self->data)->id==run.living; }
static Thing* __fastcall dropThing(Thing* t,void*,unsigned flags) {check(flags==0);++run.baseDrops;return t;}
static void __fastcall frame(void* self,void*) { check(self==&game); ++run.frames; }
static bool __fastcall region(void* self,void*,const char** name) {
    check(self==&game && strcmp(*name,"BanditCampCentre")==0); ++run.regions; return run.regions>=run.loadAt;
}
static Thing* __fastcall lookup(void* self,void*,Thing* result,const char** name) {
    static const char* wanted[]={"CampHostage2","CampHostage","Gate3Guard","DefensiveGuardLeader"};
    check(self==&game && run.lookups<4);
    check(strcmp(*name,wanted[run.lookups])==0);
    result->table=thingSlots; result->info=0; result->data=&actors[run.lookups++]; return result;
}
static bool __fastcall killed(Actor* self,void*,const char** name) {
    check(**name==0); ++run.killedChecks; return self->id==run.victim;
}
extern "C" void* __fastcall copyText(const char** dest,void*,const char** src) {
    ++run.creates; *dest=*src; return dest;
}
extern "C" bool __fastcall lessText(const char** a,void*,const char** b) { return strcmp(*a,*b)<0; }
extern "C" void* __fastcall copyObject(void** dest,void*,void** src) {dest[1]=src[1];return dest;}
extern "C" void* __fastcall assignActor(void** dest,void*,void** src) {dest[0]=src[0];dest[1]=src[1];return dest;}
extern "C" void* __fastcall insertActor(void*,void*,void** result,void*,const char** pair) {
    const char* keys[]={"HERO","HOST1","HOST2"};
    check(inserts<3 && strcmp(*pair,keys[inserts])==0);
    *result=nodes[inserts++];return result;
}
static void __fastcall fixCamera(void* self,void*,bool fix) {check(self==&game && fix==(cameras==0));++cameras;}
static void __fastcall giveMorality(void* self,void*,float value) {check(self==&game); ++run.moralityCalls; run.morality=value;}

extern "C" void __fastcall dropMovieHandle(void*,void*) { ++run.movieDrops; }
extern "C" void __fastcall dropObject(void*,void*) {}
extern "C" void* __fastcall makeObject(unsigned long* obj,void*) {obj[0]=obj[1]=0; return obj;}
extern "C" void __fastcall playCutscene(const char** name,void* cast,void* flags,void* named,bool skip,bool load) {
    check(cast && !flags && !named && !skip && load && run.pauseFlag && run.movie==1);
    if(rescue) {
        check(strcmp(*name,initialGate?"CS_BANDITCAMP_HOSTAGEFREE_NOTOPEN":"CS_BANDITCAMP_HOSTAGEFREE")==0);
        check(inserts==3 && cameras==1);
        for(int i=0;i<3;++i) check(nodes[i][7]==(unsigned long)(i+1));
    } else check(strcmp(*name,"CS_BANDITCAMP_HOSTAGEKILL")==0);
    ++run.scenes;
}
static Thing* __fastcall getHero(void* self,void*) {check(self==&game);return &hero;}
static bool __fastcall startActor(void* self,void*,Thing* thing,void* handle,int priority) {
    check(self==&game && handle && priority==4);
    check(run.actorsStarted==0?thing==&hero:thing->data==&actors[run.actorsStarted-1]);
    static_cast<unsigned long*>(handle)[2]=++run.actorsStarted; return true;
}
static void __fastcall movie(void* self,void*,const char** name,void* handle) {
    check(self==&game && **name==0 && handle); ++run.movie;
}
static void __fastcall pauseAll(void* self,void*,bool freeze) { check(self==&game && freeze!=(run.pauseFlag!=0));run.pauseFlag=freeze?1:0; }
static bool __fastcall fade(void* self,void*,float hold,float fadeTime,unsigned long colour) {
    check(self==&game && hold==0.5f && fadeTime==0.5f && colour==0xff000000u);++run.fades;return true;
}
static void __fastcall pause(void* self,void*,float time) {check(self==&game && time==1.0f);++run.pauses;}
static void __fastcall removeThing(void* self,void*,Thing* guard,bool first,bool second) {
    check(self==&game && guard->data==&actors[2] && !first && second); ++run.removed;
}
static int __fastcall bandits(void* self,void*,const char** name,Thing** list) {
    check(self==&game && strcmp(*name,"DefensiveGuardBandit")==0);++run.banditQueries;
    if (banditCount) {
        list[0]=static_cast<Thing*>(malloc(sizeof(Thing)*banditCount));
        list[1]=list[2]=list[0]+banditCount;
        for(int i=0;i<banditCount;++i) {list[0][i].table=thingSlots;list[0][i].data=&actors[i];list[0][i].info=0;}
    }
    return banditCount;
}
static float* __fastcall getPos(Thing* thing,void*) {check(thing->data==&actors[3]);return pos;}
static Thing* __fastcall spawn(void* self,void*,Thing* out,const char** def,float* point,const char** name,bool persistent) {
    check(self==&game && strcmp(*def,"CREATURE_BANDIT_LEADER_LEVEL2")==0 && point==pos && **name==0 && !persistent);
    out->info=0; out->data=&actors[4]; out->table=thingSlots; ++run.createdLeader; return out;
}
static void __fastcall giveTarget(void* self,void*,Thing* thing,Thing* target) {
    check(self==&game && target==&hero);
    if(thing->data==&actors[4]) ++run.assignedLeader;
    else {check(assignedBandits<banditCount && thing->data==&actors[assignedBandits]); ++assignedBandits;}
}

static void begin(int loadAt,int stop,int victim,int living,bool gate,bool rescued) {
    memset(&run,0,sizeof(run)); memset(script,0,sizeof(script));
    script[0x40/4]=reinterpret_cast<unsigned long>(&game);
    reinterpret_cast<unsigned char*>(script)[0x4d]=gate;
    reinterpret_cast<unsigned char*>(script)[0x4e]=rescued;
    memset(nodes,0,sizeof(nodes)); inserts=cameras=assignedBandits=0; rescue=rescued;initialGate=gate;
    run.loadAt=loadAt; run.stop=stop; run.victim=victim; run.living=living;
    runHostage(script,0);
    check(run.creates==run.drops);
}
int main() {
    for (int i=0;i<500;++i) gs[i]=(void*)unobservedCall;
    for (int j=0;j<100;++j) thingSlots[j]=(void*)unobservedCall;
    gs[7]=(void*)frame; gs[12]=(void*)region; gs[72]=(void*)lookup; gs[156]=(void*)giveMorality; thingSlots[18]=(void*)killed; thingSlots[0]=(void*)dropThing;
    gs[8]=(void*)startActor; gs[70]=(void*)getHero; gs[75]=(void*)bandits; gs[91]=(void*)spawn; gs[108]=(void*)removeThing;
    gs[371]=(void*)fixCamera; gs[370]=(void*)movie; gs[373]=(void*)fade; gs[376]=(void*)pause; gs[379]=(void*)pauseAll; gs[451]=(void*)giveTarget; thingSlots[6]=(void*)getPos;
    for (int a=0;a<5;++a) { actors[a].table=thingSlots; actors[a].id=a+1; }
    reinterpret_cast<float*>(def)[0xe68/4]=7.25f;
    reinterpret_cast<float*>(def)[0xe6c/4]=-9.5f;
    reinterpret_cast<float*>(def)[0xe70/4]=-22.0f;
    begin(5,1,0,0,false,false);
    check(run.regions==1 && run.frames==1 && run.lookups==0 && run.moralityCalls==0);
    begin(1,1,0,0,false,false);
    check(run.regions==1 && run.frames==0 && run.lookups==0);
    begin(2,3,0,0,false,false);
    check(run.regions==2 && run.frames==1 && run.lookups==2 && run.killedChecks==0 && run.baseDrops==2);
    for (int victim=1;victim<=2;++victim) {
        for (int living=0;living<=2;++living) {
            begin(2,50,victim,living,true,false);
            check(run.regions==3 && run.frames==1 && run.lookups==2);
            check(run.killedChecks==victim && run.livingChecks==(living==1?1:2));
            check(run.moralityCalls==1 && run.morality==(living?-9.5f:-22.0f));
            check(reinterpret_cast<unsigned char*>(script)[0x4f]==1 && run.baseDrops==2);
        }
    }
    begin(1,5,0,0,true,true);
    check(run.lookups==2 && run.killedChecks==2 && !run.moralityCalls && run.checks==5);
    begin(1,100,2,0,false,false);
    check(run.movie==1 && run.movieDrops==1 && !run.pauseFlag && run.fades==1 && run.pauses==1 && run.scenes==1 && run.removed==1);
    check(run.actorsStarted==1 && run.banditQueries==1 && run.createdLeader==1 && run.assignedLeader==1 && run.morality==-22.0f);
    check(reinterpret_cast<unsigned char*>(script)[0x4d]==1);
    begin(1,12,0,0,false,false);
    check(run.frames>=2 && run.killedChecks>=4 && !run.moralityCalls && !run.scenes && !reinterpret_cast<unsigned char*>(script)[0x4f]);
    banditCount=2;
    begin(1,100,1,2,false,false);
    check(assignedBandits==2 && run.assignedLeader==1 && run.createdLeader==1 && run.scenes==1 && !run.pauseFlag);
    const int fullChecks=run.checks;
    for(int limit=1;limit<=fullChecks;++limit) {
        begin(1,limit,1,2,false,false);
        check(run.checks==limit && run.createdLeader==0 && !run.pauseFlag);
    }
    for(int gate=0;gate<2;++gate) {
        begin(1,50,0,0,gate!=0,true);
        check(run.actorsStarted==3 && run.scenes==1 && run.movie==1 && run.movieDrops==1 && run.removed==1);
        check(run.morality==7.25f && run.moralityCalls==1 && cameras==2 && inserts==3 && !run.pauseFlag);
        check(reinterpret_cast<unsigned char*>(script)[0x4d]==1);
    }
    begin(1,50,1,0,false,true);
    check(run.scenes==1 && run.morality==7.25f && run.killedChecks==1 && !run.livingChecks);
    check(reinterpret_cast<unsigned char*>(script)[0x4f] && run.actorsStarted==3 && !run.pauseFlag);
    if (errors) { printf("00d0fe80_TEST FAIL %d\n",errors);return 1; }
    puts("00d0fe80_TEST PASS"); return 0;
}

#pragma comment(linker, "/alternatename:@runHostage@8=?ProcessHostageCutscenes@CQ_BanditCampBossBattleScript@NScript@@QAEXXZ")
#pragma comment(linker, "/alternatename:?Validate@CBaseObject@@UBEXXZ=_unobservedCall")
#pragma comment(linker, "/alternatename:??_GCScriptGameResourceObjectBase@@UAEPAXI@Z=_unobservedCall")
#pragma comment(linker, "/alternatename:??1CBaseObject@@MAE@XZ=@dropObject@8")
#pragma comment(linker, "/alternatename:??4?$CCountedPointer@VCScriptGameResourceObjectScriptedThingBase@@@@QAEAAV0@ABV0@@Z=@assignActor@12")
#pragma comment(linker, "/alternatename:??4CBaseObject@@IAEAAV0@ABV0@@Z=@copyObject@12")
#pragma comment(linker, "/alternatename:??0CBaseObject@@IAE@XZ=@makeObject@8")
#pragma comment(linker, "/alternatename:??1?$CCountedPointer@VCScriptGameResourceObjectMovieBase@@@@QAE@XZ=@dropMovieHandle@8")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@dropText@8")
#pragma comment(linker, "/alternatename:??1CScriptGameResourceObjectScriptedThingBase@@UAE@XZ=@dropObject@8")
#pragma comment(linker, "/alternatename:??MCCharString@@QBE_NABV0@@Z=@lessText@12")
#pragma comment(linker, "/alternatename:??0CBaseObject@@IAE@ABV0@@Z=@copyObject@12")
#pragma comment(linker, "/alternatename:?IsEqualTo@CScriptThing@@MBE_NABV1@@Z=_unobservedCall")
#pragma comment(linker, "/alternatename:?IsNull@CScriptThing@@UBE_NXZ=_unobservedCall")
#pragma comment(linker, "/alternatename:?IsDead@CScriptThing@@UBE_NXZ=_unobservedCall")
#pragma comment(linker, "/alternatename:?IsAlive@CScriptThing@@UBE_NXZ=@isAlive@8")
#pragma comment(linker, "/alternatename:?GetScriptCounter@CScriptThing@@UAEJXZ=_unobservedCall")
#pragma comment(linker, "/alternatename:?DecrementScriptCounter@CScriptThing@@UAEXXZ=_unobservedCall")
#pragma comment(linker, "/alternatename:?IncrementScriptCounter@CScriptThing@@UAEXXZ=_unobservedCall")
#pragma comment(linker, "/alternatename:?UpdateThingAttachment@CScriptThing@@UAEXXZ=_unobservedCall")
#pragma comment(linker, "/alternatename:?SetToKillOnLevelUnload@CScriptThing@@UAEX_N@Z=_unobservedCall")
#pragma comment(linker, "/alternatename:?SetActivationTriggerStatus@CScriptThing@@UAEX_N@Z=_unobservedCall")
#pragma comment(linker, "/alternatename:?GetActivationTriggerStatus@CScriptThing@@UBE_NXZ=_unobservedCall")
#pragma comment(linker, "/alternatename:?SetFriendsWithEverythingFlag@CScriptThing@@UAEX_N@Z=_unobservedCall")
#pragma comment(linker, "/alternatename:?SetAsUsable@CScriptThing@@UAEX_N@Z=_unobservedCall")
#pragma comment(linker, "/alternatename:?IsSummonedCreature@CScriptThing@@UBE_NXZ=_unobservedCall")
#pragma comment(linker, "/alternatename:?IsOpenDoor@CScriptThing@@UBE_NXZ=_unobservedCall")
#pragma comment(linker, "/alternatename:?IsBeingCarriedBy@CScriptThing@@UBE_NABVCCharString@@@Z=_unobservedCall")
#pragma comment(linker, "/alternatename:?IsUsable@CScriptThing@@UBE_NXZ=_unobservedCall")
#pragma comment(linker, "/alternatename:?IsUnconscious@CScriptThing@@UBE_NXZ=_unobservedCall")
#pragma comment(linker, "/alternatename:?MsgIsKicked@CScriptThing@@UBE_NXZ=_unobservedCall")
#pragma comment(linker, "/alternatename:?MsgOnCutSceneAnimEvent@CScriptThing@@UBE_NAAVCCharString@@@Z=_unobservedCall")
#pragma comment(linker, "/alternatename:?MsgOnMoralityChanged@CScriptThing@@UBE_NAAJ@Z=_unobservedCall")
#pragma comment(linker, "/alternatename:?MsgPerformedSuccessfulFlourish@CScriptThing@@UBE_NXZ=_unobservedCall")
#pragma comment(linker, "/alternatename:?MsgPerformedFlourish@CScriptThing@@UBE_NXZ=_unobservedCall")
#pragma comment(linker, "/alternatename:?MsgGetThingsKilled@CScriptThing@@UBE_NAAV?$vector@KV?$allocator@K@std@@@std@@@Z=_unobservedCall")
#pragma comment(linker, "/alternatename:?MsgTalkedToAnyone@CScriptThing@@UBE_NXZ=_unobservedCall")
#pragma comment(linker, "/alternatename:?MsgAttackedWithBareHandsWithoutHittingAnything@CScriptThing@@UBE_NXZ=_unobservedCall")
#pragma comment(linker, "/alternatename:?MsgAttackedWithMeleeWeaponWithoutHittingAnything@CScriptThing@@UBE_NXZ=_unobservedCall")
#pragma comment(linker, "/alternatename:?MsgHitFriendWithBareHands@CScriptThing@@UBE_NXZ=_unobservedCall")
#pragma comment(linker, "/alternatename:?MsgHitEnemyWithBareHands@CScriptThing@@UBE_NXZ=_unobservedCall")
#pragma comment(linker, "/alternatename:?MsgHitFriendWithRangedWeapon@CScriptThing@@UBE_NXZ=_unobservedCall")
#pragma comment(linker, "/alternatename:?MsgHitEnemyWithRangedWeapon@CScriptThing@@UBE_NXZ=_unobservedCall")
#pragma comment(linker, "/alternatename:?MsgHitFriendWithMeleeWeapon@CScriptThing@@UBE_NXZ=_unobservedCall")
#pragma comment(linker, "/alternatename:?MsgHitEnemyWithMeleeWeapon@CScriptThing@@UBE_NXZ=_unobservedCall")
#pragma comment(linker, "/alternatename:?MsgOpenedChest@CScriptThing@@UBE_NXZ=_unobservedCall")
#pragma comment(linker, "/alternatename:?MsgIsHitByAnyNonAggressiveSpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_unobservedCall")
#pragma comment(linker, "/alternatename:?MsgIsHitByAnyAggressiveSpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_unobservedCall")
#pragma comment(linker, "/alternatename:?MsgIsHitByAnySpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_unobservedCall")
#pragma comment(linker, "/alternatename:?MsgIsHitBySpecialAbilityFrom@CScriptThing@@UBE_NW4EHeroAbility@@ABVCCharString@@@Z=_unobservedCall")
#pragma comment(linker, "/alternatename:?MsgPerformedAnyNonAggressiveSpecialAbility@CScriptThing@@UBE_NXZ=_unobservedCall")
#pragma comment(linker, "/alternatename:?MsgPerformedAnyAggressiveSpecialAbility@CScriptThing@@UBE_NXZ=_unobservedCall")
#pragma comment(linker, "/alternatename:?MsgPerformedAnySpecialAbility@CScriptThing@@UBE_NXZ=_unobservedCall")
#pragma comment(linker, "/alternatename:?MsgPerformedSpecialAbility@CScriptThing@@UBE_NW4EHeroAbility@@@Z=_unobservedCall")
#pragma comment(linker, "/alternatename:?MsgReceivedInventoryItem@CScriptThing@@UBE_NXZ=_unobservedCall")
#pragma comment(linker, "/alternatename:?MsgIsPresentedWithItem@CScriptThing@@UBE_NAAVCCharString@@@Z=_unobservedCall")
#pragma comment(linker, "/alternatename:?MsgReceivedMoney@CScriptThing@@UBE_NAAJ@Z=_unobservedCall")
#pragma comment(linker, "/alternatename:?MsgWhoKnockedMeOut@CScriptThing@@UBE?AV1@XZ=_unobservedCall")
#pragma comment(linker, "/alternatename:?MsgIsKnockedOutBy@CScriptThing@@UBE_NABVCCharString@@@Z=_unobservedCall")
#pragma comment(linker, "/alternatename:?MsgHowLongWasExpressionPerformed@CScriptThing@@UBEJXZ=_unobservedCall")
#pragma comment(linker, "/alternatename:?MsgWhoExpressedToMe@CScriptThing@@UBE?AV1@XZ=_unobservedCall")
#pragma comment(linker, "/alternatename:?MsgExpressionPerformedTo@CScriptThing@@UBE_NAAVCCharString@@@Z=_unobservedCall")
#pragma comment(linker, "/alternatename:?MsgWhoTalkedToMe@CScriptThing@@UBE?AV1@XZ=_unobservedCall")
#pragma comment(linker, "/alternatename:?MsgIsTalkedToBy@CScriptThing@@UBE_NABVCCharString@@@Z=_unobservedCall")
#pragma comment(linker, "/alternatename:?MsgWhoHitMe@CScriptThing@@UBE?AV1@XZ=_unobservedCall")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithProjectileWeapon@CScriptThing@@UBE_NABVCCharString@@AAM@Z=_unobservedCall")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithWeapon@CScriptThing@@UBE_NABVCCharString@@0@Z=_unobservedCall")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithDecapitate@CScriptThing@@UBE_NABVCCharString@@@Z=_unobservedCall")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithFlourish@CScriptThing@@UBE_NABVCCharString@@@Z=_unobservedCall")
#pragma comment(linker, "/alternatename:?MsgIsHitBy@CScriptThing@@UBE_NABVCCharString@@@Z=_unobservedCall")
#pragma comment(linker, "/alternatename:?MsgIsUsedBy@CScriptThing@@UBE_NABVCCharString@@@Z=_unobservedCall")
#pragma comment(linker, "/alternatename:?MsgWhoKilledMe@CScriptThing@@UBE?AV1@XZ=_unobservedCall")
#pragma comment(linker, "/alternatename:?MsgIsTriggeredBy@CScriptThing@@UBE_NABVCCharString@@@Z=_unobservedCall")
#pragma comment(linker, "/alternatename:?IsAwareOfHero@CScriptThing@@UBE_NXZ=_unobservedCall")
#pragma comment(linker, "/alternatename:?IsSneaking@CScriptThing@@UBE_NXZ=_unobservedCall")
#pragma comment(linker, "/alternatename:?GetCurrentScriptPriority@CScriptThing@@UBE?AW4EScriptAIPriority@@XZ=_unobservedCall")
#pragma comment(linker, "/alternatename:?GetCurrentStateGroupType@CScriptThing@@UBE?AW4EAIStateGroupType@@XZ=_unobservedCall")
#pragma comment(linker, "/alternatename:?GetPThingUniqueID@CScriptThing@@UBE_KXZ=_unobservedCall")
#pragma comment(linker, "/alternatename:?GetPThing@CScriptThing@@UBEPAVCThing@@XZ=_unobservedCall")
#pragma comment(linker, "/alternatename:?GetAngleXY@CScriptThing@@UBEMXZ=_unobservedCall")
#pragma comment(linker, "/alternatename:?GetHomeMapName@CScriptThing@@UBE?AVCCharString@@XZ=_unobservedCall")
#pragma comment(linker, "/alternatename:?GetCurrentMapName@CScriptThing@@UBE?AVCCharString@@XZ=_unobservedCall")
#pragma comment(linker, "/alternatename:?GetHomePos@CScriptThing@@UBE?AVC3DVector@@XZ=_unobservedCall")
#pragma comment(linker, "/alternatename:?GetPos@CScriptThing@@UBEABVC3DVector@@XZ=_unobservedCall")
#pragma comment(linker, "/alternatename:?GetFocalPos@CScriptThing@@UBE?AVC3DVector@@XZ=_unobservedCall")
#pragma comment(linker, "/alternatename:?SetDataString@CScriptThing@@UAEXABVCCharString@@@Z=_unobservedCall")
#pragma comment(linker, "/alternatename:?GetDataString@CScriptThing@@UBE?AVCCharString@@XZ=_unobservedCall")
#pragma comment(linker, "/alternatename:?GetDefName@CScriptThing@@UBE?AVCCharString@@XZ=_unobservedCall")
#pragma comment(linker, "/alternatename:?GetName@CScriptThing@@UBEABVCCharString@@XZ=_unobservedCall")
#pragma comment(linker, "/alternatename:??_GCScriptThing@@UAEPAXI@Z=_unobservedCall")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=@dropBase@8")
#pragma comment(linker, "/alternatename:??_GCScriptGameResourceObjectMovieBase@@UAEPAXI@Z=_unobservedCall")
#pragma comment(linker, "/alternatename:?Wait@CScriptGameResourceObjectScriptedThingBase@@UAEXM@Z=_unobservedCall")
#pragma comment(linker, "/alternatename:?WaitForEntityToFinishPerformingTasks@CScriptGameResourceObjectScriptedThingBase@@UAEXABV1@@Z=_unobservedCall")
#pragma comment(linker, "/alternatename:?IsFollowingThing@CScriptGameResourceObjectScriptedThingBase@@UBE_NXZ=_unobservedCall")
#pragma comment(linker, "/alternatename:?IsPerformingScriptTask@CScriptGameResourceObjectScriptedThingBase@@UBE_NXZ=_unobservedCall")
#pragma comment(linker, "/alternatename:?UnsheatheWeapons@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_unobservedCall")
#pragma comment(linker, "/alternatename:?DropGenericBox@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_unobservedCall")
#pragma comment(linker, "/alternatename:?MoveToAndPickUpGenericBox@CScriptGameResourceObjectScriptedThingBase@@UAEXAAVCScriptThing@@W4EScriptEntityMoveType@@_N@Z=_unobservedCall")
#pragma comment(linker, "/alternatename:?ClearAllActionsIncludingLoopingAnimations@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_unobservedCall")
#pragma comment(linker, "/alternatename:?ClearAllActions@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_unobservedCall")
#pragma comment(linker, "/alternatename:?PlayLoopingAnimation@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCCharString@@J_N111111@Z=_unobservedCall")
#pragma comment(linker, "/alternatename:?PlayCombatAnimation@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCCharString@@_N11111@Z=_unobservedCall")
#pragma comment(linker, "/alternatename:?PlayAnimation@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCCharString@@_N111111@Z=_unobservedCall")
#pragma comment(linker, "/alternatename:?PerformExpression@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@ABVCCharString@@@Z=_unobservedCall")
#pragma comment(linker, "/alternatename:?Converse@CScriptGameResourceObjectScriptedThingBase@@UAEXABV1@PBD@Z=_unobservedCall")
#pragma comment(linker, "/alternatename:?AskHeroQuestion@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@PBDABVCCharString@@22_N3@Z=_unobservedCall")
#pragma comment(linker, "/alternatename:?Speak@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@KW4ETextGroupSelectionMethod@@_N22@Z=_unobservedCall")
#pragma comment(linker, "/alternatename:?Speak@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@PBDW4ETextGroupSelectionMethod@@_N33@Z=_unobservedCall")
#pragma comment(linker, "/alternatename:?GetScriptThing@CScriptGameResourceObjectScriptedThingBase@@UBE?AVCScriptThing@@XZ=_unobservedCall")
#pragma comment(linker, "/alternatename:?WaitWhilePerformingTasks@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_unobservedCall")
#pragma comment(linker, "/alternatename:?ClearCommands@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_unobservedCall")
#pragma comment(linker, "/alternatename:?IsFollowActionRunning@CScriptGameResourceObjectScriptedThingBase@@UBE_NABVCScriptThing@@@Z=_unobservedCall")
#pragma comment(linker, "/alternatename:?StopFollowingThing@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@@Z=_unobservedCall")
#pragma comment(linker, "/alternatename:?FollowThing@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@M_N@Z=_unobservedCall")
#pragma comment(linker, "/alternatename:?FollowPreCalculatedRoute@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@W4EScriptEntityMoveType@@_N2@Z=_unobservedCall")
#pragma comment(linker, "/alternatename:?MoveToThing@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@MW4EScriptEntityMoveType@@_N222@Z=_unobservedCall")
#pragma comment(linker, "/alternatename:?MoveToPosition@CScriptGameResourceObjectScriptedThingBase@@UAEXABVC3DVector@@MW4EScriptEntityMoveType@@_N2@Z=_unobservedCall")
#pragma comment(linker, "/alternatename:?FireProjectileWeaponAtTarget@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@@Z=_unobservedCall")
#pragma comment(linker, "/alternatename:?SummonerLightningOrbAttackTarget@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@@Z=_unobservedCall")
#pragma comment(linker, "/alternatename:?Validate@CScriptGameResourceObjectScriptedThingBase@@MBEXXZ=_unobservedCall")
#pragma comment(linker, "/alternatename:??_GCScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z=_unobservedCall")
#pragma comment(linker, "/alternatename:?insert_unique@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@3@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@2@@2@U32@ABU?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@2@@Z=@insertActor@20")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@copyText@12")
#pragma comment(linker, "/alternatename:?RunCutsceneMacro@@YIXABVCCharString@@AAV?$map@VCCharString@@VCScriptGameResourceObjectScriptedThingBase@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@4@@std@@PAV?$map@VCCharString@@_NU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@_N@std@@@3@@3@PAV?$map@VCCharString@@V1@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@V1@@std@@@3@@3@_N4@Z=@playCutscene@24")
#pragma comment(linker, "/alternatename:?pGlobalScriptDef@@3V?$CDefPointer@$$CBVCScriptDef@@@@A=_testDef")
#pragma comment(linker, "/alternatename:?IsActiveThreadTerminating@CScriptBase@@QAE_NXZ=@checkStop@8")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@makeText@16")
#pragma comment(linker, "/alternatename:__fltused=_unobservedCall")
