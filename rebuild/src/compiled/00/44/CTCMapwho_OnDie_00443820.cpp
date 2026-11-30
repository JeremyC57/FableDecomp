// CCountedPointer<NPlayerGui::CDrawPerceivers>::DeleteData(void* data) -- the counted pointer's per-type deleter: `delete (T*)data`,
// null-guarded; the implicit ~CDrawPerceivers is called out of line (0x00441C20), then operator delete 0x00BFE9BC.
// Leaf: ?DeleteData@?$CCountedPointer@VCDrawPerceivers@NPlayerGui@@@@SIXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00443820, a static __fastcall member (data in ecx), plain `ret`. Only its address is used: the
//   one reference in the image is CCountedPointer<NPlayerGui::CDrawPerceivers>::Reset 0x00444670 storing it as the count block's
//   DeleteFunc (no rel32 caller).
// Name fix (NF516, HP21 NAME_FIXES): was the free stand-in `extern "C" void __fastcall OnDie(T*)` (@OnDie@4, a made-up name shared by
//   the other drawers' deleters) over a local `T::Cleanup_00441c20`. Ego_r.pdb + FableWin.pdb
//   ?DeleteData@?$CCountedPointer@VCDrawPerceivers@NPlayerGui@@@@SIXPAX@Z; Ego_r CPlayerGui::PDrawPerceivers is
//   CCountedPointer<NPlayerGui::CDrawPerceivers>. The form is the landed sibling 0x00443520 (CDrawStamina) with HP21's shared
//   NPlayerGui_CDrawPerceivers.h (the preamble of 0x00441C20, whose object already carries this DeleteData copy).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "engine/NPlayerGui_CDrawBase.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/NPlayerGui_CDrawPerceivers.h"
#include "engine/CCountedPointer.h"

template void FABLE_FASTCALL CCountedPointer<NPlayerGui::CDrawPerceivers>::DeleteData(void*);
