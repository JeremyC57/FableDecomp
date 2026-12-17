# P5C_CVA_1: the four CConversationAttitude statics take their private Ego_d spellings, plus three RTTI-basis heap member names (agent C, PLAN5 round 6), 5 tracker moves

- Queue subject: `land: P5C_CVA_1, CConversationAttitude statics become private as Ego_d spells them, 9 rows, 5 tracker moves`
- Body: `PLAN5 lane C round 6, brief item 2 (C3 record 0x013B8A2C) with pilot PILOT_CVA (0x013B8A28 / 38 / 44, unit class:CConversationAttitude). Ego_d (one PDB) names GeneralAttitudeToAnimName / ConversationAttitudeToAnimName / ConversationAttitudeToAnimGroupName / Initialised as private statics (0V / 0_NA); the landed rows spelt the vectors public and Init 0x004CD670 used g_AttitudeAnimNames / g_ConversationAttitudeInitialised. 6 rows respelt by access edits in their local class models and two renames in Init (objeq_rename); the three atexit rows 0x01228D00 / 40 / 80, which defined the statics a second time (LNK2005 at HEAD), become Option S thin rows of their initializers (leafeq). Riders: best-evidence:rtti-type-descriptor descriptive lines (coordinator ruling) for 0x00AF8BC0 / 0x00AF8C50 / 0x00AF8860. Gated at 87ce3ed452: 5 moves = expected.`

## What changes
| datum | old spellings | new spelling (Ego_d, one PDB) | rows |
|---|---|---|---|
| 0x013B8A2C | `?GeneralAttitudeToAnimName@CConversationAttitude@@2V...` (01228D00, 0121A460), `?g_AttitudeAnimNames@@3V...` (004CD670) | `?GeneralAttitudeToAnimName@CConversationAttitude@@0V?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@A` | 004CD670, 01228D00, 0121A460 |
| 0x013B8A38 | `...ConversationAttitudeToAnimName...@@2V...` | `?ConversationAttitudeToAnimName@CConversationAttitude@@0V...` | 004CD670, 004CD9B0, 01228D40, 0121A4F0 |
| 0x013B8A44 | `...ConversationAttitudeToAnimGroupName...@@2V...` | `?ConversationAttitudeToAnimGroupName@CConversationAttitude@@0V...` | 004CD670, 004CD9C0, 01228D80, 0121A580 |
| 0x013B8A28 | `?g_ConversationAttitudeInitialised@@3_NA` (descriptive) | `?Initialised@CConversationAttitude@@0_NA` | 004CD670 |

- Edits: `private:` before each static in the rows' local `CConversationAttitude` models (the readers GetAnimName / GetAnimGroupName / Init are static members, the initializers and atexit destructors define the statics). In Init, the two extern globals become the private statics `Initialised` / `GeneralAttitudeToAnimName`. Tests unchanged (self-contained models).
- **DECISIONS.tsv** (decisions_check `--pending --rows`: all pass at 4688a42c8d): basis `std` for the three vector spellings (the Ego_d carved set drops `@std@@` lines, so the tracker classes them std); empty for 0x013B8A28 (one PDB, ONE_PDB note).
- **DESCRIPTIVE.tsv:** delete the `style` line of 0x013B8A28; add `best-evidence:rtti-type-descriptor` lines for 0x00AF8BC0 `?Release@?$CDynamicObjectHeap@$0HE@$0CBB@@@EAEXXZ`, 0x00AF8C50 `??1?$CDynamicObjectHeap@$0HE@$0CBB@@@UAE@XZ` (type descriptor 0x01399764) and 0x00AF8860 `?Release@?$CDynamicObjectHeap@$0JM@$0IDE@@@EAEXXZ` (type descriptor 0x01399734, the F2d rider).
- **TABLE_CHANGES:** 5 deletes (the public and g_ spellings), 4 adds (the private spellings, witness 0x004CD670).
- **Thin rows:** 0x01228D00 / 0x01228D40 / 0x01228D80 (`_$E2`) now `#include` the initializer rows 0x0121A460 / 0x0121A4F0 / 0x0121A580 (OPTION_S.tsv); their RENAME lines became LEAFEQ lines (same leaf, the access respell as the map). Pre-check: pk_all grades no NEQ copy in their objects (unreached STLport copies listed).
- **Built with:** `respell_batch.py prep --auto` / `build` (lane `cva/build.sh`; `--auto` applied no letters, so the access edits were made by a lane script): 9 rows proven by objeq_rename, 0 left; the thin-row change was made by hand after the first gate stopped at step 7b (owner ports gain LNK2005: the respelt statics were defined by both the initializer and the atexit row).

## Tracker moves: 5 (EXPECTED_MOVES = dry run)
- 0x013B8A2C: split_unknown -> agree_std; 0x013B8A28: agree_descriptive -> agree_pdb;
- 0x00AF8860, 0x00AF8BC0, 0x00AF8C50: agree_unverified -> agree_descriptive.
- 0x013B8A38 / 0x013B8A44 stay agree_std with the private spelling. The initializers 0x0121A460 / A4F0 / A580 and the atexit rows 0x01228D00 / 40 / 80 stay standin (`_$E1` / `_$E2` selves; not this kit's records).

## Gate
Gated at 87ce3ed452 (second gate): **KIT_P5C_CVA_1_GATES_PASS**. The log is `logs/land_check.log`; moves 5 = expected 5.
