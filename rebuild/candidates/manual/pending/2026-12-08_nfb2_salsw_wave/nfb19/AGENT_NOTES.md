# Agent NFB19 (2026-12-09): PRIORITY nfb6, the SalSw wave after NFB18 (FABLE_ROOT wt_BEH69 at cbf7f3fdea, read-only)

## Count: 24 rows handed back over 5 runs, all LANDED by main (HEAD 998c92eac3): slot36 2, bufdef 12 (4 definers + 8 binder ports), queue 6 (3 + 3; nfb19c), setplay 2 (1 + 1), rmbuf 2 (1 + the Advance 0x00C44320 re-port; 0x00C44320 is counted in queue and rmbuf, so 23 distinct addresses)

## Landing order
1. runs/slot36 (independent: no code reference, no binding, leaf bodies; no header). Applies DESCRIPTIVE_NAMES.tsv (2 lines, basis
   `slot-position (SDK 2.10 fork; body differs)`, R-NFB18-1) and relabel.tsv; SELF_SYMBOLS.tsv inserts a self_symbols line for 0x00C3F460.

2. runs/bufdef (independent of slot36; shares no row with the later queue / setplay cuts). Applies DESCRIPTIVE_NAMES.tsv (4 lines, REPLACE
   style lines by address), relabel.tsv, SELF_SYMBOLS.tsv (4; inserts 0x00C5CEA0) and TABLE_CHANGES.tsv (4 delete + 4 add).

3. runs/queue (after bufdef; shares no row with it or with setplay). Applies HEADERS/engine/CCodaBufferQueue.h (add-only opt-in), DESCRIPTIVE_NAMES.tsv
   (3 lines, REPLACE by address), relabel.tsv, SELF_SYMBOLS.tsv (3; inserts 0x00C44320 and 0x00C432F0), TABLE_CHANGES.tsv (3 delete + 3 add) and
   EXPECTED_MOVES.tsv (00c35d10 split_unknown -> agree_descriptive). 0x00C44270 was held for R-NFB19-1, now accepted: see run 5. 0x00C35A10 is not a caller of 0x00C44270.

4. runs/setplay (independent of the others; no header). Applies DESCRIPTIVE_NAMES.tsv (1 line, ADDED), relabel.tsv, SELF_SYMBOLS.tsv (1, replaces),
   TABLE_CHANGES.tsv (1 delete + 1 add) and EXPECTED_MOVES.tsv (00c59880 split_unknown -> agree_descriptive). Removes the [STAGED] line
   for 00c59880 from the wave's stage/DESCRIPTIVE_NAMES_STAGED.tsv.

5. runs/rmbuf (after queue: stacked on HEAD 4c87f8351c). Applies HEADERS/engine/CCodaBufferQueue.h (add-only opt-in), DESCRIPTIVE_NAMES.tsv (1 line,
   REPLACE), relabel.tsv, SELF_SYMBOLS.tsv (1, replaces), TABLE_CHANGES.tsv (1 delete + 1 add, plus the stale ?Release@CItem@@QAEXXZ 00c3c5f0 00c44270 delete that main also made at landing). No tracker move.

## reloc_bindings lines deleted or respelt
- slot36: none.
- bufdef (respelt, all witnesses in the run): delete ?CommitWrite@CAudioRingBuffer@@QAEXK@Z 00c5cf00 00c5a5b0, ?CommitRead@CAudioRingBuffer@@QAEXK@Z
  00c5cf20 00c5b030, ?ClearChannel@CAudioRingBuffer@@QAEXKK@Z 00c5cfd0 00c5b480, ?Flush@CAudioRingBuffer@@QAEXXZ 00c5cea0 00c5a2a0; add
  ?Invalidate@CSalSwBuffer@@QAEXXZ 00c5cea0 00c5a2a0, ?Add@CSalSwBuffer@@QAEXI@Z 00c5cf00 00c5a5b0, ?Remove@CSalSwBuffer@@QAEXI@Z 00c5cf20 00c54f30,
  ?ZeroChannel@CSalSwBuffer@@QAEXII@Z 00c5cfd0 00c5b480.
- queue (respelt, all witnesses in the run): delete ?DequeueNext@CircularQueue@@QAEKXZ 00c44320 00c5b300,
  ?GetCurrentEntry@CircularQueue@@QBEPAVCSoundBuffer@@XZ 00c35d10 00c5b300, ?ReportQueueInfo@CAudioObject@@QAEXXZ 00c432f0 00c43a10; add
  ?GetPlayBuffer@CCodaBufferQueue@@QBEPAVCSalBuffer@@XZ 00c35d10 00c5b300, ?QueueCallback@CCodaSource@@QAEXXZ 00c432f0 00c43a10,
  ?Advance@CCodaBufferQueue@@QAEIXZ 00c44320 00c5b300. Kept: ?DequeueItem@CircularQueue@@QAE_NK@Z 00c44270 00c44320.
- setplay (respelt, witness in the run): delete ?SetBuffer@CCodaVoice@@UAEXPAVCSoundBuffer@@_N@Z 00c59880 00c5a2e0; add
  ?SetPlayBuffer@CSalBaseVoice@@MAEXABVCSalBuffer@@_N@Z 00c59880 00c5a2e0.
- rmbuf (respelt, witness in the run): delete ?DequeueItem@CircularQueue@@QAE_NK@Z 00c44270 00c44320; add ?RemoveBuffer@CCodaBufferQueue@@QAE_NI@Z
  00c44270 00c44320. Flagged, not changed: ?Release@CItem@@QAEXXZ 00c3c5f0 00c44270 (stale at HEAD; FLAGS.tsv).
## Header opt-ins added
- queue: engine/CCodaBufferQueue.h, macro FABLE_RETAIL_CCODABUFFERQUEUE_GETPLAYBUFFER (GetPlayBuffer declared out of line; else the unchanged
  inline). ppid: 93 includers same, 0 DIFF.
- rmbuf: engine/CCodaBufferQueue.h, macro FABLE_RETAIL_CCODABUFFERQUEUE_REMOVEBUFFER (declares RemoveBuffer). ppid: 93 includers same, 0 DIFF.

## Held / open
- 0x00C3E4C0: the R-NFB4-4 probe stopped at the ruling's stop condition. R-NFB19-2 was then ACCEPTED by main and closes R-NFB2-3. Run e4c0 was
  not started: it is 0x00C3E4C0 + 7 referencers, 4 of them funclets of step 03's voice ctor / dtor parents. Plan in stage/README.md.
- Done: the read-only regrade of B's 0x00C5B7C0 / 0x00C724F0 at HEAD 998c92eac3 (evidence/B_regrade/: RELOCATION_MATCH / MATCH PASS, strict + non-strict, with and without the stage overlay; only the accepted GetDesc alias warning remains).
- Not reached: step 03 (statics + forced flips + ctors), steps 04-06, 0x00C5ACB0, the g_OpenAL family, slot 19.
