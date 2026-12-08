# B12A run-17 landing, 2026-12-08 (Account B): 0x00AE2E20 CParticleProgram::OptimiseSpringOrder

**Result.** RELOCATION_MATCH with `/Gr` under strict headers, after 10 grades. The test passes and a mutant fails.

**New add-only opt-in.** engine/CArray.h `FABLE_RETAIL_CARRAY_PUSHBACK_FASTPATH`: Lionhead's CArray::push_back (Ego_r
`?push_back@?$CArray@K@@QAEXABK@Z`) tests the free slot, then hands off to STLport. Nothing after the insertion uses `__LINE__` or asserts,
and no other row defines the macro. About 18,000 landed rows include CArray.h, so a seeded random sample of 40 includers was regraded as the
control: all 40 PASS (4 MATCH, 36 RELOCATION_MATCH; list in the commit record below).

**Pick-any debt under the 2026-11-24 rule.** The leaf calls 0x00464ACE `vector<unsigned long>::_M_insert_overflow`, and our copy is NEQ: the
/O2 216-byte copy against retail's 188-byte size-mode owner. All four conditions hold.
1. **Same copy already landed.** A COFF compare of this row's object with the landed 0x009CCEF0's (vland recheck, RELOCATION_MATCH)
   finds the section identical: bytes, relocations (offset, type, symbol), characteristics 0x60501020, COMDAT selection 2. The agent's
   NOTES ("none found") predate this check.
2. **No fix on record.** Every copy-EQ text moves the leaf: 1207, 1389, 1175 and 1477 bytes against 1293 (NOTES_00ae2e20.md).
3. **Nothing else.** Both checkers were run on the lander's object ($S/land/a17w/00/ae/00ae2e20/00ae2e20.obj, rerun 2026-12-08 at the advisor's
   check): pk_all.py with the leaf relocations mapped, and pass26 pickany_vs_retail.py. Each finds exactly two NEQ copies, 0x00464ACE and
   0x004292C0, and nothing else NEQ. pickany_vs_retail does not see the 0x00464ACE leaf reference that pk_all reports (leaf=y).
   `__destroy_aux<set<unsigned long>*>` is EQ at the grader's address 0x00AE76E0. Its ADDR_CONFLICT with the table's 0x0051AC70 is that
   address's wrong name, queued as a name fix.
4. **Booked.** The source has the `// Pick-any:` line, and T3_PORT_QUEUE's nf340 0x00464ACE line now lists this row as an emitter.

**Other pick-any copies.** 0x004292C0 `_Rb_global<bool>::_M_increment` is NEQ, not leaf-referenced, and bound at HEAD. It has a
`// Pick-any:` line and is debt.

**Name fix queued (acctB_b12a17).** 0x0051AC70 is `__destroy_aux<CStaticMapGenerationVisibiilityInfo::CMapDesc*>`, not the set<unsigned long>
instance.
Sample: 00a42060 00923f60 0046296e 00419036 00a42fc0 004d642d 0051e210 00a41ea0 00627400 0121e6c0 006631c0 00625ed0 0042da10 00628f10 00a40ef0 004d33dc 00a44f40 00773c90 0072d360 006cb6c0 006285f0 00535ac0 00947c30 004d670a 00407a70 007723d0 00772490 0096e610 00948880 0056e93d 00409730 00457936 00a416e0 00663ba0 00a41260 00a41b60 00946f30 00433273 00772590 00a418a0
