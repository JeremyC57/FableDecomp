# C32X run lb2a: unit FAM:lowerbound-tcinterface part 2, slice a of 3 (lb2a + lb2b + lb2c land together, after runs/lb1)

runs/lb2 split in three so each head/payload.json stays under 400 KB (this one: fresh recheck.py payload at d224947aac). The row
sources are byte-identical to runs/lb2/rows; each slice was re-graded on its own (fx/full.sh) and re-gated.

Rows (9): 0093c2f0 0074ee90 00606300 005cdccb 005cdbbe 006594bb 0082def0 0082de20 0064a1ae.

Each TU declares a local explicit specialization `template <> class CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<...> >`
(the 0x0074EE90 idiom) and defines LowerBound (non-const 0x0040F020 and/or const 0x004365B0) out of class without `inline`: a strong
copy (COMDAT selection 1) that collides (LNK2005) with the owners' and the Codex rows' pick-any copies. The engine/CVectorMap.h opt-ins
used in lb1 do not reach these TUs.

## Change
- 11 out-of-class definitions become `inline __declspec(noinline)` (`template<> inline __declspec(noinline)` for the explicit member
  specializations in 00606300); one comment line per file. `noinline` keeps the call out of line, as retail.
- Non-retail bodies made the 60-byte owner body: 005cdccb, 005cdbbe, 006594bb and 0064a1ae (005cdbbe also `>> 1` -> `/ 2`). In size-mode TUs the definitions compile under `#pragma optimize("ty", on)`
  (as engine/CVectorMap.h does for the owner bodies), then `#pragma optimize("", on)` and the TU's own pragmas re-issued.
- Every LowerBound copy in these objects is selection 2, 60 B, sha1 7fc0626bb2fd (the owners' bytes).

## Gates
- Grades (RESULTS.tsv): every row keeps its head grade; plain RELOCATION_MATCH on all; strict as at head (HEADER_POLICY from the local
  views, pre-existing, 00606300 RELOCATION_MATCH). All landed tests pass unchanged.
- Purity genuine (GATES.tsv, re-run with HEAD's self symbol for rows whose `// Leaf:` is missing or cut short; GATES_head.tsv = head).
  Banned-token scan: clean. Strict HEADER_POLICY rows get no pairs from gates, so pk and the link check are the evidence there.
- pk (evidence/PK_DIFF.txt, PKLAND_*): only the body-fixed rows change, LowerBound lines NEQ -> EQ (5 lines); every LowerBound line in
  the new pk is EQ. Gained-copy holds: 0 on every row (evidence/GAINED.txt).
- Link: evidence/LINK_lb2.txt (for all three runs): 44 objects (lb1 + lb2a/b/c rows, both owners, the nine Codex rows using LowerBound). Head 2 duplicates (the two
  LowerBound symbols), new 0 duplicates of any symbol; every LowerBound copy selection 2, 60 B, 7fc0626bb2fd.
- Census: evidence/CENSUS_lowerbound.txt (33 strong TUs = lb1's 5 + lb2a/b/c's 28; compiled, not text-only).
- Tracker: 0 moves (evidence/TRACKER_SIM.tsv: this slice's own rows, payload leaves patched to HEAD's self symbol; without it the
  rows with a missing or short `// Leaf:` show the known false agree_pdb -> split_fixable).
- own_split: 0x0082DE20 lists `?IsLocked@CThingBuilding@@QBE_NXZ` at head and new (pre-existing; queued SPLIT:0082de20-islocked).
- strong_extra: at head 00606300 listed the const LowerBound; at new only `??$GetAllLeafThings@...` remains (pre-existing, for AUDIT:lnk2005-owners).
- relabel.tsv: header only (inplace.py proposed none).
- T3_PORT_QUEUE (case-insensitive): no line targets these rows (some name them as binders of other targets; none is about LowerBound).

SELF_SYMBOLS / relabel / TABLE / CATALOG / DESCRIPTIVE / EXPECTED_MOVES / DEBT: header only.
