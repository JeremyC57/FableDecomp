# Plan 3 kit S2_SELFIX2: 44 N1-range GetSubDef / GetDef homes emit their template instance pick-any, as their callers do

Staged and gated; nothing landed. S2_SELFIX's transform (the S2_SUBDEF-4 ruling) over the N1-range NODUPLICATES homes of the S2_SELFIX sweep,
assigned to this lane for this kit by the coordinator. The 88 homes are split over S2_SELFIX2 and S2_SELFIX3 to keep each gate run short.
- 44 landed rows change, sources only: 0042af9e .. 007afa90. Selves, bytes and relocations unchanged; tests untouched.
- No shared header, table, catalog or tracker change (0 moves).
- No K02 / K02b / n13 / N1-owned row or address (the rebuilt exclusion list: every column of K02 / K02b plus the N1 list); 4 excluded rows
  appear only as read-only definers in the owner link.
- Gated on origin/FullDecomp with tools02f applied (`logs/GATED_AT.txt`); the run ends with `KIT_S2_SELFIX2_GATES_PASS`.

## The change
Each home's out-of-line `template <>` explicit specialization (NODUPLICATES) becomes `template <> inline` with r16's address-taking helper
(anonymous namespace, `Fidelity: scaffolding, not retail`, never called): the object emits it pick-any. Bodies token for token; the
size-mode homes keep their optimize pair, which an inline specialization takes at its definition (measured byte-equal).

## Copy census (`logs/CALLER_COPIES.tsv`, the advisor's selection-fix rule)
The kit's homes against every census binder of their selves (HEAD text, catalog flags; comdat_cmp against the new home object): 12 DIFFERENT (2/1), 21 IDENTICAL (2/2), 18 NOCOPY (2/-).
**Pick-any DIFFERENT rows over the kit's homes: 0.** Homes with any pick-any DIFFERENT copy are held (S2_SELFIX2-5, 31 homes). Strong
DIFFERENT copies stay LNK2005 and are booked as caller ports (S2_SELFIX2-3); `S2_SELFIX2/logs/DIFF_CAUSES.tsv` groups every DIFFERENT pair by cause.

## Gates (`logs/land_check.log`)
regrade 44 / 44 RELOCATION_MATCH with test PASS (strict leaf; HDR_AS_HEAD for HEAD's local def models); LEAFEQ 44 / 44; pk_all 0 NEQ gained;
6b 0 clashes; owner link (7b, the 44 homes + 48 census binders): LNK2005 lines 44 -> 23 (HEAD -> kit), 0 symbols gained; tracker 0 moves.

## Landing
Independent of the other pending kits (S2_SELFIX2 and S2_SELFIX3 in either order).

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_SELFIX2 \
      "fix: 44 GetSubDef / GetDef homes emit their template instance pick-any as their callers do (PLAN3 kit S2_SELFIX2)" \
      "PLAN3 N2 S2_SELFIX2: 44 homes NODUPLICATES -> pick-any (LEAFEQ 44 / 44), 0 pick-any DIFFERENT caller copies, 0 moves."
