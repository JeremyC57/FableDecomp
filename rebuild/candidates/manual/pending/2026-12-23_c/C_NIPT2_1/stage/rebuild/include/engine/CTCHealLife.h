#ifndef FABLE_ENGINE_CTCHEALLIFE_H
#define FABLE_ENGINE_CTCHEALLIFE_H
// Both original PDBs: native containers reduce original size64 to retail48.
#include "engine/CTCBase.h"
#include "engine/CDefPointer.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
class CSpecialAbilitiesHealLifeDef;class CThingCreatureBase;
#ifdef FABLE_RETAIL_VT_CTCHEALLIFE
class CCharString; enum ETCInterfaceType;
#endif
class CTCHealLife:public CTCBase {
#ifdef FABLE_RETAIL_VT_CTCHEALLIFE
// Off by default. Every virtual function of the class, in the order of the FableWin.pdb class record. Declarations only.
public:
    CTCHealLife(CThing &);
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual ~CTCHealLife();
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
    virtual void OnKill();
    virtual void OnRemove();
#endif
public:
#ifdef FABLE_RETAIL_CTCHEALLIFE_CANCELMOVE
 // Opt-in (PLAN7 Q2, row 0x007C3E90): Ego_r.pdb / FableWin.pdb ?CancelMove@CTCHealLife@@QAEXXZ (public, non-virtual; retail
 // 0x007C3E90 `mov ecx,[ecx+4] ; push 99h ; call CThing::RemoveTC`). Declaration only: no layout change.
 void CancelMove();                                                  // 0x007C3E90
#endif
#ifdef FABLE_RETAIL_CTCHEALLIFE_SETAICAST
 // NF259 opt-in (2026-11-22, q12731, row 0x008C2AD0 CCombatAction_WillHealInto::FinishAction): Ego_r.pdb 0x007C2CC0 + FableWin.pdb 0x02714670
 // ?SetAICast@CTCHealLife@@QAEXJ@Z (public), out of line in retail at 0x007C3EA0 (reloc_bindings witness 0x008B97E0). Declaration only; no layout change.
 void SetAICast(long spell_level);                                    // 0x007C3EA0
#endif
#ifdef FABLE_RETAIL_CTCHEALLIFE_CTOR_PASS23
 // Both original PDB PUBLICs: original CThing& constructor.
public:
#ifndef FABLE_RETAIL_VT_CTCHEALLIFE
CTCHealLife(CThing&);
#endif
#endif
#ifdef FABLE_RETAIL_CTCHEALLIFE_ONREMOVE
// PLAN4 P4A_R11B4H (ruling F1-H2, an override of the existing CTCBase slot 2; no new slot): Ego_r.pdb + FableWin.pdb declare a public virtual
// OnRemove in CTCHealLife; retail vftable 0x0126E36C slot 2 = 0x007C4420 (tail call to FinalCleanup 0x007C4320). Declaration only (no layout change).
public:
#ifndef FABLE_RETAIL_VT_CTCHEALLIFE
 virtual void OnRemove();                                            // slot 2, 0x007C4420
#endif
private:
 void FinalCleanup();                                                // 0x007C4320 ?FinalCleanup@CTCHealLife@@AAEXXZ
public:
#endif // FABLE_RETAIL_CTCHEALLIFE_ONREMOVE
 void StartHealingEffect();
#ifdef FABLE_RETAIL_CTCHEALLIFE_CAST_SETTERS
    // Opt-in (row 0x008B97E0): members of FableWin.pdb that retail expands there. Needs FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN and _COPY. No layout change.
public:
    void SetPItemRemoved(CIntelligentPointer<CThing> item) { PItemRemoved = item; }
#endif
#ifdef FABLE_RETAIL_CTCHEALLIFE_FRAMEUPDATE_PASS26
 // Ego_r 0x007C2D30 / FableWin 0x02713BD0; retail vtable slot 0x0126E390.
#ifndef FABLE_RETAIL_VT_CTCHEALLIFE
 virtual void FrameUpdate();
#endif
#endif
private:
 CCharString GetLevelEffectName();
 CDefPointer<const CSpecialAbilitiesHealLifeDef> PDef;
 float TotalHealthAccum;
 unsigned long LoopingSound;
 long SpellLevel;
 CIntelligentPointer<CThing> PItemRemoved;
 std::list<CIntelligentPointer<CThingCreatureBase> > ThingsToHeal;
 std::vector<CIntelligentPointer<CThing> > HealingEffects;
 std::vector<float> HealthIncreaseAccum;
 CIntelligentPointer<CThing> PHealingTarget;
};
FABLE_STATIC_ASSERT_AT(24, sizeof(CTCHealLife)==0x48);
#endif
