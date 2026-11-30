// CCountedPointer<NPlayerGui::CDrawQuickAccessIcons>::DeleteData(void* data) -- the counted pointer's per-type deleter: `delete (T*)data`,
// null-guarded; the implicit ~CDrawQuickAccessIcons is called out of line (0x00441CB0), then operator delete 0x00BFE9BC.
// Leaf: ?DeleteData@?$CCountedPointer@VCDrawQuickAccessIcons@NPlayerGui@@@@SIXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00443890, a static __fastcall member (data in ecx), plain `ret`. Only its address is used: the
//   one reference in the image is CCountedPointer<NPlayerGui::CDrawQuickAccessIcons>::Reset 0x00444750 storing it as the count block's
//   DeleteFunc (no rel32 caller).
// Name fix (NF517, R514-1): was the free stand-in `extern "C" void __fastcall OnDie(T*)` (@OnDie@4, a made-up name shared by the other
//   drawers' deleters) over a local `T::Cleanup_00441cb0`. Ego_r.pdb + FableWin.pdb ?DeleteData@?$CCountedPointer@VCDrawQuickAccessIcons@NPlayerGui@@@@SIXPAX@Z;
//   Ego_r CPlayerGui::PDrawQuickAccessIcons is CCountedPointer<NPlayerGui::CDrawQuickAccessIcons>. The form is the landed siblings 0x00443520 /
//   0x00443820 with HP22's shared NPlayerGui_CDrawQuickAccessIcons.h (the preamble of 0x00441CB0, whose object already carries this DeleteData copy).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_IMPLICIT_DTOR
#include "engine/NPlayerGui_CDrawBase.h"
#include "engine/CEnginePrimitiveHandle.h"
enum EXboxControllerButton;   // the drawer's FlashButton member type (engine/CGamePlayerInterface.h declares it only under FABLE_RETAIL_EXPRESSION_FRAME; 0x00437A10's form)
#include "engine/NPlayerGui_CDrawQuickAccessIcons.h"
#include "engine/CCountedPointer.h"

template void FABLE_FASTCALL CCountedPointer<NPlayerGui::CDrawQuickAccessIcons>::DeleteData(void*);
