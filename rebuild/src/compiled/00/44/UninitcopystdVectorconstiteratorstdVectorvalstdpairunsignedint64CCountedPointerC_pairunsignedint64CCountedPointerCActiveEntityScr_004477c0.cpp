// _Uninit_copy<pair<u64-ish 8B stride, refcounted 2nd dword>>. __fastcall first=ecx,last=edx,
// dest+tag on stack (ret 8). base /O2 /Oy (no pragma). family len50 x31 (template 004477c0).
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00446ef0/respell/004477c0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
// Leaf: ??$__uninitialized_copy@PAV?$CCountedPointer@$$CBVCInputTypeBase@@@@PAV1@@std@@YIPAV?$CCountedPointer@$$CBVCInputTypeBase@@@@PAV1@00ABU__false_type@0@@Z
// Descriptive: The typed STLport instantiation from the shared headers matches all 50 native bytes. Callers 00449050 and the native sort integration exercise this specialization. (basis one-source:caller; Codex pass 33 DESCRIPTIVE.tsv)
// Flags: /Gr
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_EXPRESSION_FRAME
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_DEF_CLASS_BASE
class CEnginePrimitivePrepareInfo;
#include "engine/CGamePlayerInterface.h"
typedef CCountedPointer<const CInputTypeBase> Counted;
template Counted* __fastcall std::__uninitialized_copy(Counted*,Counted*,Counted*,const std::__false_type&);
