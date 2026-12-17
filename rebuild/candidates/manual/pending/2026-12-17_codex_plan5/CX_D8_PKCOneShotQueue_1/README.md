# CX_D8_PKCOneShotQueue_1

Base: 60b6fec959b56b9b5304715eb83f9bacd7f09e62

## Scope

The final, format, frame, start and stop channels pair Take and Put. The existing ten compiler unwind slices follow their parent names in SELF_SYMBOLS. Parent sources use complete Leaf comments as at HEAD. Inserting a second table record for each parent would create new duplicate entries. OPTION_S records the pre-existing parent includes.

The SFileReply constructor 00c1dd50 is a separate C8 split. Its self is already correct. The other spellings in 00c1df70 and 00c32060 need the associated mailbox closure including 00c1d9d0 and 00c1da30. See LEFT.

Header claims: none. No header or filename changes. All staged paths replace existing sources or tests. DECISIONS.tsv records the full decorated names checked before editing. PROOF.tsv gives the old and new self for every owner.

## Evidence

These are descriptive entries under PLAN5. No direct PDB or RTTI attribution is claimed. The basis column identifies the supporting source. LABELS.tsv carries the readable labels and DESCRIPTIVE.tsv carries the evidence classification.

| Address | Label | Basis | Reason |
| --- | --- | --- | --- |
| 00c39d50 | `PKCOneShotQueue<CInstanceFinalMessage>::Take` | `string:0x012B3350 "PKCOneShotQueue.h" + 0x012B542C ".\CInstance.cpp"` | Table 012b5484, slot 0 returns the single item. The 00c39130 constructor pairs the queue with the CInstance mailbox at +0x0c, read by 00c392f0. State 5 calls 00c38b10 to drain this four-byte final notification before entering state 6. |
| 00c39e20 | `PKCOneShotQueue<CInstanceFinalMessage>::Put` | `string:0x012B3350 "PKCOneShotQueue.h" + 0x012B542C ".\CInstance.cpp"` | Table 012b5484, slot 1 stores the single item. The 00c39130 constructor pairs the queue with the CInstance mailbox at +0x0c, read by 00c392f0. State 5 calls 00c38b10 to drain this four-byte final notification before entering state 6. |
| 00c39f30 | `PKCOneShotQueue<CInstanceFormatMessage>::Take` | `string:0x012B3350 "PKCOneShotQueue.h" + 0x012B542C ".\CInstance.cpp"` | Table 012b5494, slot 0 returns the single item. The 00c39130 constructor pairs the queue with the CInstance mailbox at +0x40, read by 00c394b0. 00c38a40 reads this twelve-byte reply and caches its two parameters after testing the format validity flag. |
| 00c3a010 | `PKCOneShotQueue<CInstanceFormatMessage>::Put` | `string:0x012B3350 "PKCOneShotQueue.h" + 0x012B542C ".\CInstance.cpp"` | Table 012b5494, slot 1 stores the single item. The 00c39130 constructor pairs the queue with the CInstance mailbox at +0x40, read by 00c394b0. 00c38a40 reads this twelve-byte reply and caches its two parameters after testing the format validity flag. |
| 00c3a130 | `PKCOneShotQueue<CInstanceFrameMessage>::Take` | `string:0x012B3350 "PKCOneShotQueue.h" + 0x012B542C ".\CInstance.cpp"` | Table 012b54a4, slot 0 returns the single item. The 00c39130 constructor pairs the queue with the CInstance mailbox at +0x74, read by 00c39670. State 3 uses 00c38ac0 to obtain a frame pointer and two parameter words from this twelve-byte reply. |
| 00c3a210 | `PKCOneShotQueue<CInstanceFrameMessage>::Put` | `string:0x012B3350 "PKCOneShotQueue.h" + 0x012B542C ".\CInstance.cpp"` | Table 012b54a4, slot 1 stores the single item. The 00c39130 constructor pairs the queue with the CInstance mailbox at +0x74, read by 00c39670. State 3 uses 00c38ac0 to obtain a frame pointer and two parameter words from this twelve-byte reply. |
| 00c3a330 | `PKCOneShotQueue<SInstanceStartMessage>::Pop` | `string:0x012B3350 "PKCOneShotQueue.h" + 0x012B542C ".\CInstance.cpp"` | Table 012b54b4, slot 0 copies out the single item. The 00c39130 constructor pairs the queue with the CInstance mailbox at +0xac, read by 00c39830. In state 1, 00c38a40 reads this sixteen-byte start reply, including the two format words passed to the frame streamer. |
| 00c3a420 | `PKCOneShotQueue<SInstanceStartMessage>::Push` | `string:0x012B3350 "PKCOneShotQueue.h" + 0x012B542C ".\CInstance.cpp"` | Table 012b54b4, slot 1 stores the single item. The 00c39130 constructor pairs the queue with the CInstance mailbox at +0xac, read by 00c39830. In state 1, 00c38a40 reads this sixteen-byte start reply, including the two format words passed to the frame streamer. |
| 00c3a540 | `PKCOneShotQueue<CInstanceStopMessage>::Take` | `string:0x012B3350 "PKCOneShotQueue.h" + 0x012B542C ".\CInstance.cpp"` | Table 012b54c4, slot 0 returns the single item. The 00c39130 constructor pairs the queue with the CInstance mailbox at +0xd8, read by 00c399f0. State 4 waits for this four-byte stop notification and an idle streamer, then calls 00c38af0 before deleting the streamer. |
| 00c3a610 | `PKCOneShotQueue<CInstanceStopMessage>::Put` | `string:0x012B3350 "PKCOneShotQueue.h" + 0x012B542C ".\CInstance.cpp"` | Table 012b54c4, slot 1 stores the single item. The 00c39130 constructor pairs the queue with the CInstance mailbox at +0xd8, read by 00c399f0. State 4 waits for this four-byte stop notification and an idle streamer, then calls 00c38af0 before deleting the streamer. |

