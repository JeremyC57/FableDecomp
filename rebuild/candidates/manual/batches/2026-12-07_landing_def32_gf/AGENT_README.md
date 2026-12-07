# runs/gf (DEF32, BRIEF_DEF32 scope 1): 0x013B8AA8 = NUISystem::CMenuEntry::GForceProcessing (protected), one unit of 2 rows + the g_MenuTimer extern removal

| row | self (unchanged) | change |
|---|---|---|
| 0x0041E6D3 (CManager::Action) | ?Action@CManager@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z | respell only: `#define FABLE_RETAIL_CMENUENTRY_GFORCEPROCESSING` (its eight `CMenuEntry::GSetForceProcessing(...)` calls now store `@@1_NA`) |
| 0x0053D200 (CMenuEntry::ProcessEvent) | ?ProcessEvent@CMenuEntry@NUISystem@@UAEXW4EEvent@2@@Z | respell only: the same define + a comment line |

- **Name (landing def31 NAME_FIXES):** 0x013B8AA8 is Ego_d.pdb `?GForceProcessing@CMenuEntry@NUISystem@@1_NA` (protected static bool;
  `ghidra_out/egod_carved_names.tsv` PUB32, one PDB, so no descriptive line; `rebuild/oracles/descriptive_names.tsv` has no line for
  0x013B8AA8). Landed was the public `@@2_NA`. ProcessEvent is a CMenuEntry member; Action stores it only through the inline public
  `GSetForceProcessing` (FableWin.pdb `?GSetForceProcessing@CMenuEntry@NUISystem@@SIX_N@Z`), so the protected access compiles as retail's.
  Each new object's undefined external reads `...@@1_NA` (HEAD's `...@@2_NA`).
- **Header (HEADERS/ + HEADERS.diff), engine/NUISystem_CMenuEntry.h (NUISystem headers are the DEF set; BRIEF_BEH38 names none):**
  1. add-only opt-in `FABLE_RETAIL_CMENUENTRY_GFORCEPROCESSING`: `static bool GForceProcessing;` in the trailing protected section next to
     GLastInputTime; the ACTION block's public declaration is wrapped in `#ifndef FABLE_RETAIL_CMENUENTRY_GFORCEPROCESSING` (kept for
     includers that do not define it; after this run no landed object emits `@@2_NA`, so it can go in a cleanup, RULINGS_NEEDED R32-1).
  2. the one sanctioned non-add-only change: DEF30's unused `extern double g_MenuTimer;` block (under GOFORWARD_BACKWARDS) removed.
  hdrcheck2 (evidence/HDRCHECK2.txt): default and every existing macro `=same` except GOFORWARD_BACKWARDS `=DIFF` (the extern removal,
  sanctioned); the new macro DIFF. The AT(90) assert needed no re-pin (pin_asserts 0).
- **Includer proof (evidence/OBJINCLUDERS.txt, PPINCLUDERS.txt):** all 52 landed includers of the header (closure = the header itself)
  compiled from their HEAD sources with the worktree headers and with HEADERS/ first, objects compared with coordinator/objeq.sh: 51
  SYMS_EQUAL SECTIONS_EQUAL; 0x0053D200 (HEAD source) differs only in local-label numbering ($L, one declaration fewer) and the object path
  string, its `objdump -dr` with $L normalised and section bytes are identical. Preprocess: 3 includers differ (0x0053D200 / 0x0053D720 /
  0x0053DDD0, the GOFORWARD_BACKWARDS rows: the extern line), the 49 others and the one includer test (0x00625AF0) identical. Object census:
  only HEAD 0x0041E6D3 / 0x0053D200 emit any GForceProcessing symbol; none emits g_MenuTimer.
- **Grades (evidence/grade_*):** 0x0053D200 strict headers + leaf RELOCATION_MATCH PASS (HEAD the same). 0x0041E6D3 non-strict
  RELOCATION_MATCH PASS; strict HEADER_POLICY exactly as HEAD (its row-local models; HEAD debt untouched); its 60 warnings identical to HEAD's.
- pk_all v HEAD (evidence/PK.txt): 0x0053D200 0 NEQ; 0x0041E6D3 32 NEQ (22 leaf-referenced) at HEAD and new, newonly 0 / headonly 0.
  relsym (4 problems) and vtgate / vtgate2 (GATE2 BAD, 3 unbound CAnimFilter slots) identical to HEAD (RELSYM_head.txt, VTGATE*_head.txt).
  ppcheck same x2. Tests unchanged (self-contained models, no header).
- **TABLE_CHANGES:** add `?GForceProcessing@CMenuEntry@NUISystem@@1_NA` 013b8aa8, delete `@@2_NA` (witness 0x0041E6D3 for both).
  `rebuild/oracles/data_vas.tsv` still names 0x013B8AA8 `?g_IgnoreInputDelay@NUISystem@@3_NA` (derived file).
- **EXPECTED_MOVES (gen/trkruns.sh gf v the worktree):** 1 move, 0x013B8AA8 agree_unverified -> agree_pdb.
- land_check pre: evidence/land_check_pre.txt (stops at the claim check) + land_check_rest.txt (PASS after the claim check). Catalog
  flags (0x0041E6D3 keeps its catalog /GS; no FLAGS.tsv). No derived slot lines, no relabel.
