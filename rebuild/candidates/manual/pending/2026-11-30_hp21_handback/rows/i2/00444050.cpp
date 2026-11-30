// CCountedPointer::Reset(T*) -- release the old pointee, take the new one and give it a fresh count block (T = NPlayerGui::CDrawHealth)
// Leaf: ?Reset@?$CCountedPointer@VCDrawHealth@NPlayerGui@@@@QAEXPAVCDrawHealth@NPlayerGui@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00444050, 103 bytes. Callees: the count block's DeleteFunc (indirect), operator delete 0x00BFE9BC.
// Was landed as _global::CCountedPointer_Set_00444050 (stand-in name).
// T = NPlayerGui::CDrawHealth, proven by: the stored deleter 0x00443500 calls NPlayerGui::CDrawHealth::~CDrawHealth 0x00441800 then operator delete (DeleteData<CDrawHealth>); CPlayerGui::CPlayerGui 0x0043B570 binds Reset<NPlayerGui::CDrawHealth> (PDrawHealth: Ego_r CPlayerGui CCountedPointer<NPlayerGui::CDrawHealth>); FableWin.pdb Reset name.
// Member: the in-class Reset of engine/CCountedPointer.h (ReleaseData expanded; its Data store dies under Data = data), own COMDAT.
// The count block stores CCountedPointer<T>::DeleteData (its own COMDAT).
// HP21 (2026-11-30, HP20 HOLDS / DEBT 0x00444050, R502-2): CDrawHealth is complete here (engine/NPlayerGui_CDrawHealth.h PASS28 on
//   CDrawBase's retail branch, IMPLICIT_DTOR + HANDLES, as 0x00441800), so the DeleteData<CDrawHealth> copy this TU emits deletes through
//   the implicit destructor as retail 0x00443500 does (it was forward-declared only: the copy called no destructor, 8 v 23 bytes).
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWHEALTH_PASS28
#include "engine/NPlayerGui_CDrawBase.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/NPlayerGui_CDrawHealth.h"
#include "engine/CCountedPointer.h"
template void CCountedPointer<NPlayerGui::CDrawHealth>::Reset(NPlayerGui::CDrawHealth*);
