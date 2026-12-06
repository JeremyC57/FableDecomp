# runs/uTN (agent BEH25, 2026-12-06): the CThingTrackNode ctor unit (0x00837C70 binds ??0CThingPhysical@@QAE@K@Z)

Worktree HEAD 47dbacaa66. Grade: vland strict headers + strict leaf, `--recheck-landed`, HOVL = `HEADERS/` (src/ mirrors rows/ via syncsrc.sh, so
the ctor and thin ??_G rows' `#include` of the dtor row read the run's version). `logs/vland_new.log`: 6 rows, 5 RELOCATION_MATCH + 1 MATCH,
every test PASS (HEAD's registered PassPatterns; tests unchanged), 0 RELOC_IDENTITY. One WARN: STANDIN_LEAF on the thin ??_G 0x00838500 (catalog
`scalar_deleting_destructor`, as BEH24's thin rows).

| address | role | old self | new self | grade | vtgate2 |
|---|---|---|---|---|---|
| 0x00837C70 | ctor (scope 2) | `??0CThingTrackNode@@QAE@XZ` | same | RELOCATION_MATCH | OK |
| 0x00836D00 | ~CThingTrackNode (port) | `??1CThingTrackNode@@UAE@XZ` | same | RELOCATION_MATCH | OK |
| 0x00838500 | thin ??_G of 0x00836D00 (port) | `??_GCThingTrackNode@@UAEPAXI@Z` | same | RELOCATION_MATCH | OK |
| 0x00837CE0 | slot 3 (respell + port) | made-up `?SerialiseGameState@CThingTrackNode@@QAE_NPAVCPersistContext@@@Z` | `?SerialiseGameState@CThingTrackNode@@UAE_NAAVCPersistContext@@@Z` | RELOCATION_MATCH | OK |
| 0x008384F0 | slot 19 (respell) | made-up `?WorldUpdate@CThingTrackNode@@QAE_NXZ` | `?WorldUpdate@CThingTrackNode@@UAE_NXZ` (FableWin, one PDB set) | MATCH | OK |
| 0x00837040 | slot 27 (respell + port) | made-up `?DrawIsDrawable@CThingTrackNode@@QAE_NXZ` | `?DrawIsDrawable@CThingTrackNode@@UBE_NXZ` | RELOCATION_MATCH | OK |

Why six rows: a ctor on the shared headers stores the vptrs, so its TU emits `??_7CThingTrackNode`, `??_7CThingGameObject`, the CIntelligentPointer
vftable and their `??_G`s. vtgate2 on the first trial (`logs/trials.txt`) wanted slots 3 / 19 / 27 bound to the landed made-up non-virtual
selves, and the ctor TU's `??_GCThingTrackNode` was the implicit-dtor form (41 bytes, no vptr store) v retail's 47. Retail's TU (thing_track_node,
0x00836C50..0x0083852F) holds the ctor, the dtor 0x00836D00 and the ??_G 0x00838500 together, so the ctor row includes the dtor row (Option S) and
the ??_G row is a thin row of the dtor row: symeq `logs/symeq_G.txt` d5b2ae739332 (14 insns) in all three objects, retail's inlined form.

Checks:
- vtgate2 with `VTG_EXTRA=SELF_SYMBOLS.tsv` (`logs/vtgate2.txt`): GATE2 OK x6 (??_7CThingTrackNode 71 slots, slot 0 ??_G EQ 47; ??_7CThingGameObject
  71 slots, slot 0 EQ 28 = 0x005298C0; CIntelligentPointer slot 0 EQ 30). Slot 2 (0x00837570 Save, no landed row) is a PDB-name NOTE.
