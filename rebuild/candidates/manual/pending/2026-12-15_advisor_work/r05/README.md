# Advisor work kit r05: g56b, 0x00EB5D50 respelt under the 2026-11-24 rule (2026-12-15)

RULINGS Q1 (g56b): 0x00EB5D50 is respelt from the row-local `?DoSayingThankYouToHero@CMurderTwistAssassinGuard@@QAEXXZ` to its PDB
name `?DoSayingThankYouToHero@CMurderTwistAssassinGuard@CV_MurderTwistFinalScript@NScript@@AAEXXZ` (Ego_r + FableWin PUBLIC32: a private
member of the nested script class). The text is the pass 33 g59 `g56_parked` stage plus a `// Pick-any:` note. The respelt object emits
two pick-any copies that differ from retail. They are booked as debt under the 2026-11-24 rule; the 2026-12-15 ruling extends that rule
to respells. Staged and gated, nothing landed. Gated on origin/FullDecomp 85bfa1cda3 by `land_check.sh` (`logs/land_check.log`). Last line
of a passing run: `ADV_R05_GATES_PASS`.

## Condition 1: the copies are object-identical to a landed emitter's
| Copy | Retail | Size (ours / retail) | comdat_cmp v landed 0x00D62480 HEAD object |
|---|---|---|---|
| `??1CScriptGameResourceObjectMovieBase@@UAE@XZ` | 0x006E7B80 | 25 B, sha1 7b960dff | IDENTICAL |
| `??_GCScriptGameResourceObjectMovieBase@@UAEPAXI@Z` | 0x006E7BD0 | 46 / 87 B, sha1 fd1b9002 | IDENTICAL |

`PK_DEBT.tsv` lists both (emitter 00d62480). The gate re-ran comdat_cmp on its own compile (`logs/PK_DEBT_used.txt`,
`logs/COMDAT_CMP_00eb5d50_00d62480.txt`). `T3_ADD.tsv` adds the two debt lines to T3_PORT_QUEUE.

## The copy-EQ probes on record (probes/)
Two probes tried to make the copies EQ. Both cost the leaf, so the copies stay booked:
- `probes/probe1.cpp` defines the destructor out of line: leaf DIFFER (1121 v 1185).
- `probes/probe2.cpp` drops `MURDER_GUARD_MOVIE_PIMP_DECL_P50`: the copies grow to 66 / 87 B, leaf DIFFER (1121 v 1185).
- HEAD's own `?DestroyInline@CScriptGameResourceObjectMovieBase@@QAEXXZ` (25 B) is objcmp SAME, under the rename, as the new `??1`. So
  the `??1` debt is the same bytes under the PDB name (`RENAMED.tsv`). HEAD's 36-byte `??_G` stand-in differs from the new 46 B, so the
  `??_G` is a gained copy, covered by PK_DEBT.

## vtgate2 (VT_ACCEPT.tsv)
HEAD: 2 BAD slots in `??_7CScriptGameResourceObjectMovieBase@@6B@` (stand-in spellings `?b000` / `?m001`) plus a base table that was not
found. New: the base table is OK, and one slot reads BAD only because slot 0's `??_G` bytes are the booked 46-byte copy. vtgate2 itself
says the copy "is pk_all's to judge". The verdict is recorded in `logs/vt_00eb5d50.expected`.

## Gates (logs/land_check.log)
| Gate | Result |
|---|---|
| strict headers + strict leaf | 1 / 1 RELOCATION_MATCH, test PASS |
| pk_all | 0 gained NEQ; 2 NEQ copies booked by PK_DEBT (object-identical to 0x00D62480's) |
| vtgate2 | 1 object, as recorded in VT_ACCEPT.tsv (HEAD: 2 BAD slots, now 1, the booked copy) |
| real VC7.1 link | 1 owner object + 8 definers, LNK2005 gained 0 (HEAD and new both have the same 2 pre-existing lines) |
| tracker | 1 move = EXPECTED_MOVES.tsv: 0x00EB5D50 agree_unverified -> agree_pdb |
| residual-binder census | 0 |

## Landing
KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_advisor_work TAG=adv, kit r05. Independent of the other kits.
