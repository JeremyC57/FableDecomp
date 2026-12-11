#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct Info { unsigned long count; void (__fastcall *release)(void*); void* owner; };
struct Thing { void** table; Thing* data; Info* info; };
struct TextData { const char* text; unsigned long length, capacity, refs; };
struct Text { TextData* data; };
struct Game { void** table; };
struct Quest {
    char base[0x40]; Game* game; char residual[0x1d0-0x44];
};
struct Actor { void** table; };
static unsigned char definitionData[0x420];
extern "C" { unsigned char* globalDefs=definitionData; Text emptyString={0}; }
extern "C" void __fastcall assassinWatch(Quest*,void*,Thing);
extern "C" void __fastcall ambushWatch(Quest*,void*,Thing);
extern "C" Thing* __fastcall invoke(Thing*,void*,Thing*);
extern "C" Thing* __fastcall copyHandle(Thing*,void*,const Thing*);
static void* slots[79]; static void* gameSlots[917];
static Game game={gameSlots};
static Quest quest;
static Thing who={slots,0,0}, opponent={slots,0,0};
static Info resultCount={1,0,0},enemyCount={2,0,0};
static int checks,stopAt,frames,kills,queries,card,experience,region,decrement,dieAfter,scenario,total;
static bool hero, alive;
static TextData heroData={"SCRIPT_NAME_HERO",16,16,1},otherData={"Other",5,5,1},regionData={"Region",6,6,1},defData={"EnemyDef",8,8,1},questData={"Quest",5,5,1};
static Text nameHero={&heroData},nameOther={&otherData},regionText={&regionData},defText={&defData},questText={&questData};
static TextData textStorage;
static long regionCounts[5];
static void check(bool ok) {if (!ok) {printf("watch fixture failure in scenario %d (step %d, frames %d)\n",scenario,checks,frames);exit(2);}}
extern "C" void unused() { puts("unexpected watch call"); exit(3);}
extern "C" void* __fastcall baseCtor(void* p,void*) {return p;}
extern "C" void __fastcall baseDtor(void*,void*) {}
extern "C" bool __fastcall terminating(Quest* p,void*) {check(p==&quest);return ++checks==stopAt;}
extern "C" Text* __fastcall textCopy(Text* out,void*,const Text* in){out->data=in->data;return out;}
extern "C" void __fastcall textDestroy(Text*,void*) {}
extern "C" Text* __fastcall textBuild(Text* out,void*,const char* s,int){textStorage.text=s;textStorage.length=strlen(s);textStorage.capacity=textStorage.length;textStorage.refs=1;out->data=&textStorage;return out;}
extern "C" bool __fastcall textAssign(Text* out,void*,const Text* in){out->data=in->data;return true;}
extern "C" int __fastcall chooseRegion(Quest* p,void*,Text value){check(p==&quest && value.data==&regionData);++region;return 2;}
extern "C" void __fastcall removeEnemy(Quest* p,void*,Text value){check(p==&quest && value.data==&defData);++decrement;}
static void __fastcall nextFrame(Game* p,void*){check(p==&game && ++frames<=5);}
static void __fastcall reward(Game* p,void*,long n){check(p==&game && n==7);++experience;}
static const Text* __fastcall getRegion(Game* p,void*){check(p==&game);return &regionText;}
static Text* __fastcall activeQuest(Game* p,void*,Text* out){check(p==&game);*out=questText;return out;}
static void __fastcall giveCard(Game* p,void*,const Text* a,const Text* b,bool flag){check(p==&game && !strcmp(a->data->text,"OBJECT_QUEST_CARD_ASSASSIN_ATTACKS") && b->data==&questData && flag);++card;}
static Thing* __fastcall killed(Thing* p,void*,Thing* out) {
    check(p==&opponent);
    Thing reply={slots,0,0};
    if (++queries>dieAfter) {reply.data=&who;reply.info=&resultCount;++kills;}
    return copyHandle(out,0,&reply);
}
static Text* __fastcall getDef(Thing* p,void*,Text* out){check(p==&opponent);*out=defText;return out;}
static const Text* __fastcall getName(Thing* p,void*){check(p==&who);return hero?&nameHero:&nameOther;}
static bool __fastcall isAlive(Thing* p,void*){check(p==&opponent);return alive;}
static bool __fastcall isNull(Thing* p,void*){check(p==&who);return false;}
static int run(int which,int delay,bool isHero,bool live,bool given,int stop){
    ++scenario; checks=frames=kills=queries=card=experience=region=decrement=0;
    dieAfter=delay; hero=isHero;alive=live;stopAt=stop;enemyCount.count=2;resultCount.count=1;
    memset(&quest,0,sizeof(quest));quest.game=&game;
    *(long*)(definitionData+0x3e4)=7;((char*)&quest)[0xb6]=given;
    regionCounts[2]=0;*(long**)(((char*)&quest)+0xa8)=regionCounts;
    ((char*)&quest)[0x58+2*16+12]=true;
    Thing victim={slots,&opponent,&enemyCount};
    if(which)ambushWatch(&quest,0,victim);else assassinWatch(&quest,0,victim);
    check(enemyCount.count==1 && resultCount.count==1);
    if(!stop){
        if(which){check(frames==delay && decrement==int(isHero) && !region && !card && !experience);}
        else if(!live && delay){check(!frames && !region && !card && !experience);}
        else {check(frames==delay && region==1 && card==int(!given) && experience==int(isHero) && regionCounts[2]==int(isHero));}
    }
    ++total;return checks;
}
int main() {
    for(int i=0;i<79;++i)slots[i]=(void*)unused;
    for(int j=0;j<917;++j)gameSlots[j]=(void*)unused;
    slots[1]=(void*)getName;slots[2]=(void*)getDef;slots[19]=(void*)killed;slots[75]=(void*)isAlive;slots[77]=(void*)isNull;
    gameSlots[7]=(void*)nextFrame;gameSlots[15]=(void*)getRegion;gameSlots[128]=(void*)reward;gameSlots[295]=(void*)giveCard;gameSlots[655]=(void*)activeQuest;
    Thing empty={slots,0,0},out={0,0,0};check(invoke(&empty,0,&out)==&out && !out.data && !out.info && out.table[19]==(void*)invoke);
    for(int which=0;which<2;++which)for(int delay=0;delay<=2;++delay)for(int hero=0;hero<2;++hero)for(int live=0;live<2;++live)for(int given=0;given<2;++given) {
        const int steps=run(which,delay,hero!=0,live!=0,given!=0,0);
        for(int stop=1;stop<=steps;++stop){check(run(which,delay,hero!=0,live!=0,given!=0,stop)==stop);}
    }
    printf("004ABE60 with 00E39140/00F08590 PASS (%d full watch and interruption scenarios, handle counts)\n",total);
    return 0;
}

