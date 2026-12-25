#ifndef FABLE_ENGINE_NUISYSTEM_CMOUSECURSOR_H
#define FABLE_ENGINE_NUISYSTEM_CMOUSECURSOR_H
#ifdef FABLE_RETAIL_CMOUSECURSOR_OVERRIDES
#ifndef FABLE_RETAIL_CMOUSECURSOR_PROCESSEVENT_PASS27
#define FABLE_RETAIL_CMOUSECURSOR_PROCESSEVENT_PASS27
#endif
#ifndef FABLE_RETAIL_CMOUSECURSOR_GETSIZE_PASS32
#define FABLE_RETAIL_CMOUSECURSOR_GETSIZE_PASS32
#endif
#ifndef FABLE_RETAIL_CMOUSECURSOR_GETPOSITION
#define FABLE_RETAIL_CMOUSECURSOR_GETPOSITION
#endif
#ifndef FABLE_RETAIL_CMOUSECURSOR_TURNTO
#define FABLE_RETAIL_CMOUSECURSOR_TURNTO
#endif
#endif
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
#ifdef FABLE_RETAIL_CMOUSECURSOR_OVERRIDES
    // Opt-in (kit C_UITABLES_2): the slots in which the tables 0x0124C22C and 0x0124C208 differ from the base class's, as in Fable.exe;
    // Ego_r.pdb / FableWin.pdb spellings. Declarations only, no layout change. It takes the older switches for the other slots along (top of the file).
    virtual void Update(float);                                         //   1 0x0055C580
    virtual void Initialise();                                          //  43 0x0055C560
#endif
    void GetDataFromDef();
#ifdef FABLE_RETAIL_CMOUSECURSOR_PROCESSEVENT_PASS27
    virtual void ProcessEvent(EEvent event);
#endif
#ifdef FABLE_RETAIL_CMOUSECURSOR_GETSIZE_PASS32
    virtual C2DVector GetSize() const; // Original primary table slot 23, 0055C600.
#endif
#ifdef FABLE_RETAIL_CMOUSECURSOR_GETPOSITION
    // agentNF19 (row 0x0055C5D0): the GetPosition override (vtable 0x0124C22C slot 16; its body copies CComponent::GetPosition
    // 0x0052E890, ?GetPosition@CComponent@NUISystem@@UBE?AVC2DVector@@XZ). Declaration only.
    virtual C2DVector GetPosition() const;
#endif
#ifdef FABLE_RETAIL_CMOUSECURSOR_TURNTO
    // Opt-in (MC3, rows 0x0055A740 / 0x0055A7C0 CDraggable): the three new virtuals of vtable 0x0124C22C, slots 149 TurnToHand 0x0055C810,
    // 150 TurnToClosedHand 0x0055C860, 151 TurnToPointer 0x0055C5B0 (Ego_r.pdb ?TurnToHand@CMouseCursor@NUISystem@@UAEXXZ etc.). Declarations only.
    virtual void TurnToHand();
    virtual void TurnToClosedHand();
    virtual void TurnToPointer();
#endif
#ifdef FABLE_RETAIL_CMOUSECURSOR_GPOSITION
    // Opt-in (kit C_UITABLES_3, row 0x0055C560 Initialise): Ego_r.pdb ?GPosition@CMouseCursor@NUISystem@@1VC2DVector@@A, 0x013B8AD8. Declaration only.
protected:
    static C2DVector GPosition;
#endif
};
}
#endif
