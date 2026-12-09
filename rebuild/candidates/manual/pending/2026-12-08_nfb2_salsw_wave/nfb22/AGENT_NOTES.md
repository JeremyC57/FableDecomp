# NFB22 notes (account A naming / re-port worker, 2026-12-09)

Brief: rebuild/candidates/manual/pending/2026-12-06_alloc_factories/BRIEF_NFB22.md. Base: wt_BEH69, read-only, first at 17df27b49b (run flipa),
then moved by main to 77221f97a0 (runs flipb, srcv, cur). orig/ and head/payload.json of every run equal main at hand-back.

## Runs (10 rows; landing order flipa, then flipb / srcv / cur in any order: they share no row and no table line)
| run | rows | state | what |
|---|---|---|---|
| flipa | 2 | LANDED by main (453be0d537) | step 03 sub-run 2a: 0x00C5AF50 / 0x00C5B480 from g_mixRing / g_monoRing to CSalSwBaseVoice::m_ProcessBuffer / m_FormatBuffer; selves unchanged; HAND rewitness of g_mixRing to 00c5a2a0 |
| flipb | 4 | handed back; on main when I last looked (row sources and self table equal mine) | step 03 sub-run 2b: 0x00C5A2A0 -> InitPlay@CSalSwBaseVoice, 0x00C5A5B0 -> ConvertFormat@CSalSwBaseVoice, 0x00C59860 -> InitPlay@CSalBaseVoice, binder port 0x00C5C290; HAND rewitness of g_mixRing / g_monoRing to 00c5b1a0 |
| srcv | 2 | handed back; on main when I last looked | 0x00C5B030 -> ConvertSampleRate@CSalSwBaseVoice + its caller 0x00C5B480 (binder port) |
| cur | 2 | handed back; on main when I last looked | step 04 leaf slots: 0x00C5A250 -> SetPlayCursor@CSalSwBaseVoice (slot 14), 0x00C3F510 -> GetPlayCursor@CSalSwBaseVoice (slot 13); no table change |

No header change in any run (existing opt-ins only), so no HEADERS/ and no ppid. No T3 line resolved or set aside. Tests unchanged everywhere.

## Held
- **0x00C5B1A0** (the ctor, + funclets 012162F0 / 012162F8, statics 0x0143C5C0 / 0x0143CBC0): HELD.tsv, with the closure list. It emits the
  voice vftable, and of the 21 CSalSwBaseVoice symbols its vftable emitter references, 14 had no landed self at the probe; flipb and cur bound 4 (InitPlay, ConvertFormat, GetPlayCursor, SetPlayCursor), so 10 remain (dtor, ??_G, Create, Release, PlayQueue, Update, SetPlayBuffer, InitParams, Mix, StartRunOut), plus 22 at the CSalBaseVoice / CSalVoice level (evidence/CTOR_00c5b1a0_vftable_slot_symbols.txt), so it waits
  on steps 04-06. D-NFB20-2 (the funclets' member classes) stays with it. After flipb it is the only emitter of g_mixRing / g_monoRing.

## Not done
- Steps 04-06 beyond run cur, 0x00C5ACB0, the g_OpenAL family, slot 19. The regenerated closure oracle is x/refgraph.tsv + x/cuts.tsv
  (17df27b49b); stage/README.md lists the cuts that close alone and what each needs.

## B regrade (read-only, at main 77221f97a0; evidence/B_regrade/)
- 0x00C5B7C0 RELOCATION_MATCH PASS and 0x00C724F0 MATCH PASS, non-strict and strict; the only warning is the accepted GetDesc alias.
- pk of both HEAD objects is identical against main and against main + the adds of flipb / srcv (1 EQ + 27 NOADDR; 1 NOADDR), 0 NEQ.
- B's m_ProcessBuffer reference is bound (run stat); its ProcessSilence / ProcessSamples callees keep their selves.

## Root files
- FLAGS.tsv F-NFB22-1..3; DEBT.tsv D-NFB22-1; HELD.tsv (the ctor); DESCRIPTIVE_NAMES.tsv (6 lines, 4 of them replace style lines);
  runs/EXPECTED_MOVES_ALL.tsv (2 moves). RULINGS_NEEDED / NAME_FIXES / HEADER_REQUESTS / FOLD_LIST_ADDS: empty.

## reloc_bindings lines deleted or respelt (for the B log)
- flipa: rewitness ?g_mixRing 0143bf68 (00c5af50 -> 00c5a2a0).
- flipb: delete ?Prepare@CAudioDevice_00c5c290@@QAEXXZ 00c5a2a0; delete ?Reset@CCodaVoice@@UAEXXZ 00c59860; rewitness ?g_mixRing 0143bf68 and
  ?g_monoRing 0143bf88 to 00c5b1a0.
- srcv: delete ?Resample@CSoftwareVoice@@QAEXPAVCAudioRingBuffer@@0KK@Z 00c5b030.
- cur: none.

## Checks added after the runs were handed back
- **Retired spellings in out-of-run objects** (evidence/OLD_SPELLING_SWEEP.txt): nm of the HEAD objects of 15 rows (every row that declares
  one of the seven old method names in a voice class, plus the ctor / dtor / vftable-emitter rows 0x00C5B1A0, 0x00C3F490, 0x00C3F600,
  0x00C3F760, 0x00C555E0, 0x00C72600) shows none of the seven retired spellings. B's two objects have none either (evidence/B_regrade/undef_*).
- **SDK body comparison of the six respelt selves** (evidence/SDKCMP_six.txt; the descriptive notes of the runs were written from nm only):
  0x00C59860 is byte-identical to the SDK COMDAT (25 bytes). 0x00C5A2A0 (49), 0x00C5B030 (186), 0x00C5A250 (72) and 0x00C3F510 (62) have the
  SDK length with 3 to 5 differing bytes, which sit at member displacements (the native layout: six-channel history). 0x00C5A5B0 is a
  native fork: the SDK body is 235 bytes, retail's 250. Corrected note wording for the six lines: DESCRIPTIVE_NAMES_NOTE_FIXES.tsv.
- **B regrade with the stage overlay** (HOV = stage/HEADERS): the same grades (evidence/B_regrade/GRADE_head_overlay_*.txt).
- **Cleanup not done:** a safety check refused my cleanup command, so x/ still holds about 287 MB of tracker / witness / after sandboxes
  (x/trk_*, x/wit_*, x/after_*). They can be deleted; I did not retry.

## Tool notes
- tools/fullrun.sh <run> <addrs> (refresh orig / head from $W, grade, relsym, pk, allgates); tools/allgates.sh; tools/dnafter.py <run> builds
  the descriptive_names after-file trkrun3 needs (without it a respelt SDK self reads agree_unverified instead of agree_descriptive).
- mkrun_payload reads `// Leaf:`; a row with no Leaf line grades strict LEAF_MISMATCH on the catalog leaf (0x00C5C290 at HEAD).
- A local that caches `m_pcBuffer` across two calls costs a byte in 0x00C3F510: retail reloads the member for the second call.
