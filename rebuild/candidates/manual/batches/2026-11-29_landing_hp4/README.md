# HP4 landing (2026-11-29): the booked header work

The hand-back is in `pending/2026-11-29_hp4_handback/` (NOTES.md, VERDICTS.tsv, RULINGS_NEEDED.tsv, evidence/). Before copying, every
unit's orig rows, tests and the CWorldMap.h base were checked equal to HEAD.

## Landed (land_scripted, 6 rows; 0 held)
| Unit | Batch | Rows | Change |
|---|---|---|---|
| defclass_ctor | `2026-11-29_landing_hp4_defclass` | 0x0042D9E0 | The self is respelled `??0CDefClassBase@@AAE@XZ` (Ego_d + FableWin, RHP2-3), pick-any, in HP1's 0x00430370 form. Strict goes from HEADER_POLICY to RELOCATION_MATCH. Closes the 0x0042D9E0 split |
| scriptbase_makeone | `2026-11-29_landing_hp4_scriptbase` | 0x006E7A60, 0x006E70A0, 0x004AB170 | Ported onto engine/CScriptGameResourceObjectBase.h. The `MakeOne` scaffolding helper (not a retail function; the graded symbols are the `??_G` destructors) moves into an anonymous namespace, which clears the whole-set `?MakeOne@@YAPAXXZ` duplicate. Leaf lines added. 0x004AB170 answers T3 line nf328 0x004AB170, closed by `--release-t3 nf328` |
| worldmap_loadall | `2026-11-29_landing_hp4_worldmap` | 0x004FE2A0, binder 0x00507C30 | New add-only opt-in `FABLE_RETAIL_CWORLDMAP_LOADALL_PROTECTED` in engine/CWorldMap.h. The self goes QAE -> IAE (Ego_r + FableWin), from agree_unverified to agree_pdb. The binder's table line was rewitnessed by hand: `reloc_bindings.tsv` 0x004FE2A0 / 0x00507C30 QAE -> IAE |

## Gates (HP4, plus the coordinator's checks)
- **Rows:** every leaf is raw-equal HEAD v new; all rows pass strict; the pick-any and Leaf-line rows also pass strict-leaf. pk finds 0
  NEQ in any new object.
- **Link:** one combined /FORCE link of the 12 rows (CVolume's included) and 8 definers: HEAD 7 duplicates -> new 0. A planted control
  adds 1.
- **Headers:** equiv_check over the include closure (242 rows) finds 0 that differ; its planted control flags 225. pin_asserts finds 0
  pinned. No `__asm` / `naked` / `_emit`.
- **Tracker** (the coordinator's run against the pre-landing status): 0 new splits; 0x0042D9E0 closes; agree_pdb 31,481 -> 31,483.

## Records
- **self_symbols.tsv:** 6 lines (4 replaced in place, 2 inserted by address).
- **descriptive_names.tsv** gains two `best-evidence:pdb-name-wchar-mangling` lines (R495-W), for 0x00540320 KeyPressed and 0x0054F4B0
  GetCharWidthW.
- **T3 queue:**
  - NF491's 9 header-edit lines are matched by tag and address, not line number.
  - 0x00540320 is closed (RHP4-6) and kept in `2026-11-29_landing_hp4_worldmap/T3_CLOSED_HP4.tsv`.
  - The other 8 keep their line with HP3's blocker as the reason.
  - 0x0054F4B0's line now names the caller respell at 0x0054FB10.

## Held
- **0x00BF8810 / bgtree_private (RHP4-1).** HP4 found the 118 missing bytes: four retail blocks the HEAD row lacks.
  - Its best attempt reaches 912 B, equal length, but NEQ in register choice in the last block.
  - A row that still grades DIFFER does not replace a landed row. The attempt is in `pending/2026-11-29_hp4_handback/`.
  - This is byte-matching work, outside the naming plan (section 7).
- **The CSurface pair 0x009F40A0 / 0x009F3B00 (RHP4-5):** HP5 takes it. Test RHP3-1 with the owner's flags first, else Option S owned
  by 0x009F33E0.
- **The friend units (item 4) were not started.** The conditions hold for 0x00A02140 and 0x009D52D0, and these go to HP5.
  0x008F5FA0 goes to research holds: its caller is the stand-in `RetailMap`.
- **NAME_FIXES** (0x00BF7DF0 GetDesiredLODBand, 0x009F2F60, 0x00A674B0): all three ride held units, so none is respelled now.

## Departures accepted (RHP4-7)
- The item 1 sweep ran four compile batches, past the one-job cap.
- Three prechecks shared a call with their compile.
- HP4 took over the finished HP3's bgtree locks (now released).
- One call carried a stray `rm` of a variable path; the permission layer denied it, so nothing ran.
