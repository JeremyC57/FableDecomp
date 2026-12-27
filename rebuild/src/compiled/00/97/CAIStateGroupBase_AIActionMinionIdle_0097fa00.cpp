// CAIStateGroupBase::AIAction_MinionIdle() -- track the nearest interesting thing, then 80% of the time play an idle (a yawn 9% of the time within 100 time units of the creature's two sleep times), else report done
// Leaf: ?AIAction_MinionIdle@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@XZ
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0097FA00, length 468 bytes.
// Callees: IsStopping @ 0x008FD010, CVectorMap::LowerBound @ 0x0040F020 (0x43 CTCLook), CTCLook::TrackNearestInterestingThing
//          @ 0x00753840, GetPWorldSeed @ 0x008FCFD0, GFROR13 @ 0x00497890, CThingAICreature::GetSleepTimes @ 0x00833390,
//          GetPWorld @ 0x008FCFA0 (manifest "CPlayer::GetCurrentMode" is propagated), the world's time object (+0x1c)
//          IsTimeOfDayInRange @ 0x006BB390 (thiscall; manifest "_global::Game_IsTimeOfDayInRange"), CCharString @ 0x0099EBF0 /
//          ~ @ 0x0099EAE0, CThingCreatureBase::GetRandomLoadedAnimFromName @ 0x00662FA0, CCreatureAction_PlayAnimation(creature,
//          CAnimationEntry*, ...) @ 0x00842570, AIAction_PerformAction @ 0x0097D8B0, ~CCreatureActionBase @ 0x00693EF0.
// Shape: `if (rand < 80) { ... return Perform(...); } return 2;` (the done return sits at the end); the time object is
//          reached through an inline GetPTime() accessor, which makes VC evaluate GetPWorld() before the pushed bounds
//          (with `->PTime->` the clamp computations sink into the argument evaluation); the two animation names are
//          implicit CCharString conversion temporaries whose calls tail-merge.
// Layout: the base follows engine/CAIStateGroupBase.h (PBrain +4), modelled locally so the member functions can be declared;
//          CWorld +0x1c time object (descriptive).
class CTCBase;
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
#define FABLE_RETAIL_CREATURE_ACTION_COPY_LIFETIME
#define FABLE_RETAIL_CCREATUREACTIONBASE_COPYCTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_NOTEQUAL
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ANIMATION
#define FABLE_RETAIL_CTHINGCREATUREBASE_ANIMFILTER
#define FABLE_RETAIL_CTHINGCREATUREBASE_BEDSLEEP
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_HOMEBUILDING
#define FABLE_RETAIL_CTHINGAICREATURE_SLEEPTIMES
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_ANIMCTOR
#define FABLE_RETAIL_CCREATUREACTION_GETINBED
#define FABLE_RETAIL_CCREATUREACTION_GETOUTOFBED
#define FABLE_RETAIL_CCREATUREACTION_UNSHEATHEWEAPONS
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_CTOR_INLINE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCSLEEP
#define FABLE_RETAIL_CTCSLEEP_READY
#define FABLE_RETAIL_CTCCARRYING
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CTCCREATURENAVIGATION
#define FABLE_RETAIL_CTCCREATURENAVIGATION_NAVIGABLE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTHINGCREATUREBASE_GETRANDOMLOADEDANIMFROMNAME_DECL
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

class CAnimationEntry;

