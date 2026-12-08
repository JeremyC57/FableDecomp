# 0x006B97E0 ??0CFactionManager@@QAE@ABVCWorld@@@Z -- HELD (pick-any), 2026-12-08

The leaf is RELOCATION_MATCH (37 grades; strict vland PASS, one RELOC_NAME warning on the wrongly named 0x006BAA70). Held under the
2026-11-20 pick-any rule: the leaf calls two copies that have landed owners, and both copies differ from retail:
- 0x006B9D90 `??$GetDef@VCFactionDef@@@CDefinitionManager@@QBE_NJPAV?$CDefPointer@$$CBVCFactionDef@@@@@Z` (116 B): the GETDEF_GLOBAL_INLINE
  overlay body tests the pointer for null before AddRef; retail has no test.
- 0x006BAA90 `vector<pair<unsigned long, CCountedPointer<CFaction> > >::_M_insert_overflow` (ours 258 B, retail 240): our copy calls the
  uninitialized-copy / destroy helpers cdecl, retail fastcall. Three declaration-only fixes (f1-f3) all moved the leaf to DIFFER(1470v1438).
Next: respell the GetDef overlay body without the null test; give _M_insert_overflow visible noinline __fastcall helpers (the landed owner's
shape). Unreferenced differing copies (debt, landed owners): _Rb_global _M_increment 0x004292C0 / _M_decrement 0x004294E2, ??MCCharString
0x009E6530, less<CCharString>::operator() 0x0042AAB3.
Coordinator notes: one TU, two CRC bodies (same-TU sibling 0x006B9610 is landed on CCRC_PASS22_BODY; this row needs
CCRC_ORIGINAL_TYPED_LOOP_PASS27 + CCHARSTRING_GETASCHARARRAY_NULLRETURN); 0x0129A168 is bound as both g_CRCTable and CRC32TAB.
