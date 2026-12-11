# C32X in-place unit vtsf: the CSpawnedFunc slot owners 0x00CDD410 / 0x00CDD420 (was ?Hook@T@@QAEXXZ at both)

Coordinator ruling (2026-12-11): a small in-place respell, PDB names, a descriptive line only if no PDB set has them. Both names are in
FableWin.pdb (one PDB set: used as proven, noted; no descriptive line). Form: BRIEF_FIX1 in-place unit.
- `orig/` holds HEAD's sources and tests. These are gapscan files, which the landed runs r1 / a868 / a868c0 / h12r do not touch.
- `head/` holds the HEAD payload and `paths.tsv`.
- `rows/<addr>.cpp` is the new source for the repo path in `head/paths.tsv`. The file names stay as they are.
- Tests are unchanged (both print-only). There is no header change.

## What changes (evidence/RESPELL_<addr>.diff)
The `struct T { void Hook(); }` stand-in becomes the shared engine/CSpawnedFuncBase.h retail class (`FABLE_RETAIL_SUSPENDABLE_PROCESS`, with the
header contract's CCharString model and engine/CCountedPointer.h), and each row defines the empty virtual:
- 0x00CDD410 `void CSpawnedFuncBase::OnPredicateFail() {}`, Leaf `?OnPredicateFail@CSpawnedFuncBase@@UAEXXZ`
- 0x00CDD420 `void CSpawnedFuncBase::OnInterrupted() {}`, Leaf `?OnInterrupted@CSpawnedFuncBase@@UAEXXZ`
Each new object defines only its own function: no vftable, no `??_G`.

## Identity (which name goes where)
- **Names:** FableWin.pdb `?OnPredicateFail@CSpawnedFuncBase@@UAEXXZ` (donor 0x03B0A340) and `?OnInterrupted@CSpawnedFuncBase@@UAEXXZ`
  (donor 0x03B0A350), ghidra_out/fablewin_pdb_names.tsv lines 158511 / 158512. The header already declares both as slots 5 / 6.
- **Slots:** retail's CSpawnedFuncBase vftable 0x012C2F9C (stored by the ctor 0x00CDD450) has 0x00CDD410 at slot 5 and 0x00CDD420 at slot 6.
  Derived classes put their landed, PDB-named overrides in the same slots:
  - CQ_HangingTreeEvilScript::CHTE_AssaultGuard's table 0x012D223C has OnPredicateFail 0x00D6AE30 at slot 5 (0x012D2250) and OnInterrupted
    0x00D6AE70 at slot 6 (0x012D2254);
  - CQ_GuildTrainingWoodsWillScript::CWillWhisper's table 0x012D1F60 has OnPredicateFail 0x00D687E0 at slot 5.
- **Order:** FableWin's donor order 0x03B0A340 < 0x03B0A350 matches retail's 0x00CDD410 < 0x00CDD420.
  The header comment calls the slot order "probable"; this evidence proves it. The header text is left unchanged.
- **Link:** no landed source or header defines either function. Of the local CSpawnedFuncBase models, only one test spells an inline
  body (tests/00/cb/CScriptBase_UpdateSpawnedFunction_00cb7950_test.cpp), and it is not linked with these rows.
  No table line binds either address.

## Grades
```
address   head_ns  head_st                         new_ns  new_st  test
00cdd410  MATCH    LEAF_MISMATCH(?Hook@T@@QAEXXZ)  MATCH   MATCH   PASS
00cdd420  MATCH    LEAF_MISMATCH(?Hook@T@@QAEXXZ)  MATCH   MATCH   PASS
```
Strict now passes. The new objects raise no warning.

## Other gates
- pk_all: no pick-any copies. Purity: genuine. PDB set: fablewin. No new table pairs and no table change.
- SELF_SYMBOLS.tsv: the two selves move to the PDB spellings.
- relabel.tsv: manifest `_gapscan / sub_00cdd4x0` becomes `CSpawnedFuncBase / OnPredicateFail` and `OnInterrupted`.
- CATALOG_CHANGES.tsv: the name column of rebuild/oracles/auto-re-candidates.tsv (the tracker's catalog name), `sub_00cdd410` / `sub_00cdd420`,
  becomes `CSpawnedFuncBase::OnPredicateFail` / `CSpawnedFuncBase::OnInterrupted`.
- Tracker sim:
  - selves only (evidence/TRACKER_SIM.tsv): standin -> catalog_standin (fix `catalog`);
  - with the catalog rename (evidence/TRACKER_SIM_with_catalog.tsv): 00cdd410 and 00cdd420 standin -> agree_pdb, 0 new splits.
  - EXPECTED_MOVES assumes the catalog rename lands with the unit.

## T3_PORT_QUEUE lines settled
None (the queue has no line for 0x00CDD410 / 0x00CDD420).

## Landing order
Land before, or with, runs/d67890: that row's vftable gate needs these two selves.
