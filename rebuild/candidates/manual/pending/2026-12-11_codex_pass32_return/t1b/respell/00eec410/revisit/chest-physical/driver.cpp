#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct Info { unsigned long count; void (__fastcall *release)(void*); void* owner; };
struct Thing { void** methods; Thing* data; Info* info; };
struct TextData { const char* text; unsigned long length,capacity,refs; };
struct Text { TextData* data; };
struct Game { void** methods; };
struct Quest { unsigned char base[0x40]; Game* game; };
extern "C" void __fastcall runChest(Quest*,void*);
extern "C" Thing* __fastcall copyHandle(Thing*,void*,const Thing*);
extern "C" { Text emptyString={0}; }
static void* methods[79]; static void* gameMethods[917]; static Game game={gameMethods}; static Quest quest={{0},&game};
static Thing heroImp={methods,0,0},containerImp={methods,0,0};
static Info heroCount={1,0,0},containerCount={1,0,0}; static Thing hero={methods,&heroImp,&heroCount};
static TextData namedData={"OBJECT_CHEST_REWARD_ON_DEATH",28,28,1},otherData={"Other",5,5,1},qData={"Quest",5,5,1};
static Text questText={&qData};
static int kind,controlDelay,clickDelay,scenario,total,stopAt,ticks,frames,controlCalls,clicks,granted,removed,persist,tut,deactivated,predicate;
static bool child,display;
static void check(bool b){if(!b){printf("chest check failed at scenario %d check %d frame %d\n",scenario,ticks,frames);exit(2);}}
extern "C" void unused(){puts("unexpected call in reward chest");exit(3);}
extern "C" void __fastcall baseDtor(void*,void*){}
extern "C" Text* __fastcall textCopy(Text* out,void*,const Text* in){*out=*in;return out;}
extern "C" void __fastcall textDestroy(Text*,void*){}
extern "C" bool __fastcall terminating(Quest* p,void*){check(p==&quest);return ++ticks==stopAt;}
extern "C" void __fastcall setPredicate(Quest* p,void*,const void* pred){
    const Thing* held=(const Thing*)((const char*)pred+4);
    check(p==&quest && held->data==&heroImp && held->info==&heroCount && heroCount.count==2);
    ++predicate;
}
static Thing* __fastcall getHero(Game* p,void*){check(p==&game);return &hero;}
static Text* __fastcall activeQuest(Game* p,void*,Text* out){check(p==&game);*out=questText;return out;}
static void __fastcall persistent(Game* p,void*,Text* n,bool value){check(p==&game && n->data==&qData && !value);++persist;}
static Thing* __fastcall target(Game* p,void*,Thing* out){check(p==&game); Thing t={methods,kind?&containerImp:0,kind?&containerCount:0};return copyHandle(out,0,&t);}
static bool __fastcall alive(Thing* p,void*){check(p==&containerImp);return kind>=2;}
static Text* __fastcall getDef(Thing* p,void*,Text* out){check(p==&containerImp);out->data=kind==3?&namedData:&otherData;return out;}
static bool __fastcall give(Game* p,void*,Thing* t,bool flag){check(p==&game && t->data==&containerImp && !flag);++granted;return true;}
static void __fastcall removeT(Game* p,void*,Thing* t,bool first,bool second){check(p==&game && t->data==&containerImp && !first && second);++removed;}
static void __fastcall frame(Game* p,void*){check(p==&game && ++frames<=6);}
static bool __fastcall controlled(Game* p,void*){check(p==&game);return controlCalls++>=controlDelay;}
static bool __fastcall isChild(Game* p,void*){check(p==&game);return child;}
static bool __fastcall tutorial(Game* p,void*,int n){check(p==&game && n==10);++tut;return display;}
static bool __fastcall clicked(Game* p,void*){check(p==&game);return clicks++>=clickDelay;}
static void __fastcall deactivate(Game* p,void*,Text* name,unsigned long time){check(p==&game && name->data==&qData && !time);++deactivated;}
static int run(int t,int delay,int wait,bool c,bool show,int stop){
    ++scenario;ticks=frames=controlCalls=clicks=granted=removed=persist=tut=deactivated=predicate=0;
    kind=t;controlDelay=delay;clickDelay=wait;child=c;display=show;stopAt=stop;
    heroCount.count=containerCount.count=1;
    runChest(&quest,0);
    check(predicate==1 && heroCount.count==1 && containerCount.count==1);
    if(!stop){
        check(persist==1 && deactivated==1 && granted==int(kind>=2) && removed==granted);
        check(tut==int(kind==3 && !child));
        check(frames==1+controlDelay+((tut && display)?clickDelay:0));
    } else check(!deactivated);
    ++total;return ticks;
}
int main(){
    for(int i=0;i<79;++i)methods[i]=(void*)unused;
    for(int j=0;j<917;++j)gameMethods[j]=(void*)unused;
    methods[75]=(void*)alive;methods[2]=(void*)getDef;
    gameMethods[7]=(void*)frame;gameMethods[41]=(void*)clicked;gameMethods[70]=(void*)getHero;
    gameMethods[108]=(void*)removeT;gameMethods[118]=(void*)tutorial;gameMethods[124]=(void*)give;
    gameMethods[216]=(void*)isChild;gameMethods[281]=(void*)deactivate;gameMethods[290]=(void*)persistent;
    gameMethods[319]=(void*)target;gameMethods[394]=(void*)controlled;gameMethods[655]=(void*)activeQuest;
    for(int k=0;k<4;++k)for(int delay=0;delay<=2;++delay)for(int wait=0;wait<=2;++wait)
    for(int c=0;c<=1;++c)for(int show=0;show<=1;++show){
        int end=run(k,delay,wait,c!=0,show!=0,0);
        for(int stop=1;stop<=end;++stop)check(run(k,delay,wait,c!=0,show!=0,stop)==stop);
    }
    printf("00EEC410 PASS (%d real quest paths, predicate references, cancellation, item transfer and tutorials)\n",total);return 0;
}

