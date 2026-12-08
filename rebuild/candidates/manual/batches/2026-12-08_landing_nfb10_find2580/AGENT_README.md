# find2580 (NFB10) -- B's acctB_b12ab8 SPLIT line on 0x00AD2580: not a fold, a misnamed row

Serves B's NAME_FIXES_QUEUE line `acctB_b12ab8 0x00AD2580 SPLIT, not a respell: two byte-identical find() bodies folded at one address`.
No B address touched (UNMATCHED_ROWS: 0 hits; control 0x0040A7F0 = 1). FOLD_LIST_ADDS.tsv carries no line (header only).

**Finding.** Retail has no ICF (GOTCHAS nf380); byte-identical bodies sit at separate addresses. 0x00AD2580 is the non-const `find` of
COptimisedVertex::PairContractions' tree (STLport map<unsigned long, CContractionReference>): every caller passes this+0xA8 on a
non-const path -- RemovePairContraction 0x00AC8A30 (Ego_r 0x00C61670 + FableWin 0x034C0490; find then erase(iterator) 0x00AD4CA0),
its two expansions in B's PerformSubContraction (0x00ACCD57 / 0x00ACCD82) and the uncalled map::find wrapper 0x00AD2EE0. The twin
0x00AD25D0 is the const find (HasPairContraction 0x00AC7FC0; run quad). FableWin carries both (0x034CD410 QAE, 0x034CD600 QBE).
The landed set<unsigned long> const-find leaf rested on caller 0x00AC8A44, attributed to CIndexList::GetIntersection 0x00AC8960, which
ends at 0x00AC8A22 (its callees: 0xBFEA0E, 0xAD59D0, 0xAD3A10, 0x4CF810, 0xBFEA14; no find). The set<unsigned long> const find is the
landed 0x00AD2790 (CIndexList::HasIndex 0x00AC7F90), which already carries that spelling: the respell leaves one name per address.

| address | old | new | grade |
|---|---|---|---|
| 0x00AD2580 | no self line; Leaf = set<ul> const find (0x00AD2790's name) | STLport map<ul,CCR> tree `find` QAE `_Nonconst_traits` (the spelling B's 0x00ACCBF0 binds; repo STLport spelling, EXTRA_RULES 2026-11-20) | MATCH strict + non-strict (HEAD MATCH) |

SELF_SYMBOLS.tsv inserts the self line (mkafter DEF54 insert path). relabel.tsv: manifest module -> the map<ul,CCR> tree. No table change
(B's `?find@...QAE...` 00ad2580 witness 00accbf0 already binds the new self). pk_all 9 NOADDR, no NEQ; relsym 0; ppcheck same; vtgate2 /
vtmi OK; purity genuine / genuine. Census (run quad's evidence/CENSUS_quad.txt, index 19 / 20): the new spelling is defined only as COMDAT
(B's 0x00ACCBF0 copy, EQ there); the old spelling is defined by 0x00AD2790 (its own self) and this row's HEAD object only.
Tracker: 1 move (EXPECTED_MOVES.tsv), independent of quad. Landing: after or with quad (no shared file or table line).

land_check: pre stops at the claim (NFB10 active); lcrest PASS (after the claim check).
