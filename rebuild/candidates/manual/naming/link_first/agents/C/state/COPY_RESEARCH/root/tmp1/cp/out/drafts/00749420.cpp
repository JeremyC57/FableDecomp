// std::vector::_M_insert_overflow(TDangerPair* position, const TDangerPair& x, const __false_type&, unsigned int fill_len, bool atend) -- grow CTCStealth's danger-thing vector and insert fill_len copies of x
// Leaf: ?_M_insert_overflow@?$vector@U?$pair@V?$CIntelligentPointer@$$CBVCThing@@@@VCDangerStatus@NStealth@@@std@@V?$allocator@U?$pair@V?$CIntelligentPointer@$$CBVCThing@@@@VCDangerStatus@NStealth@@@std@@@2@@std@@IAEXPAU?$pair@V?$CIntelligentPointer@$$CBVCThing@@@@VCDangerStatus@NStealth@@@2@ABU32@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00749420, 270 bytes, `ret 0x14`.
// Label correction: catalog "CIntelligentPointer_Vector_Resize" -> STLport 4.x
//   vector<pair<CIntelligentPointer<const CThing>, NStealth::CDangerStatus> >::_M_insert_overflow (the landed
//   __uninitialized_fill_n 0x00748AA0 names this caller; 16-byte element: `sar eax,4`, `shl 4`).
// Callees: malloc 0x00BFEA0E, free 0x00BFEA14, __uninitialized_copy 0x00748A40, __uninitialized_fill_n 0x00748AA0,
//   CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10, ::GetPItem 0x00A01B50, ::SetPItem 0x00A01B90,
//   ::~CBaseIntelligentPointer 0x00A01C10.
// Shape: STLport `_M_insert_overflow` (see 0x006FC6A0): len = size + max(size, fill_len) via the const-ref `max`,
//   allocate (new_start parked in the dead fill_len slot), copy the head, construct one element in place (the inlined
//   pair copy: CIntelligentPointer copy constructor -- base ctor, vtable 0x01237F1C, SetPItem(x.GetPItem()) -- then
//   the two CDangerStatus words) or fill_n, copy the tail unless atend; _M_clear's destroy loop is inlined (the pair's
//   generated destructor calls the out-of-line base destructor directly; `last` parked in the dead atend slot), then
//   free and _M_set. The copy / fill helpers are the STLport bodies of
//   stlport/fable_containers.h, kept out of line.
// Inline-budget: noinline through FABLE_STLP_OUTOFLINE_UNINIT_COPY / _FILL_N -- the calls of __uninitialized_copy 0x00748A40 (two) and
//   __uninitialized_fill_n 0x00748AA0 (one), which retail makes out of line.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/C2DVector.h"
#include "engine/EGameAction.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCStealth.h"

typedef std::pair<CIntelligentPointer<const CThing>, NStealth::CDangerStatus> TDangerPair;
template void std::vector<TDangerPair>::_M_insert_overflow(TDangerPair*, const TDangerPair&, const std::__false_type&, unsigned int, bool);
