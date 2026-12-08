# BEH69 run uCL (land_scripted, PRIORITY beh69): 0x00742290 ported + respelt to the CModeHoverBase AnimQueue list's _List_base::clear
| row | old self | new self | sources | form |
|---|---|---|---|---|
| 0x00742290 | ?clear@CRetailList_CountedPointer@@QAEXXZ (made-up class; a row-local node / CCountedPointer model) | ?clear@?$_List_base@V?$CCountedPointer@VCHoverAnim@CModeHoverBase@NCreatureMode@@@@V?$allocator@V?$CCountedPointer@VCHoverAnim@CModeHoverBase@NCreatureMode@@@@@std@@@std@@QAEXXZ | STLport spelling, already bound here by ~CModeHoverBase 0x00743D40 (call at 0x00743D52); engine/NCreatureMode_CModeHoverBase.h AnimQueue +0x34 (Ego_r layout); FableWin.pdb Dinkumware ?clear@?$list@...CHoverAnim... 0x024C6460 (one PDB) | stlport/fable_containers.h default clear() explicitly instantiated, on the shared Hover header (0x00744040's macro subset) |
- **Not a fold.** All three retail callers are the one CHoverAnim list: 0x00743D40 (~CModeHoverBase), 0x00743250 and 0x00743B10 (25 bytes each:
  `call 0x00742290 ; free(node)`). The landed 0x00744040 unit's object emits ~_List_base and ~list of that list as two 25-byte pick-any COMDATs, so the
  two 25-byte callers are that pair, not other element types. Retail keeps identical COMDATs apart (uBN), and those two have no xrefs (unreferenced
  COMDATs kept), so the queue's "folded _List_base<CCountedPointer<T> >::clear" is the plain CHoverAnim instance.
- Tests: HEAD's (unchanged; standalone).
- File rename: `00/74/CRetailListCountedPointer_clear_00742290.cpp` -> `00/74/stdListbaseCCountedPointerCHoverAnim_clear_00742290.cpp` (+ `_test.cpp`).
## Gates
- vland --recheck-landed strict headers + strict leaf, no overlay: RELOCATION_MATCH + PASS, first try (logs/vland_strict.log).
- pk_all: EQ 1 / NEQ 0 / NOADDR 2. vtgate2 GATE2 OK. land_check pre (no claim): PASS.
- Tracker: no move. 0x00742290 stays split_unknown on the binder `?CActiveFile_Base_00742290@@YIXPAUCActiveFile@@@Z` (witness 0x00743250), whose row
  (with its twin 0x00743B10, both self `?CActiveFile_OnReadFinished@@YIXPAUCActiveFile@@@Z`) is the ~_List_base / ~list pair: NAME_FIXES.tsv, RN69-4.
- TABLE_CHANGES: none. reloc_bindings lines deleted or respelt: none.
- Witness (witsim.sh: witness501s pre / one / derive / control, compile-only): rows with a missing pair 0; derived add lines 0 (no DERIVED_TABLE_CHANGES_proposed.tsv). wsweep: 0 missing (logs/wsweep.txt).
