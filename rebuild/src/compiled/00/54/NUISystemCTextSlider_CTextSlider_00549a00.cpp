// NUISystem::CTextSlider::~CTextSlider() -- if the selection moved, push the starting selection back into every action's target and re-run the actions; delete the back/select action lists; destroy the action vector and the changing-state base
// Leaf: ??1CTextSlider@NUISystem@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00549A00, 280 bytes (+8 int3), `ret`.
// Identity: Ego_r.pdb / FableWin.pdb ??1CTextSlider@NUISystem@@UAE@XZ (virtual: slot 0 of the vtables is the deleting destructor
//   ??_G 0x0054A440 and its adjustor thunks 0x0054A390 / 0x0054A3A0). Was ??1CTextSlider@NUISystem@@QAE@XZ on a row-local model
//   whose base chain (CDraggableInto over CComponentInterface / CDrawableInterface / CDraggableInterface) gave the three vtables
//   wrong names.
// TU: the CTextSlider translation unit. Defining the virtual destructor makes VC7.1 emit ??_G 0x0054A440 and both ??_E adjustor
//   thunks; those rows compile this file (Option S thin rows).
// Callees: CManager::GetInstance() @ 0x0041E5F2 and its Action slot (+0x38), _List_base<CCountedPointer<CAction> >::clear @
//   0x005356A0, free @ 0x00BFEA14, operator delete @ 0x00BFE9BC, std::__destroy_aux<CCountedPointer<CAction>*> @ 0x0054A1C0 (the
//   /Gr out-of-line COMDAT: first / last in ecx / edx, the tag by reference; FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL),
//   NUISystem::CChangingStateComponent::~CChangingStateComponent @ 0x0052CCF0.
// Vtables: 0x01248A8C (CUIInterface, +0) / 0x01248A68 (CObserver, +4) / 0x01248A60 (CActionParam, +0x18), RTTI
//   .?AVCTextSlider@NUISystem@@ (ghidra_out/rtti_bases.tsv; engine/NUISystem_CTextSlider.h).
// Layout: engine/NUISystem_CTextSlider.h (retail = PDB - 0x30 up to Actions, - 0x34 after the 12-byte STLport vector).
// Shape: the revert loop is RevertValue's (size() re-read each pass) with StartSelectedChild as the value; each list pointer is a
//   `delete` of a list whose inline destructor clears it and frees its header node; the vector's member destruction is
//   __destroy_aux(first, last, tag) then free.
// Pick-any: ??1?$CCountedPointer@VCAction@NUISystem@@@@QAE@XZ is emitted here unreferenced (only its own .debug$F refers to it) and is NEQ
//   against the 5-byte retail 0x00429B72; it is comdat_cmp IDENTICAL to the copy the landed 0x0054A390 emits. Booked debt (PK_DEBT.tsv,
//   T3 pick-any debt (copy); coordinator ruling 2026-12-18): fix the emitting header text, then drop it.
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_CACTIONPARAMSLONG
#include "engine/NUISystem_CTextSlider.h"
#include "engine/NUISystem_CClickable.h"
#include "engine/NUISystem_CActionParamSLONG.h"
#include "engine/NUISystem_CManager.h"
namespace NUISystem {
CTextSlider::~CTextSlider()
{
    if (StartSelectedChild != SelectedChild) {
        for (unsigned int i = 0; i < Actions.size(); ++i) {
            static_cast<CActionParamSLONG*>(*Actions[i]->UIActionParams.begin())->Value = StartSelectedChild;
            CManager::GetInstance()->Action(Actions[i]);
        }
        Move = true;
    }
    delete PActionsOnBack;
    delete PActionsOnSelect;
}
}
