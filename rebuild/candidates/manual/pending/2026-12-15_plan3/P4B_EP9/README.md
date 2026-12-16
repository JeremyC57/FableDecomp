# P4B_EP9: the GGame / GInkeyBuffer atexit pairs, the GScratchBuffer datum, and the EP8 AttitudeStrings witness (PLAN4 R1 / R1b), 5 tracker moves

Round-6 B held the GGame / GInkeyBuffer / GScratchBuffer pairs. B had inferred that the ctor homes 0x00413200 / 0x009F49B0 / 0x009F4A00 (strong, NODUPLICATES) would clash at step 6b with the thin thunks' pick-any ctor copies. Round 7 measured that at the tip, and the clash does not exist.
- Step 6b classes each hit as HEAD debt ("the landed parent unit carries it"). The EP5 CLASH line came from the pre-Option-S form.
- The owner link (7b) gains no LNK2005.
- The three homes are untouched here; their vtgate2 thin-row fix is agent A's, after this kit (coordinator).

## Rows

**Pair 1: GGame (datum 0x013B83D0, initializer 0x01219F00, thunk 0x01228930)**
- **0x01228930 (thunk):** becomes an Option S thin row of 0x01219F00 (it `#include`s that file; Leaf `_$E2`).
  - The oracle name keeps the two-PDB proc name, with the quote style made like its siblings: `` `dynamic atexit destructor for 'GGame'' ``.
  - It closes through a DATUM_WITNESSES line (R1b) to `?GGame@@3VCGame@@A`.
- This replaces the T3 line owed for GGame in round 6: the pair lands instead.

**Pair 2: GInkeyBuffer (datum 0x013CB2F8, initializer 0x01224250, thunk 0x0122A9E0)**
- **0x0122A9E0 (thunk):** the same form. It is a thin row of 0x01224250, with a DATUM_WITNESSES line to `?GInkeyBuffer@@3VCInkeyBuffer@@A`.
- **Name:** Ego_r `.\Release\lib_global_data.obj` proc 5 and FableWin `.\Debug\lib_global_data.obj` proc 9.

**GScratchBuffer datum (0x013CB498): the parent half (parents-first)**
- **0x01224270 (initializer):** the static is respelt from `?CUnprovenGlobal_013CB498@@3VCScratchBuffer@@A` to `?GScratchBuffer@@3VCScratchBuffer@@A`.
  - Evidence: Ego_r (`.\Release\lib_global_data.obj` procs 4 / 6) and FableWin (`.\Debug\lib_global_data.obj` procs 5 / 10) both name `dynamic initializer for 'GScratchBuffer'` and its atexit destructor. Ego_d carves the PUB32 `?GScratchBuffer@@3VCScratchBuffer@@A`.
  - The same object and pattern as GInkeyBuffer (NF495). The oracle name `_gapscan::sub_01224270` becomes `` `dynamic initializer for 'GScratchBuffer'' ``.
- **9 binders** spell the datum `GScratchBuffer` (was the descriptive `g_ScratchBuffer`), with their tests: 0x00416148, 0x004161A7, 0x009A60D0, 0x009A6610, 0x00A50C20, 0x00A98E60, 0x00A9AD80, 0x00BDE860, 0x00BE8920. 0x00BF3B60 already spelled it so.
- **Leaf lines completed** (no semantic change):
  - 0x009A60D0 had no `// Leaf:` line and gets `?Uninitialise@CSystemManager@@QAEXXZ`;
  - 0x00A50C20's line was cut short (`?InitialiseAnimationInstance@`) and is now the full self.
- **Owners with no text change:**
  - the includers of the changed files: 0x009F4A30 (thin row of 0x01224270); 0x00A99510, 0x00A99420, 0x00A98F40, 0x00A9A730 (include 0x00A98E60); 0x00A9B740, 0x00A9B640, 0x00A9AE60, 0x00A9D2A0 (include 0x00A9AD80).
  - Their tests' `#pragma ALT` names move to `?GScratchBuffer@@3VCScratchBuffer@@A`.
- **Table:** both old spellings leave (`CUnprovenGlobal_013CB498`, `g_ScratchBuffer`; step 3d: 0 landed objects define or reference either). The `GScratchBuffer` line is rewitnessed from the stand-in thunk 0x0122A9F0 to the initializer 0x01224270, so the initializer closes.
  - Neither old spelling had a descriptive_names line.
  - The comments of 0x009F4950 / 0x009F49A0 still say `g_ScratchBuffer`. They are comment-only and not binders, so they are left out rather than pulled in as owners.
