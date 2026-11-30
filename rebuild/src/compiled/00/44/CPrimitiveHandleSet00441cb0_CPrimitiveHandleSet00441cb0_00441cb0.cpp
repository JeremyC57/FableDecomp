// NPlayerGui::CDrawQuickAccessIcons::~CDrawQuickAccessIcons() -- implicit destructor: free EffectPositions, destroy Effects, QuickAccessSpellCrossHandles and SpecialPrimitiveHandles (virtual element destructors), the embedded ChargeUpPrimitiveHandle, then CDrawBase's primitive-handle vector
// Leaf: ??1CDrawQuickAccessIcons@NPlayerGui@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00441CB0, 296 bytes (+ int3 padding), plain `ret` (thiscall). Callers: the `scalar deleting destructor'
//   0x00442DA0 and the CCountedPointer<CDrawQuickAccessIcons> deleter 0x00443890 (stored by Reset 0x00444750, which CPlayerGui::CPlayerGui
//   0x0043B570 uses for PDrawQuickAccessIcons).
// Callees: free 0x00BFEA14, the handles' / intelligent pointers' virtual destructor (slot 0, called with 0), the primitive's virtual slots 3
//   (OnLastHandleReleased) and 1 (Destroy) in the embedded handle's inline Clear / release, ~CBaseClass 0x0099A2E0 (out of line).
// Names: Ego_r.pdb and FableWin.pdb ??1CDrawQuickAccessIcons@NPlayerGui@@QAE@XZ (FableWin 0x01A8D750; HP20 NAME_FIXES). Was the address-named
//   stand-in CPrimitiveHandleSet_00441cb0 over a row-local record model.
// Layout (engine/NPlayerGui_CDrawQuickAccessIcons.h, Ego_d / Ego_r members, sizeof 0x94 asserted): CDrawBase::PrimitiveHandles +0x1C,
//   ChargeUpPrimitiveHandle +0x5C, SpecialPrimitiveHandles +0x64, QuickAccessSpellCrossHandles +0x70, Effects +0x7C, EffectPositions +0x88.
// Shape (HP22, 2026-11-30, 0x00441800's form, with 0x0043B570's CIVCOUNTEDPOINTER / CENGINEPRIMITIVEHANDLE / _DTOR set for the embedded
//   ChargeUpPrimitiveHandle's inline destructor): neither class declares a destructor: VC7.1 emits the compiler-generated one out of line for
//   CCountedPointer<CDrawQuickAccessIcons>::DeleteData and stores no vtable in it. CCountedPointer<CDrawQuickAccessIcons>::DeleteData alone is
//   instantiated to make the TU emit the destructor (R499-3b).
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

template void FABLE_FASTCALL CCountedPointer<NPlayerGui::CDrawQuickAccessIcons>::DeleteData(void*);   // 0x00443890
