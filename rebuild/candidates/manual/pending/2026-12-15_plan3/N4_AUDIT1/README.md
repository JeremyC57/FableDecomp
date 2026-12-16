# N4_AUDIT1: the same-object callee gap, sized, and the post-N1_TOOLS5 3d audit

Read-only audit for PLAN3 (N4, tools-and-audit agent, round 1). Tip measured: `eae406f5fe` (origin/FullDecomp, 2026-12-16).
Nothing here changes a table, a row or the gate. This folder holds addresses, symbols and verdicts, plus the lane scripts that produced them.

## Verdict

**The same-object callee gap does not exist.** FINDINGS 1774 / 1776 (2026-12-16) reported that 16 landed rows grade
RELOCATION_MATCH while calling their own pick-any copy of `??MCCharString@@QBE_NABV0@@Z`, and that census/drv.py follows a call into
a same-object COMDAT. Both claims come from a build-flag artifact in the probe, not from the grader or the census:

1. None of the 16 rows (`0x004B9D00 0x006BCEC0 0x006BD6A0 0x0071F890 0x00721640 0x00756100 0x00756BE0 0x007ACBB0 0x007ACC00
   0x007AEBE0 0x008ADF10 0x009AADB0 0x009AAE00 0x009AC700 0x009D4810 0x009EEC10`) has a `CompilerFlags` line in
   `rebuild/build_candidates.ps1`. The probe's build script read flags with an awk that takes the first `CompilerFlags` line *after* the
   row's `Source` line, so a row without flags inherited the next entry's. For 0x008ADF10 that is line 311153, `/O2 /Oy /W3 /Os`. The
   probe's build table shows `/Os` for all 16.
2. With catalog flags, all 16 grade RELOCATION_MATCH, and the leaf relocates straight to `??M?$CBasicString@D@@QBE_NABV0@@Z`. Retail's
   target there is 0x00429950, which is right. This was read two ways:
   - the census path (`verify_and_land.parity_of` and `reloc_identity.check`);
   - a direct COFF read of the leaf's section (`tools/leafrel.py`), on objects from that path and from `c32x/fx/cc.py` with no extra
     flags.

   0 of 16 leaves reference `??MCCharString`.
3. With `/Os` added (0x008ADF10, 0x004B9D00), the leaf does call the object's own `??MCCharString` copy, but the rows grade
   `DIFFER(46v65)` and `DIFFER(93v115)`. So that object is not the landed one.
4. drv.py has no call-following code. It writes the pairs that `reloc_identity.check` reads from the graded leaf block, and nothing else.

