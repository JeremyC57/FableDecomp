#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
// Widths and field offsets are checked against the shared engine declarations.
template<class T> static T ReadField(const void* p,unsigned offset) { T x; memcpy(&x,static_cast<const unsigned char*>(p)+offset,sizeof(T));return x; }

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
#include "engine/NTCScriptedControl_CActionPerformExpression.h"
#define FABLE_RETAIL_IS_THING_ALIVE
#include "engine/ThingAlive.h"
#undef private
#undef protected
extern "C" NTCScriptedControl::CActionPerformExpression* __fastcall CallSelected(NTCScriptedControl::CActionPerformExpression*,void*,CThing*,const CCharString&,long,long);
#pragma comment(linker, "/alternatename:@CallSelected@24=??0CActionPerformExpression@NTCScriptedControl@@QAE@PAVCThing@@ABVCCharString@@JJ@Z")


typedef NTCScriptedControl::CActionPerformExpression Action;
static unsigned char* target;static unsigned char* storage;static void* stringArg;static int baseCalls,strings,handleCalls,assigns,ends;
CBaseClass::CBaseClass(){}
CBaseClassNonCopyable::CBaseClassNonCopyable(){++baseCalls;}
CBaseClass::~CBaseClass(){++ends;}
CCharString::CCharString(const CCharString& other):PStringData(0){if((void*)&other!=stringArg || (void*)this!=storage+0x1c)abort();++strings;}
extern "C" CScriptThing* __fastcall Handle(const CThing* who,void*,CScriptThing* p){if((void*)who!=target)abort();++handleCalls;memset(p,0,sizeof *p);memcpy((char*)p+4,&target,4);return p;}
#pragma comment(linker,"/alternatename:?GetScriptThing@CThing@@QBE?AVCScriptThing@@XZ=@Handle@12")
extern "C" CScriptThing* __fastcall Assign(CScriptThing* p,void*,const CScriptThing& other){if((void*)p!=storage+0xc || ReadField<void*>(&other,4)!=target)abort();memcpy((char*)p+4,&target,4);++assigns;return p;}
#pragma comment(linker,"/alternatename:??4CScriptThing@@QAEAAV0@ABV0@@Z=@Assign@12")
int main(){union{double align;unsigned char b[sizeof(Action)];} a;union{double align;unsigned char b[sizeof(CThing)];} t;unsigned long string=0;stringArg=&string;storage=a.b;target=t.b;
 for(int state=0;state<15;++state){memset(a.b,0xcc,sizeof a.b);t.b[0x91]=state%3==1;bool alive=state%3==2;handleCalls=assigns=strings=baseCalls=ends=0;
 if(CallSelected((Action*)a.b,0,state%3?(CThing*)target:0,*(CCharString*)stringArg,state-9,22-state)!=(void*)a.b || baseCalls!=1 || strings!=1 || handleCalls!=int(alive) || assigns!=int(alive) || ends!=int(alive) || ReadField<void*>(a.b,4) || a.b[8] || a.b[9] || a.b[0x18] || ReadField<void*>(a.b,16)!=(alive?(void*)t.b:0) || ReadField<long>(a.b,0x20)!=state-9 || ReadField<long>(a.b,0x24)!=22-state)return 1;
 }puts("00905360_TEST PASS");return 0;}

