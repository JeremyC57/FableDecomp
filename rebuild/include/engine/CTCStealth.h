// Contract default (HP9, RHP8-3 form): every one of the 35 landed includers defines FABLE_RETAIL_CTCBASE before this header (the
// CTCBase.h branch the class body needs). Gated on CTCBase.h's own guard, so the default applies only while CTCBase.h is not yet
// configured (RHP8-2 control: an includer that configures CTCBase.h first without the macro is left as it was); no includer's
// preprocessed text changes (equiv_check). Lets the header compile alone (gen_port probe row 0x00747020).
#if !defined(FABLE_ENGINE_CTCBASE_H)
#ifndef FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE
#endif
#endif
#ifndef FABLE_ENGINE_CTCSTEALTH_H
#define FABLE_ENGINE_CTCSTEALTH_H
#include "engine/CTCBase.h"
#include "engine/CDefPointer.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
class CStealthDef; class CCreatureActionBase;
namespace NStealth {
#if defined(FABLE_RETAIL_NSTEALTH_EDANGERSTATUS)
// e01 opt-in (row 0x00747C70, same-TU body of GetNumberOfAttackersOverMaximum 0x00747890): Ego_d.pdb LF_ENUM NStealth::EDangerStatus
// (W4EDangerStatus@NStealth@@, int) enumerators; retail compares 3 / 2 (0x007478D8 / 0x007478DD). No layout change.
enum EDangerStatus { DANGER_STATUS_NULL=0, DANGER_STATUS_INVESTIGATING=1, DANGER_STATUS_CHASING=2, DANGER_STATUS_COMBAT=3, DANGER_STATUS_RANGED_COMBAT=4 };
#elif defined(_MSC_VER)||!defined(FABLE_RETAIL_STEALTH_DRAW)
enum EDangerStatus;
#else
enum EDangerStatus{};
#endif
class CDangerStatus {
public:
 CDangerStatus(NStealth::EDangerStatus p0);
 NStealth::EDangerStatus DangerStatus;
 long Timer;
};
C3DVector FABLE_FASTCALL GetStabPosOnThing(CThing&);
}
// Full original Ego_r0x28491, native vector12 yields76bytes.
class CTCStealth:public CTCBase {
public:
#if defined(FABLE_RETAIL_CTCSTEALTH_SETSNEAKING) || defined(FABLE_RETAIL_CTCSTEALTH_STATTYPE)
 // Retail opt-in (chunk Q15, row 0x00713D50): FableWin.pdb ?StatGetInterfaceType@CTCStealth@@SI?AW4ETCInterfaceType@@XZ and
 // ?SetSneaking@CTCStealth@@QAEX_N@Z (debug copies only; no Ego_r.pdb copy, expanded in retail: 0x00713DC9 `mov byte ptr [eax+0Fh],1`,
 // the bitset test of type 54 = bit 22 of +24h). Bodies only, no layout change.
 // FABLE_RETAIL_CTCSTEALTH_STATTYPE (chunk 2041, row 0x006AB820 CThingPlayerCreature::ResolveFacingDirection) selects the inline interface
 // type alone, as PeekTC<const CTCStealth> expands it (`test dword ptr [esi+24h],400000h`, key `mov [esp+1Ch],36h`, 0x006AB897 / 0x006AB8AC).
 // FABLE_RETAIL_CTCSTEALTH_STATTYPE (chunk 2009, row 0x00745120): the same inline StatGetInterfaceType alone (the PeekTC<const CTCStealth>
 // sites key the lookup with the constant 0x36 = TCI_STEALTH, 0x0074515B / 0x00745246).
 static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType() { return TCI_STEALTH; }
#else
 static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType();
#endif
 virtual ETCInterfaceType GetInterfaceType() const;
 static CTCBase * FABLE_FASTCALL Alloc(CThing & p0);
 static CCharString FABLE_FASTCALL StatGetClassTypeName();
 virtual CCharString GetClassTypeName() const;
 CTCStealth(const CTCStealth & p0);
 CTCStealth(CThing & p0);
 virtual void OnCreate();
 virtual void FrameUpdate();
 virtual bool HasFrameUpdate() const;
 virtual void DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo & p0);
 virtual void OnSetInLimbo(bool p0);
 bool IsAbleToSneak() const;
 bool IsAvailableToPerformStealthAttack(const CThing & p0) const;
#ifdef FABLE_RETAIL_STEALTH_DRAW
 bool IsViewable() const{return Viewable;}
#else
 bool IsViewable() const;
