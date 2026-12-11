#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Pair { void* object; void* info; };
struct Count { int refs; void (__fastcall* destroy)(void*); void* data; };
struct Script { void** table; };
struct Binding { void* table; void* name; void* parent; void* callback; void* allocate; bool active; unsigned char padding[3]; unsigned flags; };
struct Parent { unsigned char padding[0x40]; void* game; void* data; };
static Parent parent;
static int thing, data, inits, allocs, shared, initialised, finished, cleared, destroyed, uidCalls;
static unsigned flagsSeen;
static unsigned __int64 uidSeen;
static Script script;
static Count* count;
static void ck(bool yes) { if (!yes) {puts("factory fixture failed");exit(2);} }
extern "C" Pair* __fastcall factory(void*,void*,Pair*,void*,unsigned __int64);
extern "C" void __cdecl unused() {unsigned pc; __asm { mov eax,[ebp+4] } __asm { mov pc,eax } printf("unexpected call after %08x\n",pc);exit(3);}
extern "C" void __fastcall init(Script* self,void*) { ck(self==&script);++inits; }
static void __fastcall releaseScript(void* self) { ck(self==&script);++destroyed; }
extern "C" Pair* __fastcall allocate(Pair* result,Parent* p,void* dt,void* who) {
    ck(p==&parent && dt==&data && who==&thing);++allocs;
    count=(Count*)::operator new(sizeof(Count));count->refs=1;count->destroy=releaseScript;count->data=&script;
    result->object=&script;result->info=count;return result;
}
extern "C" void* __fastcall construct(void* self,void*,void* who,unsigned __int64 uid,unsigned flags) {
    ck(who==&thing);++initialised;uidSeen=uid;flagsSeen=flags;memset(self,0,0x58);*(void**)((char*)self+0x48)=who;return self;
}
extern "C" void __fastcall share(Pair* pair,void*,void* obj,Count* info) {
    ck(obj==&script && info==count && !pair->object && !pair->info);++shared;
    pair->object=obj;pair->info=info;++info->refs;
}
extern "C" Pair* __fastcall setResult(Pair* pair,void*,void* obj) { pair->object=obj;pair->info=0;return pair; }
extern "C" void __fastcall releaseThing(void** field,void*) { ck(*field==&thing);++cleared;*field=0; }
extern "C" void __fastcall releaseBase(void* self,void*) { ck(*(void**)((char*)self+0x48)==0);++finished; }
static Binding* bindings[5];
static int registrations, namesChecked, frameCount, postCount, termCount;
extern "C" void __fastcall originalQuest(Parent*,void*);
extern "C" const char** __fastcall textConstruct(const char** dst,void*,const char* t,long count) {ck(count==-1);*dst=t;return dst;}
extern "C" const char** __fastcall textCopy(const char** dst,void*,const char** src) {*dst=*src;return dst;}
extern "C" void __fastcall textDtor(const char** dst,void*) {*dst=0;}
extern "C" void __fastcall bindScript(Parent* p,void*,Binding* binding) {
    const char* expected[]={"TC_GuardSpawnPoint","TC_BanditFollower","TC_BanditFighter","TC_Villager","IsAGuard"};
    ck(p==&parent && registrations<5 && binding->parent==p && binding->active && !binding->flags && binding->allocate);
    ck(!strcmp(expected[registrations],(const char*)binding->name));bindings[registrations++]=binding;
}
extern "C" void __fastcall frame(void*,void*) {++frameCount;}
extern "C" void __fastcall post(void*,void*) {++postCount;}
extern "C" bool __fastcall loaded(void*,void*,const char** t) {ck(!strcmp(*t,"BarrowFields"));++namesChecked;return false;}
extern "C" bool __fastcall terminate(Parent* p,void*) {ck(p==&parent);++termCount;return true;}
static void createBindings() {
    static void* vtable[65];static void** vptr=vtable;parent.game=&vptr;parent.data=&data;
    for (int i=0;i<65;++i) vtable[i]=(void*)unused;
    vtable[7]=(void*)frame;vtable[12]=(void*)loaded;vtable[64]=(void*)post;
    originalQuest(&parent,0);ck(registrations==5 && postCount==2 && namesChecked==1 && frameCount==1 && termCount==1);
}
static int test(bool allocated,unsigned flags,Binding* original=0) {
    void* table[3]={(void*)unused,(void*)unused,(void*)init};script.table=table;parent.data=&data;
    Binding bind={0,0,&parent,(void*)unused,(void*)allocate,allocated,{0,0,0},0x37};
    inits=allocs=shared=initialised=finished=cleared=destroyed=0;count=0;
    unsigned __int64 uid=((unsigned __int64)0x778899aa<<32)|0xaabbccdd;Pair result={0,0};
    if (original) {
        typedef Pair* (__fastcall *Make)(Binding*,void*,Pair*,void*,unsigned __int64);
        Make make=(Make)((void**)original->table)[1];ck(make(original,0,&result,&thing,uid)==&result);
    } else ck(factory(&bind,0,&result,&thing,uid)==&result);unsigned char* object=(unsigned char*)result.object;
    ck(object!=0 && !result.info && flagsSeen==(original ? 0:0x37) && uidSeen==uid && initialised==1);
    ck(*(void**)(object+0x5c)==&parent && allocs==(int)allocated && inits==(int)allocated && shared==(int)allocated);
    if (allocated) ck(((Pair*)(object+0x34))->object==&script && count->refs==1);
    else ck(*(void**)(object+0x58)==bind.callback);
    typedef void* (__fastcall *Deleting)(void*,void*,unsigned);
    Deleting deleting=(Deleting)(*(void***)object)[0];ck(deleting(object,0,flags)==object);
    ck(cleared==1 && finished==1 && destroyed==(int)allocated);
    if (!(flags&1)) ::operator delete(object);
    return 1;
}
int main() {createBindings();for(int j=0;j<5;++j){test(true,1,bindings[j]);::operator delete(bindings[j]);}for(unsigned i=0;i<4;++i){test(false,i);test(true,i);}puts("00DF99F0 PASS (five registrations through 00DF6010; eight allocator and deleting-flag cases)");return 0;}

