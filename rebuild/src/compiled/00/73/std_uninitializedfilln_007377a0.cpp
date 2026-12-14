// std::__uninitialized_fill_n(CIntelligentPointer<const CThing>* first, unsigned int n, const CIntelligentPointer<const CThing>& x, const __false_type&) -- copy-construct n intelligent pointers to x's item into raw storage; returns the end
// Retail: Fable.exe (TLC, VC7.1) @ 0x007377A0, 62 bytes, __fastcall (first ecx, n edx, &x and the tag on the stack), `ret 8`.
// Identity (proven): each placement copy stores vtable 0x01237F1C, RTTI .?AV?$CIntelligentPointer@$$CBVCThing@@@@ (CIntelligentPointer<const CThing>);
//   callers the landed vector<CIntelligentPointer<const CThing> >::_M_insert_overflow 0x00739550.
// Callees: CBaseIntelligentPointer() 0x00A01B10, CBaseIntelligentPointer::GetPItem 0x00A01B50 (on x), SetPItem 0x00A01B90.
// Shape (family K008, representative 0x004AA190): STLport 4.6 `__uninitialized_fill_n(..., const __false_type&)` loop with the
//   null-tested _Construct and the __forceinline intelligent-pointer copy constructor; the class's user-declared virtual
//   destructor (the landed 0x00739550 model) gives retail's register assignment (x in edi, n in ebx); the one-parameter template the landed 0x00739550 row (and the binding) spells.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/007377a0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Flags: /O2 /Oy /W3
// Leaf: ??$__uninitialized_fill_n@PAV?$CIntelligentPointer@$$CBVCThing@@@@IV1@@std@@YIPAV?$CIntelligentPointer@$$CBVCThing@@@@PAV1@IABV1@ABU__false_type@0@@Z
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_SHOP_POINTER_COPY_LOCAL
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "rebuild_abi.h"
#include "fable_compiler.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
class CThing;
typedef CIntelligentPointer<const CThing> Handle;
template Handle* __fastcall std::__uninitialized_fill_n(Handle*,unsigned int,const Handle&,const std::__false_type&);
