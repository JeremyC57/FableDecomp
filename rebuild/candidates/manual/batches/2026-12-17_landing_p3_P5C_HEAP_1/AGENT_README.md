# P5C_HEAP_1: the four particle / lighting object heaps take their PDB names LOCAL_HEAP_<Class> (agent C, PLAN5 round 2), 6 tracker moves

The static object heaps of the particle engine and of the lighting manager each had two or three spellings in the landed rows
(`RandomAccelerationHeap`, `ParticleHeap`, `DecalHeap`, `g_UnprovenDynamicHeap_<addr>`, `g_ShadowedSpotLightHeap`). Every PDB names
them with the engine's `LOCAL_HEAP_<Class>` macro identifiers:
- **Ego_r and FableWin:** the procs `dynamic initializer for 'LOCAL_HEAP_<Class>'` and `dynamic atexit destructor for 'LOCAL_HEAP_<Class>'` in particle.obj and engine_lighting.obj;
- **Ego_d:** the S_PUB32 data symbols (`ghidra_out/egod_carved_names.tsv`).

| datum | heap (TLC) | new spelling | evidence | binders respelt |
|---|---|---|---|---|
| 0x013D2E38 | `CDynamicObjectHeap<24,853>` | `?LOCAL_HEAP_CRandomAcceleration@@3V?$CDynamicObjectHeap@$0BI@$0DFF@@@A` | exact Ego_d spelling; Ego_r + FableWin procs | 0x00AF8620, 0x00AF8680, 0x012244F0 (initializer), 0x0122AC70 |
| 0x013D7E50 | `CDynamicObjectHeap<156,2100>` | `?LOCAL_HEAP_CParticle@@3V?$CDynamicObjectHeap@$0JM@$0IDE@@@A` | PDB identifier; Ego_d's heap is `<172,1905>` (another build's CParticle size) | 0x00AF8650, 0x00AF86C0 (the initializer 0x01224540 already spelt it) |
| 0x01427E20 | `CDynamicObjectHeap<116,529>` | `?LOCAL_HEAP_CDecal@@3V?$CDynamicObjectHeap@$0HE@$0CBB@@@A` | PDB identifier; Ego_d's heap is `<132,465>` | 0x00AF8AD0, 0x00AF8B00, 0x01224590 (initializer), 0x0122ACB0 |
| 0x01437450 | `CDynamicObjectHeap<56,16>` | `?LOCAL_HEAP_CEngineLightingManager__ManagerShadowedSpotLight@@3V?$CDynamicObjectHeap@$0DI@$0BA@@@A` | exact Ego_d spelling; Ego_r + FableWin procs | 0x00B480E0: the name, and its local `CDynamicObjectHeap` template becomes a `class` (retail mangles `V`, the row spelt `U`) |

- TLC's heap arguments come from the RTTI of the vtable each initializer stores (`.?AV?$CDynamicObjectHeap@$0BI@$0DFF@@@` etc.), as the rows' own notes record.
- **DECISIONS.tsv:**
  - 0x013D2E38 and 0x01437450 take a PDB name (basis empty).
  - 0x013D7E50 and 0x01427E20 take the PDB identifier with TLC's arguments: basis `best-evidence:pdb-identifier-tlc-heap-args`, one DESCRIPTIVE add each, since the full spelling is in no PDB name set.
  - decisions_check: all pass.
- **TABLE_CHANGES:** 6 deletes of the old spellings and 2 adds.
  - The LOCAL_HEAP_CRandomAcceleration / LOCAL_HEAP_CDecal adds are witnessed by their initializers (0x012244F0, 0x01224590), which define the heaps.
  - That is what lets the tracker close 0x012244F0 (R498-2).

**Built with:** `respell_batch.py prep` / `build` at f9a25a7adb. Edits come from one script (lane `heap/edit.sh`: whole-word renames in 11 row sources and 6 tests, plus the class key line in 0x00B480E0 and its test). **11 rows proven by objeq_rename** (11 RENAME lines), 0 left.