#endif
#ifdef FABLE_RETAIL_STEALTH_DRAW
 bool IsSmellable() const{return Smellable;}
#else
 bool IsSmellable() const;
#endif
#ifdef FABLE_RETAIL_STEALTH_DRAW
 bool IsHearable() const{return Hearable;}
#else
 bool IsHearable() const;
#endif
 bool IsPerceptible() const;
 #if defined(FABLE_RETAIL_CTCSTEALTH_SNEAKTOGGLE) || defined(FABLE_RETAIL_STEALTH_DRAW)
 // Retail opt-in (agent1022, row 0x00691D70 CInputProcessCreatureMovement::ProcessInput): Ego_r.pdb / FableWin.pdb
 // ?IsSneaking@CTCStealth@@QBE_NXZ and ?SetSneakingToggleSet@CTCStealth@@QAEX_N@Z expanded in place in retail
 // (0x00691F36 `mov cl,[eax+0Fh] ; test cl,cl ; sete cl ; mov [eax+10h],cl`). Bodies only, no layout change.
 bool IsSneaking() const { return Sneaking; }
 #else
 bool IsSneaking() const;
 #endif
 bool IsSneakToggleSet() const;
 float GetSneakingSpeed() const;
#ifdef FABLE_RETAIL_CTCSTEALTH_SETSNEAKING
 void SetSneaking(bool p0) { Sneaking = p0; }
#else
 void SetSneaking(bool p0);
#endif
 #ifdef FABLE_RETAIL_CTCSTEALTH_SNEAKTOGGLE
 void SetSneakingToggleSet(bool p0) { SneakingToggleSet = p0; }
 #else
 void SetSneakingToggleSet(bool p0);
 #endif
 float GetVisibilityMultiplier() const;
 float GetAudibilityMultiplier() const;
 float GetDistanceCanBeHeardFrom() const;
 C3DVector GetPositionToMoveToForStabOn(CThing & p0, float & p1) const;
 bool SetupStealthAttackAction(CThing & p0);
 void StartSneaking();
 void SetActionPermittedToSneak(const CCreatureActionBase * p0);
 void SetAsRunningAwayFromCombat();
 void SetAsInDanger(const CThing & p0, NStealth::EDangerStatus p1);
 void SetMaxNumberOfDangerThings(long p0);
 bool IsDangerThing(const CThing & p0) const;
 bool IsRunningAwayFromCombat() const;
#ifdef FABLE_RETAIL_CTCSTEALTH_ISINDANGER
 // Retail opt-in (row 0x00808E40): FableWin.pdb ?IsInDanger@CTCStealth@@QBE_NXZ, inline in retail (`mov ecx,[eax+34h] ; test ecx,ecx ; jge`);
 // OnCreate / ClearDangerStatus reset InDangerCoolOffTimer to -1 (= not in danger).
 bool IsInDanger() const { return InDangerCoolOffTimer >= 0; }
#else
 bool IsInDanger() const;
#endif
 bool IsAbleToFlourishDangerThings() const;
 bool IsAvailableForAttack() const;
private:
 void ResetStealthVariables();
 void UpdateViewability();
 void UpdateSmellability();
 void UpdateHearability();
 void UpdateDangerInfo();
 void InitialiseSneakSpeed();
 long GetNumberOfAttackersOverMaximum(std::vector<CThing const *,std::allocator<CThing const *> > * p0) const;
 float GetRunningAwayFromCombatHangtimeFrames() const;
 float GetDangerFeedbackHangtimeFrames() const;
 void ClearDangerStatus();
 bool Viewable;
 bool Smellable;
 bool Hearable;
 bool Sneaking;
 bool SneakingToggleSet;
 float DistanceCanBeHeardFrom;
 float MaxSneakingSpeed;
 CDefPointer<CStealthDef const > PDef;
 long FrameStartedWalking;
 long FrameStartedSneakingAndMoving;
 long SneakingAndMovingDeedHandle;
 long ActionPermittedToSneakID;
 long RunningAwayFromCombatTimer;
 long InDangerCoolOffTimer;
 std::vector<std::pair<CIntelligentPointer<CThing const >,NStealth::CDangerStatus>,std::allocator<std::pair<CIntelligentPointer<CThing const >,NStealth::CDangerStatus> > > DangerThings;
 long MaxNumberOfDangerThings;
 long RegionBasedMaxNumberOfDangerThings;
public:
 virtual ~CTCStealth();
 CTCStealth & operator=(const CTCStealth & p0);
};
FABLE_STATIC_ASSERT_AT(139, sizeof(CTCStealth)==76);
#endif
