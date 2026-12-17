# CX_D8_InstanceMailboxes_1

Base: 60b6fec959b56b9b5304715eb83f9bacd7f09e62

## Scope

The five Receive methods and five channel destructors follow the layout built by 00c39130. The six caller owners also use the corresponding declarations. Ten table replacements follow the calls. All 28 existing unwind includers were tested, including 13 with unchanged self. The 15 renamed slices share their parent name by construction. SELF_MULTI_OK records the exact same address sets as at HEAD, under PLAN5 §0.4. Please review these aliases. OPTION_S lists only existing includes. Three edited sources, 00c394b0, 00c39830 and 00c38af0, are CODEX address reservations with matching assigned self source paths. They lack separate row entries.

The first link request for 00c39ce0 timed out waiting for Wine. Its unchanged input passed on retry.

Header claims: none. No header or filename changes. All staged paths replace existing sources or tests. DECISIONS.tsv records the full decorated names checked before editing. PROOF.tsv gives the old and new self for every owner.

## Evidence

These are descriptive entries under PLAN5. No direct PDB or RTTI attribution is claimed. The basis column identifies the supporting source. LABELS.tsv carries the readable labels and DESCRIPTIVE.tsv carries the evidence classification.

| Address | Label | Basis | Reason |
| --- | --- | --- | --- |
| 00c392f0 | `CInstanceFinalMailbox::Receive` | `string:0x012B3054 "PKCMailbox.h" + 0x012B542C ".\CInstance.cpp"` | The mailbox at +0x0c waits on its semaphore, checks the count at queue slot 2 and reads one message through slot 0. State 5 at 00c38d60 drains the final notification through 00c38b10 before state 6. |
| 00c394b0 | `CInstanceFormatMailbox::Receive` | `string:0x012B3054 "PKCMailbox.h" + 0x012B542C ".\CInstance.cpp"` | The mailbox at +0x40 waits on its semaphore, checks the count at queue slot 2 and reads one message through slot 0. 00c38a40 reads the format reply and caches its two parameter words when valid. |
| 00c39670 | `CInstanceFrameMailbox::Receive` | `string:0x012B3054 "PKCMailbox.h" + 0x012B542C ".\CInstance.cpp"` | The mailbox at +0x74 waits on its semaphore, checks the count at queue slot 2 and reads one message through slot 0. 00c38ac0 supplies the returned frame pointer and cache values to state 3 at 00c38d60. |
| 00c39830 | `CInstanceStartMailbox::Receive` | `string:0x012B3054 "PKCMailbox.h" + 0x012B542C ".\CInstance.cpp"` | The mailbox at +0xac waits on its semaphore, checks the count at queue slot 2 and reads one message through slot 0. State 1 of 00c38d60 uses 00c38a40 to get the start flag and two streamer format words. |
| 00c399f0 | `CInstanceStopMailbox::Receive` | `string:0x012B3054 "PKCMailbox.h" + 0x012B542C ".\CInstance.cpp"` | The mailbox at +0xd8 waits on its semaphore, checks the count at queue slot 2 and reads one message through slot 0. State 4 at 00c38d60 uses 00c38af0 to consume the stop notification before deleting the idle streamer. |
| 00c39ba0 | `CInstanceFinalChannel::~CInstanceFinalChannel` | `string:0x012B3054 "PKCMailbox.h" + 0x012B542C ".\CInstance.cpp"` | 00c39130 builds the channel at +0x00 with a single-item queue and mailbox at +0x0c. 00c38b20 destroys it by releasing the semaphore and critical section. State 5 at 00c38d60 drains the final notification through 00c38b10 before state 6. |
| 00c39bf0 | `CInstanceFormatChannel::~CInstanceFormatChannel` | `string:0x012B3054 "PKCMailbox.h" + 0x012B542C ".\CInstance.cpp"` | 00c39130 builds the channel at +0x2c with a single-item queue and mailbox at +0x40. 00c38b20 destroys it by releasing the semaphore and critical section. 00c38a40 reads the format reply and caches its two parameter words when valid. |
| 00c39c40 | `CInstanceFrameChannel::~CInstanceFrameChannel` | `string:0x012B3054 "PKCMailbox.h" + 0x012B542C ".\CInstance.cpp"` | 00c39130 builds the channel at +0x60 with a single-item queue and mailbox at +0x74. 00c38b20 destroys it by releasing the semaphore and critical section. 00c38ac0 supplies the returned frame pointer and cache values to state 3 at 00c38d60. |
| 00c39c90 | `CInstanceStartChannel::~CInstanceStartChannel` | `string:0x012B3054 "PKCMailbox.h" + 0x012B542C ".\CInstance.cpp"` | 00c39130 builds the channel at +0x94 with a single-item queue and mailbox at +0xac. 00c38b20 destroys it by releasing the semaphore and critical section. State 1 of 00c38d60 uses 00c38a40 to get the start flag and two streamer format words. |
| 00c39ce0 | `CInstanceStopChannel::~CInstanceStopChannel` | `string:0x012B3054 "PKCMailbox.h" + 0x012B542C ".\CInstance.cpp"` | 00c39130 builds the channel at +0xcc with a single-item queue and mailbox at +0xd8. 00c38b20 destroys it by releasing the semaphore and critical section. State 4 at 00c38d60 uses 00c38af0 to consume the stop notification before deleting the idle streamer. |

