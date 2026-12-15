# Plan 3 kit o06: kit n09's three held CIsThingConscious ports, on 0x00EF7AB0's pick-any form (kit o05)

Staged and gated; nothing landed. Vtable 0x012C2FE8 is `NScript::CIsThingConscious` (Ego_r + FableWin; slot owners 0x00CDDAB0 /
0x00CDDAE0 landed PDB selves, ??_G 0x00CDDB10, destructor 0x00EF7AB0). Kit n09 built these three ports and held them, because the header
model's pick-any destructor copy clashed with the strong 0x00EF7AB0. Kit o05 (landed b252a21fd7) moved 0x00EF7AB0 to the pick-any form,
so the ports are rebuilt here on current origin. 3 landed rows change; 2 table deletes; 0 tracker moves. Gated by `land_check.sh`
(`logs/GATED_AT.txt`); a passing run ends with `ADV_O06_GATES_PASS`.

## Changes
| row | was | now | proof |
|---|---|---|---|
| 0x00D22F30 CKG_Sheriff::Main | `engine/CIsThingAlive.h` (another class, vtable 0x012C32F0) | `engine/CIsThingConscious.h` | OBJEQ_RENAME PASS, 7 map lines (CIsThingAlive -> CIsThingConscious, same member layout) |
| 0x00DB7E10 CNOVI_Barrel::Main | a local `CIsThingPredicate` over a one-slot `NScript::CPredicateBase` stand-in | `engine/CIsThingConscious.h` | LEAFEQ PASS, 476 bytes / 22 relocations (map: ctor, vtable) |
| 0x00DB80C0 CNOVI_CreatedBeetle::Main | the made-up `CScriptThingFunctor_00ef7ab0`, same stand-in | `engine/CIsThingConscious.h` | LEAFEQ PASS, 232 bytes / 12 relocations |

The two local models had no virtual destructor, so the header model changes their objects (vtable slots, ??_G, ??1). The graded Main
leaves are equal under the rename (LEAFEQ), as n09 measured.

## The new destructor copies (EXTRA_RULES f67c691851, as kit o05)
Each port now emits an unreferenced 25-byte `??1CIsThingConscious@NScript@@UAE@XZ` copy:
- the only relocation to it (shared COFF reader) is its `.debug$F`;
- its ??_G copy (45 bytes) inlines the body and is referenced only by its `.debug$F`;
- its ??_7 is comdat_cmp IDENTICAL to the home's.

Each copy is object-identical to landed 0x00CDD6B0's copy. `PK_DEBT.tsv` books the gained pk_all NEQ against that copy (EXTRA_RULES
2026-11-24), and `T3_ADD.tsv` adds one `pick-any debt (copy)` line per row. All three rows link after the home: 00db80c0 at catalog entry
34,366, 00db7e10 at 36,687 and 00d22f30 at 54,692, against the home's 28,904. linkorder on the booked queue finds 0 new pairs
(`logs/linkorder.txt`). An address-ordered link would take ??_G and ??1 from an emitter.

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| regrade | 3 / 3 MATCH or RELOCATION_MATCH with test PASS (strict headers + strict leaf). Against a HEAD run: 0 warnings gained, 2 lost (the removed stand-ins) |
| rename / leaf equality | OBJEQ_RENAME 0x00D22F30 (7 lines); LEAFEQ 0x00DB7E10, 0x00DB80C0 |
| pk_all | 0 NEQ gained after 3 PK_DEBT copies object-identical to 0x00CDD6B0's |
| vtgate2 | 3 objects, each as recorded in VT_ACCEPT.tsv: GATE2 BAD at HEAD and after, from the rows' other local classes; the one changed line is the renamed predicate vftable's `retail vftable not found` (vtgate2 finds retail tables by RTTI and 0x012C2FE8 has none), as in kit n09 |
| owner link | the 3 ports + 0x00EF7AB0, 0x00CDDB10, 0x00CDD6B0: 0 LNK2005 (HEAD 0) |
| residual-binder census | 0 |
| tracker | 0 moves |

`reloc_bindings.tsv`: 2 deletes at 0x012C2FE8, `??_7CIsThingPredicate@@6B@` and `??_7CScriptThingFunctor_00ef7ab0@@6B@`, each bound only by
the row respelt here. The kit n09 T3 lines for these three addresses (binder port) are resolved by this kit; T3 lines are only appended,
so the coordinator may retire them at landing.

## Landing
After o05 (landed). Independent of S2_02.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh o06 \
      "land: three script Mains model vtable 0x012C2FE8 as engine/CIsThingConscious.h, kit n09's held ports on the pick-any 0x00EF7AB0 (plan 3 kit o06)" \
      "OBJEQ 0x00D22F30, LEAFEQ 0x00DB7E10 / 0x00DB80C0; destructor copies booked as PK_DEBT + T3 under linkorder; 2 stand-in table lines deleted."
