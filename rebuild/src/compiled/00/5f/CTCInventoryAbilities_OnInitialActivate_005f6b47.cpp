// CTCInventoryAbilities::OnInitialActivate() -- base activation, morph refresh, then steps the ability and expression row cursors back one row (not below minus one row) and re-cycles both
// Leaf: OnInitialActivate
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005F6B47, 143 bytes; frame-pointer size TU
// (`#pragma optimize("y", off)` + `optimize("s", on)`).
// Callees: NInventory::CTCInventoryBase::OnInitialActivate() @ 0x005BD1EB (qualified base call), UpdateWillMorph()
//          @ 0x005EE887, GetNumAssignableSpecialMoveButtons() @ 0x005EDCF0 (four times), CycleAssignedAbilities(bool)
//          @ 0x005F64DD, CycleAssignedExpressions(bool) @ 0x005F6793.
// Shape: each cursor is `level = Max(level - perRow, -perRow)` through an inline reference `Max(a, b)` returning
// `a < b ? b : a` (both operands are frame temporaries, the right one built first; `lea eax,[...] ; jl ; lea ;
// mov eax,[eax]`); the second clamp's temporaries land in the opposite slots.
// Layout: retail CTCInventoryAbilities CurrentAssignedAbilityLevel +0x144, CurrentAssignedExpressionLevel +0x1B8
// (PDB +0x15C / +0x1F4).
#pragma optimize("y", off)
#pragma optimize("s", on)

template <class T> inline const T& Max(const T& a, const T& b) { return a < b ? b : a; }

// NF482 class port (2026-11-28): the base is the shared NInventory::CTCInventoryBase (engine/NInventory_CTCInventoryBase.h: retail
// layout, sizeof 0x130 asserted; its _VTABLE opt-in declares the class's virtuals in retail slot order, Ego_r / FableWin spellings),
// replacing this row's global-scope stand-in model; the qualified base call now binds the PDB spelling, and the override is virtual
// (the Ego_r / FableWin U spelling of the self). CTCInventoryAbilities stays the row's local retail-offset model, from +0x130.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCINVENTORYBASE_ONINITIALACTIVATE   // existing landed opt-in (the callee's virtual declaration)
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/NInventory_CTCInventoryBase.h"

class CTCInventoryAbilities : public NInventory::CTCInventoryBase { public:
    unsigned char _pad_0x130[0x144 - 0x130];
    long          CurrentAssignedAbilityLevel;       // +0x144
    unsigned char _pad_0x148[0x70];
    long          CurrentAssignedExpressionLevel;    // +0x1B8

    long GetNumAssignableSpecialMoveButtons() const;              // 0x005EDCF0
    void UpdateWillMorph();                          // 0x005EE887
    // Name-fix 2026-11-12: Ego_r.pdb + FableWin.pdb ?CycleAssignedAbilities@CTCInventoryAbilities@@QAEX_N@Z /
    //   ?CycleAssignedExpressions@CTCInventoryAbilities@@QAEX_N@Z (bool parameter; engine/CTCInventoryAbilities.h declares the same).
    void CycleAssignedAbilities(bool forward);       // 0x005F64DD
    void CycleAssignedExpressions(bool forward);     // 0x005F6793
    void OnInitialActivate();
};

void CTCInventoryAbilities::OnInitialActivate()
{
    NInventory::CTCInventoryBase::OnInitialActivate();
    UpdateWillMorph();
    CurrentAssignedAbilityLevel = Max(CurrentAssignedAbilityLevel - GetNumAssignableSpecialMoveButtons(), -GetNumAssignableSpecialMoveButtons());
    CurrentAssignedExpressionLevel = Max(CurrentAssignedExpressionLevel - GetNumAssignableSpecialMoveButtons(), -GetNumAssignableSpecialMoveButtons());
    CycleAssignedAbilities(true);
    CycleAssignedExpressions(true);
}