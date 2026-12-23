// CCreatureAction_LeapLong::CCreatureAction_LeapLong(CThingCreatureBase& creature,CThingCreatureBase& enemy) -- initialise a fifty-frame combat action before landing.
// Leaf: ??0CCreatureAction_LeapLong@@QAE@AAVCThingCreatureBase@@0@Z
// Identity: proven; own RTTI 0127A9EC and both PDB two-creature-reference ctor; actual CCombatActionBase00857F30 and Landed donor300->retail276 after container contraction; exact original RTTI CCreatureActionBase->CBaseObject->CBaseClass chain.
// Layout: generated action/base headers flatten polymorphic bases, omit constructor API and have donor-derived member offsets; local actual real base chain preserves action168/combat276/Landed276. CThing tags only provide reference conversions, never object fields or size. Shared CSoundPair header absent.
#define FABLE_RETAIL_CCOMBATACTIONBASE_TARGETCTOR
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
class CSoundPair;
#include "engine/CCombatActionBase.h"
class CCreatureActionBase;
class CThing{};class CThingCreatureBase:public CThing{};class CSoundPair{public:long FirstSound,LastSound;CSoundPair():FirstSound(0),LastSound(0){}};
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0
class CBaseObjectPointer;class CCreatureAction_LeapLong:public CCombatActionBase{
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual bool IsToFaceTargetAtStart() const;
    virtual CCreatureActionBase *Clone() const;
    virtual bool IsToEvadeAllHits() const;
    virtual void Initialise();
    virtual void FinishAction();
    virtual bool IsToRetainSafeDistance() const;
    virtual bool IsPhysicsPushableByHero() const;
    virtual void PerformAction();
public:bool Landed;CCreatureAction_LeapLong(CThingCreatureBase&,CThingCreatureBase&);};
CCreatureAction_LeapLong::CCreatureAction_LeapLong(CThingCreatureBase& creature,CThingCreatureBase& enemy):CCombatActionBase(creature,enemy,50,CSoundPair()),Landed(false){}