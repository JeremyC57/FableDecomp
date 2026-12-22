#ifndef FABLE_ENGINE_CTCDIVINEWRATH_H
#define FABLE_ENGINE_CTCDIVINEWRATH_H
// Opt-ins FABLE_RETAIL_CTCDIVINEWRATH_IMPLICIT_INFO_DTORS / _INLINE_ACCESSORS (agent wfE10, row 0x0078FD60): the twins of the
// CTCUnholyPower opt-ins of row 0x00795300 (identical FrameUpdate text, 11 constants apart).
// Complete original owner: Ego0x2ed75/FableWin0x3189e; native size200.
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CDefPointer.h"
#include "engine/CWillButtonHelperTimer.h"
#include "engine/C3DVector.h"
#include "engine/CEnginePrimitiveThemeChannelDesc.h"
#include "stlport/fable_map.h"
#include "stlport/fable_containers.h"
class CSpecialAbilitiesDivineWrathDef;class CThingCreatureBase;
class CTCDivineWrath:public CTCBase{
private:
 struct PerCreatureInfo{
public:
 CIntelligentPointer<CThingCreatureBase> ActualCreature;
 long FramesToGetHit;
 CIntelligentPointer<CThing> Effect;
 CEnginePrimitiveThemeChannelDesc DefaultChannel;
 PerCreatureInfo(const PerCreatureInfo & p0);
#ifdef FABLE_RETAIL_SPELL_CREATURE_INFO_DEFAULT_PASS31
 // FableWin and retail initialise the two intelligent pointers and DefaultChannel.
 PerCreatureInfo() { }
#else
 PerCreatureInfo();
#endif
#ifndef FABLE_RETAIL_CTCDIVINEWRATH_IMPLICIT_INFO_DTORS
 ~PerCreatureInfo();
#endif
 PerCreatureInfo & operator=(const PerCreatureInfo & p0);
 };
 struct PerEffectInfo{
public:
 C3DVector Position;
 CIntelligentPointer<CThing> Effect;
#ifdef FABLE_RETAIL_SPELL_EFFECT_COPY_PASS31
 // Both debug procedures copy Position first and Effect second.
 PerEffectInfo(const PerEffectInfo& other) : Position(other.Position), Effect(other.Effect) { }
#else
 PerEffectInfo(const PerEffectInfo & p0);
#endif
 PerEffectInfo();
#ifndef FABLE_RETAIL_CTCDIVINEWRATH_IMPLICIT_INFO_DTORS
 ~PerEffectInfo();
#endif
 PerEffectInfo & operator=(const PerEffectInfo & p0);
 };
#ifdef FABLE_RETAIL_CTCDIVINEWRATH_CREATURE_MAP_PUBLIC
 // Per-TU opt-in (rows 0x00792A70 / 0x00792C40, the map's insert_unique): the same private typedef, readable outside the class. VC7.1 refuses the
 // private PerCreatureInfo in the parameter list of an explicit instantiation (C2248). No layout or name change.
public:
 typedef std::map<CThingCreatureBase*,PerCreatureInfo> MapOfCreaturesToPerCreatureInfo;
private:
#else
 typedef std::map<CThingCreatureBase*,PerCreatureInfo> MapOfCreaturesToPerCreatureInfo;
#endif
 typedef std::vector<PerEffectInfo> VectorOfCreaturesToPerEffectInfo;
public:
 static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType();
 virtual ETCInterfaceType GetInterfaceType() const;
 static CTCBase * FABLE_FASTCALL Alloc(CThing & p0);
 static CCharString FABLE_FASTCALL StatGetClassTypeName();
 virtual CCharString GetClassTypeName() const;
 CTCDivineWrath(const CTCDivineWrath & p0);
 CTCDivineWrath(CThing & p0);
 virtual ~CTCDivineWrath();
 virtual bool HasFrameUpdate() const;
 virtual void OnCreate();
 virtual void FrameUpdate();
 virtual void OnKill();
 virtual void OnRemove();
 void FinishMove();
 void CancelMove();
 void CancelForCutscene();
#ifdef FABLE_RETAIL_CTCDIVINEWRATH_INLINE_ACCESSORS
 // Opt-in (agent wfE10, row 0x0078FD60, the twin of CTCUnholyPower's _INLINE_ACCESSORS used by 0x00795300): FableWin.pdb header-inline
 // accessors (no Ego_r.pdb out-of-line copy); retail reads / writes the flag in place.
 void SetDivineWrathActionInitialised(bool initialised){DivineWrathActionInitialised=initialised;}
 bool HasDivineWrathActionInitialised() const{return DivineWrathActionInitialised;}
#else
 void SetDivineWrathActionInitialised(bool p0);
 bool HasDivineWrathActionInitialised() const;
#endif
 void SetPItemRemoved(CIntelligentPointer<CThing> p0);
 float GetDamageMultiplier() const;
#ifdef FABLE_RETAIL_CTCDIVINEWRATH_INLINE_ACCESSORS
 bool IsCharging() const{return CurFramesForEnvChange<NumFramesForEnvChange;}
#else
 bool IsCharging() const;
#endif
private:
 void FinalCleanup();
 bool Attackable(CThingCreatureBase * p0);
 void ResetCreatureHitState(CIntelligentPointer<CThingCreatureBase> p0);
 void UnsheatheWeapon();
 unsigned long PlaySoundW(const CCharString & p0, bool p1);
 #ifdef FABLE_RETAIL_CTCDIVINEWRATH_STOPSOUND_INLINE
 // Opt-in (chunk Q10, row 0x0078F8F0 CancelForCutscene): the body of 0x0078EC80 visible so the cutscene cancel inlines it as retail
 // (the inline interface-16 lookup at 0x0078FA64; spelled as CTCUnholyPower::StopSound). Needs engine/CTCSoundPlayer.h with
 // FABLE_RETAIL_CTCSOUNDPLAYER + FABLE_RETAIL_CTCUNHOLYPOWER_CANCELFORCUTSCENE (StopAttachedSound) included first.
 void StopSound(unsigned long sound) {CTCSoundPlayer* sound_player=0;if(GetParentThing().GetTC(TCI_SOUND_PLAYER,&sound_player))sound_player->StopAttachedSound(sound);}
 #else
 void StopSound(unsigned long p0);
 #endif
 void SetPTarget();
 CDefPointer<CSpecialAbilitiesDivineWrathDef const > PDef;
 CIntelligentPointer<CThing> PItemRemoved;
 bool DivineWrathActionInitialised;
 CWillButtonHelperTimer Timer;
 long SpellLevel;
 long NumFramesBetweenDamageHit;
 long DurationOfSpellFrames;
 long NumFramesForEnvChange;
 long CurFramesForEnvChange;
 bool Finished;
 long NumFramesToWaitForFadeOut;
 bool CutSceneCancel;
 CIntelligentPointer<CThingCreatureBase> PTarget;
 bool IsZTargetting;
 bool PerformedReleaseAction;
 std::map<CThingCreatureBase *,CTCDivineWrath::PerCreatureInfo,std::less<CThingCreatureBase *>,std::allocator<std::pair<CThingCreatureBase * const,CTCDivineWrath::PerCreatureInfo> > > LastFrameCreaturesHit;
 std::vector<CTCDivineWrath::PerEffectInfo,std::allocator<CTCDivineWrath::PerEffectInfo> > HitEffects;
 float PerFrameStaminaModify;
 float AccModifyStamina;
 long StaminaModify;
 CIntelligentPointer<CThing> BuildUpEffect;
 CEnginePrimitiveThemeChannelDesc HeroDefaultChannel;
 CEnginePrimitiveThemeChannelDesc SpellExclusionChannel;
 CIntelligentPointer<CThing> HandEffect1;
 CIntelligentPointer<CThing> HandEffect2;
 unsigned long LoopingSound;
 CIntelligentPointer<CThing> PObstruction;
public:
 CTCDivineWrath & operator=(const CTCDivineWrath & p0);
};
FABLE_STATIC_ASSERT_AT(104, sizeof(CTCDivineWrath)==200);
#endif