#pragma comment(linker, "/alternatename:@factory@24=?CreateActiveEntityScript@?$CEntityScriptBinding@VCQ_TraderConflictEvilScript@NScript@@@@MAE?AV?$CCountedPointer@VCActiveEntityScriptBase@@@@ABVCScriptThing@@_K@Z")
#pragma comment(linker, "/alternatename:??0CActiveEntityScriptBase@@QAE@ABVCScriptThing@@_KK@Z=@construct@24")
#pragma comment(linker, "/alternatename:?ShareData@?$CCountedPointer@VCEntityScriptBase@@@@QAEXPAVCEntityScriptBase@@PAVCCPPointerInfo@@@Z=@share@16")
#pragma comment(linker, "/alternatename:??0?$CCountedPointer@VCActiveEntityScriptBase@@@@QAE@PAVCActiveEntityScriptBase@@@Z=@setResult@12")
#pragma comment(linker, "/alternatename:??1CScriptThing@@UAE@XZ=@releaseThing@8")
#pragma comment(linker, "/alternatename:??1CSpawnedFuncBase@@UAE@XZ=@releaseBase@8")
#pragma comment(linker, "/alternatename:?OnInterrupted@CActiveEntityScriptBase@@UAEXXZ=_unused")
#pragma comment(linker, "/alternatename:?SuspendableProcess@?$CActiveEntityScript@VCQ_TraderConflictEvilScript@NScript@@@@UAEXXZ=_unused")
#pragma comment(linker, "/alternatename:?RunSuspendableProcess@CSuspendableProcessMicrothread@@UAEXXZ=_unused")
#pragma comment(linker, "/alternatename:?OnPredicateFail@CActiveEntityScriptBase@@UAEXXZ=_unused")
#pragma comment(linker, "/alternatename:?Restart@CSuspendableProcessMicrothread@@UAEXXZ=_unused")
#pragma comment(linker, "/alternatename:?SuspendSuspendableProcess@CSuspendableProcessMicrothread@@UAE_NXZ=_unused")

extern "C" void __fastcall finalThing(void** field,void*) { ck(*field!=0 && *field!=&thing);++cleared; }
extern "C" void __fastcall finalBase(void* self,void*) { ck(cleared==1);++finished; }
extern "C" void __fastcall emptyPredicate(Pair* field,void*) { ck(!field->object && !field->info); }

