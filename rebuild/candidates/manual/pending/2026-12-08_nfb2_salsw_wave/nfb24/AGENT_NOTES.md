# NFB24 hand-back (2026-12-09) -- SalSw wave toward the ctor unit, base main d6fee8e495 (wt_BEH69)

Three runs, 11 row sources re-authored or ported (3 + 5 + 3) and two tests, all gates passed on each run (grade head / new ns + strict,
relsym, pk, tracker, witness, after-sandbox grade, purity, passchk, land_check, ppid for the header runs). No git was used; nothing
outside $A was written. Scope item 4 (the Release / destructor / ctor unit) is HELD with a compiled probe of its six core bodies.

| run | rows (old -> new self) | table | headers | descriptive |
|---|---|---|---|---|
| initp | 00c5bd00 SetParameters@CSoftwareVoice -> InitParams@CSalSwBaseVoice; 00c551d0 Start@CAudioSource -> InitParams@CSalSw3DVoice; 00c5c2d0 SetParameters@CSoftwareStreamVoice -> InitParams@CSalSw2DVoice | 3 delete, 1 add | CSalSw2DVoice.h FABLE_RETAIL_CSALSW2D_INITPARAMS; CSalIIRFilter.h FABLE_RETAIL_CSALIIRFILTER_INLINE_CLEAR (ppid 42 same, 2 control DIFF) | 4 (2 replace style, 2 new; 00c5a9d0 is not a row, R-NFB23-2) |
| createp | 00c5a1d0 Initialise@CVtable_012B5C60 -> Create@CSalSwBaseVoice; 00c596e0 Initialise@CVtable_012B5C10 -> Create@CSalBaseVoice; 00c5c1b0 Setup@CSoftwareStreamVoice -> Create@CSalSw2DVoice; binder ports 00c556e0 (+ test), 00c72930; test 00c5a1d0 rewritten | 2 delete, 2 add | CSalSw2DVoice.h FABLE_RETAIL_CSALSW2D_CREATE; CCodaSource.h FABLE_RETAIL_CCODASOURCE_SALBASEVOICE_FRIEND (ppid 113 same, 2 control DIFF) | 3 new (1 one-source, 2 slot-position) |
| initq | 00c59bc0 BeginSound@CAudioSource -> InitQueue@CSalBaseVoice; binder ports 00c5b250, 00c72fe0 | 1 delete, 1 add | none | 1 (replaces style) |

