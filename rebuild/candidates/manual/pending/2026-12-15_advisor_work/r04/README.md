# Advisor work kit r04: 0x0078971D re-measured without the declaration-only overflow opt-in (2026-12-15)

RULINGS Q4 (item 7d): 0x0078971D defined `FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY`, so its TU saw only a declaration of
`vector<CThingGameObject*>::_M_insert_overflow`. The ruling asked for a re-measure without the opt-in under the row's own /Gr /Os, and for
the opt-in to go if the emitted copy is EQ. It is EQ, so the define is dropped. Staged and gated, nothing landed. Gated on
origin/FullDecomp e3135cc6ab by `land_check.sh` (`logs/land_check.log`). Last line of a passing run: `ADV_R04_GATES_PASS`.

## What changes
- Row 0x0078971D, in place. The `#define` is gone and a re-measure note is added. The leaf is unchanged (RELOCATION_MATCH), and the
  SELF_SYMBOLS line is HEAD's own, restated.
- Its test, in place. The test used to supply the STLport growth body so push_back would link. The row now emits that body itself, so
  the test's copy is removed (otherwise it would be a second definition).
- The object now emits the pick-any copy `?_M_insert_overflow@?$vector@PAVCThingGameObject@@...`. pk_all reads it EQ at its retail
  address 0x00788FFC (137 B = 137 B; `logs/pk/pk_0078971d.tsv`).
- The opt-in stays in `stlport/fable_containers.h`: 75 other landed sources still define it. Each needs its own re-measure, which is
  outside this item.

## Gates (logs/land_check.log)
| Gate | Result |
|---|---|
| strict headers + strict leaf | 1 / 1 RELOCATION_MATCH, test PASS |
| pk_all | 0 gained NEQ (11 EQ; the new overflow copy EQ) |
| vtgate2 | no vftable in the object |
| real VC7.1 link | 1 owner object + 10 definers, LNK2005 gained 0 |
| tracker | 0 moves = EXPECTED_MOVES.tsv |

## Landing
KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_advisor_work TAG=adv, kit r04. Independent of the other kits.
