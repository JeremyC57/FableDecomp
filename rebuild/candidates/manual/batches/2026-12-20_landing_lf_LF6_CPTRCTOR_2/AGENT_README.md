# LF6_CPTRCTOR_2: CCountedPointer<CCombatActionBase>::CCountedPointer(CCombatActionBase*) becomes an explicit instantiation of the shared header under its PDB spelling

LF6 link-first hand kit (group 2, wrong bindings). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF6_CPTRCTOR_2.tsv`, `logs/edits.patch`). Built at 57d821bb97. Gated at 57d821bb97: `KIT_LF6_CPTRCTOR_2_GATES_PASS` (`logs/land_check.log`).

**Rows (1).** 0x0085A840 `??0?$CCountedPointer@VCCombatActionBase@@@@QAE@PAVCCombatActionBase@@@Z` (was `??0CCountedPointer_0085a5a0@@QAE@PAX@Z`).

**Headers.** None changed. The row explicitly instantiates engine/CCountedPointer.h's (T*) constructor with FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY (T only declared), as LF2_CPTRCTOR_1.

**Route A** (coordinator ruling 2026-12-19: an explicit instantiation of a body already in the shared header is not a home change; not rule 3). The probe grades RELOCATION_MATCH (0 differing instructions); the caller 0x00857430's pick-any copy is comdat_cmp IDENTICAL to the new self.
**Deleter.** The constructor stores DeleteData 0x0085A5A0, a row that already defines its PDB spelling, declared only here.
**Left out.** 0x0041956C, 0x0065E198, 0x0065E2E0 and 0x0056C880 (same route, all RELOCATION_MATCH) left this kit before its gate: their callers 0x004174F1, 0x0065B854, 0x00659800 and 0x0056BE00 define pick-any copies of the same constructors that comdat_cmp reads DIFFERENT (gate step 6b would stop, as it did for 0x0065E1DB / 0x0065E29D in LF2_CPTRCTOR_1). They wait for a caller-side fix.
**Defined externals.** The object also emits the inline CCPPointerInfo constructor COMDAT (pick-any, unreferenced).
**Tests.** The row keeps its HEAD test.
**Gate numbers.** step 5 pk_all NEQ 0 gained (EQ 0, NOADDR 1); step 6b 1 row objects, 0 clashes, 0 HEAD debt, 1 new selves, 1 objects outside the kit define them, 1 of those copies identical; step 7d LEAFEQ PASS on 0x0085A840; step 7b owner link 0 LNK2005 gained; step 8 moves 1 expected 1.

**Link items cleared (1).** group 2 wrong binding: 0x0085A840 now defines the constructor spelling its caller binds (it bound the pick-any copy in 0x00857430).

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (1).** 0085a840 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: CCountedPointer<CCombatActionBase>::CCountedPointer(CCombatActionBase*) becomes an explicit instantiation of the shared header under its PDB spelling, 1 rows, 1 tracker moves (LF6 kit LF6_CPTRCTOR_2)`
- Body: `Link-first group 2: CCountedPointer<CCombatActionBase>::CCountedPointer(CCombatActionBase*) 0x0085A840 defined a local count-block stand-in, so its caller bound a pick-any copy in 0x00857430. It is now an explicit instantiation of the shared header's constructor under its FableWin spelling. Built at 57d821bb97: 1 moves expected (split_fixable -> agree_pdb).`
