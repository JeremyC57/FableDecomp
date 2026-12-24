#ifndef FABLE_ENGINE_NUISYSTEM_CMOUSECURSOR_H
#define FABLE_ENGINE_NUISYSTEM_CMOUSECURSOR_H
// NUISystem::CMouseCursor (new, chunk 765): RTTI .?AVCMouseCursor@NUISystem@@, single direct base NUISystem::CSprite at +0 (ghidra_out/rtti_bases.tsv).
// Vtables 0x0124C22C (+0, slot 0 the ??_G 0x0055C8D0), 0x0124C208 (+4, CObserver) and 0x0124C200 (+0x18, CActionParam) (rtti-vtables.tsv).
// Name set: Ego_r.pdb / FableWin.pdb ??0CMouseCursor@NUISystem@@QAE@J@Z, ??0CMouseCursor@NUISystem@@QAE@ABV01@@Z, ??1CMouseCursor@NUISystem@@UAE@XZ.
// The constructor 0x0055C650 registers the CObserver sub-object with CManager (slot 2 AddObserver), observes event 0x19 and makes
// itself the manager's mouse cursor; the destructor 0x0055C510 removes the observer (slot 5 RemoveObserver), clears the manager's
// cursor and tail-jumps ~CSprite 0x0041AB40. No own members (CManager::CreateComponent news the CSprite size).
// Overrides are not declared (no row calls them).
#include "engine/NUISystem_CSprite.h"
namespace NUISystem {
class CMouseCursor : public CSprite {
public:
    CMouseCursor(long);
    CMouseCursor(const CMouseCursor&);
    virtual ~CMouseCursor();
    void GetDataFromDef();
#ifdef FABLE_RETAIL_CMOUSECURSOR_VTABLE
    // Opt-in (account C, 2026-12-24, C_TABFN_4), declarations only, no layout change: the whole virtual list of the class in Ego_r.pdb and
    // FableWin.pdb (all public), table 0x0124C22C; only the slots of its own functions carry an address.
    // The four switches below give way to it.
    virtual void Initialise();                               // slot 43, 0x0055C560
    virtual void Update(float);                              // slot 1, 0x0055C580
    virtual void ProcessEvent(EEvent event);                 // the CObserver part's table
    virtual void TurnToHand();                               // slot 149, 0x0055C810
    virtual void TurnToClosedHand();                         // slot 150, 0x0055C860
    virtual void TurnToPointer();                            // slot 151, 0x0055C5B0
    virtual C2DVector GetPosition() const;                   // slot 16, 0x0055C5D0
    virtual C2DVector GetSize() const;                       // slot 23, 0x0055C600
#endif // FABLE_RETAIL_CMOUSECURSOR_VTABLE
#ifdef FABLE_RETAIL_CMOUSECURSOR_GPOSITION
    // Opt-in (account C, 2026-12-24, C_TABFN_4, row 0x0055C560): the static position, ?GPosition@CMouseCursor@NUISystem@@1VC2DVector@@A
    // (one PDB, protected), at 0x013B8AD8. Declaration only, no layout change.
protected:
    static C2DVector GPosition;                              // 0x013B8AD8
public:
#endif // FABLE_RETAIL_CMOUSECURSOR_GPOSITION
#if defined(FABLE_RETAIL_CMOUSECURSOR_PROCESSEVENT_PASS27) && !defined(FABLE_RETAIL_CMOUSECURSOR_VTABLE)
    virtual void ProcessEvent(EEvent event);
#endif
#if defined(FABLE_RETAIL_CMOUSECURSOR_GETSIZE_PASS32) && !defined(FABLE_RETAIL_CMOUSECURSOR_VTABLE)
    virtual C2DVector GetSize() const; // Original primary table slot 23, 0055C600.
#endif
#if defined(FABLE_RETAIL_CMOUSECURSOR_GETPOSITION) && !defined(FABLE_RETAIL_CMOUSECURSOR_VTABLE)
    // agentNF19 (row 0x0055C5D0): the GetPosition override (vtable 0x0124C22C slot 16; its body copies CComponent::GetPosition
    // 0x0052E890, ?GetPosition@CComponent@NUISystem@@UBE?AVC2DVector@@XZ). Declaration only.
    virtual C2DVector GetPosition() const;
#endif
#if defined(FABLE_RETAIL_CMOUSECURSOR_TURNTO) && !defined(FABLE_RETAIL_CMOUSECURSOR_VTABLE)
    // Opt-in (MC3, rows 0x0055A740 / 0x0055A7C0 CDraggable): the three new virtuals of vtable 0x0124C22C, slots 149 TurnToHand 0x0055C810,
    // 150 TurnToClosedHand 0x0055C860, 151 TurnToPointer 0x0055C5B0 (Ego_r.pdb ?TurnToHand@CMouseCursor@NUISystem@@UAEXXZ etc.). Declarations only.
    virtual void TurnToHand();
    virtual void TurnToClosedHand();
    virtual void TurnToPointer();
#endif
};
}
#endif