// Uncalled sibling service and virtual-table boundaries in this production object.
extern "C" void __cdecl UnusedActionBoundary0(){ printf("Unexpected ??0CBaseClass@@QAE@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??0CBaseClass@@QAE@XZ=_UnusedActionBoundary0")
extern "C" void __cdecl UnusedActionBoundary1(){ printf("Unexpected ??0CBaseClassNonCopyable@@IAE@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??0CBaseClassNonCopyable@@IAE@XZ=_UnusedActionBoundary1")
extern "C" void __cdecl UnusedActionBoundary2(){ printf("Unexpected ??0CCharString@@QAE@ABV0@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??0CCharString@@QAE@ABV0@@Z=_UnusedActionBoundary2")
extern "C" void __cdecl UnusedActionBoundary3(){ printf("Unexpected ??1CActionBase@CTCScriptedControl@@UAE@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??1CActionBase@CTCScriptedControl@@UAE@XZ=_UnusedActionBoundary3")
extern "C" void __cdecl UnusedActionBoundary4(){ printf("Unexpected ??1CBaseClass@@UAE@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??1CBaseClass@@UAE@XZ=_UnusedActionBoundary4")
extern "C" void __cdecl UnusedActionBoundary5(){ printf("Unexpected ??1CCharString@@QAE@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??1CCharString@@QAE@XZ=_UnusedActionBoundary5")
extern "C" void __cdecl UnusedActionBoundary6(){ printf("Unexpected ??_GCActionBase@CTCScriptedControl@@UAEPAXI@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??_GCActionBase@CTCScriptedControl@@UAEPAXI@Z=_UnusedActionBoundary6")
extern "C" void __cdecl UnusedActionBoundary7(){ printf("Unexpected ??_GCActionPerformExpression@NTCScriptedControl@@UAEPAXI@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??_GCActionPerformExpression@NTCScriptedControl@@UAEPAXI@Z=_UnusedActionBoundary7")
extern "C" void __cdecl UnusedActionBoundary8(){ printf("Unexpected ??_GCScriptThing@@UAEPAXI@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??_GCScriptThing@@UAEPAXI@Z=_UnusedActionBoundary8")
extern "C" void __cdecl UnusedActionBoundary9(){ printf("Unexpected ?DecrementScriptCounter@CScriptThing@@UAEXXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?DecrementScriptCounter@CScriptThing@@UAEXXZ=_UnusedActionBoundary9")
extern "C" void __cdecl UnusedActionBoundary10(){ printf("Unexpected ?GetActionName@CActionPerformExpression@NTCScriptedControl@@UBE?AVCCharString@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetActionName@CActionPerformExpression@NTCScriptedControl@@UBE?AVCCharString@@XZ=_UnusedActionBoundary10")
extern "C" void __cdecl UnusedActionBoundary11(){ printf("Unexpected ?GetActivationTriggerStatus@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetActivationTriggerStatus@CScriptThing@@UBE_NXZ=_UnusedActionBoundary11")
extern "C" void __cdecl UnusedActionBoundary12(){ printf("Unexpected ?GetAngleXY@CScriptThing@@UBEMXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetAngleXY@CScriptThing@@UBEMXZ=_UnusedActionBoundary12")
extern "C" void __cdecl UnusedActionBoundary13(){ printf("Unexpected ?GetCurrentMapName@CScriptThing@@UBE?AVCCharString@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetCurrentMapName@CScriptThing@@UBE?AVCCharString@@XZ=_UnusedActionBoundary13")
extern "C" void __cdecl UnusedActionBoundary14(){ printf("Unexpected ?GetCurrentScriptPriority@CScriptThing@@UBE?AW4EScriptAIPriority@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetCurrentScriptPriority@CScriptThing@@UBE?AW4EScriptAIPriority@@XZ=_UnusedActionBoundary14")
extern "C" void __cdecl UnusedActionBoundary15(){ printf("Unexpected ?GetCurrentStateGroupType@CScriptThing@@UBE?AW4EAIStateGroupType@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetCurrentStateGroupType@CScriptThing@@UBE?AW4EAIStateGroupType@@XZ=_UnusedActionBoundary15")
extern "C" void __cdecl UnusedActionBoundary16(){ printf("Unexpected ?GetDataString@CScriptThing@@UBE?AVCCharString@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetDataString@CScriptThing@@UBE?AVCCharString@@XZ=_UnusedActionBoundary16")
extern "C" void __cdecl UnusedActionBoundary17(){ printf("Unexpected ?GetDefName@CScriptThing@@UBE?AVCCharString@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetDefName@CScriptThing@@UBE?AVCCharString@@XZ=_UnusedActionBoundary17")
extern "C" void __cdecl UnusedActionBoundary18(){ printf("Unexpected ?GetFocalPos@CScriptThing@@UBE?AVC3DVector@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetFocalPos@CScriptThing@@UBE?AVC3DVector@@XZ=_UnusedActionBoundary18")
extern "C" void __cdecl UnusedActionBoundary19(){ printf("Unexpected ?GetHomeMapName@CScriptThing@@UBE?AVCCharString@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetHomeMapName@CScriptThing@@UBE?AVCCharString@@XZ=_UnusedActionBoundary19")
extern "C" void __cdecl UnusedActionBoundary20(){ printf("Unexpected ?GetHomePos@CScriptThing@@UBE?AVC3DVector@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetHomePos@CScriptThing@@UBE?AVC3DVector@@XZ=_UnusedActionBoundary20")
extern "C" void __cdecl UnusedActionBoundary21(){ printf("Unexpected ?GetName@CScriptThing@@UBEABVCCharString@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetName@CScriptThing@@UBEABVCCharString@@XZ=_UnusedActionBoundary21")
extern "C" void __cdecl UnusedActionBoundary22(){ printf("Unexpected ?GetPThing@CScriptThing@@UBEPAVCThing@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetPThing@CScriptThing@@UBEPAVCThing@@XZ=_UnusedActionBoundary22")
extern "C" void __cdecl UnusedActionBoundary23(){ printf("Unexpected ?GetPThingUniqueID@CScriptThing@@UBE_KXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetPThingUniqueID@CScriptThing@@UBE_KXZ=_UnusedActionBoundary23")
extern "C" void __cdecl UnusedActionBoundary24(){ printf("Unexpected ?GetPos@CScriptThing@@UBEABVC3DVector@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetPos@CScriptThing@@UBEABVC3DVector@@XZ=_UnusedActionBoundary24")
extern "C" void __cdecl UnusedActionBoundary25(){ printf("Unexpected ?GetScriptCounter@CScriptThing@@UAEJXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetScriptCounter@CScriptThing@@UAEJXZ=_UnusedActionBoundary25")
extern "C" void __cdecl UnusedActionBoundary26(){ printf("Unexpected ?IncrementScriptCounter@CScriptThing@@UAEXXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IncrementScriptCounter@CScriptThing@@UAEXXZ=_UnusedActionBoundary26")
extern "C" void __cdecl UnusedActionBoundary27(){ printf("Unexpected ?IsAlive@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsAlive@CScriptThing@@UBE_NXZ=_UnusedActionBoundary27")
extern "C" void __cdecl UnusedActionBoundary28(){ printf("Unexpected ?IsAwareOfHero@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsAwareOfHero@CScriptThing@@UBE_NXZ=_UnusedActionBoundary28")
extern "C" void __cdecl UnusedActionBoundary29(){ printf("Unexpected ?IsBeingCarriedBy@CScriptThing@@UBE_NABVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsBeingCarriedBy@CScriptThing@@UBE_NABVCCharString@@@Z=_UnusedActionBoundary29")
extern "C" void __cdecl UnusedActionBoundary30(){ printf("Unexpected ?IsDead@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsDead@CScriptThing@@UBE_NXZ=_UnusedActionBoundary30")
extern "C" void __cdecl UnusedActionBoundary31(){ printf("Unexpected ?IsEqualTo@CScriptThing@@MBE_NABV1@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsEqualTo@CScriptThing@@MBE_NABV1@@Z=_UnusedActionBoundary31")
extern "C" void __cdecl UnusedActionBoundary32(){ printf("Unexpected ?IsNull@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsNull@CScriptThing@@UBE_NXZ=_UnusedActionBoundary32")
extern "C" void __cdecl UnusedActionBoundary33(){ printf("Unexpected ?IsOpenDoor@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsOpenDoor@CScriptThing@@UBE_NXZ=_UnusedActionBoundary33")
extern "C" void __cdecl UnusedActionBoundary34(){ printf("Unexpected ?IsSneaking@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsSneaking@CScriptThing@@UBE_NXZ=_UnusedActionBoundary34")
extern "C" void __cdecl UnusedActionBoundary35(){ printf("Unexpected ?IsSummonedCreature@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsSummonedCreature@CScriptThing@@UBE_NXZ=_UnusedActionBoundary35")
extern "C" void __cdecl UnusedActionBoundary36(){ printf("Unexpected ?IsUnconscious@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsUnconscious@CScriptThing@@UBE_NXZ=_UnusedActionBoundary36")
extern "C" void __cdecl UnusedActionBoundary37(){ printf("Unexpected ?IsUsable@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsUsable@CScriptThing@@UBE_NXZ=_UnusedActionBoundary37")
extern "C" void __cdecl UnusedActionBoundary38(){ printf("Unexpected ?MsgAttackedWithBareHandsWithoutHittingAnything@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgAttackedWithBareHandsWithoutHittingAnything@CScriptThing@@UBE_NXZ=_UnusedActionBoundary38")
extern "C" void __cdecl UnusedActionBoundary39(){ printf("Unexpected ?MsgAttackedWithMeleeWeaponWithoutHittingAnything@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgAttackedWithMeleeWeaponWithoutHittingAnything@CScriptThing@@UBE_NXZ=_UnusedActionBoundary39")
extern "C" void __cdecl UnusedActionBoundary40(){ printf("Unexpected ?MsgExpressionPerformedTo@CScriptThing@@UBE_NAAVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgExpressionPerformedTo@CScriptThing@@UBE_NAAVCCharString@@@Z=_UnusedActionBoundary40")
extern "C" void __cdecl UnusedActionBoundary41(){ printf("Unexpected ?MsgGetThingsKilled@CScriptThing@@UBE_NAAV?$vector@KV?$allocator@K@std@@@std@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgGetThingsKilled@CScriptThing@@UBE_NAAV?$vector@KV?$allocator@K@std@@@std@@@Z=_UnusedActionBoundary41")
extern "C" void __cdecl UnusedActionBoundary42(){ printf("Unexpected ?MsgHitEnemyWithBareHands@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgHitEnemyWithBareHands@CScriptThing@@UBE_NXZ=_UnusedActionBoundary42")
extern "C" void __cdecl UnusedActionBoundary43(){ printf("Unexpected ?MsgHitEnemyWithMeleeWeapon@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgHitEnemyWithMeleeWeapon@CScriptThing@@UBE_NXZ=_UnusedActionBoundary43")
extern "C" void __cdecl UnusedActionBoundary44(){ printf("Unexpected ?MsgHitEnemyWithRangedWeapon@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgHitEnemyWithRangedWeapon@CScriptThing@@UBE_NXZ=_UnusedActionBoundary44")
extern "C" void __cdecl UnusedActionBoundary45(){ printf("Unexpected ?MsgHitFriendWithBareHands@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgHitFriendWithBareHands@CScriptThing@@UBE_NXZ=_UnusedActionBoundary45")
extern "C" void __cdecl UnusedActionBoundary46(){ printf("Unexpected ?MsgHitFriendWithMeleeWeapon@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgHitFriendWithMeleeWeapon@CScriptThing@@UBE_NXZ=_UnusedActionBoundary46")
extern "C" void __cdecl UnusedActionBoundary47(){ printf("Unexpected ?MsgHitFriendWithRangedWeapon@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgHitFriendWithRangedWeapon@CScriptThing@@UBE_NXZ=_UnusedActionBoundary47")
extern "C" void __cdecl UnusedActionBoundary48(){ printf("Unexpected ?MsgHowLongWasExpressionPerformed@CScriptThing@@UBEJXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgHowLongWasExpressionPerformed@CScriptThing@@UBEJXZ=_UnusedActionBoundary48")
extern "C" void __cdecl UnusedActionBoundary49(){ printf("Unexpected ?MsgIsHitBy@CScriptThing@@UBE_NABVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgIsHitBy@CScriptThing@@UBE_NABVCCharString@@@Z=_UnusedActionBoundary49")
extern "C" void __cdecl UnusedActionBoundary50(){ printf("Unexpected ?MsgIsHitByAnyAggressiveSpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgIsHitByAnyAggressiveSpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_UnusedActionBoundary50")
extern "C" void __cdecl UnusedActionBoundary51(){ printf("Unexpected ?MsgIsHitByAnyNonAggressiveSpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgIsHitByAnyNonAggressiveSpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_UnusedActionBoundary51")
extern "C" void __cdecl UnusedActionBoundary52(){ printf("Unexpected ?MsgIsHitByAnySpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgIsHitByAnySpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_UnusedActionBoundary52")
extern "C" void __cdecl UnusedActionBoundary53(){ printf("Unexpected ?MsgIsHitBySpecialAbilityFrom@CScriptThing@@UBE_NW4EHeroAbility@@ABVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgIsHitBySpecialAbilityFrom@CScriptThing@@UBE_NW4EHeroAbility@@ABVCCharString@@@Z=_UnusedActionBoundary53")
extern "C" void __cdecl UnusedActionBoundary54(){ printf("Unexpected ?MsgIsHitByWithDecapitate@CScriptThing@@UBE_NABVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgIsHitByWithDecapitate@CScriptThing@@UBE_NABVCCharString@@@Z=_UnusedActionBoundary54")
extern "C" void __cdecl UnusedActionBoundary55(){ printf("Unexpected ?MsgIsHitByWithFlourish@CScriptThing@@UBE_NABVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgIsHitByWithFlourish@CScriptThing@@UBE_NABVCCharString@@@Z=_UnusedActionBoundary55")
extern "C" void __cdecl UnusedActionBoundary56(){ printf("Unexpected ?MsgIsHitByWithProjectileWeapon@CScriptThing@@UBE_NABVCCharString@@AAM@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgIsHitByWithProjectileWeapon@CScriptThing@@UBE_NABVCCharString@@AAM@Z=_UnusedActionBoundary56")
extern "C" void __cdecl UnusedActionBoundary57(){ printf("Unexpected ?MsgIsHitByWithWeapon@CScriptThing@@UBE_NABVCCharString@@0@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgIsHitByWithWeapon@CScriptThing@@UBE_NABVCCharString@@0@Z=_UnusedActionBoundary57")
extern "C" void __cdecl UnusedActionBoundary58(){ printf("Unexpected ?MsgIsKicked@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgIsKicked@CScriptThing@@UBE_NXZ=_UnusedActionBoundary58")
extern "C" void __cdecl UnusedActionBoundary59(){ printf("Unexpected ?MsgIsKilledBy@CScriptThing@@UBE_NABVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgIsKilledBy@CScriptThing@@UBE_NABVCCharString@@@Z=_UnusedActionBoundary59")
extern "C" void __cdecl UnusedActionBoundary60(){ printf("Unexpected ?MsgIsKnockedOutBy@CScriptThing@@UBE_NABVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgIsKnockedOutBy@CScriptThing@@UBE_NABVCCharString@@@Z=_UnusedActionBoundary60")
extern "C" void __cdecl UnusedActionBoundary61(){ printf("Unexpected ?MsgIsPresentedWithItem@CScriptThing@@UBE_NAAVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgIsPresentedWithItem@CScriptThing@@UBE_NAAVCCharString@@@Z=_UnusedActionBoundary61")
extern "C" void __cdecl UnusedActionBoundary62(){ printf("Unexpected ?MsgIsTalkedToBy@CScriptThing@@UBE_NABVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgIsTalkedToBy@CScriptThing@@UBE_NABVCCharString@@@Z=_UnusedActionBoundary62")
extern "C" void __cdecl UnusedActionBoundary63(){ printf("Unexpected ?MsgIsTriggeredBy@CScriptThing@@UBE_NABVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgIsTriggeredBy@CScriptThing@@UBE_NABVCCharString@@@Z=_UnusedActionBoundary63")
extern "C" void __cdecl UnusedActionBoundary64(){ printf("Unexpected ?MsgIsUsedBy@CScriptThing@@UBE_NABVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgIsUsedBy@CScriptThing@@UBE_NABVCCharString@@@Z=_UnusedActionBoundary64")
extern "C" void __cdecl UnusedActionBoundary65(){ printf("Unexpected ?MsgOnCutSceneAnimEvent@CScriptThing@@UBE_NAAVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgOnCutSceneAnimEvent@CScriptThing@@UBE_NAAVCCharString@@@Z=_UnusedActionBoundary65")
extern "C" void __cdecl UnusedActionBoundary66(){ printf("Unexpected ?MsgOnMoralityChanged@CScriptThing@@UBE_NAAJ@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgOnMoralityChanged@CScriptThing@@UBE_NAAJ@Z=_UnusedActionBoundary66")
extern "C" void __cdecl UnusedActionBoundary67(){ printf("Unexpected ?MsgOpenedChest@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgOpenedChest@CScriptThing@@UBE_NXZ=_UnusedActionBoundary67")
extern "C" void __cdecl UnusedActionBoundary68(){ printf("Unexpected ?MsgPerformedAnyAggressiveSpecialAbility@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgPerformedAnyAggressiveSpecialAbility@CScriptThing@@UBE_NXZ=_UnusedActionBoundary68")
extern "C" void __cdecl UnusedActionBoundary69(){ printf("Unexpected ?MsgPerformedAnyNonAggressiveSpecialAbility@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgPerformedAnyNonAggressiveSpecialAbility@CScriptThing@@UBE_NXZ=_UnusedActionBoundary69")
extern "C" void __cdecl UnusedActionBoundary70(){ printf("Unexpected ?MsgPerformedAnySpecialAbility@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgPerformedAnySpecialAbility@CScriptThing@@UBE_NXZ=_UnusedActionBoundary70")
extern "C" void __cdecl UnusedActionBoundary71(){ printf("Unexpected ?MsgPerformedFlourish@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgPerformedFlourish@CScriptThing@@UBE_NXZ=_UnusedActionBoundary71")
extern "C" void __cdecl UnusedActionBoundary72(){ printf("Unexpected ?MsgPerformedSpecialAbility@CScriptThing@@UBE_NW4EHeroAbility@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgPerformedSpecialAbility@CScriptThing@@UBE_NW4EHeroAbility@@@Z=_UnusedActionBoundary72")
extern "C" void __cdecl UnusedActionBoundary73(){ printf("Unexpected ?MsgPerformedSuccessfulFlourish@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgPerformedSuccessfulFlourish@CScriptThing@@UBE_NXZ=_UnusedActionBoundary73")
extern "C" void __cdecl UnusedActionBoundary74(){ printf("Unexpected ?MsgReceivedInventoryItem@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgReceivedInventoryItem@CScriptThing@@UBE_NXZ=_UnusedActionBoundary74")
extern "C" void __cdecl UnusedActionBoundary75(){ printf("Unexpected ?MsgReceivedMoney@CScriptThing@@UBE_NAAJ@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgReceivedMoney@CScriptThing@@UBE_NAAJ@Z=_UnusedActionBoundary75")
extern "C" void __cdecl UnusedActionBoundary76(){ printf("Unexpected ?MsgTalkedToAnyone@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgTalkedToAnyone@CScriptThing@@UBE_NXZ=_UnusedActionBoundary76")
extern "C" void __cdecl UnusedActionBoundary77(){ printf("Unexpected ?MsgWhoExpressedToMe@CScriptThing@@UBE?AV1@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgWhoExpressedToMe@CScriptThing@@UBE?AV1@XZ=_UnusedActionBoundary77")
extern "C" void __cdecl UnusedActionBoundary78(){ printf("Unexpected ?MsgWhoHitMe@CScriptThing@@UBE?AV1@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgWhoHitMe@CScriptThing@@UBE?AV1@XZ=_UnusedActionBoundary78")
extern "C" void __cdecl UnusedActionBoundary79(){ printf("Unexpected ?MsgWhoKilledMe@CScriptThing@@UBE?AV1@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgWhoKilledMe@CScriptThing@@UBE?AV1@XZ=_UnusedActionBoundary79")
extern "C" void __cdecl UnusedActionBoundary80(){ printf("Unexpected ?MsgWhoKnockedMeOut@CScriptThing@@UBE?AV1@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgWhoKnockedMeOut@CScriptThing@@UBE?AV1@XZ=_UnusedActionBoundary80")
extern "C" void __cdecl UnusedActionBoundary81(){ printf("Unexpected ?MsgWhoTalkedToMe@CScriptThing@@UBE?AV1@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgWhoTalkedToMe@CScriptThing@@UBE?AV1@XZ=_UnusedActionBoundary81")
extern "C" void __cdecl UnusedActionBoundary82(){ printf("Unexpected ?OnAdd@CActionBase@CTCScriptedControl@@UAEXXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?OnAdd@CActionBase@CTCScriptedControl@@UAEXXZ=_UnusedActionBoundary82")
extern "C" void __cdecl UnusedActionBoundary83(){ printf("Unexpected ?OnCleanup@CActionBase@CTCScriptedControl@@UAEXXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?OnCleanup@CActionBase@CTCScriptedControl@@UAEXXZ=_UnusedActionBoundary83")
extern "C" void __cdecl UnusedActionBoundary84(){ printf("Unexpected ?SetActivationTriggerStatus@CScriptThing@@UAEX_N@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?SetActivationTriggerStatus@CScriptThing@@UAEX_N@Z=_UnusedActionBoundary84")
extern "C" void __cdecl UnusedActionBoundary85(){ printf("Unexpected ?SetAsUsable@CScriptThing@@UAEX_N@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?SetAsUsable@CScriptThing@@UAEX_N@Z=_UnusedActionBoundary85")
extern "C" void __cdecl UnusedActionBoundary86(){ printf("Unexpected ?SetDataString@CScriptThing@@UAEXABVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?SetDataString@CScriptThing@@UAEXABVCCharString@@@Z=_UnusedActionBoundary86")
extern "C" void __cdecl UnusedActionBoundary87(){ printf("Unexpected ?SetFriendsWithEverythingFlag@CScriptThing@@UAEX_N@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?SetFriendsWithEverythingFlag@CScriptThing@@UAEX_N@Z=_UnusedActionBoundary87")
extern "C" void __cdecl UnusedActionBoundary88(){ printf("Unexpected ?SetToKillOnLevelUnload@CScriptThing@@UAEX_N@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?SetToKillOnLevelUnload@CScriptThing@@UAEX_N@Z=_UnusedActionBoundary88")
extern "C" void __cdecl UnusedActionBoundary89(){ printf("Unexpected ?Update@CActionPerformExpression@NTCScriptedControl@@UAEXXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?Update@CActionPerformExpression@NTCScriptedControl@@UAEXXZ=_UnusedActionBoundary89")
extern "C" void __cdecl UnusedActionBoundary90(){ printf("Unexpected ?UpdateThingAttachment@CScriptThing@@UAEXXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?UpdateThingAttachment@CScriptThing@@UAEXXZ=_UnusedActionBoundary90")
extern "C" void __cdecl UnusedActionBoundary91(){ printf("Unexpected ??1CBaseClassNonCopyable@@MAE@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??1CBaseClassNonCopyable@@MAE@XZ=_UnusedActionBoundary91")
extern "C" void __cdecl UnusedActionBoundary92(){ printf("Unexpected ??_GCBaseClass@@UAEPAXI@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??_GCBaseClass@@UAEPAXI@Z=_UnusedActionBoundary92")
extern "C" void __cdecl UnusedActionBoundary93(){ printf("Unexpected ??_GCBaseClassNonCopyable@@MAEPAXI@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??_GCBaseClassNonCopyable@@MAEPAXI@Z=_UnusedActionBoundary93")