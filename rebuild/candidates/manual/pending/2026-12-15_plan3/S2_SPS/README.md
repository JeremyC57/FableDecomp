# Plan 3 kit S2_SPS: the CScreenEffectPriorityStack nested-entry deleting destructors take their RTTI classes' nested names as Option S thin rows of the units that emit them

Staged and gated; nothing landed. This is PLAN3 family 6 of `S2_07/FAMILY_RANK.tsv`, the S2_04 lines 01277ff0, 01278000 and 00884b60, by the
rtti route of EXTRA_RULES 2026-12-15: an Option S thin row of the vptr-storing unit that already emits the destructor as a COMDAT equal to retail.

## Scope
- 6 landed rows change, all at or above 0x00840000:
  - 5 deleting destructors become thin rows;
  - 0x00884D40 gets an in-place model fix.
- No shared header changes.
- `reloc_bindings.tsv`: 3 delete lines and 1 replace line.
- 8 tracker moves, all to agree_pdb.
- 5 T3 `pick-any debt (copy)` lines, the parents' own debt in the K02 form.
- No row below 0x00840000 is edited. No K02, K02b, n13 or K07 row is touched, and neither is 0x00560D00.
- Family lines left out:
  - Process<list<..>> 0x00883530 / 0x00883640 / 0x00883750 and _Rb_tree::_M_insert 0x00883920: STLport spellings, N1's family;
  - 0x00881820 was done in S2_04.
- Gated on origin/FullDecomp b558aefff2, after tools02d (`logs/GATED_AT.txt`); the run ends with `KIT_S2_SPS_GATES_PASS`.

## Rows
| row | RTTI (slot 0 of) | was | now | parent unit |
|---|---|---|---|---|
| 0x008808E0 | CStackEntry 0x01277FF0 | `??_GCStackEntry@@UAEPAXI@Z` over a global struct + strong MakeOne | `??_GCStackEntry@CScreenEffectPriorityStack@NScreenEffect@@UAEPAXI@Z` | 0x00881690 InsertRadialBlurEntry |
| 0x00882D00 | CRadialBlurEntry 0x01278050 | the same global `??_GCStackEntry@@` | `??_GCRadialBlurEntry@..` | 0x00881690 |
| 0x00880900 | CDisplacementMonochromeEffectColourEntry 0x01277FF8 | the same global `??_GCStackEntry@@` | `??_GCDisplacementMonochromeEffectColourEntry@..` | 0x00881780 InsertDisplacementEntry |
| 0x00880920 | ICustomProcessInterface 0x01278000 | `??_GICustomProcessInterface@@` | `??_GICustomProcessInterface@CScreenEffectPriorityStack@NScreenEffect@@UAEPAXI@Z` | 0x00880E50 Process |
| 0x00884BC0 | CScreenFilterEntry 0x01278060 | `?CScreenFilterEntry_scalar_deleting_destructor@@YI..` calling a free `CScreenFilterEntry_dtor` | `??_GCScreenFilterEntry@..`, calling `??1CScreenFilterEntry@CScreenEffectPriorityStack@NScreenEffect@@UAE@XZ` (0x00884B60's PDB self) | 0x00881C90 InsertScreenFilterEntry |
| 0x00884D40 | (copy constructor, own leaf unchanged) | its model's `virtual ~CStackEntry();` (out of line) made a 30-byte DIFFERENT `??_GCStackEntry@..` copy | `virtual ~CStackEntry() {}`, as retail's 0x008808E0 and the header's FULL branch: the copy is IDENTICAL | - |

## Tables
| action | line |
|---|---|
| delete | `??_7CStackEntry@@6B@` 01277ff0 (witness 008808e0); the nested name is already bound there |
| delete | `??_7ICustomProcessInterface@@6B@` 01278000 (witness 00880920); the nested name is already bound there |
| delete | `??_ECStackEntry@@UAEPAXI@Z` 008808e0 (witness 00880900) |
| replace | `?CScreenFilterEntry_dtor@@YIXPAUCScreenFilterEntry@@@Z` -> `??1CScreenFilterEntry@CScreenEffectPriorityStack@NScreenEffect@@UAE@XZ` 00884b60 (witness 00884bc0) |

- SELF_SYMBOLS: 5 lines (4 replaced, 1 added for 0x008808E0).
- RENAMED: 5 old selves.
- ORACLE_EDITS: two catalog names in the sibling form (S2_SPS-6).

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 6 staged sources, 0 gained warnings; HDR_AS_HEAD 0x00884D40 (its HEAD model warnings) |
| residual census | 0 |
| regrade | 6 / 6 RELOCATION_MATCH with test PASS (strict) |
| leaf equality (7d) | 6 / 6 PASS (31 / 31 / 31 / 31 / 30 / 72 bytes) |
| pk_all | 0 gained NEQ; 7 PK_DEBT copies object-identical to the parents' (S2_SPS-4) |
| vtgate2 | 1 OK; 5 VT_ACCEPT, each the parent unit's HEAD verdict line for line (S2_SPS-5: a vtgate2 `.?AU` gap) |
| strongdef 6b + new-self check | 0 clashes; 4 identical pick-any copies of the new selves, 0 debt |
| owner link (7b) | 0 LNK2005 (HEAD's owner objects: 4, the stand-ins' MakeOne helpers) |
| tracker | 8 moves == EXPECTED_MOVES |
| linkorder | `shared_gates.py linkorder` with the 5 T3_ADD lines applied: 0 new pairs (`logs/LINKORDER.txt`) |

Tracker moves:
- 0x008808E0 / 0x00880900 / 0x00880920 / 0x00882D00: agree_std -> agree_pdb.
- 0x00884BC0: agree_unverified -> agree_pdb.
- 0x00884B60 / 0x01277FF0 / 0x01278000: split_fixable -> agree_pdb.

OWNER_DEFINERS lists the definers that are not parents: 0x00883F10, 0x00884B60, 0x008826F0, 0x00882720 and 0x00882750. The Option S parents stay out (one translation unit twice). logs/SELF_COPIES_HEAD.tsv is the manual screen over the 72 rows that name the classes; S2_SPS-3 covers the one DIFFERENT copy, which is now fixed.

## Findings
`FINDINGS.tsv`: S2_SPS-1 to S2_SPS-6. S2_SPS-5 asks for a tools fix: vtgate2 should try `.?AU` as well as `.?AV`.

## Landing
Independent of the other pending kits.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_SPS \
      "land: five CScreenEffectPriorityStack nested-entry deleting destructors take their RTTI classes' nested names as Option S thin rows of the units that emit them, and 0x00884D40's copy matches (PLAN3 kit S2_SPS)" \
      "PLAN3 N2 S2_SPS: 5 thin rows + 1 in-place model fix (LEAFEQ 6 / 6), 8 tracker moves to agree_pdb, 4 table lines, 5 T3 parent-debt lines, 4 HEAD LNK2005 gone."
