// CTCAssassinRush::FinishMove(CThingCreatureBase* creature) -- finish the creature's current action, start the FinalAction when one is held, set StartTrailDelay and clean up the effects
// Leaf: ?FinishMove@CTCAssassinRush@@AAEXAAVCThingCreatureBase@@@Z
// NF543 (2026-11-30; item 2, NF542 screen: a text definer of the new self, see the compiled census): the self ?FinishMove@CTCAssassinRush@@QAEXPAVCThingCreatureBase@@@Z respelled to the Ego_r.pdb / FableWin.pdb spelling
//   ?FinishMove@CTCAssassinRush@@AAEXAAVCThingCreatureBase@@@Z (private; pointer -> reference, R489-3: never null-tested); engine/CTCAssassinRush.h declares it so. The PDB spelling is also bound by
//   0x007AAC50 (RushForwards), whose row carries an inline FinishMove body and emits it pick-any (EQ at 0x007AA840).
//   The NF538-1 demote of that body moves RushForwards' leaf (1336 -> 1304 B, evidence/demote_probe_007aac50.txt): NF535-1 / NF540-3 form, this row
//   defines it `inline` too and emits a pick-any copy through the anonymous-namespace friend helper class below (the landed 0x006E8730 form).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007AA840, length 49 bytes (+ int3 padding).
// Callees: CThingCreatureBase::FinishCurrentAction @ 0x00662650, CThingCreatureBase::SetCurrentAction
// (CCreatureActionBase*) @ 0x006644F0 (result dropped), CTCAssassinRush::CleanUpEffects @ 0x007AA370.
// Layout: Ego_r.pdb CTCAssassinRush StartTrailDelay +0x2c; FinalAction (CCountedPointer<CCreatureActionBase>)
// PDB +0x94 = retail +0x90 (ItemAlphaList is a 12-byte vector in retail), its object pointer first.
// Shape: the creature argument rides in edi through both calls; the flag store is scheduled after
// `mov ecx,esi` for the trailing call.
class CCreatureActionBase;

class CThingCreatureBase { public:
    void FinishCurrentAction();                             // 0x00662650
    bool SetCurrentAction(const CCreatureActionBase& action);     // 0x006644F0
};

struct SCountBlock;

struct CCountedActionPointer {                              // CCountedPointer<CCreatureActionBase>
    CCreatureActionBase* m_pObject;                         // +0
    SCountBlock*         m_pCount;                          // +4
};

class CTCAssassinRush;
namespace { class CTCAssassinRushEmit { public: static void Use(CTCAssassinRush& rush, CThingCreatureBase& creature); }; }
class CTCAssassinRush { public:
    unsigned char         _pad00[0x2c];
    bool                  StartTrailDelay;                  // +0x2c
    unsigned char         _pad2d[0x90 - 0x2d];
    CCountedActionPointer FinalAction;                      // +0x90
    friend class CTCAssassinRushEmit;
    private:
    void CleanUpEffects();
                                  // 0x007AA370
    void FinishMove(CThingCreatureBase& creature);
};

inline void CTCAssassinRush::FinishMove(CThingCreatureBase& creature)
{
    creature.FinishCurrentAction();
    if (FinalAction.m_pObject)
        creature.SetCurrentAction(*FinalAction.m_pObject);
    StartTrailDelay = true;
    CleanUpEffects();
}

namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit the inline private member (the row's leaf) as a pick-any COMDAT; internal to this TU
//   (a friend of the row-local model, which changes no layout or mangling), never called.
#pragma inline_depth(0)
void CTCAssassinRushEmit::Use(CTCAssassinRush& rush, CThingCreatureBase& creature)
{
    rush.FinishMove(creature);
}
#pragma inline_depth()
}
