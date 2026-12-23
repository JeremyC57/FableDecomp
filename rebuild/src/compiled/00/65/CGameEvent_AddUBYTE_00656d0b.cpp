// std::deque<std::pair<CCharString, long> >::deque() -- STLport 4.6: an empty deque (`_Deque_base(allocator_type(), 0)`)
// Leaf: ??0?$deque@U?$pair@VCCharString@@J@std@@V?$allocator@U?$pair@VCCharString@@J@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00656D0B, 21 bytes, thiscall, returns this; size TU. Callee: _Deque_base(const allocator&, size_t) 0x00655C55.
// Name: FableWin.pdb. Caller: NPlayerGui::CDrawGuildSeal::CDrawGuildSeal 0x00651904 (Messages, a queue over this deque). Was CGameEvent::AddUBYTE (propagated label).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_DEQUE_COPY_CTOR      // the counted _Deque_base constructor 0x00655C55 is called out of line
#define FABLE_RETAIL_STLP_DEQUE_DTOR_DECL_ONLY     // no copies of the destructors 0x004432B0 and 0x0043F560 in this size unit
#define FABLE_RETAIL_STLP_QUEUE
#include "fable_string.h"
#include "stlport/fable_deque.h"
#pragma optimize("s", on)

template std::deque<std::pair<CCharString, long> >::deque();