## Local checks

- Checked 10 decisions against pending decisions and owner rows. No unresolved decision failures. Applied whole-token maps in scratch. Checked 16 replacement files against base and staged SHA-1 values. Placeholder, assembly, include and header regression checks passed.
- VC7.1 RTM 13.10.3077, catalog flags and retail SHA-1 39fd416ba23a91a89713ec80c789f57ddb22e2c8. Rechecked with includers and strict leaf, 39 with strict headers and 5 via the existing HDR_AS_HEAD exception in land_check.sh step 4. 0 MATCH and 44 RELOCATION_MATCH. All 44 tests passed.
- Whole-object rename comparison passed on 44/44 owners. 19 unchanged-self owners also passed leafeq. Maps are owner-specific. Local labels were regenerated by lmap.
- Compared HEAD and staged objects with pk_all including vtable reachability. Zero gained NEQ copies. No object defines a vftable, so vtgate2 and VT_ACCEPT do not apply.
- Tracker dry run with staged files, self, binding and descriptive changes produced 25 moves via mv.py. 3 split_unknown → agree_descriptive, 7 standin → agree_descriptive, 15 standin → agree_std. No new split, loss of agreement, spelling gain or new multi-target binding.
- Header claims are empty, so no include-tree equivalence comparison is needed. All existing source includers are in OWNERS.tsv.
- Additional VC7.1 owner-only DLL link comparison with unresolved externals allowed and one object per translation unit on each side. Both links completed with zero duplicate definitions.

These are local review results. Claude runs the shared landing gate.

## Landing

Queue subject: `land: Identify the CInstance mailboxes and channel destructors (Codex kit CX_D8_InstanceMailboxes_1)`

Body: Identify the CInstance mailboxes and channel destructors. The 10 primary decisions account for 25 expected tracker moves. All 44 owners pass retail grading, tests and object comparison. The kit changes no shared header and adds no duplicate definition.

## Repair (review agent, 2026-12-17; not a Codex edit)
- Hold: gate step 3b residual binder (FEEDBACK.tsv): `rebuild/tests/00/c3/CComponent_GetCurrentState_00c38af0_test.cpp` still defined
  `?Get@CInner@@QAEPAUCUIState@@PAH@Z`, the old name of 0x00C399F0.
- Fix: the test's local model now mirrors the staged source: `struct CInstanceStopMailbox { void* Receive(void* out); }`,
  `static_cast<CUIState*>(self->inner.Receive(&tmp))`. One staged file and one FILES.tsv line added; nothing else changed.
- No staged file was stale at 85740b14d6 (every `head_sha1` matched). Gated at 85740b14d6 in a separate worktree:
  `KIT_CX_D8_INSTANCEMAILBOXES_1_GATES_PASS` (173 s, `logs/gate.log`).
