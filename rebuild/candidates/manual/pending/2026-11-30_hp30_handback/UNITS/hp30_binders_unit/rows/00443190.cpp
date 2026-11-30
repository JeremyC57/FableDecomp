// NPlayerGui::CStatBar::~CStatBar() -- the implicit destructor: the ChangeTexts list (clear 0x004407B0 out of line, then free of its node), then ~CStatBase 0x00442280
// Leaf: ??1CStatBar@NPlayerGui@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00443190, 38 bytes, no code reference (a stat-bar COMDAT the PlayerGui TU keeps).
// Identity: FableWin.pdb ??1CStatBar@NPlayerGui@@QAE@XZ (FableWin's stat-bar order: ~CStatBar first; 0x004431C0, byte-identical, is ~CCrimeStatBar).
// Shape (HP30, 2026-11-30, R523-1): the class from its shared header with the implicit-destructor opt-in(s) NF523 added; the compiler
//   emits the destructor as a pick-any COMDAT from the harness below (an emission helper in an anonymous namespace, not a retail function).
// Callees: std::_List_base<CChangeText>::clear 0x004407B0, free 0x00BFEA14, ~CStatBase 0x00442280.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_GUIMODE
#define FABLE_RETAIL_NPLAYERGUI_CSTATBAR_CHANGE_TEXT_PASS23
#define FABLE_RETAIL_NPLAYERGUI_CSTATBAR_IMPLICIT_DTOR
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "fable_string.h"
#include "engine/CRGBColour.h"
#include "engine/NPlayerGui_CStatBar.h"

namespace { void EmitCStatBarDestructor(NPlayerGui::CStatBar* p) { p->NPlayerGui::CStatBar::~CStatBar(); } }
