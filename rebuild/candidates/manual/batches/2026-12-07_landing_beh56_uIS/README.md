# Landing BEH56 (2026-12-07): the CCompressorZlib inflate statics, CAFile's hard-disk callback, and four tier-1 script Allocs

Three runs land: 3 respells and 4 new tier-1 rows. On the owner's word ("one on naming, one on the 58", 2026-12-07), BEH56 switched mid-round
to the 58 unlanded tier-1 rows. nS1 is the first batch of them. uIS / uHD are the naming runs it had already finished.

| record | rows | kind |
|---|---|---|
| this (uIS) | R55-4: 0x00A3AB00's row-local descriptive `g_staticInflate` struct is split into the Ego_d private statics `?InflateStream@CCompressorZlib@@0Uz_stream_s@@A` (0x013D27EC) and `?InflateInitialised@CCompressorZlib@@0_NA` (0x013D2824 = +0x38), through the add-only opt-in `FABLE_RETAIL_CCOMPRESSORZLIB_INFLATE_STATICS`. The data layout is unchanged; every retail reference is inside 0x00A3AB00. Its descriptive_names line is removed | respell |
| `..._uHD` | `?DebugMessage@@3P6IXPBD@ZA` → `?m_harddiskErrorCallback@CAFile@@0P6IXPBD@ZA` (Ego_d; FableWin's inline `?SetHardDiskErrorCallback@CAFile@@` writes it) in 0x0099AA90 Write and 0x00402510 GFMain, the only definers. CAFile.h opt-in `FABLE_RETAIL_CAFILE_HARDDISKCALLBACK_STATIC`; the default branch is unchanged (hdrcheck2 `=same`). Its descriptive_names line is removed | respell |
| `..._nS1` | **New tier-1 rows:** 0x00DD1EF0 CQ_OrchardFarmRaidScript::Alloc, 0x00E24C30 CQR_EscortTraderScript::Alloc, 0x00ED0E00 CV_SickChildScript::Alloc, 0x00EE8BE0 CCS_OakValeRevisitedScript::Alloc. Each is the bound PDB self, defined out of line as the headers already declare it. Add-only CQ_OrchardFarmRaidScript.h `_CTOR_DECL`. 4 table adds bind each callee ctor under its landed row's own PDB leaf | new x4 |

## Rulings
1. **R56-1, accepted:** a vftable of a class with no RTTI (the NScript level-script classes) is gated slot by slot against its single
   `reloc_bindings` address (`$S/w23/tools/vtnortti.py`).
   - RETAIL_LONGER is not a failure when the next dword is the start of another bound vftable, because no-RTTI tables carry no COL dword
     between them.
   - vtgate2 stays the gate for every class with RTTI.
2. **R56-2, accepted:** new tier-1 rows land by the new-row recipe of landing beh39:
   1. Manifest lines in the landed pool format.
   2. The oracle from the exe.
   3. fixmove + keypayload.
   4. `vland --land` under strict headers + strict leaf.
   5. self_symbols lines.
   6. TABLE_CHANGES.
   7. The bindings multi-check.
   8. objcheck9.
3. **R56-3, ruled:** the BEH lane respells each made-up callee ctor inside its Alloc's run: the ctor re-land, the caller-binding census, then the
   Alloc, with R41-1 as usual.
   - That keeps the 58 moving without waiting on the def lane.
   - The 13 ctors are listed in `NAME_FIXES.tsv` and queued `PRIORITY beh57`.
4. **R56-4, ruled: adopt Ego_d's PActiveScript for 0x013CA894** (one PDB, an S_LDATA32 static of lib_microthread.obj).
   - It is landed today under two other spellings, `?g_pActiveMicroThread@MicroThread@@...` (witness 0x009D8890) and `_ActiveThread` (witness
     0x009D87F0), a split.
   - BEH57 settles the exact mangled form from the PDB record (scope and type), respells both binders, then lands 0x009D8690 MicroThreadReturn.
     That row is plain C++, not asm.
5. **R56-5, accepted:** `friend class CDiskFileWin32` in the CAFile.h opt-in.
   - Write reads the private static in place (0x0099AB57); the PDBs name no CAFile accessor for it.
   - A friend adds no name, code or layout.
   - The three accessor-shaped bodies at 0x0099A520 / 0x0099A530 / 0x0099AE80 stay unlanded until their own names are found.

## Coordinator checks
- Headers: CCompressorZlib.h, CAFile.h and CQ_OrchardFarmRaidScript.h are unchanged since the agent's worktree; all three changes are add-only or
  guarded.
- uIS / uHD:
  - land_check pre PASS; land 1 + 2, 0 held.
  - pk 0 NEQ.
  - Witness OK (uIS 2 / 2; uHD 59 / 59, its one missing pair is GFMain's at HEAD).
  - The two descriptive lines were removed after the land.
- nS1:
  - `vland --land` RELOCATION_MATCH PASS x4 (strict).
  - self_symbols lines added.
  - The 4 table adds were already written by vland (apply_table reports them as duplicates).
  - Bindings multi-check unchanged from HEAD.
  - objcheck9 0 bad of 4.
- Derived lines: 2 from uHD, both CONFLICT, none applied (`DERIVED_skipped.tsv`).
  - The `??_E` line conflicts with the made-up CDiskFileWin32 scalar-deleting self.
  - `?g_bCompileFrontendDefinitions@@3_NA` at 0x013B8648 conflicts with its tracked self `?GOnlyBuildStaticMaps@@3_NA` (queued).
- Tracker: exactly 3 moves.
  - 0x013D27EC agree_descriptive → agree_pdb.
  - 0x013D2824 → agree_pdb.
  - 0x013BCA00 agree_descriptive → agree_pdb.
  - New rows do not move a tracked status.
- agree_pdb is now 34,054.

## Tier-1 count (58 at the switch)
- 4 landed here, so **54 are left**.
- Held, with reasons in `HELD.tsv`:
  - 4 script Allocs whose callee ctors have made-up selves (R56-3);
  - 0x00EEC390 and its 8 CGlobal_ / CExpression_ siblings (R56-1 now unblocks them);
  - 9 NCreatureMode Allocs behind CThing* ctor selves (R56-3);
  - 0x009D8690 (R56-4).
- Not attempted: 31 (CModeNull, CModeBlock, CModeWalkInAllDirections, 0x00D84AF0, 0x00EA8690, CalextestData and the 25 CAIStateGroup rows).

## Open (`PRIORITY beh57`)
- The 54 tier-1 rows first.
- Then the beh57 naming lines (0x00B2C8E0 parked in `held/uDB`, 0x013B8648, the CAFile.h dead extern).
