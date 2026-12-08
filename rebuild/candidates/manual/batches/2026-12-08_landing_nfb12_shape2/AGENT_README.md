# shape2 (NFB12): the self respell for CTCShapeManager::EditUpdateDisplacement (F-NFB11-2)

This run carries on from NFB11's held shape work (`pending/2026-12-08_nfb11_held/`). It was built against `$A/base`, the worktree plus the newer main-checkout files.
orig/ equals HEAD. No header changes and no test changes.

## Rows: 1 lands, 1 held
| row | was | now | how |
|---|---|---|---|
| 0x00762E10 EditUpdateDisplacement | `?EditUpdateDisplacement@CTCShapeManager@@QAEXABVC2DVector@@@Z` | `?EditUpdateDisplacement@CTCShapeManager@@QAEXABVC3DVector@@@Z` (Ego_r + FableWin publics) | The row-local C2DVector stand-in is dropped and the parameter is `const C3DVector&`. The body is unchanged. |
| 0x007624E0 CreateShape | (enumerator stand-ins) | `enum EShape { SHAPE_CLOSED = 0, SHAPE_LINE = 1 };` (F-NFB11-1) | **Held** (rows_held.txt; draft in held/). T3 nf303 names the row. |

## Tables
- SELF_SYMBOLS.tsv has 1 line.
- TABLE_CHANGES.tsv is header-only: no binding names the old C2DVector spelling.
- relabel.tsv is empty: the catalog already says `CTCShapeManager::EditUpdateDisplacement`.
- Witness stage (evidence/WITNESS_SUMMARY.txt): 0 missing pairs, 0 add lines, no slot adds.

## Gates (evidence/)
| gate | result |
|---|---|
| Non-strict grade | RELOCATION_MATCH, the same as HEAD; the after sandbox gives the same grade |
| Strict grade | HEADER_POLICY, the same as HEAD (row-local CTCShapeManager model; engine/CTCShapeManager.h exists, the port is a follow-up) |
| pk_all | new 4 NEQ / 8 NOADDR = HEAD 4 NEQ / 8 NOADDR, so no new NEQ |
| relsym | 4 problems, the same 4 as HEAD (made-up callee helpers) |
| vtgate2 / vtmi | OK |
| ppcheck | same |
| purity | genuine |
| lcrest | PASS (after the claim check) |
| Tracker | 1 move: 0x00762E10 agree_unverified -> agree_pdb (EXPECTED_MOVES.tsv) |

No ??_G or ??_E was gained, so symeq does not apply.

## Not done here
These stand-in bindings remain under witness 0x00762E10. They are other-spelling pairs, and the port is a follow-up:
- `??0CPointVector` -> 0x006F0810 (std::vector<C3DVector> copy ctor)
- `??4CPointVector` -> 0x0075B8D0
- `?erase@CShapeVector` -> 0x00764D10
- `?CreateShape@..JABUCPointVector` -> 0x007624E0 (T3 nf303)
- `?AddNewShape` -> 0x00762580
