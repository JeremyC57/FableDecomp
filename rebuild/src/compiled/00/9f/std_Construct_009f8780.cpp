// std::_Construct<T, T>(T*, const T&), T = CGraphicBankManager::CGraphicDataBankInfo -- STLport 4.6 _construct.h: null-tested placement copy of a graphic-bank record: init block, bank handle, counted bank pointer
// Leaf: ??$_Construct@VCGraphicDataBankInfo@CGraphicBankManager@@V12@@std@@YIXPAVCGraphicDataBankInfo@CGraphicBankManager@@ABV12@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009F8780, __fastcall (destination ecx, source edx); unreferenced in retail (no call, no data).
// Identity: stands with the list members of the same class (0x009F8860, 0x009F88C0).
// Name: FableWin.pdb lists the instance (Dinkumware arguments <T, const T&>); spelled <T, T> as every landed _Construct row (STLport).
// Callee: ??0CCharString@@QAE@ABV0@@Z 0x0099EC30.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER_DTOR_DECL_ONLY
#define FABLE_RETAIL_CGRAPHICBANKMANAGER_BANKINFO
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#include "engine/CGraphicBankManager.h"
#include "stlport/fable_containers.h"
typedef CGraphicBankManager::CGraphicDataBankInfo Value;
template void __fastcall std::_Construct(Value*, const Value&);
