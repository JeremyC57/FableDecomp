# run queue (agent NFB19, 2026-12-09): the CCodaBufferQueue / CCodaSource queue definers take their GameCODA SDK selves, with their 3 binder ports (PRIORITY nfb6)

6 rows, all ACCEPT, MATCH / RELOCATION_MATCH + test PASS, strict headers + strict leaf and non-strict. FABLE_ROOT wt_BEH69 at cbf7f3fdea.
This is the queue half (cut Q) of NFB18's "bufdef+queue" group; see the stage README. Land after bufdef (the two cuts share no row).

## Self respells (3 definers)
| address | was | now (one-source:gamecoda-sdk) | header |
|---|---|---|---|
| 00c44320 | ?DequeueNext@CircularQueue@@QAEKXZ | ?Advance@CCodaBufferQueue@@QAEIXZ | engine/CCodaBufferQueue.h, existing opt-ins |
| 00c35d10 | ?GetCurrentEntry@CEntryTable_00c35d10@@QBEPAUCEntry_00c35d10@@XZ | ?GetPlayBuffer@CCodaBufferQueue@@QBEPAVCSalBuffer@@XZ | engine/CCodaBufferQueue.h, NEW add-only opt-in FABLE_RETAIL_CCODABUFFERQUEUE_GETPLAYBUFFER |
| 00c432f0 | ?ReportQueueInfo@CAudioObject@@QAEXXZ | ?QueueCallback@CCodaSource@@QAEXXZ | engine/CCodaSource.h, existing opt-ins |
- DESCRIPTIVE_NAMES.tsv: 3 lines (one-source:gamecoda-sdk). 2 REPLACE the style lines by address (00c44320, 00c432f0); 00c35d10's is added.
- SELF_SYMBOLS.tsv: 3 lines; 00c44320 and 00c432f0 have no self_symbols line at HEAD, so they are inserted.
- relabel.tsv: 3 lines (catalog class / method).
- Advance keeps its call to 0x00C44270 on the landed stand-in (`reinterpret_cast<CircularQueue*>(this)->DequeueItem(m_nPlay)`): the SDK's
  RemoveBuffer is not proven for 0x00C44270 (its body calls 0x00C3C5F0, the SDK calls CCodaRefCounter::DecRefCount on +0xC). Held: HELD.tsv,
  RULINGS_NEEDED R-NFB19-1, evidence at ../../evidence/R-NFB19-1_removebuffer.txt.
- QueueCallback keeps its queue-info read on the landed stand-in 0x00C442F0 through a cast.
- 00c432f0's test is respelt to the catalog pattern `00c432f0_TEST PASS` and calls the new self; the other two tests are HEAD's mirrors.
- 00c35d10 gains two NOADDR pick-any COMDATs (?GetSize@CCodaBufferQueue@@QBEIXZ, ?IsCreated@CCodaBufferQueue@@QBE_NXZ: the header inlines its
  body uses). pk_all: no NEQ. They have no retail table address and are not bound.

## Header opt-in (HEADERS/engine/CCodaBufferQueue.h, add-only)
Inside the existing `#ifndef FABLE_RETAIL_CCODASOURCE_EAX` block, the inline `GetPlayBuffer()` becomes a declaration only under the new
macro `FABLE_RETAIL_CCODABUFFERQUEUE_GETPLAYBUFFER` (retail has an out-of-line copy at 0x00C35D10); `#else` is the unchanged inline.
ppid (clang -E -P of every landed includer, with and without the overlay): 93 includers same, 0 DIFF; the controls 00c35d10 / 00c43a10 /
00c5b300 / 00c73050 (the rows that define the macro) DIFF as intended (evidence/PPID_includers.txt). The header in the main checkout equals $W.

## Binder ports (3 rows; each self unchanged, RESULTS col 3 == col 4)
- 0x00C5B300 SetNextPlayBuffer: Advance, GetPlayBuffer, QueueCallback through casts of its stand-in queue / sound; adds
  `#include "engine/CCodaSource.h"` (CSalSwBaseVoice.h includes it only under another macro) and the GETPLAYBUFFER macro.
- 0x00C73050 UpdateStream: Advance, QueueCallback.  0x00C43A10 CAudioObject::Update: QueueCallback.
- evidence/BINDIFF.txt: identical .text bytes (instructions + relocation kinds) v HEAD; symbol sets differ only old -> new definer spelling.

## The cut and its closing proof: evidence/CUTS.tsv, evidence/REFGRAPH.tsv
- **Code references:** every retail code reference to the 3 definers is inside a run row (00c44320 <- 00c5b300 00c73050; 00c35d10 <- 00c5b300;
  00c432f0 <- 00c43a10 00c5b300 00c73050). No .rdata reference.
- **Bindings:** every reloc_bindings line on them is respelt in the run.
- **Old spellings:** no object of the after state emits an old spelling (re-witness: 0 missing).
- **B rows:** none references a definer.

## reloc_bindings lines (TABLE_CHANGES.tsv; every witness is a row of this run)
| action | symbol | target | witness |
|---|---|---|---|
| delete | ?DequeueNext@CircularQueue@@QAEKXZ | 00c44320 | 00c5b300 |
| delete | ?GetCurrentEntry@CircularQueue@@QBEPAVCSoundBuffer@@XZ | 00c35d10 | 00c5b300 |
| delete | ?ReportQueueInfo@CAudioObject@@QAEXXZ | 00c432f0 | 00c43a10 |
| add | ?GetPlayBuffer@CCodaBufferQueue@@QBEPAVCSalBuffer@@XZ | 00c35d10 | 00c5b300 |
| add | ?QueueCallback@CCodaSource@@QAEXXZ | 00c432f0 | 00c43a10 |
| add | ?Advance@CCodaBufferQueue@@QAEIXZ | 00c44320 | 00c5b300 |
Unchanged and still valid: `?DequeueItem@CircularQueue@@QAE_NK@Z 00c44270 00c44320`.

## Gates
- **Grades** (evidence/GRADE_*): new ns / st MATCH x1, RELOCATION_MATCH x5, all PASS; the after state (after2.sh) the same. Only HEAD's own GetDesc
  RELOC_NAME warning on 0x00C5B300 remains.
- **Objects:** relsym 6 objects, 0 problems. pk_all: no NEQ. symeq: no ??_G / ??_E / ??1 (evidence/SYMEQ.txt). purity genuine x6. passchk OK.
- **Tracker** (evidence/TRACKER_MOVES.txt): one move, 00c35d10 split_unknown -> agree_descriptive (EXPECTED_MOVES.tsv).
- **land_check:** pre stops only at the open NFB19 claim (expected); the rest (lcrest) PASS (evidence/land_check_*.txt).
