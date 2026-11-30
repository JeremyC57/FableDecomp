// CCountedPointer<NPlayerGui::CDrawStatUpdates>::DeleteData(void* data) -- the counted pointer's per-type deleter: `delete (T*)data`,
// null-guarded; the implicit ~CDrawStatUpdates is called out of line (0x00441B90), then operator delete 0x00BFE9BC.
// Leaf: ?DeleteData@?$CCountedPointer@VCDrawStatUpdates@NPlayerGui@@@@SIXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004437C0, a static __fastcall member (data in ecx), plain `ret`. Only its address is used: the
//   one reference in the image is CCountedPointer<NPlayerGui::CDrawStatUpdates>::Reset 0x00444590 storing it as the count block's
//   DeleteFunc (no rel32 caller).
// Name fix (NF514, HP19 NAME_FIXES): was the free stand-in `extern "C" void __fastcall OnDie(T*)` (@OnDie@4, a made-up name shared by
//   the other drawers' deleters) over a local `T::Cleanup_00441b90`. Ego_r.pdb + FableWin.pdb
//   ?DeleteData@?$CCountedPointer@VCDrawStatUpdates@NPlayerGui@@@@SIXPAX@Z; Ego_r CPlayerGui::PDrawStatUpdates is
//   CCountedPointer<NPlayerGui::CDrawStatUpdates>. The form is the landed sibling 0x00443640 (CDrawRenown) with HP19's shared
//   NPlayerGui_CDrawStatUpdates.h (the preamble of 0x00441B90, whose object already carries this DeleteData copy, pk EQ here).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWSTATUPDATES
#include "engine/NPlayerGui_CDrawBase.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/NPlayerGui_CDrawStatUpdates.h"
#include "engine/CCountedPointer.h"

template void FABLE_FASTCALL CCountedPointer<NPlayerGui::CDrawStatUpdates>::DeleteData(void*);