- pk_all on the six objects (`PK_post.tsv`, measured on HEAD's tables, FABLE_ROOT = the worktree, not a post-landing shadow): 0 NEQ. HEAD's six objects (land_check pre, pk_head): 3 NEQ
  (`??_GCThingTrackNode` 49 v 47 in 0x00836D00's, `??1CThingGameObject@@QAE@XZ` 11 v 40 in 0x00837C70's, `??0CThingTrackNode@@QAE@XZ` 29 v 108 in
  0x00838500's): the port cures all three.
- The ctor's base call: `call ??0CThingPhysical@@QAE@K@Z` (REL32) at +0x6, retail `call 0x005296B0`; no row of the run binds `??0CThing@@QAE@J@Z`.
- Relocation symbols: vland RELOCATION_MATCH with no RELOC_NAME / RELOC_IDENTITY WARN on any row.
- No landed row outside the run `#include`s any of the six HEAD files (grep of rebuild/src and rebuild/tests: 0 each).
- NF532-4 identity: none of the new selves is a self, a bound spelling or a `// Leaf:` at another address.

Headers: engine/CThingTrackNode.h only (`logs/CThingTrackNode.h.diff`, add-only): new `FABLE_RETAIL_CTHINGTRACKNODE_OVERRIDES` (~CThingTrackNode,
SerialiseGameState, OnInitialActivate, WorldUpdate, DrawGetEditDrawInfo, DrawIsDrawable; Save / IsEntitySerialisable / DrawPreparePrimitivesForRendering
under `#ifndef` of the older _SAVE / _VSLOTS / _DRAWPREPARE opt-ins). hdrcheck2 (`logs/hdrcheck2.txt`): default and every pre-existing macro `=same`
(the new macro DIFF by design). Includer proof (ppid.py, direct + one header level, `logs/ppid.txt`): 23 files, 0 differ. Not in BRIEF_DEF20's set.

Table: TABLE_CHANGES.tsv deletes the made-up `?GetDisplayEngine@CThingTrackNode@@QAEPAVCDisplayEngine@@XZ` 0x004C7A70 (its only witness is 0x00837040,
now binding the address's self `?PeekComponent@CThing@@QBEABVCMainGameComponent@@XZ`). SLOT_TABLE_CHANGES_ok.tsv: 6 slotscreen-kept
`??_7CThingTrackNode` lines (slots 2, 4, 10, 22, 25, 36), each target's manifest name the slot's method; 0x00837B30's manifest module is the
propagated `CThingStaticMeshPrimitive_837b30`, so relabel.tsv sets it to CThingTrackNode. apply_table on the shadow copy: multi-target 22 -> 22.

EXPECTED_MOVES.tsv (trksim2: rows, SELF_SYMBOLS, TABLE_CHANGES, the slot lines and relabel applied): 4 moves to agree_pdb (0x00837040, 0x00837CE0,
0x008384F0 agree_unverified; 0x00837570 new via the slot-2 line).

Option S (RULINGS_NEEDED 1): the ctor row includes the dtor row, so 0x00837C70 becomes a second definer of `??1CThingTrackNode@@UAE@XZ` (the
same body, one retail TU), as landing beh24 ruling 1 made 0x004C8310 a third owner of `??3CThing@@KIXPAX@Z`. Without it the ctor TU's ??_G is the
28-byte call form (trial 3 in `logs/trials.txt`, measured) or, with no destructor declared, the 41-byte implicit form (trial 2).

T3: 0x00837CE0 is a binder on T3 nf310 line 1021 (0x006A5AF0, `?SerialiseGameState@CThingPhysical@@UAE_NAAVCPersistContext@@@Z`): it now binds the
PDB virtual. The line stays open for 0x0083C230 (CThingSwitch) and 0x0083D940; the line names 0x00837CE0 only in its reason column, which the holds stage
does not read. land_check pre: claim copy (`logs/land_check_pre.log`) stops only on the claim line; no-claim copy
(`logs/land_check_pre_noclaim.log`) PASS (screen, holds, results 6, stale, HEAD graded + pk_head on all 6); the port copy with T3PORT=nf310 PASS too.
relabel.tsv (0x00837B30, not a run row) is for coordinator/relabel_tab.py, which applies by address: build_candidates.ps1 and
auto-re-candidates already say CThingTrackNode, so only the functions.tsv module changes (`CThingStaticMeshPrimitive_837b30`).
