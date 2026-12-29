#ifndef FABLE_ENGINE_CAISTATEGROUP_NONVILLAGEGUARDPATROL_H
#define FABLE_ENGINE_CAISTATEGROUP_NONVILLAGEGUARDPATROL_H
// New header (B3, row 0x0093CC60 CAIStateGroup_NonVillageGuardPatrol::IsRunnable). Retail class: CAIStateGroupBase-derived, Ego_r.pdb
// sizeof 0x1C: CIntelligentPointer<const CThingTrackNode> CurrentGuardpostThing +0x14 (the landed row writes it through
// CBaseIntelligentPointer::SetPItem at this +0x14). Methods: the Ego_r.pdb / FableWin.pdb spellings; only IsRunnable is declared here
// (?IsRunnable@CAIStateGroup_NonVillageGuardPatrol@@UAE_NXZ, 0x0093CC60). Needs FABLE_RETAIL_CAISTATEGROUPBASE (+ _MEMBERS) and
// FABLE_RETAIL_CINTELLIGENTPOINTER.
// Opt-in FABLE_RETAIL_CAISTATEGROUP_NONVILLAGEGUARDPATROL: the class needs the CAIStateGroupBase MEMBERS model and CThingTrackNode.h
// (which itself needs CCharString first), so with default macros this header is empty.
#ifdef FABLE_RETAIL_CAISTATEGROUP_NONVILLAGEGUARDPATROL
#include "engine/CAIStateGroupBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingTrackNode.h"
class CAIStateGroup_NonVillageGuardPatrol : public CAIStateGroupBase {
public:
#ifdef FABLE_RETAIL_CAISTATEGROUP_NONVILLAGEGUARDPATROL_ALLOC_UNIT   // opt-in (account C, 2026-12-26), off by default: the other members that Ego_r.pdb and FableWin.pdb name and the Alloc file needs; declarations only, no layout change
    static CAIStateGroupBase* FABLE_FASTCALL Alloc();             // 0x00902302
    virtual void Cleanup();                                                 // slot 9  0x0093CA60
    virtual void Update();                                                  // slot 12 0x0093CB20
#endif
    virtual bool IsRunnable();                                              // 0x0093CC60
private:
#ifdef FABLE_RETAIL_CAISTATEGROUP_NONVILLAGEGUARDPATROL_FINDNEXT
    // Opt-in (row 0x0093CAB0): Ego_r.pdb, FableWin.pdb and Ego_d.pdb ?FindNextGuardPatrolPosition@CAIStateGroup_NonVillageGuardPatrol@@AAEXXZ (private). Declaration only.
    void FindNextGuardPatrolPosition();                                     // 0x0093CAB0
#endif
    CIntelligentPointer<const CThingTrackNode> CurrentGuardpostThing;       // +0x14
};
FABLE_STATIC_ASSERT_AT(15, sizeof(CAIStateGroup_NonVillageGuardPatrol) == 0x1c);
#ifdef FABLE_RETAIL_CAISTATEGROUP_NONVILLAGEGUARDPATROL_POINTER_OWNER
// Fidelity: scaffolding, not retail (the FABLE_RETAIL_TRESPASSER_CREATURE_POINTER_OWNER_PASS32 form in engine/CIntelligentPointer.h).
// Retail's out-of-line copies of CIntelligentPointer<const CThingTrackNode>'s constructor (0x0065E0F8) and scalar deleting destructor
// (0x0065E117) come from a size-optimised compiland; a TU that constructs the pointer emits both as pick-any COMDATs. The ordinary
// destructor stays at speed; the constructor is defined under optimize("s"), and the declaration after it (the size assert) is where
// VC7.1 fixes the generated ??_G's mode. `#pragma optimize("", on)` returns to the command-line settings, so a row using this opt-in
// carries no row-head optimize pragma before its include.
template<> inline CIntelligentPointer<const CThingTrackNode>::~CIntelligentPointer() {}
template<> inline CIntelligentPointer<const CThingTrackNode>::CIntelligentPointer(const CThingTrackNode* pointer);
#ifdef _MSC_VER
#pragma optimize("s",on)
#endif
template<> inline CIntelligentPointer<const CThingTrackNode>::CIntelligentPointer(const CThingTrackNode* pointer) { SetPointer(pointer); }
FABLE_STATIC_ASSERT_AT(32, sizeof(CIntelligentPointer<const CThingTrackNode>) == 8);
#ifdef _MSC_VER
#pragma optimize("",on)
#endif
#endif
#endif // FABLE_RETAIL_CAISTATEGROUP_NONVILLAGEGUARDPATROL
#endif
