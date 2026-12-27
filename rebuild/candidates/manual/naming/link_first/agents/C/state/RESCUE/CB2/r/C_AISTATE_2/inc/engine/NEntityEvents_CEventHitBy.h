#ifndef FABLE_ENGINE_NENTITYEVENTS_CEVENTHITBY_H
#define FABLE_ENGINE_NENTITYEVENTS_CEVENTHITBY_H
// Original classes/signatures: both PDB type records in evidence/00839940.
#include "engine/NEntityEvents_CEventHitBase.h"
#include "engine/EHeroAbility.h"
namespace NEntityEvents {
#ifdef FABLE_RETAIL_NENTITYEVENTS_CEVENTHITBY_TYPE
// chunk Q15 (row 0x00738A80): Ego_r.pdb / FableWin.pdb ?StatGetType@CEventHitBy@NEntityEvents@@SI?AW4EEventType@2@XZ (inline: the
// GetEvent<const CEventHitBy, ..> instances compare GetType() with the immediate 1, EVENT_HIT_BY) and ?GetType@..@UBE (slot 1).
// Needs FABLE_RETAIL_NENTITYEVENTS_CEVENTBASE_VSLOTS3 (EEventType, the pure CEventBase::GetType).
class CEventHitBy:public CEventHitBase {public:CEventHitBy(const CHitParameters&);
 static EEventType FABLE_FASTCALL StatGetType(){return (EEventType)1;}
 virtual EEventType GetType()const;
};
#else
class CEventHitBy:public CEventHitBase {public:CEventHitBy(const CHitParameters&);};
#endif
#ifdef FABLE_RETAIL_NENTITYEVENTS_CEVENTHITBYSPECIALABILITY_TYPE
// Opt-in (row 0x008D4C10): FableWin.pdb ?StatGetType@CEventHitBySpecialAbility@NEntityEvents@@SI?AW4EEventType@2@XZ 0x025A9C70 (EVENT_HIT_BY_SPECIAL_ABILITY, 27; retail
// compares 0x1B in 0x008D4C10) and the slot 1 override GetType 0x025A9C50 (retail 0x00812300). Needs EEventType, as FABLE_RETAIL_NENTITYEVENTS_CEVENTHITBY_TYPE.
class CEventHitBySpecialAbility:public CEventHitBase {public:CEventHitBySpecialAbility(const CHitParameters&,EHeroAbility);
 static EEventType FABLE_FASTCALL StatGetType(){return (EEventType)27;}
 virtual EEventType GetType()const;
#ifdef FABLE_RETAIL_NENTITYEVENTS_CEVENTHITBYSPECIALABILITY_ISABILITYAGGRESSIVE   // opt-in (account C, 2026-12-27, rows 0x009643D0, 0x00965520): Ego_r.pdb / FableWin.pdb ?IsAbilityAggressive@CEventHitBySpecialAbility@NEntityEvents@@QBE_NXZ, inline in Fable.exe
 bool IsAbilityAggressive()const{return Aggressive;}
#endif
#ifdef FABLE_RETAIL_NENTITYEVENTS_CEVENTHITBASE_ISFLOURISH
 virtual bool IsFlourish()const;   // slot 5, 0x00812310 (FableWin.pdb; row 0x00811830 stores the class table 0x012723F0)
#endif
private:EHeroAbility Ability;bool Aggressive;};
#else
class CEventHitBySpecialAbility:public CEventHitBase {public:CEventHitBySpecialAbility(const CHitParameters&,EHeroAbility);private:EHeroAbility Ability;bool Aggressive;};
#endif
}
FABLE_STATIC_ASSERT_AT(20, sizeof(NEntityEvents::CEventHitBy)==0x10);
FABLE_STATIC_ASSERT_AT(21, sizeof(NEntityEvents::CEventHitBySpecialAbility)==0x18);
#endif