#include "engine/CThingAICreature.h"
class CTCLook { public:                                // interface 0x43
    // NF386 (2026-11-24): ?TrackNearestInterestingThing@CTCLook@@QAE_N_N@Z (Ego_r.pdb + FableWin.pdb; landed self 0x00753840): returns bool (unused here).
    bool TrackNearestInterestingThing(bool b);  // 0x00753840
};
class CSoundPair { public:
    long m_first;
    long m_second;
    CSoundPair() : m_first(0), m_second(0) { }
};
class CCreatureActionBase { public:
    virtual void v00();
    unsigned char _body[0xa4];
    virtual ~CCreatureActionBase();                     // 0x00693EF0
};
class CCreatureAction_PlayAnimation : public CCreatureActionBase { public:
    unsigned char _anim[0x0c];
    CCreatureAction_PlayAnimation(CThingCreatureBase& creature, const CAnimationEntry& animation,
        const CSoundPair& sound, bool a, bool b, bool c, long d, long e);   // 0x00842570
};
// NF55 (2026-11-17): the world clock (+0x1c) is the shared engine/CGameTimeManager.h (FABLE_RETAIL_CGAMETIMEMANAGER_ISTIMEBETWEEN:
//   Ego_r.pdb 0x006F6B80 + FableWin.pdb 0x024607E0 ?IsTimeBetween@CGameTimeManager@@QBE_NJJ@Z, 0x006BB390), as NF54's 0x00957F20; it was a
//   local stand-in with the made-up IsTimeOfDayInRange.
#define FABLE_RETAIL_CGAMETIMEMANAGER
#define FABLE_RETAIL_CGAMETIMEMANAGER_ISTIMEBETWEEN
#include "engine/CGameTimeManager.h"
class CWorld { public:
    unsigned char _pad[0x1c];
    CGameTimeManager* PTime;                           // +0x1c
    CGameTimeManager* GetPTime() const { return PTime; }
};
class CAIBrain { public:
    unsigned char _pad[0x18];
    CThingAICreature* PCreature;                // +0x18
};
long __fastcall GFROR13(unsigned long value);   // 0x00497890
inline unsigned long WorldRandomRange(unsigned long& seed, unsigned long range)   // Fidelity: scaffolding, not retail; the world's seeded random step, which Fable.exe has expanded twice in this function
{
    seed = seed * 0x24A1 + 0x24DF;
    seed = GFROR13(seed);
    if (range == 0)
        return 0;
    return seed % range;
}
enum EAIActionReturn { AI_ACTION_STOPPING = 1, AI_ACTION_DONE = 2, AI_ACTION_RUNNING = 4 };
class CAIStateGroupBase { public:
    virtual void v00();
    CAIBrain* PBrain;                           // +0x04
    unsigned char _pad08[0x0c];
    CThingAICreature* GetCreature() const { return PBrain->PCreature; }
protected:
    bool IsStopping() const;                          // 0x008FD010 (Ego_r.pdb protected const)
public:
protected:
    const CWorld& PeekWorld() const;    // 0x008FCFA0
public:
    protected:
    unsigned long* GetPWorldSeed() const;       // 0x008FCFD0
    public:
protected:
    EAIActionReturn AIAction_PerformAction(const CCreatureActionBase& action);   // 0x0097D8B0 (NF35: Ego_r + FableWin IAE?AW4EAIActionReturn@@ABVCCreatureActionBase@@@Z)
public:
protected:
    EAIActionReturn AIAction_MinionIdle();
public:
};

EAIActionReturn CAIStateGroupBase::AIAction_MinionIdle()
{
    if (IsStopping())
        return AI_ACTION_STOPPING;
    CTCLook* look;
    if (GetCreature()->GetTC(TCI_LOOK, &look))
        look->TrackNearestInterestingThing(true);
    if (WorldRandomRange(*GetPWorldSeed(), 100) < 80) {
        long wakeTime, sleepTime;
        GetCreature()->GetSleepTimes(wakeTime, sleepTime);
        long beforeWake = wakeTime - 100;
        if (beforeWake < 0)
            beforeWake = 2330;
        long afterSleep = sleepTime + 100;
        if (afterSleep > 2400)
            afterSleep = 30;
        const CAnimationEntry* animation;
        if ((PeekWorld().GetPTime()->IsTimeBetween(sleepTime, afterSleep) || PeekWorld().GetPTime()->IsTimeBetween(beforeWake, wakeTime))
            && WorldRandomRange(*GetPWorldSeed(), 100) < 9)
            animation = GetCreature()->GetRandomLoadedAnimFromName("STANDARD_YAWN", true);
        else
            animation = GetCreature()->GetRandomLoadedAnimFromName("ST_IDLE", true);
        return AIAction_PerformAction(CCreatureAction_PlayAnimation(*GetCreature(), *animation, CSoundPair(), false, true, false, 0, 0));
    }
    return AI_ACTION_DONE;
}