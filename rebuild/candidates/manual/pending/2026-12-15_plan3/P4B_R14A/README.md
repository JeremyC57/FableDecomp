# Kit P4B_R14A (respell_batch.py): CIVCountedPointer<T> out-of-line Reset(T*) / Release / ~ copies onto their FableWin names

Agent B, PLAN5 round 15 (brief work order item 1; coordinator rulings 2 and 3 of 2026-12-17). Unit: D5_shared_counted_pointer
(assign/b), groups `?Adopt@CIVCP@@QAEXPAUObj@@@Z`, `?Reset@AutoTinyCountedHandle@@QAEXXZ`, `?Release@CIVCP@@QAEXXZ`.

## Rows: 21 (21 self respells of shared counted-pointer stand-ins)
All are unreferenced out-of-line COMDAT copies (round-14 E8/E9 scan: no caller, no absolute pointer). Each row becomes the explicit
instantiation of engine/CIVCountedPointer.h's member under its FableWin.pdb name (one PDB, owner rule 2026-11-30). The HEAD row's own
`#pragma optimize` line is kept. The tests are self-contained behaviour models (`CountedPointerModel`), as in P4B_R13A.
- **9 Reset(T*) (adopting form, 45 bytes, `FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT`):** T complete through its own header and the
  define block of a landed sibling row of the same TU (e.g. 0x00A29A90 from 0x00A249A0, 0x00A29CE0 from 0x00A25B20, 0x005E00D0 needs
  `FABLE_RETAIL_CANIMATIONENTRY_GETCOMPONENT(_BODY)` for CAnimComponentMap's definition).
  - proven (agree_pdb): 0x00AC6240 CMapFilenames, 0x00A6AF40 CManagedTextureData, 0x00A94F70 CAnimatedBlock::CDeviceIndependent (the one
    Reset name of their module, one copy); 0x00A29CE0 C3DAnimationInfo::CAnimationData (pinned between agree_pdb anchors 0x00A29C50
    Reset<C3DAnimation2> and 0x00A29D20 Reset<CMeshDataBankEntry>, one candidate in the gap: ruling 2).
  - placement guesses: 0x005E00D0 / 0x005E0130 (animation_set 1, 2 of 2), 0x00A3C900 (lib_3d_animation_state 1 of 2),
    0x00A29A90 / 0x00A29B30 (lib_mesh_data_bank 1, 3 of 5): T by module listing order.
- **12 Release / ~CIVCountedPointer copies (27 bytes):** `?Release@` and `??1` (Release inlined) compile to the same bytes (both probed EQ
  on all copies). Count-equal per TU: lib_mesh_data_bank holds 10 copies for 5 `?Release@` + 5 `??1` names (P4B_R13A's T3 line measured
  10 v 10), animation_set 2 copies for `?Release@` + `??1` of CAnimComponentBase. Placement is P4B_R13A's group-then-module-order: the
  Release group first (0x00A281F0, 0x00A28230, 0x00A28260, 0x00A28290, 0x00A28300; 0x005DFAA0), then the destructor group (0x00A29A30,
  0x00A29AC0, 0x00A29B10, 0x00A29B60, 0x00A29CC0; 0x005E0110), T order from the module listing. Independent support: the module lists
  each `??1` just before its T's Reset (286/291, 293/295, 297/299, 302/307, 328/333; animation_set 227/230), and in retail each destructor
  copy sits just before its T's Reset copy. Note: round 14's pause note called the second group "Release partners"; the module
  evidence puts them as destructors.
- `rebuild/oracles/placement_guesses.tsv`: 17 lines added (staged as the landed file plus these lines; basis `module-order` for the
  Reset copies, `group-then-module-order` for the Release / ~ copies). DECISIONS.tsv: 21 lines, `decisions_check --pending --rows`: all pass.
- **Catalog:** ORACLE_EDITS.tsv (21 `name` lines, e.g. `CIVCountedPointer<CPhysicsMesh>::~CIVCountedPointer`) and CATALOG_EDITS.tsv
  (21 `Module` lines `CIVCountedPointer<T>`); without them the tracker classes the rows `catalog_standin` (build check, logs/FINDINGS_build.tsv).
  No source file is renamed.

## Measured, not built, or left (T3_ADD.tsv: 3 lines)
- 0x00A3C990 (CSharedData Reset): C2248, CSharedData is private to C3DAnimationBlendState.
- 0x00ABFA70, 0x00A433F0, 0x00AF19F0, 0x00A29AE0, 0x00A29B80: no header defines T; the layouts are keyed by unqualified name with flattened
  bases, so gen_class_headers.py cannot give the nested class (ruling 3: T3).
- lib_3d_primitive_2 (0x00A93B30, 0x00A93B90, 0x00A94EA0, 0x00A94F50, 0x00A96580): 5 copies v 4 names, not count-equal.
- 10 HOLD rows of the `?` TU and ui_manager 0x0041BCD0 / 0x0041BD20 stay as they are (brief).
- **T3 strike for the coordinator:** P4B_R13A's T3 line "0x00A281F0 0x00A28230 0x00A28260 0x00A28290 0x00A28300 0x00A29A30 0x00A29AC0
  0x00A29B10 0x00A29B60 0x00A29CC0 (lib_mesh_data_bank)" is closed by this kit.

## Tracker moves: 21 (EXPECTED_MOVES = the tracker dry run at the gate tip, `logs/tracker_dry.txt`)
17 standin -> agree_descriptive (placement_guesses), 4 standin -> agree_pdb.

## Passed / failed / unopened
D5 Reset(T*): 9 passed, 6 failed to T3 (1 access, 5 no T definition). D5 Release / ~: 12 passed, 5 to T3 (not count-equal).

## Gate
Gated at 51206a322a (`/tmp/claude-0/s/998039617953/scratchpad/gate_slot.sh bash gate15.sh`): `KIT_P4B_R14A_GATES_PASS` (313 s; log `logs/gate.log`). Step 5 0 NEQ, step 6b clean, step 8 tracker = EXPECTED_MOVES (21).

## Landing
- **Queue subject:** `land: 21 CIVCountedPointer<T> out-of-line Reset / Release / ~ copies onto their FableWin names (4 one-PDB, 17 with a recorded placement guess), 21 tracker moves (PLAN5 kit P4B_R14A)`
- **Body:** `D5: the unreferenced CIVCountedPointer COMDAT copies of six TUs (lib_mesh_data_bank, animation_set, lib_3d_animation_state, lib_3d_mesh_file_engine_material, lib_texture_manager_2, lib_3d_primitive_2) become explicit instantiations of engine/CIVCountedPointer.h under the FableWin names; 17 placements recorded in rebuild/oracles/placement_guesses.tsv (module order; Release group before the destructor group as P4B_R13A); 9 addresses to T3.`
