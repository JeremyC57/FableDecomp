# CX_D9_CASyncDecoder_1

Base: e7ff7e12515cc3c2d1c8d6a3baaa90560b834d44

## Scope

The eight function names describe the asynchronous decoder and the six queues it uses to exchange requests and replies. The constructor and Run keep their existing class relationship and calling conventions. The compiler emits no new decoder vftable in this kit. The separate base class and the two existing vftable spellings at 012b8034 stay outside this change.

Header claims: none. The shared Run row 00c47f10 was checked after the InstanceMailboxes landing at 2bf9c8c358. The kit includes callers 00c39130 and 00c47f00 and all 19 cleanup rows that include affected translation units. The six cleanup entries under 00c39130 retain the parent constructor spelling. The other 13 use their renamed parents.

## Evidence

| Address | Name | Evidence |
| --- | --- | --- |
| 00c48640 | `CASyncDecoder::CASyncDecoder` | The constructor passes this to the worker thread at 00c355e0. The allocation warning cites CASyncDecoder.cpp line 193 at 00c486b8. |
| 00c47f10 | `CASyncDecoder::Run` | The worker enters the request loop at 00c47f10 via slot zero at 012b8034. It serves requests posted to the mailbox at decoder offset 0x18. |
| 00c48960 | `CDecoderRequestMailbox::ProcessMessage` | The stub at 00c47f00 forwards the 64-byte request to the mailbox at decoder offset 0x18. |
| 00c48a00 | `CDecoderCloseReplyMailbox::ProcessMessage` | Case 2 deletes the stream and sends a four-byte close acknowledgement through the pointer at request offset 0x20. |
| 00c48aa0 | `CDecoderSeekReplyMailbox::ProcessMessage` | Case 3 posts status, stream position and user data through the seek reply pointer. |
| 00c48b40 | `CDecoderReadReplyMailbox::ProcessMessage` | Case 4 posts the filled frame, position and user data through the read reply pointer. |
| 00c48be0 | `CDecoderOpenReplyMailbox::ProcessMessage` | Case 1 posts status, channel count, rate and unit size through the open reply pointer. |
| 00c48c80 | `CDecoderExitReplyMailbox::ProcessMessage` | Case 5 saves the reply pointer at request offset 0x3c. After the loop it posts a four-byte exit acknowledgement. |

The six functions follow the ProcessMessage spelling at 00c49b90. They check the queue under a lock, signal the semaphore, then call the queue push slot. The distinct request and reply types follow the calls from 00c47f00 and 00c47f10. CloseReply and ExitReply have return types that name these queues, so their references at 00c47ec0 and 00c47ef0 change with Run. Both targets already have split spellings. No new agreement is claimed for either one.

## Checks

- Pipeline5 routed all eight decisions to R. The Codex pending check passed against 28 ledger entries. The stock reservation check passed on the complete checkout.
- The catalog census and staged source inspection covered both direct callers and both return-type bindings. The old Run name occurs outside the ten files in comments only, including the five tests. No test defines an old decoder or mailbox method.
- All 29 objects matched their original objects under the rename map. The 19 cleanup entries carry their parents in OPTION_S.tsv. All 29 unique rows graded RELOCATION_MATCH with passing behavior tests and strict leaf checking. The constructor at 00c48640 retains the existing local CString declaration and the same shared-header warning as HEAD. It uses the stock HDR_AS_HEAD path. The other 28 rows passed strict headers.
- No object defined a vftable. The original local Run declaration describes slot 5 from 012b8020. The single pointer at 012b8034, immediately after the four queue slots beginning at 012b8024, is the worker entry. This kit keeps the landed local model and changes the class spelling only.
- The tracker replay shows eight moves from standin to agree_descriptive and 13 from standin to agree_std. No other record changes status or gains a spelling. The nine binding replacements leave the multi-target count at 43. The 21 updated self symbols preserve the existing parent and cleanup address groups.

The ten touched source owners passed respell_batch with no rows left. Its internal tracker runs before the descriptive and cleanup tables are included. EXPECTED_MOVES.tsv records the independent full replay with those tables included. The earlier decoder base and vftable proposals were excluded before proof. No header or shared model changed.

## Stock gate

- The gate carried all 19 include rows with no flag differences. It found no new placeholder identifiers or header warnings. The 15 header notes cover local declarations. No header equivalence check was necessary.
- All 32 strict regrades passed, including the additional checks under the constructor's existing header warning. OBJEQ_RENAME passed all 29 owner objects. LEFT.tsv is empty apart from its header.
- The comparison found 4 EQ, 203 NOADDR and zero gained NEQ or no-home copies. One existing unreached pick-any destructor, SOpenArgs::~SOpenArgs in 01215920, differs from the 00c415a1 home just as it does on HEAD. No vftable exception was needed.
- The orphan and residual binder checks were clear. Step 6b read 544 candidate objects and found zero outside definitions of the new selves, zero strong-definition clashes and zero selection changes. The owner link succeeded with no duplicate definitions. The HEAD owner link reported 20 LNK2005 or LNK1169 lines.
- The gate reproduced all 21 expected tracker moves and found no additional addresses with a spelling gain. No split appeared or agreement regressed.

The stock gate finished in 1262 seconds. Its full output is in `logs/gate.log`.

```
KIT_CX_D9_CASYNCDECODER_1_GATES_PASS
```

## Landing

Queue subject: `land: Name the asynchronous audio decoder and its six mailbox methods (Codex kit CX_D9_CASyncDecoder_1)`

Body: Name the CASyncDecoder constructor, its Run method and the six request and reply mailbox methods. Update two callers, nine relocation bindings and the 13 cleanup symbols that follow their parents. All 29 owners pass strict grading and object comparison, yielding eight descriptive and 13 standard agreements.