#pragma comment(linker, "/alternatename:@originalQuest@8=?Main@CQ_TraderConflictEvilScript@NScript@@UAEXXZ")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@textConstruct@16")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@textCopy@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@textDtor@8")
#pragma comment(linker, "/alternatename:?AddEntityScriptBinding@CScriptBase@@QAEXPAVCEntityScriptBindingBase@@@Z=@bindScript@12")
#pragma comment(linker, "/alternatename:?IsActiveThreadTerminating@CScriptBase@@QAE_NXZ=@terminate@8")
#pragma comment(linker, "/alternatename:?PostAddScriptedEntities@CScriptBase@@QAEXXZ=@post@8")
#pragma comment(linker, "/alternatename:?Alloc@CIsAGuard@CQ_TraderConflictEvilScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z=@allocate@16")
#pragma comment(linker, "/alternatename:?Alloc@CTC_Villager@CQ_TraderConflictEvilScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z=@allocate@16")
#pragma comment(linker, "/alternatename:?Alloc@CTC_BanditFighter@CQ_TraderConflictEvilScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z=@allocate@16")
#pragma comment(linker, "/alternatename:?Alloc@CTC_BanditFollower@CQ_TraderConflictEvilScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z=@allocate@16")
#pragma comment(linker, "/alternatename:?Alloc@CTC_GuardSpawnPoint@CQ_TraderConflictEvilScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z=@allocate@16")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=@finalThing@8")
#pragma comment(linker, "/alternatename:?NullString@CScriptThing@@1VCCharString@@A=_unused")
#pragma comment(linker, "/alternatename:?Compare@?$CBasicString@D@@KIJPBD0@Z=_unused")
#pragma comment(linker, "/alternatename:??1CSuspendableProcessMicrothread@@MAE@XZ=@finalBase@8")
#pragma comment(linker, "/alternatename:??1?$CCountedPointer@$$CBVCPredicateBase@NScript@@@@QAE@XZ=@emptyPredicate@8")
#pragma comment(linker, "/alternatename:?IsEqualTo@CScriptThing@@MBE_NABV1@@Z=_unused")
#pragma comment(linker, "/alternatename:?IsNull@CScriptThing@@UBE_NXZ=_unused")
#pragma comment(linker, "/alternatename:?IsDead@CScriptThing@@UBE_NXZ=_unused")
#pragma comment(linker, "/alternatename:?IsAlive@CScriptThing@@UBE_NXZ=_unused")
#pragma comment(linker, "/alternatename:?GetScriptCounter@CScriptThing@@UAEJXZ=_unused")
#pragma comment(linker, "/alternatename:?DecrementScriptCounter@CScriptThing@@UAEXXZ=_unused")
#pragma comment(linker, "/alternatename:?IncrementScriptCounter@CScriptThing@@UAEXXZ=_unused")
#pragma comment(linker, "/alternatename:?UpdateThingAttachment@CScriptThing@@UAEXXZ=_unused")
#pragma comment(linker, "/alternatename:?SetToKillOnLevelUnload@CScriptThing@@UAEX_N@Z=_unused")
#pragma comment(linker, "/alternatename:?SetActivationTriggerStatus@CScriptThing@@UAEX_N@Z=_unused")
#pragma comment(linker, "/alternatename:?GetActivationTriggerStatus@CScriptThing@@UBE_NXZ=_unused")
#pragma comment(linker, "/alternatename:?SetFriendsWithEverythingFlag@CScriptThing@@UAEX_N@Z=_unused")
#pragma comment(linker, "/alternatename:?SetAsUsable@CScriptThing@@UAEX_N@Z=_unused")
#pragma comment(linker, "/alternatename:?IsSummonedCreature@CScriptThing@@UBE_NXZ=_unused")
#pragma comment(linker, "/alternatename:?IsOpenDoor@CScriptThing@@UBE_NXZ=_unused")
#pragma comment(linker, "/alternatename:?IsBeingCarriedBy@CScriptThing@@UBE_NABVCCharString@@@Z=_unused")
#pragma comment(linker, "/alternatename:?IsUsable@CScriptThing@@UBE_NXZ=_unused")
#pragma comment(linker, "/alternatename:?IsUnconscious@CScriptThing@@UBE_NXZ=_unused")
#pragma comment(linker, "/alternatename:?MsgIsKicked@CScriptThing@@UBE_NXZ=_unused")
#pragma comment(linker, "/alternatename:?MsgOnCutSceneAnimEvent@CScriptThing@@UBE_NAAVCCharString@@@Z=_unused")
#pragma comment(linker, "/alternatename:?MsgOnMoralityChanged@CScriptThing@@UBE_NAAJ@Z=_unused")
#pragma comment(linker, "/alternatename:?MsgPerformedSuccessfulFlourish@CScriptThing@@UBE_NXZ=_unused")
#pragma comment(linker, "/alternatename:?MsgPerformedFlourish@CScriptThing@@UBE_NXZ=_unused")
#pragma comment(linker, "/alternatename:?MsgGetThingsKilled@CScriptThing@@UBE_NAAV?$vector@KV?$allocator@K@std@@@std@@@Z=_unused")
#pragma comment(linker, "/alternatename:?MsgTalkedToAnyone@CScriptThing@@UBE_NXZ=_unused")
#pragma comment(linker, "/alternatename:?MsgAttackedWithBareHandsWithoutHittingAnything@CScriptThing@@UBE_NXZ=_unused")
#pragma comment(linker, "/alternatename:?MsgAttackedWithMeleeWeaponWithoutHittingAnything@CScriptThing@@UBE_NXZ=_unused")
#pragma comment(linker, "/alternatename:?MsgHitFriendWithBareHands@CScriptThing@@UBE_NXZ=_unused")
#pragma comment(linker, "/alternatename:?MsgHitEnemyWithBareHands@CScriptThing@@UBE_NXZ=_unused")
#pragma comment(linker, "/alternatename:?MsgHitFriendWithRangedWeapon@CScriptThing@@UBE_NXZ=_unused")
#pragma comment(linker, "/alternatename:?MsgHitEnemyWithRangedWeapon@CScriptThing@@UBE_NXZ=_unused")
#pragma comment(linker, "/alternatename:?MsgHitFriendWithMeleeWeapon@CScriptThing@@UBE_NXZ=_unused")
#pragma comment(linker, "/alternatename:?MsgHitEnemyWithMeleeWeapon@CScriptThing@@UBE_NXZ=_unused")
#pragma comment(linker, "/alternatename:?MsgOpenedChest@CScriptThing@@UBE_NXZ=_unused")
#pragma comment(linker, "/alternatename:?MsgIsHitByAnyNonAggressiveSpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_unused")
#pragma comment(linker, "/alternatename:?MsgIsHitByAnyAggressiveSpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_unused")
#pragma comment(linker, "/alternatename:?MsgIsHitByAnySpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_unused")
#pragma comment(linker, "/alternatename:?MsgIsHitBySpecialAbilityFrom@CScriptThing@@UBE_NW4EHeroAbility@@ABVCCharString@@@Z=_unused")
#pragma comment(linker, "/alternatename:?MsgPerformedAnyNonAggressiveSpecialAbility@CScriptThing@@UBE_NXZ=_unused")
#pragma comment(linker, "/alternatename:?MsgPerformedAnyAggressiveSpecialAbility@CScriptThing@@UBE_NXZ=_unused")
#pragma comment(linker, "/alternatename:?MsgPerformedAnySpecialAbility@CScriptThing@@UBE_NXZ=_unused")
#pragma comment(linker, "/alternatename:?MsgPerformedSpecialAbility@CScriptThing@@UBE_NW4EHeroAbility@@@Z=_unused")
#pragma comment(linker, "/alternatename:?MsgReceivedInventoryItem@CScriptThing@@UBE_NXZ=_unused")
#pragma comment(linker, "/alternatename:?MsgIsPresentedWithItem@CScriptThing@@UBE_NAAVCCharString@@@Z=_unused")
#pragma comment(linker, "/alternatename:?MsgReceivedMoney@CScriptThing@@UBE_NAAJ@Z=_unused")
#pragma comment(linker, "/alternatename:?MsgWhoKnockedMeOut@CScriptThing@@UBE?AV1@XZ=_unused")
#pragma comment(linker, "/alternatename:?MsgIsKnockedOutBy@CScriptThing@@UBE_NABVCCharString@@@Z=_unused")
#pragma comment(linker, "/alternatename:?MsgHowLongWasExpressionPerformed@CScriptThing@@UBEJXZ=_unused")
#pragma comment(linker, "/alternatename:?MsgWhoExpressedToMe@CScriptThing@@UBE?AV1@XZ=_unused")
#pragma comment(linker, "/alternatename:?MsgExpressionPerformedTo@CScriptThing@@UBE_NAAVCCharString@@@Z=_unused")
#pragma comment(linker, "/alternatename:?MsgWhoTalkedToMe@CScriptThing@@UBE?AV1@XZ=_unused")
#pragma comment(linker, "/alternatename:?MsgIsTalkedToBy@CScriptThing@@UBE_NABVCCharString@@@Z=_unused")
#pragma comment(linker, "/alternatename:?MsgWhoHitMe@CScriptThing@@UBE?AV1@XZ=_unused")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithProjectileWeapon@CScriptThing@@UBE_NABVCCharString@@AAM@Z=_unused")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithWeapon@CScriptThing@@UBE_NABVCCharString@@0@Z=_unused")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithDecapitate@CScriptThing@@UBE_NABVCCharString@@@Z=_unused")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithFlourish@CScriptThing@@UBE_NABVCCharString@@@Z=_unused")
#pragma comment(linker, "/alternatename:?MsgIsHitBy@CScriptThing@@UBE_NABVCCharString@@@Z=_unused")
#pragma comment(linker, "/alternatename:?MsgIsUsedBy@CScriptThing@@UBE_NABVCCharString@@@Z=_unused")
#pragma comment(linker, "/alternatename:?MsgWhoKilledMe@CScriptThing@@UBE?AV1@XZ=_unused")
#pragma comment(linker, "/alternatename:?MsgIsKilledBy@CScriptThing@@UBE_NABVCCharString@@@Z=_unused")
#pragma comment(linker, "/alternatename:?MsgIsTriggeredBy@CScriptThing@@UBE_NABVCCharString@@@Z=_unused")
#pragma comment(linker, "/alternatename:?IsAwareOfHero@CScriptThing@@UBE_NXZ=_unused")
#pragma comment(linker, "/alternatename:?IsSneaking@CScriptThing@@UBE_NXZ=_unused")
#pragma comment(linker, "/alternatename:?GetCurrentScriptPriority@CScriptThing@@UBE?AW4EScriptAIPriority@@XZ=_unused")
#pragma comment(linker, "/alternatename:?GetCurrentStateGroupType@CScriptThing@@UBE?AW4EAIStateGroupType@@XZ=_unused")
#pragma comment(linker, "/alternatename:?GetPThingUniqueID@CScriptThing@@UBE_KXZ=_unused")
#pragma comment(linker, "/alternatename:?GetPThing@CScriptThing@@UBEPAVCThing@@XZ=_unused")
#pragma comment(linker, "/alternatename:?GetAngleXY@CScriptThing@@UBEMXZ=_unused")
#pragma comment(linker, "/alternatename:?GetHomeMapName@CScriptThing@@UBE?AVCCharString@@XZ=_unused")
#pragma comment(linker, "/alternatename:?GetCurrentMapName@CScriptThing@@UBE?AVCCharString@@XZ=_unused")
#pragma comment(linker, "/alternatename:?GetHomePos@CScriptThing@@UBE?AVC3DVector@@XZ=_unused")
#pragma comment(linker, "/alternatename:?GetPos@CScriptThing@@UBEABVC3DVector@@XZ=_unused")
#pragma comment(linker, "/alternatename:?GetFocalPos@CScriptThing@@UBE?AVC3DVector@@XZ=_unused")
#pragma comment(linker, "/alternatename:?SetDataString@CScriptThing@@UAEXABVCCharString@@@Z=_unused")
#pragma comment(linker, "/alternatename:?GetDefName@CScriptThing@@UBE?AVCCharString@@XZ=_unused")
#pragma comment(linker, "/alternatename:?GetName@CScriptThing@@UBEABVCCharString@@XZ=_unused")
#pragma comment(linker, "/alternatename:?OnInterrupted@CSpawnedFuncBase@@UAEXXZ=_unused")
#pragma comment(linker, "/alternatename:?OnPredicateFail@CSpawnedFuncBase@@UAEXXZ=_unused")
#pragma comment(linker, "/alternatename:??0CSpawnedFuncBase@@QAE@ABVCCharString@@K@Z=_unused")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=_unused")
#pragma comment(linker, "/alternatename:?IsDistanceBetweenThingsUnder@@YI_NABVCScriptThing@@0M@Z=_unused")
#pragma comment(linker, "/alternatename:?erase@?$vector@VCScriptThing@@V?$allocator@VCScriptThing@@@std@@@std@@QAEPAVCScriptThing@@PAV3@@Z=_unused")
#pragma comment(linker, "/alternatename:?AddSpawnedFunction@CScriptBase@@QAEXPAVCSpawnedFuncBase@@ABVCCharString@@@Z=_unused")
#pragma comment(linker, "/alternatename:?WatchTimeLimit@CQ_TraderConflictEvilScript@NScript@@QAEXXZ=_unused")
#pragma comment(linker, "/alternatename:?PlayCutscene@CQ_TraderConflictEvilScript@NScript@@QAEXVCCharString@@@Z=_unused")
#pragma comment(linker, "/alternatename:?UpdateLiveEnemies@CQ_TraderConflictEvilScript@NScript@@QAEXXZ=_unused")
