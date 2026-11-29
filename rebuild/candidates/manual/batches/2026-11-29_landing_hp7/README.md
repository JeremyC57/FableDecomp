# HP7 landing (2026-11-29): CScriptThing wrapper respells, local-model ports, add-only declarations

The hand-back is in `pending/2026-11-29_hp7_handback/`: NOTES.md, PILOT.md, VERDICTS.tsv, RULINGS_NEEDED.tsv, DEBT.tsv, tools/
(`gen_port.py`, `gen_decls.py`). The rulings are RHP7-1..10 in BRIEF_NF_BATCH.md.

## Landed (land_scripted, 74 rows; 0 held), plus 8 header blocks
| Unit | Batch | Rows | Change |
|---|---|---:|---|
| (headers) | | | Add-only `#ifdef FABLE_RETAIL_<CLASS>_HP7_DECLS` member declarations from both PDB sets (RHP7-6). The headers are C3DAnimationManager, CConsole, CEngineComponent, CStartupDefinitionManager, CTCCombat, CTCCreatureNavigation, CVolume and CWorld. 7 asserts are pinned with `_AT` |
| decl_port | `2026-11-29_landing_hp7_decl_port` | 10 | rows ported onto the new declarations |
| cst_wrap_a | `2026-11-29_landing_hp7_cst_wrap_a` | 32 | census rows: the `PImp.Data->` wrapper respelled to the EQ form `PImp->`. 4 rows also reorder the wrapper's null test (RHP7-4) |
| cst_wrap_a_selves | `2026-11-29_landing_hp7_cst_wrap_a_selves` | 3 | pick-any selves 0x004AAB10 MsgIsUsedBy, 0x004AABB0 MsgIsHitByWithProjectileWeapon, 0x004AABF0 MsgExpressionPerformedTo |
| port_pilot | `2026-11-29_landing_hp7_port_pilot` | 6 | local models ported onto the class header (one unit per row) |
| port_scale | `2026-11-29_landing_hp7_port_scale` | 23 | the same, scaled inside the generator-ready subset (R499-1; the pilot was 12%) |

## Gates
**HP7's:**
- vland HEAD and new, non-strict and strict: none worse, and 16 go HEADER_POLICY -> PASS.
- Leaves raw-equal.
- Item 1 pk: 52 NEQ copies turn EQ, 0 new NEQ.
- `??_7` definers unchanged, with a planted control.
- equiv_check over the 2,054-row closure: 0 differ; the planted control flags 1,006.
- A compiled old-spelling census of 76 rows.
- Link: 0 added in every set.

**Callee check:** HP7 compared relocation pairs HEAD v new, with reloc_identity, and found them equal for all changed rows. That check
is **differential**: it shows the ports add no wrong binding, not that every binding is right.

**The coordinator's, on the landed tree.** HP7's pk / link / tracker runs had all 82 rows applied, and 7 are held, so the landed set was
re-measured:
- **Held rows:** the three landing selves' member names appear in none of the held rows (the five cst_wrap_t3 census rows,
  0x00E0D210, and the seven local-model rows).
- **Uncompiled census rows:** the three HP7 could not compile (0x00568850, 0x00946670 and 0x00C35130, under NF501's locks) were compiled
  with reloc_identity. None binds any HP7 target.
- **vland:** all 74 MATCH / RELOCATION_MATCH. /FORCE link of the 74: 0 duplicates.
- **Q10, CTCBase slots:** each of 0x00686850 / 60 / 70 / 0x006868D0 sits at one slot index (4 / 5 / 6 / 12) in every vftable that holds
  it (228 / 344 / 205 / 339 vftables). Every one is a CTC* component class, CTCBase included.
- **Catalog:** 17 relabels (Module, the auto-re-candidates name, the manifest name), applied before the tracker compare (RHP7-7).
- **Tracker** against the pre-landing status: 0 new splits.
  - 38 addresses -> agree_pdb (22 split_fixable, 16 rtti_identified); 4 narrowed (0x00686870, 0x00A67440, 0x00A67450, 0x00B59750).
  - Address for address, this equals HP7's hp7f dry run minus exactly what did not land: 0x004AAAF0 / 0x004AAB30 (held) and
    0x0042D9D0 (held in the pilot).

## Held (to HP8)
- **cst_wrap_t3** (7 rows) waits for 0x00E0D210 (cl /Zs once vland grades it MATCH, RHP7-2) and a pk of the seven local-model rows.
- **The two selves 0x004AAAF0 / 0x004AAB30** wait with it. If any copy is NEQ they go to holds.
- **The 77 virtual declarations:** only those whose vftable is fully named up to the slot.
- **The CSurface::Unswizzle declaration.**
- **Header health:** 69 rows hold because their header branch does not compile alone.

## Debt
137 lines added to `naming/DEBT_BY_CLASS.tsv`: HP7's DEBT.tsv, plus one line for the row-local CScriptThing wrapper copies in several
textual forms (retail has one inline body).

## Departures (accepted, recorded: RHP7-8)
- A stray write to `/tmp/x1`.
- A command containing `rm -f /dev/null` that the permission system denied. This is the fourth `rm` attempt across agents today.
- One background job combined a cl check and a grade.
- A half-written scratch tree was removed with clean.py.
- HP7 stopped its own jobs with kill.
- Four census rows were not compiled (three are covered above; the fourth is a libvorbis C file).
- An earlier tracker run is superseded.
