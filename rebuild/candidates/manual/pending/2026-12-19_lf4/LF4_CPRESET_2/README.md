# LF4_CPRESET_2: CCountedPointer<std::vector<unsigned __int64> >::Reset becomes an explicit instantiation of the shared header under its PDB spelling

LF4 link-first hand kit (group 2, wrong bindings). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF4_CPRESET_2.tsv`, `logs/edits.patch`). Built at 259531cf8d. Gated at 259531cf8d: `KIT_LF4_CPRESET_2_GATES_PASS` (`logs/land_check.log`).

**Rows (1).** 0x00618660 `?Reset@?$CCountedPointer@V?$vector@_KV?$allocator@_K@std@@@std@@@@QAEXPAV?$vector@_KV?$allocator@_K@std@@@std@@@Z` (was `?Reset@CCountedPointer_006174f0@@QAEXPAX@Z`).

**Headers.** None changed. The row explicitly instantiates engine/CCountedPointer.h's default Reset (FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY), T from stlport/fable_containers.h.

**Route (coordinator ruling 2026-12-19, option A).** A template instance is pick-any in retail. The target row is an explicit instantiation of the body the shared header already has, so this is not a rule 3 home change.
**Copies (comdat_cmp of the probe object against the link-probe objects; IDENTICAL: selection 2, 103 bytes, relocations ??3 / ??2 / DeleteData<T>).** 0x00606300, 0x006174F0, the only other definers in the link probe.
**Deleter.** The row stores the DeleteData<T> its own row defines (0x006174F0), declared only here.
**Retail references.** Only direct calls; a 4-byte absolute search of Fable.exe finds no address reference to the row.
**Left out.** 0x007222F0 Reset<CTCAppearanceMorphBase::CMeshMorphSet> (dropped at build, respell_batch LEFT: OBJEQ_RENAME FAIL). Its probe grades RELOCATION_MATCH and both copies (0x007222B0, 0x00728000) are comdat_cmp IDENTICAL, but the nested T needs the full engine/CTCAppearanceMorphBase.h include set, and the object then carries more sections than HEAD's; held with that residue.
**Tests.** The row keeps its HEAD host-model test.
**Probe stale.** 0x006E2710 Reset<CTCDParticleEmitter::CParticleCreationParameters> already defines its PDB spelling at HEAD; nothing to do.

**Oracle names (1).** ORACLE_EDITS.tsv sets the auto-re-candidates name of 0x007222F0 (`CCountedPointer_007222b0::Reset` -> `CCountedPointer<CTCAppearanceMorphBase::CMeshMorphSet>::Reset`).

**Link items cleared (1).** the row now defines the Reset<T> spelling its callers bind (group 2 wrong bindings): 0x00618660.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (1).** 00618660 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: CCountedPointer<std::vector<unsigned __int64> >::Reset becomes an explicit instantiation of the shared header under its PDB spelling, 1 rows, 1 tracker moves (LF4 kit LF4_CPRESET_2)`
- Body: `Link-first group 2: the CCountedPointer<vector<unsigned __int64>>::Reset row defined a local stand-in, so its callers bound pick-any copies elsewhere. It now explicitly instantiates the shared header's Reset under its PDB spelling; both caller copies are comdat_cmp IDENTICAL. Built at 259531cf8d: 1 moves expected (split_fixable -> agree_pdb).`
