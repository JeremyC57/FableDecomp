# Agent BEH26 (2026-12-06): behaviour lane after BEH25 (worktree wt_BEH26 = HEAD 6c95006ba3)

Tools: BEH25's tools/ copied, paths repointed to agentBEH26 / wt_BEH26, claim tag BEH26; the shared $S/w23/tools/vtgate2.py, slotscreen.py, ppid.py used
as is. git disclosure as BEH22-25: naming_status runs with the `nogit` shim; lcpre.sh drops the shim only for land_check's own read-only `git show`.
I ran no git command myself. PDB type records read from agentBEH/pdbq (read-only).

## Landing order (independent of each other; both on HEAD 6c95006ba3)
1. runs/uSW -- the CThingSwitch ctor unit (scope 1), 7 rows: 0x00529B00 ctor now binds ??0CThingPhysical@@QAE@K@Z; 0x00529BA0 ??_G a thin row of it;
   0x0083C230 / 0x0083CD70 / 0x0083BE40 / 0x0083BE30 / 0x00529B60 respelt (made-up QAE -> PDB virtual). READY: RELOCATION_MATCH x4 + MATCH x3, all PASS
   strict; vtgate2 GATE2 OK x7; pk 0 NEQ (HEAD's seven objects had 2, cured); land_check pre (no-claim copy) PASS. Header engine/CThingSwitch.h: new
   add-only _CTOR / _TRIGGERS / _OVERRIDES (hdrcheck2 =same, 18 includers 0 differ). TABLE_CHANGES 2 deletes; 9 slot lines (slotscreen ok, manifest names
   checked); no relabel; EXPECTED_MOVES 6 to agree_pdb (incl. 0x006A5AF0 split_fixable -> agree_pdb).
2. runs/uOBs -- two CThingObject slot respells ahead of the 0x007031C0 unit: 0x00702D00 vfunc_40 -> GetFloorMaterial, 0x00703470 vfunc_22 ->
   IsEntitySerialisable. READY pending RULINGS_NEEDED 1 (landing ahead of the ctor unit, ruling 2): MATCH + RELOCATION_MATCH, both PASS strict; pk 0 NEQ; land_check pre (no-claim) PASS. Header engine/CThingObject.h new
   add-only _OVERRIDES (hdrcheck2 =same, 180 includers 0 differ). No table lines; EXPECTED_MOVES 2 to agree_pdb.

## T3 lines a run ports
- uSW: T3 nf310 line 1021 (0x006A5AF0 binders): ports the binder 0x0083C230 (now binds ?SerialiseGameState@CThingPhysical@@UAE_NAAVCPersistContext@@@Z)
  and TABLE_CHANGES deletes its made-up binder line; with it 0x006A5AF0 moves split_fixable -> agree_pdb in the tracker simulation. The line stays open
  for 0x0083D940 (CThingPhysicalSwitch::SerialiseGameState, still a non-virtual CPersistContext* self, not in my scope). It names the binders only in
  its reason column, so the holds stage passes without T3PORT.
- uOBs: none.
- nf437 line 3086: not started (HELD.tsv); no change.

## Recipe notes
- R1 decides the ??_G recipe before any trial: both PDBs mark ~CThingSwitch and ~CThingObject `public virtual compiler-generated`, so no destructor is
  declared and there is no Option S. VC7.1 then gives retail's form either way: CThingSwitch's implicit dtor is inlined into ??_G (52 bytes, no vptr
  store, = 0x00529BA0); CThingObject's (the CDefPointer PDef release) stays out of line, ??_G is the 28-byte call form (= 0x00704280) and the TU emits
  ??1CThingObject@@UAE@XZ as a COMDAT (= retail 0x007042A0). The ??_G / implicit-dtor rows become thin rows of the ctor row.
- A def class with no engine header (CThingSwitchDef: engine/_quarantine only) is declared in the row on the shared base def header (CThingBaseDef,
  0x70 bytes retail), its members at PDB offset - 4; the strict-header check only looks at engine/<Class>.h.
- `switch (PeekDefinition()->X)` keeps retail's temporary release (null store kept); RELEASE_SELFDELETING_POINTEE and RELEASE_COUNTREF give the same bytes
  there. The WorldUpdate jump table counts in the oracle length (200 code + 20 table = 220).
- uSW's WorldUpdate: the HEAD row's ESwitchTriggerType enumerators 3-5 were made up; the row now uses the Ego_r LF_ENUM names (bytes unchanged, regraded).
- PeekTC on a const method reaches a TC's inline accessor with FABLE_RETAIL_CTHING_GETTC_EXPANDED (+ the TC header's own macros: CTCInventoryItem needs
  FABLE_RETAIL_CTCINVENTORYITEM and _PASS26 for GetPInventory).

## Not reached / held (HELD.tsv)
0x007031C0 CThingObject ctor unit (ctor EQ and its vftable gate OK in a trial; held on OnCreate 0x007032F0, a 380-byte port not started for context, and
IsCover 0x00703780, blocked by NAME_FIXES 1: 0x0087C420's landed self is not the PDB spelling); scope 3 (0x004C7A70's five binders, 0x00411010) and
scope 4 (T3 nf437) not started for context. The ctor draft, defs and overlay are in work/uOB_wip/.

Headers touched: engine/CThingSwitch.h (uSW), engine/CThingObject.h (uOBs); neither is in BRIEF_DEF21's set (it names neither class). No CThing.h macro added.
RULINGS_NEEDED.tsv: 1 (uOBs ahead of its ctor unit). HEADER_REQUESTS.tsv: none. DESCRIPTIVE_NAMES.tsv: none (every name is a PDB spelling).
trk/rec.json (naming_status on HEAD 6c95006ba3) deleted at hand-back to save disk; tools/headrec.sh rebuilds it.