#pragma comment(linker, "/alternatename:??0CBaseClass@@QAE@XZ=@baseCtor@8")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@textCopy@12")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@textBuild@16")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=@baseDtor@8")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@textDestroy@8")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=@textCopy@12")
#pragma comment(linker, "/alternatename:?DecrementScriptCounter@CScriptThing@@UAEXXZ=_unused")
#pragma comment(linker, "/alternatename:?EntityCountDecrease@CQ_AmbushTradersScript@NScript@@QAEXVCCharString@@@Z=@removeEnemy@12")
#pragma comment(linker, "/alternatename:?GetActivationTriggerStatus@CScriptThing@@UBE_NXZ=_unused")
#pragma comment(linker, "/alternatename:?GetAngleXY@CScriptThing@@UBEMXZ=_unused")
#pragma comment(linker, "/alternatename:?GetCurrentMapName@CScriptThing@@UBE?AVCCharString@@XZ=_unused")
#pragma comment(linker, "/alternatename:?GetCurrentScriptPriority@CScriptThing@@UBE?AW4EScriptAIPriority@@XZ=_unused")
#pragma comment(linker, "/alternatename:?GetCurrentStateGroupType@CScriptThing@@UBE?AW4EAIStateGroupType@@XZ=_unused")
#pragma comment(linker, "/alternatename:?GetDataString@CScriptThing@@UBE?AVCCharString@@XZ=_unused")
#pragma comment(linker, "/alternatename:?GetFocalPos@CScriptThing@@UBE?AVC3DVector@@XZ=_unused")
#pragma comment(linker, "/alternatename:?GetHomeMapName@CScriptThing@@UBE?AVCCharString@@XZ=_unused")
#pragma comment(linker, "/alternatename:?GetHomePos@CScriptThing@@UBE?AVC3DVector@@XZ=_unused")
#pragma comment(linker, "/alternatename:?GetPThing@CScriptThing@@UBEPAVCThing@@XZ=_unused")
#pragma comment(linker, "/alternatename:?GetPThingUniqueID@CScriptThing@@UBE_KXZ=_unused")
#pragma comment(linker, "/alternatename:?GetPos@CScriptThing@@UBEABVC3DVector@@XZ=_unused")
#pragma comment(linker, "/alternatename:?GetRegionIdForRegion@CV_AssassinAttacksScript@NScript@@QAE?AW4AA_LocationIdentifier@12@VCCharString@@@Z=@chooseRegion@12")
#pragma comment(linker, "/alternatename:?GetScriptCounter@CScriptThing@@UAEJXZ=_unused")
#pragma comment(linker, "/alternatename:?IncrementScriptCounter@CScriptThing@@UAEXXZ=_unused")
#pragma comment(linker, "/alternatename:?IsActiveThreadTerminating@CScriptBase@@QAE_NXZ=@terminating@8")
#pragma comment(linker, "/alternatename:?IsAwareOfHero@CScriptThing@@UBE_NXZ=_unused")
#pragma comment(linker, "/alternatename:?IsBeingCarriedBy@CScriptThing@@UBE_NABVCCharString@@@Z=_unused")
#pragma comment(linker, "/alternatename:?IsDead@CScriptThing@@UBE_NXZ=_unused")
#pragma comment(linker, "/alternatename:?IsEqualTo@CScriptThing@@MBE_NABV1@@Z=_unused")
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
#pragma comment(linker, "/alternatename:?MsgWhoHitMe@CScriptThing@@UBE?AV1@XZ=_unused")
#pragma comment(linker, "/alternatename:?MsgWhoKnockedMeOut@CScriptThing@@UBE?AV1@XZ=_unused")
#pragma comment(linker, "/alternatename:?MsgWhoTalkedToMe@CScriptThing@@UBE?AV1@XZ=_unused")
#pragma comment(linker, "/alternatename:?NullString@CScriptThing@@1VCCharString@@A=_emptyString")
#pragma comment(linker, "/alternatename:?SetActivationTriggerStatus@CScriptThing@@UAEX_N@Z=_unused")
#pragma comment(linker, "/alternatename:?SetAsUsable@CScriptThing@@UAEX_N@Z=_unused")
#pragma comment(linker, "/alternatename:?SetDataString@CScriptThing@@UAEXABVCCharString@@@Z=_unused")
#pragma comment(linker, "/alternatename:?SetFriendsWithEverythingFlag@CScriptThing@@UAEX_N@Z=_unused")
#pragma comment(linker, "/alternatename:?SetToKillOnLevelUnload@CScriptThing@@UAEX_N@Z=_unused")
#pragma comment(linker, "/alternatename:?UpdateThingAttachment@CScriptThing@@UAEXXZ=_unused")
#pragma comment(linker, "/alternatename:?pGlobalScriptDef@@3V?$CDefPointer@$$CBVCScriptDef@@@@A=_globalDefs")
#pragma comment(linker, "/alternatename:@ambushWatch@20=?WatchForEnemyDeath@CQ_AmbushTradersScript@NScript@@QAEXVCScriptThing@@@Z")
#pragma comment(linker, "/alternatename:@assassinWatch@20=?WatchForAssassinDead@CV_AssassinAttacksScript@NScript@@QAEXVCScriptThing@@@Z")
#pragma comment(linker, "/alternatename:@copyHandle@12=??0CScriptThing@@QAE@ABV0@@Z")
#pragma comment(linker, "/alternatename:@invoke@12=?MsgWhoKilledMe@CScriptThing@@UBE?AV1@XZ")