## Local checks

- Checked 10 decisions against pending decisions and owner rows. No unresolved decision failures. Applied whole-token maps in scratch. Checked 18 replacement files against base and staged SHA-1 values. Placeholder, assembly, include and header regression checks passed.
- VC7.1 RTM 13.10.3077, catalog flags and retail SHA-1 39fd416ba23a91a89713ec80c789f57ddb22e2c8. Rechecked with includers and strict leaf, 10 with strict headers and 10 via the existing HDR_AS_HEAD exception in land_check.sh step 4. 0 MATCH and 20 RELOCATION_MATCH. All 20 tests passed.
- Whole-object rename comparison passed on 20/20 owners. 0 unchanged-self owners also passed leafeq. Maps are owner-specific. Local labels were regenerated by lmap.
- Compared HEAD and staged objects with pk_all including vtable reachability. Zero gained NEQ copies. No object defines a vftable, so vtgate2 and VT_ACCEPT do not apply.
- Tracker dry run with staged files, self, binding and descriptive changes produced 20 moves via mv.py. 10 standin → agree_descriptive, 10 standin → agree_std. No new split, loss of agreement, spelling gain or new multi-target binding.
- Header claims are empty, so no include-tree equivalence comparison is needed. All existing source includers are in OWNERS.tsv.
- Additional VC7.1 owner-only DLL link comparison with unresolved externals allowed and one object per translation unit on each side. Both links completed with zero duplicate definitions.

These are local review results. Claude runs the shared landing gate.

## Landing

Queue subject: `land: Name the five CInstance one-shot queue message types (Codex kit CX_D8_PKCOneShotQueue_1)`

Body: Name the five CInstance one-shot queue message types. The 10 primary decisions account for 20 expected tracker moves. All 20 owners pass retail grading, tests and object comparison. The kit changes no shared header and adds no duplicate definition.
