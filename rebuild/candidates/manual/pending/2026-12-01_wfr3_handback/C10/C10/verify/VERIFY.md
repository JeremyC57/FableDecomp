# C10 verifier (wfr3), 2026-12-02

Rows: 00ad75d0, 00a85360, 00a85e40, 00a85010. Sandbox verify/work/rsroot (oracles + build_candidates.ps1 copied, rest symlinked), removed after the run.

- vland --recheck-landed HEAD v new, all 4 rows (evidence/vland_*.txt):
  - non-strict: HEAD 4/4 RELOCATION_MATCH; new 4/4 RELOCATION_MATCH PASS. 00ad75d0 warns STANDIN_LEAF until relabel.tsv is applied.
  - strict: HEAD 2/4 (00a85e40 and 00a85010 HEADER_POLICY); new 4/4 PASS. With relabel.tsv applied to the sandbox catalog
    (ps1 Module and auto-re-candidates name), strict new 00ad75d0 is PASS with no warning (vland_st_n_relabel.txt).
- COMDAT selections of my new objects (evidence/comdat_selections.tsv): every definition is Any except
  `?EmitCNavigationLayerCopy@?A0x...@@` in 00a85010 (NoDuplicates, anonymous namespace; the hash differs between builds, so it is unique).
- Callee spellings: the five vector copy constructors are in a PDB set character for character (fablewin all five; egor three).
  `??0CNavigationLayer@CNavQuadTree@@QAE@ABV01@@Z` is fablewin only (tracker pdb_sets fablewin). New std selves follow the landed <T, T> `_Construct` precedent
  (25 landed rows, e.g. CRegion, whose FableWin spelling is also <T, const T&>).
- Census (R522-6): every mangled token and source-level spelling of the 7 deletes appears only in the batch rows. The rows checked were the
  First/Second Copy models, N00a85360, CArrayNodes / CLineListVector / CSwitchableLineVector, and the one-parameter `list` templates naming C2DLineF
  (00a85930, 0051bba0, 00517480, 0051bcd0 plus 00a85e40; the porter compiled those four, with no vector<list>/vector<pair> copy symbol). Headers: none.
- Purity (crawl/purity.classify): genuine on all 4 rows. No __asm, naked, _emit, volatile or pragma.
- T3: the queue lines naming batch rows or relocation targets are nf303 00a80b80, nf303 00ad2730, nf311 00ad26d0, nf313 00a83170 and nf313 00a83a30,
  and all five are in T3_PULL. The line numbers in T3_PULL are stale (917/920/1202/1278/1279 v current 911/914/1191/1267/1268), but prep.py
  falls back to a content match, so each line still resolves uniquely. The nf340 lines name 00ad83d0, which is not a batch row or target.
- HOLDS (pending/2026-11-29_research/HOLDS.tsv), COORDINATION_CLAIMS (open claims) and UNMATCHED_ROWS acctB: no batch row named.
- orig/ equals the repo for all 4 rows (rechecked after the regrade). The headers used are unchanged.
- Gained pick-any v landed NoDuplicates owners outside the batch: `??2@YAPAXIPAX@Z` (new in 00ad75d0) meets landed 00abcc20's non-inline
  placement new (NoDuplicates). HEAD's 00a85360 / 00a85e40 / 00a85010 objects already define it Any, so the pair is pre-existing:
  R-WFM2-DUP debt. No out-of-line landed definitions were found of the COptimisedSubMesh copy ctor, ~COptimisedBone, the CNavigationLayer copy
  ctor (other than 00a85010), ~_List_base<C2DLineF> or clear.
- 00a85010: lands only on C10-R1. RN-WN3A-3 covers `delete new X;` for an implicit default ctor. A placement-copy harness for an implicit
  copy ctor is an extension that has not been ruled. Verified: the leaf is defined, its selection is Any, the harness is in an anonymous
  namespace and is never called, and DEBT C10-D2 names it.
- Fallback if 00a85010 is pulled: HEAD carries the pair (h/00a85e40 `??0CNavigationLayer` Any v h/00a85010 NoDuplicates;
  evidence/comdat_selections.tsv). New 00a85360's Any copy is then R-WFM2-DUP debt, not a new pair. The C04 verifier pulled a new pair
  (HEAD 0 / new 3), which is a different case. The 7 moves do not depend on 00a85010; porter run1, with 3 rows, gave the same 7.
- NF520: the tracker base shows one pdb_spelling for each relocation target (00ad26d0, 00ad2730, 00a80b80, 00a83170, 00a83a30, 00a85b90).
  None is folded.