HAND_TABLE_CHANGES and T3_PULL are empty in every run. **Landing order:** initp before createp (createp's CSalSw2DVoice.h carries
initp's block; no shared row); initq is independent. Full names and evidence: runs/<run>/README.md. Moves: runs/EXPECTED_MOVES_ALL.tsv.

## reloc_bindings lines removed or added (for the B log)
- initp: - `?Configure@CAudioSource@@QAEKPAUCSoundDesc@@PAUCPlayParams@@@Z 00c5bd00`, - `?SetParameters@CSoftwareVoice@@UAEKPAVCCodaBuffer@@PBUSVoiceDesc@@@Z 00c5bd00`,
  - `?SetModulation@CCodaVoice@@QAEXPBUSModulationParams@@@Z 00c5a9d0`; + `?InitParams@CSalSwBaseVoice@@MAEIPBVCCodaSource@@ABUCODASOURCE@@@Z 00c5bd00`
- createp: - `?Setup@CSoftwareVoice_00c5a1d0@@UAEJPAUCVoiceDesc_00c556e0@@@Z 00c5a1d0`, - `?Initialise@CVtable_012B5C10@@UAEJPAVCAudioObject@@@Z 00c596e0`;
  + `?Create@CSalSwBaseVoice@@UAEHPBVCCodaSource@@@Z 00c5a1d0`, + `?Create@CSalBaseVoice@@UAEHPBVCCodaSource@@@Z 00c596e0`
- initq: - `?BeginSound@CAudioSource@@QAEXPAVCAudioObject@@@Z 00c59bc0`; + `?InitQueue@CSalBaseVoice@@IAEXPAVCCodaSource@@@Z 00c59bc0`

## Rulings (RULINGS_NEEDED.tsv)
- R-NFB24-1 ANSWERED (a): 0x00C72600 is A's landed row; the ctor unit may port it calls-only.
- R-NFB24-2 OPEN: basis of 0x00C5C1B0 (shipped as slot-position; only the basis field would change).
- R-NFB24-3 OPEN: where the destructors' release-test expression lives (ctor unit).
- R-NFB24-4 OPEN: the CCodaSource friend opt-in of run createp.

## B's rows (read-only users)
Regraded on the tree with initp + createp + initq stacked: 0x00C5B7C0 RELOCATION_MATCH PASS, 0x00C724F0 MATCH PASS, 0x00C71E10 /
0x00C71E90 RELOCATION_MATCH PASS, ns + strict, identical to head (evidence/B_regrade/). No B source was touched.

## Verified v inferred
Verified (measured in this session): every row's grade and gate; the SDK comparisons in each run's evidence/SDKCMP.txt; the caller
sets (raw scan of the retail PE); the tracker moves on the stacked tree (runs/createp/evidence/TRACKER_MOVES_stacked_on_initp.txt);
the B regrade; evidence/CTOR_PROBE.txt (six core bodies MATCH, both vftables' slot symbols); that 0x00C72930 / 0x00C72FE0 / 0x00C72600 /
0x00C4CF20 and its eight callers are landed rows absent from UNMATCHED_ROWS.tsv.
Inferred: that the ctor unit closes with the row list in HELD.tsv (from the caller scan and the bindings table, not built; the
binder rows, the funclets, the two ??_G rows and ??0CSalSwFilter were not compiled); that 0x00C564B0 / 0x00C56850 / 0x00C568E0 are
the OpenAL voice destructors (from NFB23's closure note, not re-read); the friend access path of R-NFB24-4; that the F-NFB24-1 cut
closes as described (bindings and caller scan only; the SDK bodies of 0x00C59C60 / 0x00C59890 were not compared).

## Not started
The ctor unit as a run (HELD.tsv) and its prerequisite 0x00C4CF20 cut (F-NFB24-2); F-NFB24-1; F-NFB22-3; the rest of F-NFB22-1 /
F-NFB23-3; F-NFB23-2 / -4; 0x00C5ACB0's own re-author; the g_OpenAL family (incl. the respell of 0x00C72930 / 0x00C72FE0, D-NFB24-2);
slot 19.

## Disk
$A is about 3.5 MB; sandboxes, object trees and probes are deleted.

## Update 2026-12-09 (after the coordinator moved wt_BEH69 to main 8474f9f4e0; initp / createp / initq landed)

- **Run objctor (land-ready):** 0x00C4CF20 -> `??0CCodaObject@@QAE@XZ` (SDK Object.obj COMDAT byte-identical) with seven callers ported
  calls-only (00c3c590 00c3ce50 00c3cea0 00c3dcd0 00c3dde0 00c42d60 00c59ba0). Header opt-in `FABLE_RETAIL_CCODAOBJECT_CTOR`
  (engine/CCodaObject.h). T3 nf348x pulled (stale line at 0x00C59BA0). See runs/objctor/README.md.
- **0x00C596A0 left out** (coordinator hold nf370): it is `??0CSalVoice@@QAE@XZ` (F-NFB24-6); R-NFB24-5 asks about held rows.
- **The Release / destructor / ctor unit is still HELD** (HELD.tsv, evidence/CTOR_PROBE.txt with appended notes): not started as a run.
- Advisor sweep: evidence/OLD_SPELLING_SWEEP.txt (no retired spelling is still called; F-NFB24-9); the landed note of 0x00C5A9D0
  names the wrong container for call site 0x00C5B449 (F-NFB24-8).
- One slip to record: a read-only `git log -1` was run once in wt_BEH69 (to read the HEAD hash); nothing was written.