#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@textCopy@12")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=@baseDtor@8")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@textDestroy@8")
#pragma comment(linker, "/alternatename:??2@YAPAXI@Z=_unused")
#pragma comment(linker, "/alternatename:??RCIsThingConscious@NScript@@UBE_NXZ=_unused")
#pragma comment(linker, "/alternatename:?DecrementScriptCounter@CScriptThing@@UAEXXZ=_unused")
#pragma comment(linker, "/alternatename:?GetActivationTriggerStatus@CScriptThing@@UBE_NXZ=_unused")
#pragma comment(linker, "/alternatename:?GetAngleXY@CScriptThing@@UBEMXZ=_unused")
#pragma comment(linker, "/alternatename:?GetCurrentMapName@CScriptThing@@UBE?AVCCharString@@XZ=_unused")
#pragma comment(linker, "/alternatename:?GetCurrentScriptPriority@CScriptThing@@UBE?AW4EScriptAIPriority@@XZ=_unused")
#pragma comment(linker, "/alternatename:?GetCurrentStateGroupType@CScriptThing@@UBE?AW4EAIStateGroupType@@XZ=_unused")
#pragma comment(linker, "/alternatename:?GetDataString@CScriptThing@@UBE?AVCCharString@@XZ=_unused")
#pragma comment(linker, "/alternatename:?GetFocalPos@CScriptThing@@UBE?AVC3DVector@@XZ=_unused")
#pragma comment(linker, "/alternatename:?GetHomeMapName@CScriptThing@@UBE?AVCCharString@@XZ=_unused")
#pragma comment(linker, "/alternatename:?GetHomePos@CScriptThing@@UBE?AVC3DVector@@XZ=_unused")
#pragma comment(linker, "/alternatename:?GetName@CScriptThing@@UBEABVCCharString@@XZ=_unused")
#pragma comment(linker, "/alternatename:?GetPThing@CScriptThing@@UBEPAVCThing@@XZ=_unused")
#pragma comment(linker, "/alternatename:?GetPThingUniqueID@CScriptThing@@UBE_KXZ=_unused")
#pragma comment(linker, "/alternatename:?GetPos@CScriptThing@@UBEABVC3DVector@@XZ=_unused")
#pragma comment(linker, "/alternatename:?GetScriptCounter@CScriptThing@@UAEJXZ=_unused")
#pragma comment(linker, "/alternatename:?IncrementScriptCounter@CScriptThing@@UAEXXZ=_unused")
#pragma comment(linker, "/alternatename:?IsActiveThreadTerminating@CScriptBase@@QAE_NXZ=@terminating@8")
#pragma comment(linker, "/alternatename:?IsAwareOfHero@CScriptThing@@UBE_NXZ=_unused")
#pragma comment(linker, "/alternatename:?IsBeingCarriedBy@CScriptThing@@UBE_NABVCCharString@@@Z=_unused")
#pragma comment(linker, "/alternatename:?IsDead@CScriptThing@@UBE_NXZ=_unused")
#pragma comment(linker, "/alternatename:?IsEqualTo@CScriptThing@@MBE_NABV1@@Z=_unused")
#pragma comment(linker, "/alternatename:?IsNull@CScriptThing@@UBE_NXZ=_unused")
#pragma comment(linker, "/alternatename:?IsOpenDoor@CScriptThing@@UBE_NXZ=_unused")
#pragma comment(linker, "/alternatename:?IsSneaking@CScriptThing@@UBE_NXZ=_unused")
#pragma comment(linker, "/alternatename:?IsSummonedCreature@CScriptThing@@UBE_NXZ=_unused")
#pragma comment(linker, "/alternatename:?IsUnconscious@CScriptThing@@UBE_NXZ=_unused")
#pragma comment(linker, "/alternatename:?IsUsable@CScriptThing@@UBE_NXZ=_unused")
#pragma comment(linker, "/alternatename:?MsgAttackedWithBareHandsWithoutHittingAnything@CScriptThing@@UBE_NXZ=_unused")
#pragma comment(linker, "/alternatename:?MsgAttackedWithMeleeWeaponWithoutHittingAnything@CScriptThing@@UBE_NXZ=_unused")
#pragma comment(linker, "/alternatename:?MsgExpressionPerformedTo@CScriptThing@@UBE_NAAVCCharString@@@Z=_unused")
#pragma comment(linker, "/alternatename:?MsgGetThingsKilled@CScriptThing@@UBE_NAAV?$vector@KV?$allocator@K@std@@@std@@@Z=_unused")
#pragma comment(linker, "/alternatename:?MsgHitEnemyWithBareHands@CScriptThing@@UBE_NXZ=_unused")
#pragma comment(linker, "/alternatename:?MsgHitEnemyWithMeleeWeapon@CScriptThing@@UBE_NXZ=_unused")
#pragma comment(linker, "/alternatename:?MsgHitEnemyWithRangedWeapon@CScriptThing@@UBE_NXZ=_unused")
#pragma comment(linker, "/alternatename:?MsgHitFriendWithBareHands@CScriptThing@@UBE_NXZ=_unused")
#pragma comment(linker, "/alternatename:?MsgHitFriendWithMeleeWeapon@CScriptThing@@UBE_NXZ=_unused")
#pragma comment(linker, "/alternatename:?MsgHitFriendWithRangedWeapon@CScriptThing@@UBE_NXZ=_unused")
#pragma comment(linker, "/alternatename:?MsgHowLongWasExpressionPerformed@CScriptThing@@UBEJXZ=_unused")
#pragma comment(linker, "/alternatename:?MsgIsHitBy@CScriptThing@@UBE_NABVCCharString@@@Z=_unused")
#pragma comment(linker, "/alternatename:?MsgIsHitByAnyAggressiveSpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_unused")
#pragma comment(linker, "/alternatename:?MsgIsHitByAnyNonAggressiveSpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_unused")
#pragma comment(linker, "/alternatename:?MsgIsHitByAnySpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_unused")
#pragma comment(linker, "/alternatename:?MsgIsHitBySpecialAbilityFrom@CScriptThing@@UBE_NW4EHeroAbility@@ABVCCharString@@@Z=_unused")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithDecapitate@CScriptThing@@UBE_NABVCCharString@@@Z=_unused")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithFlourish@CScriptThing@@UBE_NABVCCharString@@@Z=_unused")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithProjectileWeapon@CScriptThing@@UBE_NABVCCharString@@AAM@Z=_unused")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithWeapon@CScriptThing@@UBE_NABVCCharString@@0@Z=_unused")
#pragma comment(linker, "/alternatename:?MsgIsKicked@CScriptThing@@UBE_NXZ=_unused")
#pragma comment(linker, "/alternatename:?MsgIsKilledBy@CScriptThing@@UBE_NABVCCharString@@@Z=_unused")
#pragma comment(linker, "/alternatename:?MsgIsKnockedOutBy@CScriptThing@@UBE_NABVCCharString@@@Z=_unused")
#pragma comment(linker, "/alternatename:?MsgIsPresentedWithItem@CScriptThing@@UBE_NAAVCCharString@@@Z=_unused")
#pragma comment(linker, "/alternatename:?MsgIsTalkedToBy@CScriptThing@@UBE_NABVCCharString@@@Z=_unused")
#pragma comment(linker, "/alternatename:?MsgIsTriggeredBy@CScriptThing@@UBE_NABVCCharString@@@Z=_unused")
#pragma comment(linker, "/alternatename:?MsgIsUsedBy@CScriptThing@@UBE_NABVCCharString@@@Z=_unused")
#pragma comment(linker, "/alternatename:?MsgOnCutSceneAnimEvent@CScriptThing@@UBE_NAAVCCharString@@@Z=_unused")
#pragma comment(linker, "/alternatename:?MsgOnMoralityChanged@CScriptThing@@UBE_NAAJ@Z=_unused")
#pragma comment(linker, "/alternatename:?MsgOpenedChest@CScriptThing@@UBE_NXZ=_unused")
#pragma comment(linker, "/alternatename:?MsgPerformedAnyAggressiveSpecialAbility@CScriptThing@@UBE_NXZ=_unused")
#pragma comment(linker, "/alternatename:?MsgPerformedAnyNonAggressiveSpecialAbility@CScriptThing@@UBE_NXZ=_unused")
#pragma comment(linker, "/alternatename:?MsgPerformedAnySpecialAbility@CScriptThing@@UBE_NXZ=_unused")
#pragma comment(linker, "/alternatename:?MsgPerformedFlourish@CScriptThing@@UBE_NXZ=_unused")
#pragma comment(linker, "/alternatename:?MsgPerformedSpecialAbility@CScriptThing@@UBE_NW4EHeroAbility@@@Z=_unused")
#pragma comment(linker, "/alternatename:?MsgPerformedSuccessfulFlourish@CScriptThing@@UBE_NXZ=_unused")
#pragma comment(linker, "/alternatename:?MsgReceivedInventoryItem@CScriptThing@@UBE_NXZ=_unused")
#pragma comment(linker, "/alternatename:?MsgReceivedMoney@CScriptThing@@UBE_NAAJ@Z=_unused")
#pragma comment(linker, "/alternatename:?MsgTalkedToAnyone@CScriptThing@@UBE_NXZ=_unused")
#pragma comment(linker, "/alternatename:?MsgWhoExpressedToMe@CScriptThing@@UBE?AV1@XZ=_unused")
#pragma comment(linker, "/alternatename:?MsgWhoKnockedMeOut@CScriptThing@@UBE?AV1@XZ=_unused")
#pragma comment(linker, "/alternatename:?MsgWhoTalkedToMe@CScriptThing@@UBE?AV1@XZ=_unused")
#pragma comment(linker, "/alternatename:?NullString@CScriptThing@@1VCCharString@@A=_emptyString")
#pragma comment(linker, "/alternatename:?SetActivationTriggerStatus@CScriptThing@@UAEX_N@Z=_unused")
#pragma comment(linker, "/alternatename:?SetAsUsable@CScriptThing@@UAEX_N@Z=_unused")
#pragma comment(linker, "/alternatename:?SetDataString@CScriptThing@@UAEXABVCCharString@@@Z=_unused")
#pragma comment(linker, "/alternatename:?SetFriendsWithEverythingFlag@CScriptThing@@UAEX_N@Z=_unused")
#pragma comment(linker, "/alternatename:?SetPredicate@CScriptBase@@QAEXABVCPredicateBase@NScript@@@Z=@setPredicate@12")
#pragma comment(linker, "/alternatename:?SetToKillOnLevelUnload@CScriptThing@@UAEX_N@Z=_unused")
#pragma comment(linker, "/alternatename:?UpdateThingAttachment@CScriptThing@@UAEXXZ=_unused")
#pragma comment(linker, "/alternatename:@copyHandle@12=??0CScriptThing@@QAE@ABV0@@Z")
#pragma comment(linker, "/alternatename:@runChest@8=?Main@CGlobal_GiveHeroItemsFromRewardChestScript@NScript@@UAEXXZ")
