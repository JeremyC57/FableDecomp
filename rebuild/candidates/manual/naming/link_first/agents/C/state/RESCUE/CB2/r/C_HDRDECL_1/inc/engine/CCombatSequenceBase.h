#ifndef FABLE_ENGINE_CCOMBATSEQUENCEBASE_H
#define FABLE_ENGINE_CCOMBATSEQUENCEBASE_H
#if defined(FABLE_RETAIL_COMBAT_SEQUENCE_SELECTION_PASS27) || defined(FABLE_RETAIL_CCOMBATSEQUENCEBASE) // NF325: + the class-model opt-in (NF322 Q1 ruling)
#include "rebuild_abi.h"   // HP8 header health (2026-11-29): FABLE_STATIC_ASSERT_AT below is defined there; every includer already has it
#include "stlport/fable_containers.h"
class CCombatAction; class CThingCreatureBase; class CCharString;
#ifdef FABLE_RETAIL_CCOMBATSEQUENCEBASE_NEXTACTION
class CCombatActionBase;   // BEH44 opt-in below
#endif
enum ECombatSequenceType; enum ECombatSequenceInterruptionType;
class CCombatSequenceBase {
public:
    virtual ~CCombatSequenceBase();
#ifdef FABLE_RETAIL_CCOMBATSEQUENCEBASE_CTOR
    // Opt-in (agent BEH45, 2026-12-07, rows 0x008B0AB0 / 0x008B3430): declaration only, no layout change. Ego_r.pdb + FableWin.pdb
    // ??0CCombatSequenceBase@@QAE@AAVCThingCreatureBase@@0@Z (public; the class's only constructor, out of line at 0x008B0AB0).
    CCombatSequenceBase(CThingCreatureBase& creature, CThingCreatureBase& target);  // 0x008B0AB0
#endif
#ifdef FABLE_RETAIL_CCOMBATSEQUENCEBASE_VIRTUALS
    // HP10 opt-in (2026-11-29, RHP8-4 / RHP9-6): the retail slot list of vftable 0x01278FEC (19 slots). Slots 1, 2 and 15 are
    // _purecall (0x00BFEA08) in retail, so they are pure here; names and signatures from every descendant override at those slots
    // (OnCreate 54 / GetName 64 / GetZone 64 of 64 classes, RHP7-10). OnCreate keeps its body (Ego_r.pdb + FableWin.pdb
    // ?OnCreate@CCombatSequenceBase@@UAEXXZ, called qualified by the derived OnCreate rows): a pure virtual with a definition.
    virtual void OnCreate() = 0;                                         // slot 1  _purecall
    virtual CCharString GetName() const = 0;                             // slot 2  _purecall
#else
    virtual void OnCreate();
    virtual CCharString GetName() const;
#endif
    virtual ECombatSequenceType GetCombatSequenceType() const;
    virtual ECombatSequenceInterruptionType GetCombatSequenceInterruptionType() const;
    virtual bool IsInterruptable() const;
    virtual bool IsInterruptableDueToZoneChange() const;
    virtual bool IsMeleeSequence() const;
    virtual bool IsBreakIntoMeleeSequence() const;
    virtual bool IsBoastSequence() const;
    virtual bool IsOuterRingSequence() const;
    virtual bool IsAllowedOnOuterRing() const;
    virtual bool IsValid() const;
    virtual bool IsToPreferSequenceWhenValid() const;
    virtual bool IsSequenceWithActions() const;
#ifdef FABLE_RETAIL_CCOMBATSEQUENCEBASE_VIRTUALS
    virtual unsigned long GetZone() const = 0;                           // slot 15 _purecall
#else
    virtual unsigned long GetZone() const;
#endif
#ifdef FABLE_RETAIL_CCOMBATSEQUENCEBASE // NF325: retail access (RTTI vftable 0x01278FEC slots 16-18 + FableWin.pdb ?GetFramesToPredictTargetPosition@CCombatSequenceBase@@MBEJXZ, ?OnStart@..@@MAEXXZ, ?OnStop@..@@MAEXXZ)
protected:
#endif
    virtual long GetFramesToPredictTargetPosition() const;
    virtual void OnStart();
    virtual void OnStop();
#ifdef FABLE_RETAIL_CCOMBATSEQUENCEBASE
public:
#endif
    bool IsZoneValid() const;
#ifdef FABLE_RETAIL_CCOMBATSEQUENCEBASE_STOP
    // Opt-in (row 0x008B0640, which defines it): Ego_r.pdb 0x008EBB40 + FableWin.pdb 0x02A385B0 ?Stop@CCombatSequenceBase@@QAEXXZ.
    // Declaration only: no layout change.
    void Stop();                                                           // 0x008B0640
#endif
#ifdef FABLE_RETAIL_CCOMBATSEQUENCEBASE_INCREMENTACTIONINDEX
    // Opt-in (E1_CALLS_2, row 0x008B0600): declaration only, no layout change. Ego_r.pdb 0x008EBAF0 (4 bytes, right before IsZoneValid, as in retail) +
    // FableWin.pdb ?IncrementActionIndex@CCombatSequenceBase@@QAEXXZ.
    void IncrementActionIndex();                                           // 0x008B0600
#endif
#ifdef FABLE_RETAIL_CCOMBATSEQUENCEBASE_ACCESSORS
    // HP33 opt-in (2026-12-01, F560-1): declarations and inline bodies only, no layout change. FableWin.pdb (access `I`, protected):
    // ?GetCreature@CCombatSequenceBase@@IAEAAVCThingCreatureBase@@XZ / ?GetCreature@..@@IBEABVCThingCreatureBase@@XZ and
    // ?GetTarget@..@@IAEAAVCThingCreatureBase@@XZ / ?GetTarget@..@@IBEABVCThingCreatureBase@@XZ (inline in retail: no Fable.exe copy;
    // the derived OnCreate / IsValid bodies read +0x1C / +0x20 in place), and Ego_r.pdb + FableWin.pdb
    // ?PushAction@CCombatSequenceBase@@IAEXAAVCCombatAction@@@Z (0x008B0B10, out of line).
protected:
    CThingCreatureBase& GetCreature() { return Creature; }
    const CThingCreatureBase& GetCreature() const { return Creature; }
    CThingCreatureBase& GetTarget() { return Target; }
    const CThingCreatureBase& GetTarget() const { return Target; }
    void PushAction(CCombatAction& action);                                // 0x008B0B10
#endif
#ifdef FABLE_RETAIL_CCOMBATSEQUENCEBASE_NEXTACTION
    // Opt-in (agent BEH44, 2026-12-07, run uSB, rows 0x008B0750 / 0x008B0780): declarations only, no layout change. Ego_r.pdb + FableWin.pdb
    // ?IsNextActionInSequenceStrikeAction@CCombatSequenceBase@@QBE_NXZ and ?GetNextActionInSequence@CCombatSequenceBase@@QAEPAVCCombatActionBase@@XZ
    // (public, out of line). Needs a complete CCombatAction (engine/CCombatAction.h) and CCombatActionBase in the defining row.
public:
    bool IsNextActionInSequenceStrikeAction() const;                       // 0x008B0750
    CCombatActionBase* GetNextActionInSequence();                          // 0x008B0780
#endif
#ifdef FABLE_RETAIL_CCOMBATSEQUENCEBASE_CLONEACTIONS
    // Opt-in (agent BEH45, 2026-12-07, row 0x008B0B60): declaration only, no layout change. Ego_r.pdb 0x008EC0D0 + FableWin.pdb
    // ?CloneActions@CCombatSequenceBase@@IAEXABV1@@Z (protected; Fable.exe keeps no out-of-line copy: CCombatSequenceGeneric::OnCreateSpecial
    // expands it, vector operator= 0x008B3180 + the NoAvailableActions copy).
protected:
    void CloneActions(const CCombatSequenceBase& other);
#endif
#ifdef FABLE_RETAIL_CCOMBATSEQUENCEBASE_STATREGISTERCLASS
    // Opt-in (agent BEH50, 2026-12-07, run uFC, row 0x008B0D10): declaration only, no layout change. Ego_r.pdb 0x008EBDB0 + FableWin.pdb 0x02A2EFE0
    // ?StatRegisterClass@CCombatSequenceBase@@SIXABV?$map@VCCharString@@P6IPAVCCombatSequenceBase@@AAVCThingCreatureBase@@0@Z...@std@@@std@@@Z (public static
    // __fastcall, out of line at 0x008B08B0). Needs a complete CCharString and std::map (fable_string.h, stlport/fable_map.h) in the including row.
public:
    static void __fastcall StatRegisterClass(const std::map<CCharString, CCombatSequenceBase* (__fastcall*)(CThingCreatureBase&, CThingCreatureBase&)>& special_sequences);   // 0x008B08B0
#endif
private:
    bool Running;
#ifdef FABLE_RETAIL_COMBAT_MANAGER_DEFENDER_TRACE_PASS32
public:
    bool IsRunning() const { return Running; }
private:
#endif
    long NoAvailableActions, CurrentActionIndex;
    std::vector<CCombatAction> CombatActions;
    CThingCreatureBase& Creature;
    CThingCreatureBase& Target;
    bool CreateCalled;
};
FABLE_STATIC_ASSERT_AT(37, sizeof(CCombatSequenceBase)==0x28);
#endif
#endif
