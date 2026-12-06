# BEH modeunits run: 30 NCreatureMode ctor respells (2026-12-06, Account A)

30 landed NCreatureMode ctor rows move from wrong spellings (global namespace and/or `CThing*`) to the PDB spelling
`??0CModeX@NCreatureMode@@QAE@AAVCThing@@@Z` (both PDB name sets and both type records: user-declared, public, `CThing&`), with their
vftable bindings (30 replaces), one hand rewitness (CBase stand-in -> 0x0073F170), catalog relabels (module CModeX ->
NCreatureMode::CModeX) and the 30 descriptive_names.tsv lines that wrongly claimed no PDB name removed. Landed with land_check after the
standbase run.

- **Coordinator pull:** 0x00740340 (CModeJackOfBladesFloat) is out: T3 nf455 b2h names it (duplicate definitions with 0x007710D0, NF281
  D2), which a respell does not resolve. With it went the delete of the old `??0CModeStandBase@@QAE@PAVCThing@@@Z` line (0x00740340 still
  binds it). Its Alloc row 0x00742850 waits. u3 0x00848730 and 0x0073FCE0 were already out (RN-W2B-1).
- **pre:** all OK (claim done, no T3 / lock / claim on the 30 rows, orig = HEAD). **land:** 30 landed, 0 held, multi-target 22 -> 22.
  HAND applied (1 rewitness, 0 misses); relabel applied.
- **tracker:** exactly the 60 expected moves, all gains: 30 ctors agree_descriptive -> agree_pdb, 30 vftables agree_std / split_fixable ->
  agree_pdb (agree_pdb 33,291 -> 33,351).
- **pk:** FAIL as printed, on one finding repeated per row: each row gains a 31-byte `??_GCAnimFilterBase@@UAEPAXI@Z` copy, leafref n /
  reach n, that reads EQ_AMBIG: EQ at equal length against 0x00834CD0, NEQ against the 29-byte 0x0041CCE4 / 0x00429A45. That symbol is
  the known three-address multi-target (RHP34-2, header lane). Coordinator ruling: R-WFB1-AMBIG (equal-length EQ_AMBIG is an EQ read)
  applies; the copies are unreferenced and unreachable. The other notes are R524-1 NOADDR copies (may land).
- **rename:** OK. **witness:** 0 of 31 rows with a missing pair; control 32 of 32; derived add file misses 0.
