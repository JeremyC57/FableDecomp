// NPlayerGui::CCrimeStatBar::~CCrimeStatBar() -- the implicit destructor: the inherited ~CStatBar expanded (the ChangeTexts list: clear 0x004407B0 out of line,
//   then free of its node), then ~CStatBase 0x00442280
// Leaf: ??1CCrimeStatBar@NPlayerGui@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004431C0, 38 bytes, no code reference (a stat-bar COMDAT the PlayerGui TU keeps); byte-identical to ~CStatBar 0x00443190.
// Identity: FableWin.pdb ??1CCrimeStatBar@NPlayerGui@@QAE@XZ (one PDB set: used as proven; FableWin's stat-bar order, NF523). HP30's 0x0043B570 object emits this
//   COMDAT pick-any EQ to 0x004431C0 (HP30 evidence/i2).
// Shape (NF526, 2026-11-30, HP30's binder form, R523-1): the class from its shared header with the implicit-destructor opt-ins (HP30's
//   FABLE_RETAIL_NPLAYERGUI_CCRIMESTATBAR_IMPLICIT_DTOR); the compiler emits the destructor as a pick-any COMDAT from the harness below (an emission
//   helper in an anonymous namespace, not a retail function). Was the row-local stand-in ??1CRecordWithEntryList@@QAE@XZ.
// Callees: std::_List_base<CChangeText>::clear 0x004407B0, free 0x00BFEA14, ~CStatBase 0x00442280.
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

namespace { void EmitCCrimeStatBarDestructor(NPlayerGui::CCrimeStatBar* p) { p->NPlayerGui::CCrimeStatBar::~CCrimeStatBar(); } }
