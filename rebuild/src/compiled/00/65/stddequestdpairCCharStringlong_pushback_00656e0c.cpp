// std::deque<std::pair<CCharString,long> >::push_back(const value_type& t) -- construct t at the finish cursor when the current block has room, else take the _M_push_back_aux_v path
// Leaf: ?push_back@?$deque@U?$pair@VCCharString@@J@std@@V?$allocator@U?$pair@VCCharString@@J@std@@@2@@std@@QAEXABU?$pair@VCCharString@@J@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00656E0C, 50 bytes, thiscall `ret 4`. Callers: NPlayerGui::CDrawGuildSeal::AddMessage
// (landed 0x0064E0DA, call at 0x0064E1AA: the Messages queue's push) and a jmp at 0x00656F2A.
// Callees: pair<CCharString,long> copy constructor @ 0x0050B7B0 (placement copy at finish.cur), _M_push_back_aux_v
// @ 0x006569DA (the block-full path).
// Label correction: the catalog "ComboMultiplierData_ConstructOrAppend" is propagated; this is STLport 4.x
// `deque<pair<CCharString,long>>::push_back`.
// Shape: STLport verbatim: `if (finish.cur != finish.last - 1) { _Copy_Construct(finish.cur, t); ++finish.cur; }
// else _M_push_back_aux_v(t);` -- `last - 1` is the `sub eax,8` on the loaded last pointer.
// Opt: size TU (`optimize("s", on)`; no frame-pointer pragma: with `y` off the lane adds `push ebp`).
// Form: the inline member of the shared stlport/fable_deque.h, instantiated here; the slow path stays a call.
#define FABLE_STLPORT_DEQUE_PUSH_BACK
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "stlport/fable_deque.h"
#pragma optimize("s", on)
typedef std::pair<CCharString, long> TTimedMessage;
template <> TTimedMessage::pair(const TTimedMessage&);                              // 0x0050B7B0
template void std::deque<TTimedMessage>::push_back(const TTimedMessage&);
