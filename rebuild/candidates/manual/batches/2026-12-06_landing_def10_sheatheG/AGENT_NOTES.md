# Agent DEF10 (2026-12-06): the def lane after DEF9 (worktree $S/w23/wt_DEF10, HEAD 8e8b1d0314)

## Status (kept current)
| folder | rows | state |
|---|---|---|
| runs/sheatheG | 0x006A08F0 ??_GCCreatureAction_SheatheItemToInventory + owners 0x0069FFD0 / 0x0069EF80 (ruling 5, one unit) | READY: RM PASS strict x3, pk 0 NEQ, relsym 0, vtgate 3 x 70 slots 0 unbound; owners' ??_G COMDAT now the 96-byte copy; land_check pre passes all but the claim stage; `--release-t3 route4-identity` |
| runs/gsr | 0x006F5700 CCombatAction_GenericStrikeResponseBase::IsUsingAnimationMovement port | READY: RM PASS strict, pk 0 NEQ, relsym 0, vtgate 0; one add-only opt-in (HEADERS/, =same, 16 includers identical); table delete ?virtual_tgt@GS@@QAEDXZ; `--release-t3 nf324` |
| runs/pdcbG | 0x004303F0 ??_GCParentDefClassBase (T3 route4-identity; 0x009FC550's one name) | HELD (NF532-4: the CUIDef ctors 0x0062FE60 / 0x006303C0 carry a short copy; RULINGS_NEEDED 2), otherwise ready: RM PASS strict, pk 0 NEQ, relsym 0, vtgate 3 vftables 60 slots 0 unbound; Option S thin row of the unchanged owner 0x00430370 (7 other landed copies identical, 2 differ); relabel.tsv; two table deletes; `--release-t3 route4-identity` |
| batches/b2 | 0x0062D190 CWorld::EAUseProjectileWeaponThirdPerson | HELD: DIFFER 493 v 492 (al v dl); 16 more builds (8 tail forms, 3 flag sets, 5 bisection diagnostics) of the z-target block (VARIANTS.txt) |
| (none) | 0x00857D10 GetWeaponTrailUsedInStrikeAction | HELD: RULINGS_NEEDED 1 (callee 0x0085A960's stand-in names) |

**Landing order:** sheatheG and gsr are independent (no shared row, header or table line); any order. sheatheG applies relabel.tsv
first. pdcbG is held (when released: relabel.tsv first, then its two TABLE_CHANGES deletes). gsr lands its HEADERS/ overlay and applies its
TABLE_CHANGES.tsv delete. Both: land_check pre run from the repo root (stops at the claim stage, no DEF10 claim line: the coordinator's);
gen/lcrest.py ran the later stages (all three runs) (holds per row, results, stale) with the run's own T3 tag noted as released: PASS.
After BEH12 and BEH13 (repo HEAD e9dd274213): stale.sh all `same`, ppcheck (rows + tests preprocessed against the worktree's and the repo's
rebuild/include) all `same`, gsr overlay still add-only against the repo copy (0 removed, 7 added). I ran no git command.

## Notes / recipes
- gen/ = DEF9's set retargeted to DEF10. New: gen/mksbx.py (symlink sandbox FABLE_ROOT with replaced files: grade a thin row that includes a
  changed owner row; land_scripted copies all run rows before its recheck, so this is what landing sees), gen/ppcheck.sh, grade_run2.sh takes
  ROOT= / HOV= (FABLE_ROOT, header overlay), lcrest.py takes REL=<tag,...> (a T3 line of the run's own released tag is a NOTE, not a hold).
- land_scripted UNITS.tsv: the `kind` column must be exactly `S` for an Option S member; a row whose unit value differs from its own address is
  treated as a binder (symbol check relaxed), so the unit is keyed by the owner address as the precedents do.
- engine/CCombatActionBase.h default (non-MELEE) define set: clang rejects every out-of-line CCombatActionBase member definition ("different
  calling convention attributes than the function it overrides"); the MELEE set (landed 0x008562F0's) does not. Use MELEE for tests that
  define a base member double.
- ??_G emission (sheatheG): VC7.1 expands the implicit dtor into the ??_G only when the implicit ??1 is instantiated in the TU; the owners'
  anonymous-namespace DestroyOne (0x0048C950 form) does it and gains no external symbol.
- Thin ??_G rows: check the owner's copy first (comdathash.py on the HEAD owner object v an emitter-added variant). sheatheG's owners needed
  the implicit-dtor emitter; CParentDefClassBase's owner 0x00430370 already emits the full copy (7 other landed TUs identical; 2 CUIDef TUs differ).
- Prove copy identity with the coordinator's symeq.py ($S/w23/tools/), never a section-number lookup (gen/comdathash.py is superseded).
- 0x0062D190 bisection: removing the z-target block, reusing penemy for the second GetPBestEnemyCreatureForAttack call or dropping IsZTargetable
  gives `cl` (pplayer then loaded into ecx after the ternary); dropping IS_THING_ALIVE keeps `dl`; nothing gives `al`.
- 0x0062D190 for the next agent: the ternary temp avoids `eax` even with the whole z-target block deleted, so the cause is upstream of the
  tail (allocation state of the earlier blocks); more tail spellings are not worth trying.
- 0x01230BA0 is ??_7CDefPointeeBase@@6B@ (Ego_d, bound); ~77 stand-in global lines name it from other witnesses (NAME_FIXES family line).
