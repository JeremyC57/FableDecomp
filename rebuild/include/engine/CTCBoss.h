#ifndef FABLE_ENGINE_CTCBOSS_H
#define FABLE_ENGINE_CTCBOSS_H
#include "engine/CTCBase.h"
#include "engine/CDefPointer.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CBossDef.h"
class CThingAICreature;
// Full original Ego_r0x2fa7d data; original private composites retained.
class CTCBoss:public CTCBase {
public:
#ifdef FABLE_RETAIL_POWERUP_SWORD_FIXTURE_PASS27
    CTCBoss(CThing& thing);
#endif
 static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType(){return (ETCInterfaceType)173;}
#ifdef FABLE_RETAIL_MAZE_FIXTURE_PASS27
    CTCBoss(CThing&);
#endif
 virtual ETCInterfaceType GetInterfaceType()const;
 virtual CCharString GetClassTypeName()const;
 virtual bool HasFrameUpdate()const;
 virtual void FrameUpdate();
 long GetBossPhase()const;
 void SetNextBossPhase(long,bool);
#if defined(FABLE_RETAIL_JACK_STAGE1_UPDATE) || defined(FABLE_RETAIL_CTCBOSS_ISREADYFORPHASECHANGE)   // FABLE_RETAIL_CTCBOSS_ISREADYFORPHASECHANGE: wfD4, row 0x00974AA0 (0x007AEE90)
 bool IsReadyForPhaseChange()const;
#endif

#ifdef FABLE_RETAIL_CTCBOSS_SETPHASESTARTPOS
 // Opt-in (wf20, row 0x00972990): FableWin.pdb ?SetPhaseStartPos@CTCBoss@@QAEXABVC3DVector@@@Z, inline in retail (3-dword copy at +0x22).
 void SetPhaseStartPos(const C3DVector& pos){PhaseStartPos=pos;}
#endif
#ifdef FABLE_RETAIL_CTCBOSS_GETPHASESTARTPOS
 // NF74 opt-in (the same-TU GetValidRushPosition 0x008C1600 in row 0x008C2550): FableWin.pdb ?GetPhaseStartPos@CTCBoss@@QBEABVC3DVector@@XZ,
 // inline (no Ego_r / Fable.exe copy). No layout change.
 const C3DVector& GetPhaseStartPos() const { return PhaseStartPos; }
#endif
 bool HasBossDef()const{return !PBossDef.IsNull();}
#ifdef FABLE_RETAIL_CTCBOSS_GENERICCOUNTER
 // Opt-in (chunk 2009, row 0x00952890 CAIStateGroup_JackDragon::UpdateGround): FableWin.pdb ?GetGenericCounter@CTCBoss@@QBEJXZ, inline in
 // retail (UpdateGround reads GenericCounter +0x10 of the GetTC<CTCBoss> result in place, 0x00952CE4 `mov edx,[ecx+10h]`). No layout change.
 long GetGenericCounter()const{return GenericCounter;}
#endif
 const CBossDef& GetBossDef()const{return *PBossDef;}
#ifdef FABLE_RETAIL_CTCBOSS_SETHELPERCREATURE
 // Opt-in (chunk 2017, row 0x00974110 CAIStateGroup_JackOfBladesBase::Summon): Ego_r.pdb ?SetHelperCreature@CTCBoss@@QAEXAAVCThingAICreature@@@Z
 // (donor 0x007B0CE0), out of line in retail at 0x007AF310 (bound by that spelling). Declaration only.
 void SetHelperCreature(CThingAICreature&);                           // 0x007AF310
#endif
#ifdef FABLE_RETAIL_CTCBOSS_STRIKES
 // Opt-in (chunk 2034, row 0x0097BDA0 CAIStateGroup_ScorpionKing::UpdateCombat): FableWin.pdb
 // ?SetCountingStrikesSinceHitHero@CTCBoss@@QAEX_N@Z (no Ego_r.pdb or Fable.exe copy: inline; UpdateCombat stores the byte BCountStrikes
 // +0x20 in place, 0x0097BFDD / 0x0097C1E2) and Ego_r.pdb / FableWin.pdb ?ResetStrikesSinceHitHero@CTCBoss@@QAEXXZ (donor 0x007B06A0
 // after GetStrikesSinceHitHero 0x007B0690 as retail 0x007AED50 after 0x007AED40; the body stores 0 to StrikesSinceHit +0x14).
 void SetCountingStrikesSinceHitHero(bool counting){BCountStrikes=counting;}
 void ResetStrikesSinceHitHero();                                      // 0x007AED50
#endif
#ifdef FABLE_RETAIL_CTCBOSS_GETSTRIKESSINCEHITHERO
 // LF1 opt-in (link-first, row 0x007AED40): Ego_r.pdb 0x007B0690 + FableWin.pdb 0x026D1390 ?GetStrikesSinceHitHero@CTCBoss@@QAEJXZ (non-const),
 // between IncrementStrikesSinceHitHero 0x007AED30 and ResetStrikesSinceHitHero 0x007AED50 (`mov eax,[ecx+14h] ; ret`: StrikesSinceHit). Declaration only.
 long GetStrikesSinceHitHero();                                        // 0x007AED40
#endif
#ifdef FABLE_RETAIL_CTCBOSS_INCREMENTSTRIKESSINCEHITHERO
 // NF191 opt-in (q12153, row 0x007AED30): Ego_r.pdb 0x007B0680 + FableWin.pdb 0x026D1330 ?IncrementStrikesSinceHitHero@CTCBoss@@QAEXXZ,
 // between IncrementBossPhase (Ego_r 0x007B0670 = retail 0x007AED20) and GetStrikesSinceHitHero (0x007AED40). Declaration only.
 void IncrementStrikesSinceHitHero();                                  // 0x007AED30
#endif
#ifdef FABLE_RETAIL_CTCBOSS_EFFECTS
 // Retail opt-in (chunk Q2, row 0x008E0A10 NCreatureMode::CModeScorpionKingVulnerable::FrameUpdate): Ego_r.pdb / FableWin.pdb
 // ?IncrementBossPhase@CTCBoss@@QAEXXZ (0x007AED20), ?IsReadyForPhaseChange@CTCBoss@@QBE_NXZ (0x007AEE90), ?CountEffects@CTCBoss@@QAEJXZ
 // (0x007AEF10), ?ClearEffects@CTCBoss@@QAEXXZ (0x007AEF60), ?AddEffect@CTCBoss@@QAEXAAVCThing@@@Z (0x007AF6C0). Declarations only.
 void IncrementBossPhase();
 bool IsReadyForPhaseChange() const;
 long CountEffects();
 void ClearEffects();
 void AddEffect(CThing&);
#endif
#ifdef FABLE_RETAIL_CTCBOSS_SETHELPER
 // Retail opt-in (chunk Q17, row 0x0095B820): Ego_r.pdb ?SetHelperCreature@CTCBoss@@QAEXAAVCThingAICreature@@@Z (out of line at
 // 0x007AF310). Declaration only.
 void SetHelperCreature(CThingAICreature& helper);                       // 0x007AF310
#endif
#ifdef FABLE_RETAIL_CTCBOSS_KILLHELPERS
 // Retail opt-in (wf12, row 0x007AF490): Ego_r.pdb ?KillHelpers@CTCBoss@@QAEXXZ (retail 0x007AF490). Declaration only.
 void KillHelpers();                                                     // 0x007AF490
#endif
#ifdef FABLE_RETAIL_CTCBOSS_LIVINGHELPERS
 // Retail opt-in (chunk Q3, rows 0x008E20F0 / 0x008E24F0 CModeGuildmasterPowerUpShield / Speed::FrameUpdate): Ego_r.pdb
 // ?CountLivingHelpers@CTCBoss@@QAEJXZ (retail 0x007AEEC0; the landed Heal FrameUpdate 0x008DFFD0 calls it too). Declaration only.
 long CountLivingHelpers();
#endif
#ifdef FABLE_RETAIL_CTCBOSS_GETGENERICCOUNTER
 // Retail opt-in (wf20, row 0x008C12D0 CCombatAction_StrikeResponseJackOfBladesIntoRush::Initialise): FableWin.pdb
 // ?GetGenericCounter@CTCBoss@@QBEJXZ (0x0181ACD6 / 0x02A0EBC0; no Fable.exe copy: inline, retail reads +0x10 in place,
 // `mov eax,[edi+10h]` at 0x008C1336) and ?SetGenericCounter@CTCBoss@@QAEXJ@Z.
 long GetGenericCounter() const { return GenericCounter; }
 void SetGenericCounter(long counter) { GenericCounter = counter; }
#endif
#ifdef FABLE_RETAIL_CTCBOSS_SETNEXTWEAPON
 // Opt-in (kit C_GETSUBDEF_3, row 0x008C89D0): ?SetNextWeapon@CTCBoss@@QAEXJ@Z in FableWin.pdb (tc_boss.hpp line 66) and Ego_d.pdb; expanded
 // in Fable.exe, the store at 0x008C8B2A. No layout change.
 void SetNextWeapon(long weapon){NextWeapon=weapon;}
#endif
private:
 CDefPointer<const CBossDef> PBossDef;
 long GenericCounter,StrikesSinceHit,currentBossPhase,NextWeapon;
 bool BCountStrikes,EnablePhaseChanges;
 C3DVector PhaseStartPos; // Original C3DVector+22, shared opt-in alignment1.
 std::vector<CIntelligentPointer<CThingAICreature> > HelperCreatures;
 std::vector<CIntelligentPointer<CThing> > Effects;
};
FABLE_STATIC_ASSERT_AT(85, sizeof(CTCBoss)==72);
#endif
