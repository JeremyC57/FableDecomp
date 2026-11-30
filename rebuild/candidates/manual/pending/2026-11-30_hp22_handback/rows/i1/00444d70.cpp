// CCountedPointer::DeleteData(void* data) -- (CCountedPointer<NPlayerGui::CDraw2DText>) the counted pointer's per-type deleter: `delete (T*)data`, null-guarded; the implicit destructor stays an out-of-line call
// Leaf: ?DeleteData@?$CCountedPointer@VCDraw2DText@NPlayerGui@@@@SIXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00444D70, a static __fastcall member (data in ecx), plain `ret`. Callees: ~CDraw2DText 0x00443140,
//   operator delete 0x00BFE9BC. Only its address is used: CCountedPointer<NPlayerGui::CDraw2DText>::Reset 0x00445120 stores it as the
//   count block's DeleteFunc (reloc_bindings witness 0x00445120).
// Names: Ego_r.pdb and FableWin.pdb ?DeleteData@?$CCountedPointer@VCDraw2DText@NPlayerGui@@@@SIXPAX@Z. Was the stand-in extern "C"
//   CTCMapwho_OnDie over an opaque CTCMapwho, calling the stand-in @CTCMapwho_Cleanup@4 (= 0x00443140, now ??1CDraw2DText).
// Shape (HP22, 2026-11-30, 0x00443640's explicit-instantiation form, R514-1): CDraw2DText complete on engine/NPlayerGui_CDraw2DText.h with
//   CDrawBase's retail branch (IMPLICIT_DTOR + HANDLES), as 0x00443140 / 0x00443BB0 compile it.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "engine/NPlayerGui_CDrawBase.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/NPlayerGui_CDraw2DText.h"
#include "engine/CCountedPointer.h"

template void FABLE_FASTCALL CCountedPointer<NPlayerGui::CDraw2DText>::DeleteData(void*);   // 0x00444D70
