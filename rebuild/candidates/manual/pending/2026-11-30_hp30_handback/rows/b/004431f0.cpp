// NPlayerGui::CMultiStatBar::~CMultiStatBar() -- the implicit destructor: the Updates list base (0x0043FD40, out of line), then the inline ~CStatBar
// Leaf: ??1CMultiStatBar@NPlayerGui@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004431F0, 46 bytes, no code reference (a stat-bar COMDAT the PlayerGui TU keeps).
// Identity: Ego_r.pdb / FableWin.pdb ??1CMultiStatBar@NPlayerGui@@QAE@XZ.
// Shape (HP30, 2026-11-30, R523-1): the class from its shared header with the implicit-destructor opt-in(s) NF523 added; the compiler
//   emits the destructor as a pick-any COMDAT from the harness below (an emission helper in an anonymous namespace, not a retail function).
// Callees: ~_List_base<CMultiStatBar::CStatUpdate> 0x0043FD40, _List_base<CChangeText>::clear 0x004407B0, free 0x00BFEA14, ~CStatBase 0x00442280.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_GUIMODE
#define FABLE_RETAIL_NPLAYERGUI_CSTATBAR_CHANGE_TEXT_PASS23
#define FABLE_RETAIL_NPLAYERGUI_CSTATBAR_IMPLICIT_DTOR
#define FABLE_RETAIL_NPLAYERGUI_CMULTISTATBAR_PASS23
#define FABLE_RETAIL_NPLAYERGUI_CMULTISTATBAR_IMPLICIT_DTOR
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "fable_string.h"
#include "engine/CRGBColour.h"
#include "engine/NPlayerGui_CMultiStatBar.h"
namespace std { template<> _List_base<NPlayerGui::CMultiStatBar::CStatUpdate, allocator<NPlayerGui::CMultiStatBar::CStatUpdate> >::~_List_base(); }   // 0x0043FD40

namespace { void EmitCMultiStatBarDestructor(NPlayerGui::CMultiStatBar* p) { p->NPlayerGui::CMultiStatBar::~CMultiStatBar(); } }
