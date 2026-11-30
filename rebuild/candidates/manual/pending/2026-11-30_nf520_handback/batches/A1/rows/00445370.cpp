// CCountedPointer<NPlayerGui::CDrawQuestInfo>::DeleteData(void* data) -- the counted pointer's per-type deleter: `delete (T*)data`,
// null-guarded; the implicit ~CDrawQuestInfo is called out of line (0x00443D70), then operator delete 0x00BFE9BC.
// Leaf: ?DeleteData@?$CCountedPointer@VCDrawQuestInfo@NPlayerGui@@@@SIXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00445370, a static __fastcall member (data in ecx), plain `ret`. Only its address is used: the
//   one reference in the image is CCountedPointer<NPlayerGui::CDrawQuestInfo>::Reset 0x00445470 storing it as the count block's
//   DeleteFunc (no rel32 caller).
// Name fix (NF520, R514-1 / RHP23-1): was the free stand-in `extern "C" void __fastcall OnDie(T*)` (@OnDie@4, a made-up name shared by the
//   other drawers' deleters) over a local `T::Cleanup_00443d70`. Ego_r.pdb + FableWin.pdb ?DeleteData@?$CCountedPointer@VCDrawQuestInfo@NPlayerGui@@@@SIXPAX@Z;
//   Ego_r CPlayerGui::PDrawQuestInfo is CCountedPointer<NPlayerGui::CDrawQuestInfo>. The form is NF519's 0x00445350 (A1) on the preamble of
//   HP25's drawer pair 0x00443D70 / 0x00444EB0 (whose objects already carry this DeleteData copy): the class is
//   engine/NPlayerGui_CDrawQuestInfo.h's NPlayerGui::CDrawQuestInfo, so the drawer's `??1` is the landed 0x00443D70
//   ??1CDrawQuestInfo@NPlayerGui@@QAE@XZ. STLport _List_base::clear() is declared only (FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE) and the
//   list<long> base destructor is a declaration-only explicit specialization (RHP23-2), as in the pair, so the `??1` copy stays EQ.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "engine/NPlayerGui_CDrawBase.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CIntelligentPointer.h"
#include "engine/NPlayerGui_CDrawQuestInfo.h"
#include "engine/CCountedPointer.h"

// Retail calls the list<long> base destructor COMDAT out of line (0x0042AB73); declared only, so this TU emits no copy of its own.
template<> std::_List_base<long, std::allocator<long> >::~_List_base();

template void FABLE_FASTCALL CCountedPointer<NPlayerGui::CDrawQuestInfo>::DeleteData(void*);   // 0x00445370
