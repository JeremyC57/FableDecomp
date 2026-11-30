// NPlayerGui::CDrawStatUpdates::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated non-virtual deleting destructor: the implicit destructor (out of line, 0x00441B90), then operator delete when bit 0 is set
// Leaf: ??_GCDrawStatUpdates@NPlayerGui@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00442CC0, 30 bytes, __thiscall `ret 4`; unreferenced in retail (like its siblings 0x00442D50 /
//   0x00442E60 / 0x00443010 / 0x004430F0). Was the stand-in CLandscapeBackgroundPatch::CLandscapeBackgroundPatch_vector_deleting_destructor
//   (label _global::ScalarDeletingDtor_00442cc0).
// Identity: FableWin.pdb ??_GCDrawStatUpdates@NPlayerGui@@QAEPAXI@Z (0x01A8C2E0), first of the player_gui ??_G run whose order retail
//   keeps (StatUpdates 0x00442CC0 < Damage 0x00442D50 (landed, FableWin 0x01A8C3A0) < HighlightingTargetingCursor 0x00442E60 (landed) <
//   MeleeActionButtonEffects 0x00443010 < NPCName 0x004430F0 (landed)); the destructor it calls is 0x00441B90's landed self
//   ??1CDrawStatUpdates@NPlayerGui@@QAE@XZ (the NF450 respell of this row), retail's only ~CDrawStatUpdates. Non-virtual (`QAE`): the
//   class's destructor is the implicit non-virtual one, as for CDrawDamage. Ego_r.pdb has no ??_G names; Ego_d.pdb carries the class's
//   ??_7 / ??_R records only.
// Shape: the TU instantiates CCountedPointer<CDrawStatUpdates>::DeleteData (retail 0x004437C0, stored by Reset 0x00444590), whose
//   `delete static_cast<T*>(data)` makes VC7.1 emit this ??_G COMDAT; the implicit destructor is large (PreviousStats, then the
//   implicit CDrawBase part: every handle's virtual destructor and the handle vector), so it stays an out-of-line call in both.
// HP19 (2026-11-30, the HP17 implicit-destructor sub-shape): on the shared headers in the 0x00442D50 form (CDrawBase IMPLICIT_DTOR +
//   HANDLES, engine/NPlayerGui_CDrawStatUpdates.h); was a local stand-in class with a qualified call of the bodiless ~CDrawStatUpdates.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWSTATUPDATES
#include "engine/NPlayerGui_CDrawBase.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/NPlayerGui_CDrawStatUpdates.h"
#include "engine/CCountedPointer.h"

template void FABLE_FASTCALL CCountedPointer<NPlayerGui::CDrawStatUpdates>::DeleteData(void*);   // 0x004437C0
