# GUILDSEAL_QUEUE: constructor of the message queue of NPlayerGui::CDrawGuildSeal

## Names
- 00656d0b ??0?$deque@U?$pair@VCCharString@@J@std@@V?$allocator@U?$pair@VCCharString@@J@std@@@2@@std@@QAE@XZ. FableWin.pdb has the name. It calls 00655c55, landed as _Deque_base<pair<CCharString, long>>(const allocator&, size_t), with a temporary allocator and 0: STLport's deque(). The caller 00651904 constructs CDrawGuildSeal::Messages, a queue over that deque (Ego_r.pdb).

## Rows to edit (2; symbols and opt-ins: rows.tsv)
- 00656d0b (draft, NOT compiled: /opt/fable_lane/sr/sheets/GUILDSEAL_QUEUE/src/00656d0b.cpp): explicit instantiation of the shared deque constructor; new self.
- 00651904 (draft, NOT compiled: /opt/fable_lane/sr/sheets/GUILDSEAL_QUEUE/src/00651904.cpp): Messages is the shared std::queue; its implicit constructor expands to the call.

## Settled: do not decide again
- FableWin.pdb also has the queue constructor. One address, one name: the deque's, because the queue's is a plain forward, which the size TU expands.
- If 00651904 expands deque() itself, add a declaration-only opt-in for it to stlport/fable_deque.h.

## Read or inferred
- Read: both rows, the callee, the header.

STATUS: READY TO TRY (compile both; is deque() called or expanded in 00651904)
