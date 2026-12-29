// std::deque<std::pair<CCharString,long> >::_M_push_back_aux_v(const value_type& t) -- push_back slow path: copy t, make room for one more map slot, allocate the next block, construct t at the old finish and move finish into the new block
// Leaf: ?_M_push_back_aux_v@?$deque@U?$pair@VCCharString@@J@std@@V?$allocator@U?$pair@VCCharString@@J@std@@@2@@std@@IAEXABU?$pair@VCCharString@@J@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006569DA, 102 bytes, thiscall `ret 4`. Only caller: deque::push_back @ 0x00656E0C
// (call at 0x00656E35), the message queue of NPlayerGui::CDrawGuildSeal (Ego_r.pdb: Messages is a
// queue<pair<CCharString,long>> over deque<pair<CCharString,long>>; landed AddMessage 0x0064E0DA pushes into it).
// Callees: pair<CCharString,long> copy constructor @ 0x0050B7B0 (out of line: CCharString copy then the long; manifest
// "CComboMultiplierData" is an identical-body label), _M_reserve_map_at_back(1) @ 0x0065676F (out of line; manifest
// "CTCUserActionPointBase::GetNumberOfActionPointsInUse" is propagated), malloc @ 0x00BFEA0E (one 128-byte block:
// 16 elements of 8 bytes, the allocate's n != 0 test folded away), ~CCharString @ 0x0099EAE0 (t_copy's implicit pair
// destructor).
// Label correction: the catalog "CTCUserActionPointBase_InsertActionPoint" is propagated; this is STLport 4.x
// `deque::_M_push_back_aux_v`.
// Shape: STLport verbatim without `_STLP_TRY`: `value_type __t_copy = __t;` in the frame, reserve, allocate the next
// node, `_Copy_Construct` at finish.cur (placement null test), `_M_set_node(node + 1)`, cur = first.
// Layout: deque _M_start +0x00, _M_finish +0x10 ({cur, first, last, node}), _M_map +0x20, _M_map_size +0x24.
// Opt: size TU (`optimize("s", on)`; the frame comes from the t_copy local).
// Form: the member template of the shared stlport/fable_deque.h; the two helpers that retail calls are declared as specializations of their own rows.
#define FABLE_STLPORT_DEQUE_PUSH_BACK
#define FABLE_STLPORT_DEQUE_PUSH_BACK_AUX_NOINLINE
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "stlport/fable_deque.h"
#pragma optimize("s", on)
typedef std::pair<CCharString, long> TTimedMessage;
template <> TTimedMessage::pair(const TTimedMessage&);                              // 0x0050B7B0
template <> void std::deque<TTimedMessage>::_M_reserve_map_at_back(size_type);       // 0x0065676F
template void std::deque<TTimedMessage>::_M_push_back_aux_v(const TTimedMessage&);