- **The GScratchBuffer thunk 0x0122A9F0 is NOT in this kit.**
  - In gate run 3 the thin thunk with its parent 0x01224270 in the same kit stopped at 6b. strongdef_check excuses a thin row's pick-any copy as "the landed parent unit carries it" only when the parent is not a kit row (`??0CScratchBuffer@@QAE@XZ` v the strong home 0x009F4A00, S2_SUBDEF-4).
  - Parents-first: the thunk follows in B's next pair kit (1 move) once this lands. Nothing else blocks it: in the probe it graded RELOCATION_MATCH, and its LEAFEQ needs only this kit's datum spelling.
- 0x009F4A30 is added to OPTION_S.tsv as the thin row of 0x01224270 it already is (its source is one `#include` of the initializer). Without that line, gate run 4's owner link read the HEAD static-pair LNK2005 under the new name as "gained" (`009f4a30.obj` v `01224270.obj`). With it, the link compares one object per unit: 0 gained.

**EP8 leftover: COpinionReactionManager::AttitudeStrings (0x013BABD0, initializer 0x0121E480)**
- The table line `?AttitudeStrings@COpinionReactionManager@@0QBVCCharString@@B` is rewitnessed from the binder 0x00683C10 to the initializer 0x0121E480, which defines the static and relocates to it.
- This closes the initializer that EP8's README left standin ("closes with any later kit that witnesses the datum from the initializer"). No source change.

## Gates
- `logs/gate_P4B_EP9.log` (run 6 at f06e93d4cb): **KIT_P4B_EP9_GATES_PASS**.
  - Step 1: include_gate clean (every includer an owner).
  - Step 3: 2 deletes and 2 rewitness, 0 misses, multi-target 44 -> 44. Step 3c: symbols at 2+ addresses 1021 -> 1021. Step 3d: 2 symbols leave, 0 landed definers or referencers.
  - Step 4: regrade 22 / 22 strict. HDR_AS_HEAD covers 0x01224270, 0x004161A7, 0x00416148, 0x009A6610, 0x009A60D0 and 0x00BDE860: their header warnings are HEAD's, and none is gained (step 1e: 0 gained).
  - Step 4w: 2 datum witness lines added.
  - Step 5: pk_all NEQ 0. 3 no-home copies listed, unbooked and unreached (`??1CGame@@UAE@XZ`, `??_GCGame@@UAEPAXI@Z`, `??1CInkeyBuffer@@UAE@XZ`).
  - Step 6: vtgate2 17 OK, unchanged. Step 6b: 0 clashes, 4 HEAD debt (the three ctor homes, as above).
  - Step 7c: OBJEQ_RENAME PASS for every respelt owner. Step 7d: LEAFEQ PASS for 0x01228930 / 0x0122A9E0.
  - Step 7b: owner link LNK2005/LNK1169 lines 33 v HEAD 34, 0 gained. There is no LNK1169 apart from the LNK2005 lines.
  - Step 8: moves 5, expected 5.
- N1_TOOLS3 lines: NEQ 0, bookings 0, listed copies 3 (above).
- Multi-target: none new.
- LNK2005: the static pair's LNK2005 is the existing static-pair one: unit link one object, no DEBT line (CPY1 ruling).

## Tracker moves (EXPECTED_MOVES = the tracker dry run and gate step 8): 5
| address | from | to |
|---|---|---|
| 0x01228930 | split_unknown | agree_std |
| 0x0122A9E0 | split_unknown | agree_std |
| 0x01224270 | standin | agree_std |
| 0x013CB498 | split_fixable | agree_pdb |
| 0x0121E480 | standin | agree_std |

Per kind: pairs 2 passed (GGame, GInkeyBuffer); datum respell 1 passed (GScratchBuffer); witness 1 passed (AttitudeStrings); GScratchBuffer thunk deferred to the next kit (parents-first, not failed).

## T3
Fixed: none (no T3_PORT_QUEUE line names any row or datum of this kit). Added: none. The owed GGame line is superseded by the landing.

## Landing
- **Queue subject:** `land: P4B_EP9 GGame and GInkeyBuffer atexit pairs, the GScratchBuffer datum onto its two-PDB name, and the AttitudeStrings initializer witness (5 moves)`
- **Body:** `Two thin _$E2 thunks (0x01228930, 0x0122A9E0) include their initializers and close through datum witnesses; the GScratchBuffer initializer 0x01224270 and its 9 binders respell CUnprovenGlobal_013CB498 / g_ScratchBuffer to the Ego_r + FableWin + Ego_d name; the GScratchBuffer and AttitudeStrings table lines are rewitnessed to their initializers. Gated at f06e93d4cb, 5 tracker moves.`
