// CCountedPointer<NPlayerGui::CMultiStatBar>::DeleteData(void* data) -- the counted pointer's per-type deleter: `delete (T*)data`, null-guarded; the
//   implicit ~CMultiStatBar is inlined: the CStatUpdate list (+0x68) through its out-of-line ~_List_base (0x0043FD40), CStatBar's ChangeTexts list (clear
//   0x004407B0 out of line, then free the sentinel), ~CStatBase 0x00442280 out of line, then operator delete 0x00BFE9BC.
// Leaf: ?DeleteData@?$CCountedPointer@VCMultiStatBar@NPlayerGui@@@@SIXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00444e10, a static __fastcall member (data in ecx), 60 bytes. Only its address is used: the one
//   reference in the image is CCountedPointer<NPlayerGui::CMultiStatBar>::Reset 0x00445270 storing it as the count block's deleter (no rel32 caller).
// Name fix (NF523, 2026-11-30; RHP27-1; HP27 NAME_FIXES): was the free stand-in CGuiControlTreePane_Destructor_4 over a local overlay model.
//   FableWin.pdb (one PDB set, used as proven): ?DeleteData@?$CCountedPointer@VCMultiStatBar@NPlayerGui@@@@SIXPAX@Z; the second source is retail Reset 0x00445270 storing 0x00444e10.
// Form: the NF519 / HP27 DeleteData form on the shared headers. It needs the header-lane opt-ins this row is proposed with (NF523 HEADERS/:
//   FABLE_RETAIL_NPLAYERGUI_CSTATBAR_IMPLICIT_DTOR, FABLE_RETAIL_NPLAYERGUI_CMULTISTATBAR_IMPLICIT_DTOR)
//   because retail inlines the implicit destructors; with the header's out-of-line ~CMultiStatBar the leaf is 23 / 33 bytes (probe, NOTES item 2).
//   The list-base destructor is the RHP26-3 declaration-only explicit specialization, so it stays a call to 0x0043FD40 (A1's self).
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
#include "engine/CCountedPointer.h"

namespace std { template<> _List_base<NPlayerGui::CMultiStatBar::CStatUpdate, allocator<NPlayerGui::CMultiStatBar::CStatUpdate> >::~_List_base(); }   // 0x0043FD40
template void FABLE_FASTCALL CCountedPointer<NPlayerGui::CMultiStatBar>::DeleteData(void*);
