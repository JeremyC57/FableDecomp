// NPlayerGui::CAutoPickupBar scalar deleting destructor -- the inline implicit ~CAutoPickupBar, then operator delete when bit 0 of the flag is set
// Leaf: ??_GCAutoPickupBar@NPlayerGui@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00443CA0, 67 bytes, no code reference (a stat-bar COMDAT the PlayerGui TU keeps).
// Identity: Ego_r.pdb / FableWin.pdb ??_GCAutoPickupBar@NPlayerGui@@QAEPAXI@Z.
// Shape (HP30, 2026-11-30, R523-1): the class from its shared header with the implicit-destructor opt-in(s) NF523 added; the compiler
//   emits the scalar deleting destructor as a pick-any COMDAT from the harness below (an emission helper in an anonymous namespace, not a retail function).
// Callees: ~_List_base<CAutoPickupBar::CAutoPickup> 0x0043FD80, _List_base<CChangeText>::clear 0x004407B0, free 0x00BFEA14, ~CStatBase 0x00442280, operator delete 0x00BFE9BC.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_GUIMODE
#define FABLE_RETAIL_NPLAYERGUI_CSTATBAR_CHANGE_TEXT_PASS23
#define FABLE_RETAIL_NPLAYERGUI_CSTATBAR_IMPLICIT_DTOR
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "fable_string.h"
#include "engine/CRGBColour.h"
#include "engine/NPlayerGui_CAutoPickupBar.h"
namespace std { template<> _List_base<NPlayerGui::CAutoPickupBar::CAutoPickup, allocator<NPlayerGui::CAutoPickupBar::CAutoPickup> >::~_List_base(); }   // 0x0043FD80

namespace { void EmitCAutoPickupBarDeletingDestructor(NPlayerGui::CAutoPickupBar* p) { delete p; } }
