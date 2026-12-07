# Agent DEF51 (2026-12-07): naming lane after DEF50 (worktree wt_DEF51)

## Status
Runs ready in `runs/` (land_scripted format: README.md, rows.txt, rows/, orig/, head/payload.json, RESULTS.tsv `ACCEPT`, SELF_SYMBOLS.tsv,
EXPECTED_MOVES.tsv, HEADERS/, evidence/; fl also has tests/):

| run | rows | what | moves |
|---|---|---|---|
| q1 | 4 | Q50-1: the implicit ~CSubDefClassBase becomes the header default. Opt-out `FABLE_RETAIL_CSUBDEFCLASSBASE_DECLARED_DTOR`, defined only in 0x00682810 / 0x00603000 / 0x00680050 / 0x007CCF50; listed debt per the coordinator amendment | 0 |
| fl | 2 | 0x0054A480 respelt to `??_GCActionParamFloat@NUISystem@@UAEPAXI@Z` (FableWin, one PDB) on engine/NUISystem_CActionParamFloat.h, with a new add-only inline-dtor opt-in. 0x0054B4B0 defines it, so its Float ??_G copy is EQ at 0x0054A480 | 1 |

**Landing order:** q1 and fl are independent: no fl row reaches CSubDefClassBase.h (checked with clang -E). Suggested order: fl, then q1.
- q1: apply HEADERS/engine/CSubDefClassBase.h together with the 4 rows. Re-run the census delta for includers landed after wt_DEF51
  (q1/README.md gives the commands).
- fl: apply HEADERS/engine/NUISystem_CActionParamFloat.h (add-only) first. The expected move is 0x0054A480 agree_std -> agree_pdb.
- No T3 line, table line, relabel or descriptive_names change in either run.

Held (HELD.tsv):
- the EBOOL respell (held/eb, ready except 2 HEADER_POLICY rows, Q51-3);
- the Q50-2 binding (preconditions open);
- 0x0047E196 and the 4 out-of-line copies;
- 0x005A3E47 / 0x005A79E6;
- the C-pragma objects;
- F49-5;
- 0x004292C0;
- scope 4.

## Q50-1 (run q1)
- **The overlay trap.** `FABLE_HDR_OVERLAY` is not a faithful way to compile "the repo with this header changed". MSVC resolves quoted
  includes against the directories of the open includers before /I and INCLUDE. So a TU that reaches engine/CSubDefClassBase.h through a
  root header (`fable_game.h`, `fable_user_profile.h`, `fable_retail_banks.h`, ... all include `engine/...`) gets the repo copy.
  - The census therefore compiled NEW against a full copy of rebuild/include (25 MB) with the header replaced.
  - Header `__FILE__` strings then differ by path. Pass 2 recompiled every DIFF with HEAD and NEW from one per-worker tree, swapping only
    the header.
  - DEF50's held/q1 census used an overlay, so its "4,199 identical" could under-report (Q51-1).
- **Completeness, two methods.**
  - (1) A textual include closure that over-approximates. Every `#include` in the tree is literal. Edges go by own-directory resolution and
    by path suffix, and the walk covers rebuild/, tools/, lift/, refs/ and share_openfable/. Result: 3,769 catalog sources + 596 tests.
  - (2) `clang -E` line markers over all 111,723 other landed sources and tests: 0 includers. 79 embed a flattened copy, and 2 integration
    tests do not preprocess (their headers are outside the closure).
  - Reconciled with DEF49 (4,224) and DEF50 (4,368) in runs/q1/README.md.
- **Result.** Newly NEQ: 0. 4,080 SAME. 124 alignment-only. 2 sources differ only in `$SG` numbering (pk_all identical). 159 /Od test
  objects changed and all PASS on both sides (catalog PassPattern). The 4 opt-out rows are SAME at one source path.
  - Same-path matters: the anonymous-namespace hash (`?A0x...`) follows the source path, so compiling an edited copy elsewhere reads as a
    leaf diff.
- **hdrcheck2 is vacuous for this header** except under `FABLE_RETAIL_DEF_CLASS_BASE`: every other single macro hits the `#error`
  (same[0](cpp-err)). Pair checks were added (runs/q1/evidence/HDRCHECK2.txt).

## Q50-2 progress (run fl; held/eb)
- 0x0054A480 (Float, /O2) is retail's copy from the NUISystem::CSlider TU. 0x0054B4B0 (CSlider::GetDataFromDef, /O2) with the inline Float
  dtor emits it byte-identically: EQ under `--addrs`, NEQ at HEAD.
  - Census: of the 13 sources that name Float / EBOOL, only 0x0054B4B0 defines the Float ??_G.
  - Of the 74 sources with a local `struct CActionParam`, only the 6 self rows define the unscoped `??_GCActionParam@@UAEPAXI@Z`, each as
    its own leaf. So the respell moves no other object.
- EBOOL (0x0047CEF3, /Os): the 5 landed definers are all /Os TUs. With `FABLE_RETAIL_CACTIONPARAMEBOOL_INLINE_DTOR` each copy reads EQ at
  0x0047CEF3 and nothing else changes. 0x004804DE / 0x004830A1 are HEADER_POLICY under strict (local CTCFishing), so held/eb is not
  handed back as a run (Q51-3).
- The binding was not attempted: the amendment's preconditions (fix the 4 out-of-line copies and 0x0047E196's 2) are open.
  - When it comes: run fl's 0x0054A480 object carries an /O2 `??_GCActionParam@NUISystem@@UAEPAXI@Z` copy. Its disassembly hash is
    identical to 0x0054B4B0's category-C copy.
  - pk_all reports both copies as leafref n / reach n: the leaf stores the ??_7 but does not relocate to the ??_G. Amendment condition 1 may
    therefore exclude them, and likely most category-C copies (Q51-4).
- The Float / EBOOL opt-ins declare the dtor because both PDBs list ~CActionParamFloat / ~CActionParamEBOOL as `public virtual`
  LF_ONEMETHODs, not compiler-generated (unlike ~CSubDefClassBase).

## Header-set check
- engine/CSubDefClassBase.h and engine/NUISystem_CActionParam*.h: the DEF set (BRIEF_DEF50 / DEF51).
- engine/CTCFishing.h (needed for held/eb) is in neither listed set; not edited (Q51-3).

## Gates (per run README and evidence/)
For each run:
- strict grades (HEAD and new);
- relsym and ppcheck;
- pk_all v HEAD (plus `--addrs` simulations);
- vtgate2 + stock vtmi, new v HEAD;
- hdrcheck2 + includer preprocess compare (fl) / the object census (q1);
- R41-1;
- R52-1 links in both orders;
- trkrun;
- the witness stage;
- stock land_check pre (screen OK, stops at the missing DEF51 claim line) + lcrest PASS.

## Process disclosures
- **git:** none. The no-op shim is on PATH only inside trkrun.sh; land_check ran without it.
- **Writes:** only under $A.
- **Processes:** no pkill, no kill. Every background job finished before hand-back (census 11054, the clang sweep 16715).
- **Landing marker:** polled per compile by census51 / trun / census2, and at start by grade_run2 / gates / lnk / wit / lcall / mkrun.
  Not polled: the clang sweep and the read-only tools (F51-5).
- **Evidence:** address + mnemonic only, no byte dumps.
