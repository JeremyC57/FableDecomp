# NF507 landing (2026-11-29): Q1, V5 and P3, 7 rows in 5 units

The hand-back is in `pending/2026-11-29_nf507_handback/`. Rulings R507-1..4 are in BRIEF_NF_BATCH.md. The batch dirs
`2026-11-29_landing_nf507_{v5,p3}/` point here; the re-witness is `2026-11-29_landing_nf507_rewitness/`.

## Landed (land_scripted, 0 held)
- **Q1 (2 units, R507-1):** the Q -> U caller wave.
  - 0x00556200 with its caller 0x005570F0 (CScrollableList / CRedefinerList OnActivate).
  - 0x00852160 with its caller 0x00852FD0 (CScriptModuleFOVZoom / CScriptModuleFOVZoomStayRelative Update). The caller's own self
    moves QAE -> UAE as well (a two-self unit, R507-1).
  - Two table `replace` lines.
- **V5 (2 one-row units):** 0x007888B4 (CTCTrapBase::FrameUpdate) and 0x008728C0 (CStringAndCageBase::Update), each Q -> U, with
  their class-scoped census complete (NF507's 246-row cen_v5small).
- **P3 (1 row, F506-4 pilot):** 0x00687F80 reads CTBaseSingleton<CConsole>::PClass through the header's inline Get. Two table
  `delete` lines and one datum_witnesses line.

## The coordinator's checks
- **Staleness:** every orig/ file and head/payload.json source equals HEAD; NF507's locks are released and its claim is closed.
- **T3:** no T3_PORT_QUEUE line names any row or 0x013CAA40.
- **P3's pick-any Get:** its landed self row 0x00414C90 is in P3's definer link (evidence/link_P3_def.txt: 12 objects, 0 -> 0
  duplicates, the planted copy +1 as stated).
- **pk_all (R502-2)** on the 7 new objects plus the 17 rows of B2, D1, D2 and HP10 that never had the absolute pass (24 objects, 18
  strict-debt). 16 of the 18 have no leaf-referenced NEQ copy. 0x009BCF70 and 0x009BCFC0 (nf506 D2) do:
  `?DeleteData@?$CCountedPointer@VCCodeSectionManager@@@@SIXPAX@Z` against 0x00413300. Their pre-D2 objects carry the same copy.
  This is recorded for a ruling (HOLDS.tsv), and the rows are not reverted here.
- **Tracker** against the dump after HP13 (31,861): exactly the 9 stated moves.
  - Q1: 0x00556200, 0x00852160 and 0x00852FD0 go agree_unverified -> agree_pdb.
  - V5: 0x007888B4 and 0x008728C0 go agree_unverified -> agree_pdb.
  - P3: 0x013CAA40 and 0x00413520 go split_fixable -> agree_pdb; 0x012241C0 and 0x0122A900 go standin -> agree_std.
  - agree_pdb is now 31,868.
- **Re-witness (witness501)** of the 7 rows plus 0x00852E10 (F507-7): 8 RELOCATION_MATCH. The positive control reproduces all 17 table
  lines these rows witness. The derive found 2 missing pairs:
  - `?UpdateAutoGoBehind@CStringAndCageBase@NCameraModes@@ABEXAAVC3DVector@@@Z` at 0x00872110 (witness 0x008728C0, its own self) is
    added;
  - `?GetPItem@CIntelligentPointerThing@@QAEPAVCThing@@XZ` at 0x00A01B50 (witness 0x00852FD0) is a stand-in spelling at an already
    split target, so it is not added. It goes with the CBaseIntelligentPointer stand-in respell.
  
  NF507's third F507-7 line (0x00852E10 -> the new Update at 0x00852FD0) is a vftable store, not a leaf relocation, so the witness
  pass has nothing to add for it.

## self_symbols.tsv (F507-3, R507-4)
- **land_scripted** now replaces each landed row's self_symbols line(s) in place with the symbol and status its own landing grade measured
  (step 4b). These seven are the first rows landed that way: 6 lines replaced, 1 appended.
- **Backfill** for the 28 batches landed since NF504 (`2026-11-29_landing_selfsym_backfill/`): each batch's own recheck log, landed
  rows only, a later batch winning. A row is skipped when:
  - its source changed after the batch landed (the 12 rows the R506-4 pk retro-check reverted);
  - its WINS line shows a demangled short name rather than a mangled symbol.
  
  193 lines are written, every one equal to its row's `// Leaf:` line. Tracker with the backfill: 0 moves.
