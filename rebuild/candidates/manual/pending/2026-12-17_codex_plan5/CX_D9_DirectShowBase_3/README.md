# CX_D9_DirectShowBase_3

Base: c932a160404ebd6742c8eda2b2b231388f85fb3a

## Scope

This kit covers 13 assigned records across the DirectShow base classes. It changes nine function names and four associated unwind records. Eight stand-ins and one split become descriptive agreements. The four cleanup records become standard agreements. The CRendererPosPassThru vftable at 012bf9f0 gains a descriptive agreement automatically when GetMediaTime is named. It has no edit, decision, label or binding change and is excluded from the Codex count. The tracker reports 14 changes including that incidental result.

Header claims: none. The sole shared owner, 00cb0f10, passed the pending-kit and reservation checks. Unlisted rows: 00ca8b50, 00cb0ca0, 01217180 and 012173c0. They are assigned addresses outside the physical row list. No other lane's source or header changes.

## Naming evidence

The lane verified eight vendor matches against retail with the Summer 2004 DirectShow SDK. The message queue destructor is identified by type, offset and its callee. DECISIONS.tsv carries the decorated names and individual sources.

| Address | Name | Evidence |
|---|---|---|
| 00ca5170 | `CRendererInputPin::BreakConnect` | Verified 31-byte SDK function. Calls the renderer at +0xd8, checks HRESULT and delegates to CBaseInputPin::BreakConnect. |
| 00ca8b50 | `CBaseInputPin::BreakConnect` | Verified 49-byte SDK body. Decommits the allocator then releases and clears it, propagating a failing HRESULT. |
| 00ca9120 | `CMediaSample::GetSize` | Verified ten-byte IMediaSample method, returns the allocated buffer length at +0x14. |
| 00ca9380 | `CMediaSample::GetActualDataLength` | Verified ten-byte IMediaSample method, returns the used length at +0x10. |
| 00cadd00 | `CRendererPosPassThru::GetMediaTime` | Verified 179-byte method. Under the position lock, fails on reset and converts the current start and optional end using the same virtual conversion slot. |
| 00cb0ca0 | `CGenericList<CMsg>::~CGenericList<CMsg>` | CMsgThread::m_ThreadQueue in wxutil.cpp. 012173a0 releases the queue at +0x0c in 00cb0f10. Tail jump to CBaseList::~CBaseList at 00cb1890. |
| 00cb0d20 | `CAMThread::~CAMThread` | Verified 83-byte worker destructor. Atomically removes the thread handle and closes it after joining, then destroys locks and events. |
| 00cb0f10 | `CMsgThread::~CMsgThread` | Verified 172-byte message thread destructor. Waits for exit and consumes all remaining messages before clearing the list and closing the semaphore. |
| 00cb1030 | `CMsgThread::GetThreadMsg` | Verified 197-byte worker loop. Takes a queued CMsg under the lock or waits on the semaphore, then copies the 16-byte record and frees it. |

## Proof and exceptions

- The 13 objects passed whole-object comparison. Each unwind comparison used a clean copy of its original parent from the base commit. The batch helper otherwise included the edited parent for both sides and reported unused mappings. No emitted bytes were changed to obtain equality. OPTION_S and SELF_MULTI_OK record only existing parent and cleanup relationships.
- Strict preflight returned three MATCH and ten RELOCATION_MATCH with all 13 behavior tests passing. No extra includers were found. The header check gained no warnings. The placeholder check passed for all 15 staged files.
- The replacement at 00ca8b50 corrects the call from 00ca5170. The table kept 43 multi-target spellings, with none added. The 00cb0ca0 definition previously used the shared C label `_Forward`. Other occurrences refer to distinct functions, comments or longer identifiers. The separate symbol scan checked 204 candidates and the gate checked 58 for the nine removed names. No actual outside uses remain. The gate found zero residual binders.
- Nine other proposals are excluded in LEFT.tsv. Seven had 22 competing definitions at the 6b precheck, including a strong NotifySample at 00caa160. Two require shared-header ports and are recorded in T3_ADD.tsv. The failed proposals contribute no files, symbol changes or moves.

## Verified gate

The unmodified gate ended with `KIT_CX_D9_DIRECTSHOWBASE_3_GATES_PASS`. It regraded all 13 owners with behavior PASS. The header check found no new warnings. The new-symbol check read 479 candidate objects, and the link found no new duplicate symbols or definers. The full updated owner link succeeded, clearing five duplicate-symbol diagnostic lines present at the base.

On the first run, 7c lost a compiler-local mapping when it regenerated the labels for the renamed message thread COMDAT. The second run used the existing 7d proof format with the complete maps in LEAFEQ.tsv. This changed proof metadata only. At 00cb1030, the comparison covers 197 bytes and 12 relocations. At 012173c0, it covers the actual 18-byte cleanup block with three relocations. The full-object and leaf results are in logs/msgthread-proof.log.

The tracker reproduced all 14 expected moves. The 13 assigned moves exclude 012bf9f0, an incidental vtable change from agree_unverified to agree_descriptive. The kit changes no source or table entry for that vtable. No address gained a spelling outside EXPECTED_MOVES.tsv.

## Coordinator

Queue subject: `land: Name DirectShow pin, sample and message thread helpers (Codex kit CX_D9_DirectShowBase_3)`

Body: Update the renderer input pin delegation and the DirectShow sample, worker and queue models. Keep the four cleanup records with their parent objects. Record two header ports and leave the seven duplicate-definition cases for follow-up.

## Follow-up on the excluded definitions

The earlier 6b precheck recorded 22 clashes. Comparing each pair with the gate’s COMDAT reader found the same size, entry offset, bytes and relocations in all 22. Twenty-one had different selection codes. The seven rows stay out of the kit under the one-round rule.

- CCritSec at 00ca4870 has eight existing inline copies. The three CBaseInputPin methods at 00ca53c0, 00ca53f0 and 00ca5510 each have three in the adjustor objects at 00ca6170, 00ca6180 and 00ca6190. CBaseInputPin at 00ca5520 and 00ca5530 has two and one respectively. A later authorized attempt should make these homes inline, compare all copies including selection, and recheck the genuine CBasePin test doubles independently.
- CBaseAllocator::NotifySample at 00caa080 has an inline copy at 00cabb70 and a strong copy at 00caa160. The latter requires its owner’s involvement before renaming. Matching bytes alone cannot resolve the competing strong definition.
