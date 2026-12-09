# NFB23 hand-back (2026-12-09) -- SalSw wave steps 04-06, base main 473921bdeb (wt_BEH69)

Four runs, 14 row sources re-authored or ported (3 + 2 + 4 + 5: 13 rows plus the held ctor 0x00C5B1A0, calls only; one test file besides), all gates passed on each run
(grade head / new ns + strict, relsym, pk, tracker, witness, sandbox grade, purity, passchk, land_check, ppid for header runs).
No git was used; nothing outside $A was written.

| run | rows (old -> new self) | table | headers | descriptive |
|---|---|---|---|---|
| swleaf | 00c5b0f0 RenderBlock@CSoftwareVoice -> Mix@CSalSwBaseVoice; 00c5a6b0 StoreConstant_00c5a6b0 -> StartRunOut@CSalSwBaseVoice; 00c5b250 StartSound@CSoftwareVoice -> PlayQueue@CSalSwBaseVoice | 1 delete | none | 4 (2 replace style, 2 new) |
| bvleaf | 00c59720 Play@CCodaVoice -> PlayBuffer@CSalBaseVoice; 00c59820 GetEAXProperty@CCodaVoice -> EAXGet@CSalBaseVoice | 1 add | none | 2 (both replace style) |
| bufsz | 00c5ceb0 Reset@CAudioRingBuffer -> Validate@CSalSwBuffer; 00c5ce60 SetCapacity -> SetSize@CSalSwBuffer; 00c5a3c0 SizeRing@CSoftwareVoice -> UpdatePlayBuffer@CSalSwBaseVoice; 00c5a250 binder port | 2 delete, 2 add | CSalSwBuffer.h FABLE_RETAIL_CSALSWBUFFER_VALIDATE_SETSIZE (ppid 93 same, 4 control DIFF) | 3 (2 replace style, 1 new) |
| create | 00c5ce00 Init@CAudioRingBuffer -> Create@CSalSwBuffer; 00c5a2e0 SetBuffer@CSoftwareVoice -> SetPlayBuffer@CSalSwBaseVoice; 00c5c290 OpenScratchStream -> InitPlay@CSalSw2DVoice; ports 00c556e0 (+ test), 00c5b1a0 (calls only, stays held) | 3 delete, 2 add | CSalSwBuffer.h FABLE_RETAIL_CSALSWBUFFER_CREATE, CSalSw2DVoice.h FABLE_RETAIL_CSALSW2D_INITPLAY (ppid 93 same, 5 control DIFF) | 4 (2 replace style, 2 new) |

HAND_TABLE_CHANGES is empty in every run. Landing order: swleaf, bvleaf free; bufsz before create.
Full mangled names, T3_PULL and per-run evidence: runs/<run>/README.md and its TSVs. All moves: runs/EXPECTED_MOVES_ALL.tsv.

## reloc_bindings lines removed or added (for the B log)
- swleaf: - `?ScheduleSound@CSoftwareVoice@@QAEXPAVCAudioObject@@_J@Z 00c5acb0` (witness 00c5b250)
- bvleaf: + `?GetVoiceProperty@CEAXManager@@QAEJKPAXKPAUCEAXVoice@@@Z 00c4e380` (witness 00c59820; pre-existing gap)
- bufsz: - `?Reset@CAudioRingBuffer@@QAEXXZ 00c5ceb0`, - `?SetCapacity@CAudioRingBuffer@@QAEXK_N@Z 00c5ce60`;
  + `?Validate@CSalSwBuffer@@QAEXXZ 00c5ceb0`, + `?SetSize@CSalSwBuffer@@QAEXI_N@Z 00c5ce60`
- create: - `?Init@CAudioRingBuffer@@QAEXPAEKKKKK@Z 00c5ce00`, - `?Open@CAudioStream_00c5c290@@QAEXPAEKJKPAX1@Z 00c5ce00`,
  - `?g_audioScratch@@3PAEA 0143bfa8`; + `?Create@CSalSwBuffer@@QAEXPAXIIIII@Z 00c5ce00`, + `?m_asFrameBuffer@CSalSw2DVoice@@0PAFA 0143bfa8`

## Rulings that touch a land-ready run (RULINGS_NEEDED.tsv)
- R-NFB23-1 (decide before landing swleaf's descriptive lines): Mix 0x00C5B0F0 (116 v SDK 119 bytes) and CalcParams 0x00C5ACB0
  (653 v 662) have the SDK instruction sequence but not the SDK length, so they fail the brief's "same length" test literally; the
  run ships basis `one-source:gamecoda-sdk`. If ruled the other way, swap the basis field of those two lines to
  `slot-position (SDK 2.10 fork; body differs)` (the note text stays true; no row or table change).
- R-NFB23-2: if the line for the non-run address 0x00C5ACB0 is rejected, its move is split_unknown -> agree_unverified instead of
  agree_descriptive (runs/EXPECTED_MOVES_ALL.tsv lists agree_descriptive).
- The data line 0143bfa8 (run create) needs no ruling: it replaces an existing style data line for the same address, and the SDK
  InitPlay has the same relocation with the same addend.
Root DESCRIPTIVE_NAMES.tsv is the four per-run files concatenated with a fifth column `run`; the per-run files have the oracle's
four columns.

## B's rows (read-only users)
Regraded on the tree with all four runs stacked: 0x00C5B7C0 RELOCATION_MATCH PASS, 0x00C724F0 MATCH PASS, 0x00C71E10 / 0x00C71E90
RELOCATION_MATCH PASS, ns + strict, identical to head (evidence/B_regrade/). No B source was touched.

## Verified v inferred
Verified (measured in this session): every row's grade; the SDK comparisons in evidence/SDKCMP2_survey.txt (COFF + capstone);
the slot state in evidence/SLOT_STATE_after_nfb23.tsv; the B regrade; tracker moves on the stacked tree
(runs/create/evidence/TRACKER_MOVES_stacked_on_bufsz.txt).
Inferred: that cuts 1-3 in stage/README.md close without the destructors (from x/refgraph.tsv, not built); that the remaining
header opt-ins in HELD.tsv suffice for the ctor unit (not compiled); F-NFB23-3 (source grep only).

## Not started
InitParams cut, Create pair, InitQueue cut, Release / dtor / ctor unit, 0x00C59BA0 / 0x00C6B9A0 respells, binder ports
0x00C3F600 / 0x00C3F760 / 0x00C555E0, F-NFB22-3 as a unit, six of seven F-NFB22-1 rows, the g_OpenAL family, slot 19.
0x00C5ACB0 itself was not re-authored (it only lost its second spelling). See HELD.tsv, FLAGS.tsv, DEBT.tsv, RULINGS_NEEDED.tsv.

## Disk
$A is about 4 MB; sandboxes and object trees are deleted.
