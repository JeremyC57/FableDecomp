# run rmbuf (agent NFB19, 2026-12-09): 0x00C44270 takes ?RemoveBuffer@CCodaBufferQueue@@QAE_NI@Z (R-NFB19-1), with the Advance 0x00C44320 re-port (PRIORITY nfb6)

2 rows, both ACCEPT, RELOCATION_MATCH + test PASS, strict headers + strict leaf and non-strict.
**Stacked on HEAD 4c87f8351c** (the queue and setplay landings). The run was built on the fixed worktree wt_BEH69 at cbf7f3fdea, with the
queue run's rows, header and tables applied first.
- **Why no new worktree:** a fresh worktree did not fit the disk (2.2 GB free; a worktree is 3.3 GB), and git in it is outside this agent's rules.
- **Inputs read from the main checkout at 4c87f8351c:** orig/ (both rows and both tests), head/payload.json (recheck.py run there, read-only),
  engine/CCodaBufferQueue.h and every oracle line on the two addresses.
- **Equivalence:** for these rows the stacked state equals HEAD (README checks below). land_check's stale stage at cbf7f3fdea reports
  00c44320 orig != HEAD. That is expected: at 4c87f8351c they are equal.

## Self respell
| address | was (style) | now | basis |
|---|---|---|---|
| 00c44270 | ?DequeueItem@CircularQueue@@QAE_NK@Z | ?RemoveBuffer@CCodaBufferQueue@@QAE_NI@Z | one-source:gamecoda-sdk (native fork; ref-count release through 0x00C3C5F0) |
- The source is on engine/CCodaBufferQueue.h with the new add-only opt-in FABLE_RETAIL_CCODABUFFERQUEUE_REMOVEBUFFER.
- The release call 0x00C3C5F0 stays on its landed stand-in `CReferenceLease::Release` through a cast, as HEAD. It is called on the buffer
  itself, not +0x0C. That is the native-fork difference R-NFB19-1 records. No SDK spelling is invented for 0x00C3C5F0.
- Test: HEAD's mirror, unchanged. It prints the catalog pattern `00c44270_TEST PASS`.
- DESCRIPTIVE_NAMES.tsv: 1 line, which REPLACES the style line by address. SELF_SYMBOLS.tsv: 1 line, which replaces HEAD's.
  relabel.tsv: CCodaBufferQueue RemoveBuffer.
- Evidence: SDK v retail disassembly in evidence/R-NFB19-1_removebuffer.txt.

## Binder re-port 0x00C44320 (Advance, self unchanged)
- Base: the landed queue version (orig/00c44320.cpp == main checkout).
- Change: `reinterpret_cast<CircularQueue*>(this)->DequeueItem(m_nPlay)` becomes `RemoveBuffer(m_nPlay)`.
  - The row-local CircularQueue stand-in is removed.
  - The macro FABLE_RETAIL_CCODABUFFERQUEUE_REMOVEBUFFER is added.
  - The comment is updated.
- Bytes: identical .text bytes. Only the callee external changes (evidence/BINDIFF.txt; HEAD side there is cbf7f3fdea's DequeueNext object).

## Header opt-in (HEADERS/engine/CCodaBufferQueue.h = HEAD 4c87f8351c's header + 5 lines, add-only)
`#ifdef FABLE_RETAIL_CCODABUFFERQUEUE_REMOVEBUFFER` / `bool RemoveBuffer(unsigned int);` / `#endif`, before GetSize.
- ppid: 93 includers are the same and 0 DIFF; the 2 run rows DIFF as controls (evidence/PPID_includers.txt).
- No file in the main checkout defines the macro.

## Cut (evidence/CUTS.tsv, REFGRAPH.tsv)
- **Retail callers of 0x00C44270:** 0x00C44320 (in the run) and 0x00C35A60 (not landed).
- **Correction:** the second call site 0x00C35A6C is not in 0x00C35A10. That function ends at 0x00C35A5D: 77 bytes, `ret 10h`, int3 padding.
- **Bindings:** the one binding on it is respelt.

## reloc_bindings lines (TABLE_CHANGES.tsv)
| action | symbol | target | witness |
|---|---|---|---|
| delete | ?DequeueItem@CircularQueue@@QAE_NK@Z | 00c44270 | 00c44320 |
| add | ?RemoveBuffer@CCodaBufferQueue@@QAE_NI@Z | 00c44270 | 00c44320 |

Not changed, flagged (FLAGS.tsv): `?Release@CItem@@QAEXXZ 00c3c5f0 00c44270`.
- It is stale at HEAD. 00c44270 emits `?Release@CReferenceLease@@QAEXXZ`, before and after.
- The witness control reports it NOT_REPRODUCED.
- 0x00C3C5F0 carries three binding spellings (CItem / CReferenceLease / CSoundBuffer).

## Gates
- **Grades:** new ns / st RELOCATION_MATCH x2, PASS.
  - The after state (queue + rmbuf tables and rows applied) is the same. Its STANDIN_LEAF warnings come from cbf7f3fdea's catalog Module
    (CircularQueue). At HEAD, 00c44320's catalog is already CCodaBufferQueue::Advance, and relabel.tsv clears 00c44270's.
- **Objects:** relsym 0 problems. pk_all nothing gained. symeq none. purity genuine x2. passchk OK (both tests unchanged and print the patterns).
- **Tracker:** queue v queue+rmbuf give identical move lists, so there is no move and EXPECTED_MOVES.tsv is header only.
- **Re-witness:** 0 missing of 7 rows.
- **land_check:** pre stops at the open claim. lcrest: holds OK and results OK. stale FAILs only on 00c44320 against cbf7f3fdea (see above).
