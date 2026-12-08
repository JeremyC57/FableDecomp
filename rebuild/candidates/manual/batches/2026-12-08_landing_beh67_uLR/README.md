# Landing BEH67 uLR (2026-12-08): 0x0091E4B0 ported onto the real GetAllThings<IsRegionNode> call, 0x0091E660 its thin instance row

This record covers 2 rows, landed in two parts, and 1 tracker move: 0x0091E660 split_unknown → agree_std (ruling RN67-6 below). agree_pdb is unchanged at 34,138.

| part | row | kind |
|---|---|---|
| this folder | 0x0091E4B0 `?Update@CAIStateGroup_MinionLeaveRegion@@MAEXXZ`: the body calls `CThingSearchTools::GetAllThings<const CThing>` with an anonymous-namespace `CThingFilter_IsRegionNode` (FableWin type record 0x5FC76) and a `std::vector<const CThing*>`. ExitPoint is the Ego_r `C3DVector` (header opt-in below). The row-local ThingVector / CThingSearchToolsMethods / GetNodes / ExitPosition views are gone. Strict RELOCATION_MATCH PASS. | port |
| `rerun_0091e660/` | 0x0091E660: made-up `??$GetAllThings@VCThing@@U?$CResultVector...@CThingSearchToolsMethods@@...` → `??$GetAllThings@$$CBVCThing@@V?$vector@PBVCThing@@...@VCThingFilter_IsRegionNode@?A0x...@@@CThingSearchTools@@QBEX...` (Ego_r 0x00941F10, FableWin 0x02C14DA0). It is a thin Option S row on 0x0091E4B0; FableWin's ai_state_group_minion_leave_region.obj holds both. RELOCATION_MATCH PASS. | thin respell |

The agent's record is `AGENT_README.md`, with its gate logs in `agent_logs/`.

## Table and T3 changes
- reloc_bindings: one delete, `?GetAllRegionNodes@CThingSearchToolsMethods@@QAEXABUCThingFilter_IsRegionNode@@PAUThingVector@@@Z 0091e660` (the made-up
  stand-in, witness 0x0091E4B0). Nothing is added, because 0x0091E4B0 calls the instance its own TU defines. Multi-target lines stay at 21.
- **For account B:** a new row that calls `?GetAllRegionNodes@CThingSearchToolsMethods@@...` no longer binds. The real callee is the TU-local
  instance above, which only 0x0091E4B0's TU can emit.
- T3: both 0x0091E4B0 lines, nf322 and nF325 (`T3_PULL.tsv`, retired). Both ask for the KEEP_ALIAS body port that removes the last row-local alias
  views, and this run does exactly that. `nF325` is the source label as written in the queue, not a typo of nf325.

## Header
`engine/CAIStateGroup_MinionLeaveRegion.h` gets an add-only opt-in, `FABLE_RETAIL_CAISTATEGROUP_MINIONLEAVEREGION_EXITPOINT`: `C3DVector ExitPoint` at +0x14
(Ego_r) in place of the three floats. It has the same offsets and size, and the moved default-path asserts are pinned with `FABLE_STATIC_ASSERT_AT`. This
was claimed as an A header item on 2026-12-08.
- Includer proof `coordinator/PPID_CAIStateGroup_MinionLeaveRegion.txt` (HEAD's header as overlay): of 5 landed includers, only 0x0091E4B0 differs,
  because it is the row that defines the opt-in. There were 0 errors.

## Rulings (coordinator)
1. **RN67-5: accept.** s_unit_check compared the thin member's Leaf with the unit object's DEF symbols exactly, so the anonymous-namespace hash
   (it hashes the build path) failed the unit.
   - The tool now matches as the grader and lander do: hash wildcarded, or a `?A0x` prefix Leaf cut at its first hash (land_scripted's rule).
     Any other difference still fails.
   - Full catalog (`--objdir` land/beh67/rcw): original tool, first patch and this patch all give `303 checked, 3 failed, 2 unchecked, 492
     implicit (3 verified)`. The 3 failures are HEAD's known ones.
   - On this unit's landed object: the original tool and the first patch FAIL; this patch reports OK, DEF checked
     (`coordinator/s_unit_check_controls.txt`, `s_unit_check_unit.txt`).
2. **Landing artefact: the Leaf must use the prefix form.**
   - The first land held 0x0091E660 at the landing recheck: RELOCATION_MATCH PASS, but its Leaf and RESULTS `new` carried FableWin's full
     `?A0x70b12cb6`, and land_scripted accepts an anonymous leaf only in the prefix form (GOTCHAS beh40 / beh55).
   - The thin row was re-landed alone (`rerun_0091e660/`) with Leaf `...VCThingFilter_IsRegionNode@?A0x` and the body unchanged.
   - self_symbols carries the build's symbol, as in every landed anonymous row.
3. **RN67-6: 0x0091E660 tracks agree_std, not agree_pdb (tracker limitation).**
   - The full PDB spelling (hash 70b12cb6) is in the tracker's PDB set, but `naming_status.anonymous_aliases` only merges hash variants measured
     at the same address. This row has one spelling, the self with the build hash, so it falls to `is_std` (std:: template arguments).
   - The agent's precedent 0x0087DB50 is agree_std the same way. 101 landed one-spelling anonymous rows are agree_std, against 23 agree_pdb, and
     each agree_pdb one has a caller binding carrying the PDB hash.
   - The derive step classes the owner→instance call as `missing_anon` and proposes no line (`coordinator/derive_summary_0091e4b0.txt`).
   - So no binding is invented, and the expected move is corrected to agree_std. A naming_status follow-up (merge a lone anonymous self with
     its PDB-set spelling) is queued; it is a tracker change both accounts read, so it gets its own `tools:` commit with a full before / after diff.

## Coordinator checks
- The drift check passed: orig/ of both rows equalled HEAD; the header and its includes were unchanged since the agent's base 37b88c577e.
- land_check pre PASS for both parts.
- Lander:
  - First part: 1 landed, 1 held (above); table delete 1, multi-target 21 → 21.
  - Rerun: 1 landed, 0 held. land_check crashed after the lander while writing its log, because the batch name `.../rerun_0091e660` has a `/`
    (GOTCHAS line). The lander's recheck log (`rerun_0091e660/logs/recheck.log`) shows 0x0091E660 RELOCATION_MATCH PASS. There are no
    includers to recheck and no table step.
- Tracker against the pre-landing base: exactly the 1 expected move.
- pk_all --leaf OK on both objects. Witness OK (control 1 / 1 for 0x0091E4B0, 0 / 0 for the rerun).