**Tracker moves: 6** (EXPECTED_MOVES = dry run; respell_batch predicted 2, and its FINDINGS lines are superseded by the dry run):
- 0x013D2E38: split_unknown -> agree_pdb;
- 0x01437450: split_fixable -> agree_pdb;
- 0x013D7E50, 0x01427E20: split_unknown -> agree_descriptive;
- 0x012244F0, 0x01224780 (the initializers of the RandomAcceleration / ShadowedSpotLight heaps): standin -> agree_std.

No record moves backward.

## Gate

Gated at f9a25a7adb (first gate): **KIT_P5C_HEAP_1_GATES_PASS**. The log is `logs/land_check.log`.

| Step | Result |
|---|---|
| 1 | include_gate: 17 changed paths, 0 includer lines |
| 3 | 8 table lines (6 delete, 2 add); multi-target 44 -> 44; 2 descriptive lines; 0 left on an old spelling |
| 3d / 3b | 6 symbols lose their last address (the six old spellings); residual binders 0 |
| 4 | regrade **11 / 11** MATCH or RELOCATION_MATCH with PASS (strict headers + strict leaf) |
| 5 | pk_all EQ 5, NOADDR 18, NEQ 0 gained (1 NEQ copy the HEAD object also has, unchanged) |
| 6 / 6b | vtgate2: 4 objects with a vftable, 4 OK; strong-definition 0 clashes (8 HEAD debt); 0 new selves |
| 7b | owner link: LNK2005 / LNK1169 lines 2 on both sides, 0 gained (the stand-in `?ClearCachedDefs@@YIXXZ` at 0x0122AC70 / 0x0122ACB0, HEAD debt; see LEFT) |
| 8 | moves **6**, expected 6; 0 addresses gain a spelling outside EXPECTED_MOVES |
| 9 | UNMATCHED_NOW.tsv drops 2 (0x0122AC70 / 0x0122ACB0, "baked data address, not counted until spelled": they now spell the heap's name) |

## LEFT / next

- The three stand-in atexit thunks 0x0122AC70 / 0x0122AC90 / 0x0122ACB0 (`?ClearCachedDefs@@YIXXZ`, one stand-in name at three addresses) are the `_$E2` thunks of these initializers.
  - They stay split_unknown here.
  - They take the EP thin-row route in a later EP kit: 0x0122AC70 would close (its datum is now agree_pdb), and the other two go to standin.
- 0x01224540 and 0x01224590 stay standin: their datums are agree_descriptive.
- 0x00B49010 `CreateMoreBlocks` (C7, a PDB hint) is not touched.

## Known

- 0x00B480E0 is in SHARED_ROWS.tsv (lanes A, B, C: CManagerShadowedSpotLight and the vector rows bind through it). No pending kit
  (pending/*/FILES.tsv, OWNERS.tsv) holds it at f9a25a7adb. The kit changes only the heap's name and class key.
- None of the rows are in RESERVED.tsv.
- B7 note for the coordinator: 0x01437450 is the B7 record in this kit (data_other, class-key letter). The other B7 records are vftable spellings bound through rows with local class models; see the hand-off message.

## Landing block

- Queue subject: `land: P5C_HEAP_1, the particle and lighting object heaps take their PDB names LOCAL_HEAP_<Class>, 11 rows, 6 tracker moves`
- Body: `Ego_r / FableWin dynamic initializer procs and Ego_d publics name the heaps LOCAL_HEAP_CRandomAcceleration / CParticle / CDecal / CEngineLightingManager__ManagerShadowedSpotLight; 11 binder rows respelt (objeq_rename), 0x00B480E0's local heap template takes the class key retail mangles; Particle / Decal keep TLC's heap arguments with a best-evidence line. Gated: 6 moves = expected.`
