// NPlayerGui::CCrimeStatBar scalar deleting destructor -- the inline implicit ~CCrimeStatBar (the inherited ~CStatBar expanded: clear 0x004407B0 out of line,
//   free of the list node, then ~CStatBase 0x00442280), then operator delete when bit 0 of the flag is set
// Leaf: ??_GCCrimeStatBar@NPlayerGui@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00443C10, 59 bytes, no code reference (a stat-bar COMDAT the PlayerGui TU keeps).
// Identity: FableWin.pdb ??_GCCrimeStatBar@NPlayerGui@@QAEPAXI@Z (one PDB set: used as proven; FableWin's stat-bar order, NF523). HP30's 0x0043B570 object emits
//   this COMDAT pick-any EQ to 0x00443C10 (HP30 evidence/i2).
// Shape (NF526, 2026-11-30, HP30's binder form, R523-1): the class from its shared header with the implicit-destructor opt-ins (HP30's
//   FABLE_RETAIL_NPLAYERGUI_CCRIMESTATBAR_IMPLICIT_DTOR); the compiler emits the scalar deleting destructor as a pick-any COMDAT from the harness below (an
//   emission helper in an anonymous namespace, not a retail function). Was the row-local stand-in ?CGuiControlTreePane_Destructor_3@GuiControlTreePaneOverlay@@QAEPAU1@E@Z.
// Callees: _List_base<CChangeText>::clear 0x004407B0, free 0x00BFEA14, ~CStatBase 0x00442280, operator delete 0x00BFE9BC.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_GUIMODE
#define FABLE_RETAIL_NPLAYERGUI_CSTATBAR_CHANGE_TEXT_PASS23
#define FABLE_RETAIL_NPLAYERGUI_CSTATBAR_IMPLICIT_DTOR
#define FABLE_RETAIL_NPLAYERGUI_CCRIMESTATBAR_IMPLICIT_DTOR
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "fable_string.h"
#include "engine/CRGBColour.h"
#include "engine/NPlayerGui_CCrimeStatBar.h"

namespace { void EmitCCrimeStatBarDeletingDestructor(NPlayerGui::CCrimeStatBar* p) { delete p; } }