What still holds: those objects emit an unreferenced pick-any `??MCCharString` copy. That is a no-home copy (N1_K6O's subject), not a
wrong callee. The probe's 226-definer shape table (22 "/Os or pragma" copies) may be inflated by the same flag lookup. The coordinator
has asked N1 to redo it with per-entry flags (orphan_check's `compile_row`).

## The general check, run cheaply (no mass recompile; coordinator scope cut)

Check: for every graded leaf relocation, tag it **D** if the row's own object defines the symbol, else **U**. Compare each D pair's retail
target (the grader's `reloc_identity` pairs, from the census cache) with the symbol's self home (`self_symbols.tsv`) and with
`reloc_bindings.tsv`.

- **Pairs:** the census cache (`$S/census/cache`, built at 110a0fe10b, keyed by source sha1). Its staleness was checked with `inv.py`'s
  logic and no `--apply`. The 28 missing or stale rows were recompiled into the lane with a drv.py copy (`tools/drv_lane.py`).
- **D lists:** orphan_check's symbol cache (`$S/orphan_cache`, read only), looked up by orphan_check's own key (gcc cpp text + catalog
  flags + source path). Two rows of the nine-row list were compiled in the lane.

**Sample:**

| Measure | Count |
|---|---|
| Graded rows at the tip | 58,181 |
| Rows with a D list, checked | 34,494 (59 %) |
| Leaf pairs read | 142,718 |
| D pairs | 27,082 |
| U pairs | 115,636 |

**Control, recorded vs unrecorded:**

| Pairs | Not in `reloc_bindings.tsv` |
|---|---|
| D (own-object symbol) | 16 of 27,082 (0.06 %) |
| U (external symbol) | 23 of 115,636 (0.02 %) |

Own-object callees are graded, recorded at landing, and visible to the tracker the same way external callees are. No blind spot hides them.

**D pairs by pattern** (`tables/D_PAIR_COUNTS.tsv`):

| Pattern | Total | Recorded, this row a witness | Recorded, other rows only | Not in table |
|---|---|---|---|---|
| wrong callee: symbol's self home is elsewhere | 7 | 6 | 1 | 0 |
| no home; retail target's landed self has another name | 1,415 | 860 | 551 | 4 |
| copy with no home, bound only by this row | 2,187 | 2,185 | 0 | 2 |
| copy with no home, also bound by other rows at the same target | 6,995 | 14 | 6,981 | 0 |
| duplicate definer (copy of another row's self, right target) | 4,688 | 1,019 | 3,667 | 2 |
| own self (recursion) | 233 | 162 | 71 | 0 |
| data (vftables, literals, statics), counted apart | 10,955 | 3,330 | 7,618 | 7 |
| TU-local (`?A0x`, `_$E`, `?$S`), counted apart | 603 | 589 | 13 | 1 |

Reading:

- The 1,415 "target has another self" pairs (1,063 rows) are ordinary binder-versus-self spelling state, already in `reloc_bindings`
  and counted by the tracker. Most are stand-in selves, e.g. `??0_Rb_tree_T_node0x24_00cdbf70` (66), `?Compare@?$CBasicString@D@@`
  (40), `?Uninit_copy` (31).
- The 7 self-home-elsewhere pairs (`tables/D_PAIRS_SELF_HOME_ELSEWHERE.tsv`) are one-name-two-address bindings already in the table.
  Rows: 0x0041E6D3, 0x004759AD, 0x005CA68E, 0x00A71910, 0x00B3CB30, 0x00D0F640, 0x00D45060.
- The 16 unrecorded D pairs (`tables/D_PAIRS_NOT_IN_TABLE.tsv`) are the lander's refused second targets or later table edits, in the
  same proportion as U pairs.

None of these is specific to own-object symbols, so no gate step is proposed for them (coordinator: "don't write a gate step for a gap
that isn't there").

**Cost:**

| Step | Time |
|---|---|
| Preprocessing every graded row for the orphan_cache key, 3 threads | 4 min 52 s |
| Lane recompile of 30 rows | about 10 s |
| Classification | seconds |

## The nine rows (duplicate definers)

From the D lists (`tables/NINE.tsv`). "Other objects defining the self" covers only the 34,494 rows that have a D list, so an absence
there is not proof.

| Row | Self | Other landed objects that define the row's self | Row defines other rows' selves |
|---|---|---|---|
| 0x00D68F00 | `??0CQ_HangingTreeEvilScript@NScript@@...` | **2: 0x00D69450, 0x00D6ED40** | 3: `??0CScriptThing` @006E7B40, `??0CTimer` @00CD4450, `??_GCScriptThing` @004AB170 |
| 0x00D80C30 | `??0CQ_HeroSoulsBriarScript@NScript@@...` | **1: 0x00D80E10** | 4: `??0CScriptGameResourceObjectBase` @006E7A60, `??0CTimer` @00CD4450, `??_GCScriptGameResourceObjectBase` @006E70A0, `??_GCScriptGameResourceObjectScriptedThingBase` @007E7520 |
| 0x009BAA10 | `?Init@CPersistContext@@...` | **1: 0x009BAE10** | 0 |
| 0x00A02C00 | `?GrowFreeArea@CHandleBasedMemoryPool@@...` | 0 seen | 0 |
| 0x00AFE220 | `??0CEnginePrimitiveParticleLine@@...` | 0 seen | 0 |
| 0x00AFE2A0 | `??0CEnginePrimitiveParticleSprite@@...` | 0 seen | 0 |
| 0x00B50C80 | `?AddWeatherMask@CEngineWeatherRenderer@@...` (lane compile) | 0 seen | 0 |
| 0x0064CC11 | `??0CStatBase@NPlayerGui@@...` (lane compile) | 0 seen | 0 |
| 0x0041DB84 | no self_symbols line; leaf `?ShowErrorMessage@CManager@NUISystem@@QAEXW4ERRORMESSAGE_TYPE@@@Z` | **0x0041CFB2 defines the leaf** (N3's same-TU stand-in body) | 0 |

The D lists do not show COMDAT selection (strong or pick-any). Each hit needs comdat_cmp and selection read in its own kit.

## Item 2: post-N1_TOOLS5 step 3d audit (done by N1; cited, not redone)

N1 audited it before handing the tools items over; the lists are in N1's lane (`names11/audit3/lands.txt`, `removed_ops.tsv`).

- Of the 13 landings since c7b6c3267b (N1_TOOLS3), only S2_12 (838836f0f9) removed an operator spelling:
  `??RCThingFilter_IsValidGossipee@@QBE_NPAVCThingAICreature@@@Z` (0x0090C900).
- N1 compiled the 11 rows at the tip that name it or include its header. 0 define it and 0 reference it.
- The one hit was a stale orphan_cache entry from before S2_12.
- No landed object still defines or references a removed operator spelling.

## Files

- `tables/D_PAIR_COUNTS.tsv`, `tables/RUN_COUNTS.txt`: the counts above.
- `tables/D_PAIRS_SELF_HOME_ELSEWHERE.tsv` (7) and `tables/D_PAIRS_NOT_IN_TABLE.tsv` (16): the listed pairs.
- `tables/NINE.tsv`: the nine-row answer.
- `tools/`: the lane scripts. They need `$S`, the census cache and the orphan cache, and are kept for reproduction only; none is a
  gate tool.
  - `phaseA.py`: pairs against the tables.
  - `phaseB.py`: D-list lookup by orphan_check's key.
  - `phaseC.py`: D/U tagging, the patterns, and the nine rows.
  - `drv_lane.py`: drv.py plus a `.du` symbol list per row.
  - `inv_list.py`: inv.py with a list output and no apply.
  - `leafrel.py`: COFF relocations of one leaf section, tagged D/U.
