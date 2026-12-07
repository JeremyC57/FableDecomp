# runs/cv: the CVertexGroupBlock-family pick-any fix (R45-1)

The run carries one header change and three rows, and lands before runs/sd. The fourth carrier, 0x00AD94F0, is runs/cw (ruling R46-1).

## What it fixes
Four /O2 TUs emit pick-any copies of map<unsigned long,long>'s tree members: 0x00A96DA0 `~CVertexGroupBlock`, 0x00ADD020
`list<CVertexGroupBlock>::operator=`, 0x00AD9F10 `AddBlocks` and 0x00AD94F0 `FindBestStartingBlock`. Retail kept the size-optimised
bodies:

| member | address | retail (bytes) | plain /O2 copy (bytes) |
|---|---|---|---|
| `_M_erase` | 0x004507A1 | 45 | 51 |
| `clear` | 0x00451046 | 41 | 51 |
| `~_Rb_tree` | 0x004518E1 | 23 | 66 (expands clear) |

At HEAD, `clear` and `_M_erase` read NEQ in all four objects (three here, one in cw). `~_Rb_tree` would join them once sd respells 0x004518E1.

## Header: stlport/fable_map.h (def lane, BRIEF_BEH53; add-only, in a new `#ifdef`)
`FABLE_RETAIL_STLP_TREE_ULONG_LONG_SIZE_OWNER` holds three explicit specializations of the existing fable_map.h bodies under
`optimize("s")`, followed by `optimize("", on)`. It is the size-pragma scaffolding of EXTRA_RULES 2026-11-20 and 2026-11-25, in the same
pattern as `FABLE_RETAIL_STLP_TREE_ULONG_ULONG_SIZE_OWNER_PASS26` and `FABLE_RETAIL_STLP_GROUP_MEMBER_TREE_CLEAR_SIZE_OWNER`.
- **Condition 1:** each row's leaf and every other COMDAT are unchanged; only the three tree members change (evidence/COMDAT_CMP.txt).
- **Condition 2:** the owner rows 0x004507A1, 0x00451046 and 0x004518E1 each set `#pragma optimize("s",on)` in their source.
- **Condition 3:** the block ends with `optimize("", on)`, and none of the three rows carries a row-head optimize pragma.

## Rows
- **0x00A96DA0, 0x00ADD020, 0x00AD9F10:** each source only adds the `#define` and a `// Pick-any:` note.
- **0x00AD94F0:** see runs/cw.

## Gates
- **Grades** (evidence/GRADES.txt):
  - Non-strict: RELOCATION_MATCH PASS on all three, before and after.
  - Strict headers + strict leaf: the verdict and WARN lines are identical to HEAD's on all three. 0x00A96DA0 and 0x00ADD020 PASS.
    0x00AD9F10 fails with HEADER_POLICY exactly as at HEAD (its row-local optimiser model), so it is narrow and fails in no new way.
- **pk_all** (evidence/CARRIERS_PK.txt), NEQ before -> after:
  - 0x00A96DA0: 2 -> 0
  - 0x00ADD020: 2 -> 0
  - 0x00AD9F10: 8 -> 6

  The remaining NEQ copies are untouched and byte-identical to HEAD's. With sd's respell simulated (`--addrs`), `~_Rb_tree` is EQ at
  0x004518E1 in all three objects.
- **relsym:** 0 problems (run over cv + cw's four objects). **ppcheck:** same.
- **hdrcheck2** (evidence/HDRCHECK2.txt): CHANGED, with default=same and every existing macro =same. The new macro is DIFF.
- **Includers** (evidence/INCLUDERS_PP.txt): clang -E over all 8,879 transitive landed includers of fable_map.h. 8,864 are same. The other
  15 differ by one blank line from clang -P's line-skip heuristic and are the same with blank lines removed.
- **R52-1 link** (evidence/LINK_R52.txt): VC7.1 link.exe over cv + cw + sd plus the other landed definers 0x00A90AE0 / 0x0045C79E, in both
  orders: 0 LNK2005. COMDAT selection is Any for every
  tree member, as at HEAD.
- **land_check pre (stock):** stops only at the coordinator's DEF46 claim line. lcrest PASSes.

No table change, no T3 line and no tracker move (`trkrun.sh cvonly cv`: none).
