# NF502 item 2: the initializer anchor (R498-2 / R501), and item 3's chain rule (R501-2)

## Method (`tools/anchor502.py`, no compile)
The PDBs name each dynamic initializer / atexit destructor as a proc (`dynamic initializer for 'X'`, `dynamic atexit destructor for 'X'`)
inside its object (`ghidra_out/egor_obj_functions.tsv`: 714 / 577 such procs; FableWin 2,187 initializers). Retail keeps them in two runs
(initializers 0x01219E90.., atexit thunks 0x012288B0..0x0122AFFF), each in link order; Ego_r keeps the same two runs in its own object order.
1. Retail rows of each run keyed by the datum they bind (table data lines they witness, datum_witnesses.tsv, and NF501's compiled
   relocations of the open rows, `PAIRS_e253.tsv` by reloc_identity); a key Ego_r never names (a stand-in spelling, an input the
   initializer only reads) is dropped.
2. A global DP alignment per run against the Ego_r procs: key match +10, key mismatch forbidden, unkeyed pair +1 in the 0.67x-1.5x size
   band, -0.5 outside; Ego_r-only procs (the editor's objects) are cheap gaps.
3. **ANCHORED** = the row's key matches the aligned proc (or, unkeyed, it sits in a gap-free run between two key matches with every
   size in the band), FableWin has that proc (same object basename, same X, same ordinal), and the name pins the place: X is unique in
   the Ego_r run, or both aligned neighbours are key matches.
Output: `tracker/anchor/ANCHORS_all.tsv` (every row of both runs: object, proc, X, FableWin object, verdict). Totals: initializers 291
ANCHORED / 92 open (of 383 aligned), atexit thunks 34 / 304 (the thunk run has few keys).

## Measurement (NF501's sets, at the 14:46 baseline; the 28 sidecar closes left out: none of these sets contains them)
| NF501 set | Rows | ANCHORED | open | not aligned |
|---|---:|---:|---:|---:|
| file-static rows (no C++ datum: `_WATER_MESH_...`, `_GNullName`, ...) | 53 | **15** | 16 | 22 |
| rows blocked by a stand-in datum | 52 | **40** | 8 | 4 |
- File-static: the 15 are the tc_inventory_weapons, sign-post, door-anim and static-map-bank names (unique in Ego_r or bracketed).
  Not anchored: the 26 / 25 WATER_MESH_VERT_SPAN rows (one name in 26 objects: order alone cannot pin which, and their neighbours are the
  same name), the 9 ORIENTATION rows and the minimap / weapon-helper names (unique names, but Ego_r links those objects in another order,
  so a global alignment leaves them out: an object-local alignment is the next step, FOLLOWUPS F502-3), and rows keyed only by stand-in
  deleter names.
- Stand-in datum: the anchor names the initializer (X and its object) for 40 of 52, but the stand-in is an INPUT datum the initializer
  reads (`g_angle_012a1130` beside `WATER_MESH_VERT_SPAN_COSINE`), so R498-2 still keeps them open (not loosened, R501-6). The anchor is a
  second source for respelling those inputs only where X is that input (it is not: X is the initialized datum). 0 closes from this set.

## Tracker patch (lands alone, as one `tools:` commit)
- `tracker/naming_status_anchor.patch` (unified diff against the working tree's naming_status.py; the git-free copy is
  `tracker/ns502_anchor.py`, made by `tracker/mkpatch_anchor.py` from `tracker/ns502.py`).
  Rule: a `_$E` initializer row with no C++ datum line closes (agree_std) when `rebuild/oracles/einit_anchors.tsv` has its line
  (`row kind egor_object X fablewin_object datum_symbol row_sha1 basis`), the tracker itself finds `dynamic initializer for 'X'` in
  that object and in no other object in BOTH PDB object lists (one name, one place; same basename), the line's datum symbol is `_X`,
  and the row's text hash still matches. (Uniqueness added after the advisor review: an order-only line for a name held by two objects
  could otherwise point at the other real object.) All 15 listed names are in exactly one object in each list; every one of the 15
  rows also has its retail size equal to the Ego_r proc's (ratio 1.0; the DP gave key matches no size check, so this was checked apart).
- Proposed list: `tracker/anchor/einit_anchors.tsv` (15 lines, `tools/mkanchors502.py`: ANCHORED, kind I, every compiled datum of the
  row file-static and one of them `_X`).
- **Final compare (the patch with uniqueness, regenerated from the current working tree, `tracker/run_anchor2.sh`):** list v no-list
  control: exactly 15 standin -> agree_std (`trkcmp_anc2.txt`); wrong-object control: 14, 0x0121E0C0 stays open (`trkcmp_anc2_plant.txt`);
  **hard control** (0x01224170 claimed on a real object that does hold `dynamic initializer for 'GNullName'`, but the name is in two
  objects in each list, `tracker/anchor/einit_anchors_hardplant.tsv`): the same 15, 0x01224170 stays open (`trkcmp_anc2_hard.txt`).
  Chain on top: 2 closes (`trkcmp_chain2.txt`), its control 1 (`trkcmp_chain2_plant.txt`). Both patches dry-apply to the current file.
- First compare (before the uniqueness check; `tracker/run_anchor.sh`): **patched + list v patched without the list: exactly 15 standin ->
  agree_std, nothing else** (`tracker/compare/trkcmp_anc_vs_nolist.txt`). Control: **one line placed in a wrong object** (0x0121E0C0 put
  in dene_scripting_tools.obj, `einit_anchors_plant.tsv`) **stays open: 14 closes** (`trkcmp_plant_vs_nolist.txt`). The no-list run v
  the 14:46 baseline shows only HEAD drift (7 moves outside `_$E`, the same in all three runs).

## Item 3: the chain rule (R501-2), measured; the thunk respells not run
- `tracker/naming_status_chain_on_anchor.patch` (on top of the anchor patch; `tracker/ns502_chain.py`, `tracker/mkpatch_chain.py`).
  Rule: `rebuild/oracles/einit_thunks.tsv` (`row thunk row_sha1 note`): an `_$E1` with no datum line whose compiled leaf only registers
  its atexit thunk closes when that thunk is itself done (agree_std / agree_pdb) and the row's hash matches. Run after the thunks' own
  R498-2 verdicts, so a chain never closes on an open thunk.
- Proposed list: `tracker/anchor/einit_thunks.tsv`: the 51 thunk_only rows -> their thunk (NF501's compiled `push offset _$E2` pairs).
- Compare: **2 closes today** (0x0121A2DC -> 0x01228AF1, 0x01224070: thunks already agree_std), nothing else
  (`tracker/compare/trkcmp_chain.txt`); control: 0x0121A2DC's line pointed at the stand-in thunk 0x012288D0 stays open (1 close,
  `trkcmp_chain_plant.txt`).
- The 51 thunks (`tracker/anchor/THUNKS_thunk_only.tsv`): 33 carry a stand-in self (22 not anchored, 1 anchored, 9 outside the aligned run,
  1 agree_unverified), 18 are `_$E2` (11 anchored). The respell in NF496's 0x0122A9E0 form (the real datum from the shared header, a
  qualified base-destructor call) was not started: each needs the datum's PDB symbol (X from the anchor + a name-set lookup), its
  header, and the destructor's PDB callee; FOLLOWUPS F502-1 has the design. NB: NF496's own 0x0122A9E0 keeps its stand-in self and reads
  `standin`, so as written the chain rule would NOT close initializers after NF496-form respells: the thunk-done condition is ruling R502-7.
