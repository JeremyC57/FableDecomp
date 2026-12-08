# 007fa26c "CTCActionUseBuyHouse::OnCreate" (30 bytes) -- not a function start (run 15, B12B), 0 grades
- Retail 0x007FA230..0x007FA289 (90 bytes, `ret 38h`) is one function: push ebx/esi/edi, ecx=first, edx=last, stack = value + a
  0x34-byte comparator by value; it calls CThingCompare_BestForTargeting2::operator() 0x007F9F00 on (value, *first); if true it
  memmove(first+1, first, last-first) (0x00BFEAE6) and stores *first = value, `ret 38h`; else (`je 0x007FA26C`) it copies the
  comparator (copy ctor 0x007F9730), calls std::__unguarded_linear_insert<CThing**,CThing*,CThingCompare_BestForTargeting2> 0x007FA0E0
  and returns through the same epilogue. That is STLport's __linear_insert<CThing**, CThing*, CThingCompare_BestForTargeting2>.
- The catalog row 0x007FA26C is the else-branch tail (no references; reached by the `je` at 0x007FA24A; uses the function's saved
  ebx/esi/edi). The label CTCActionUseBuyHouse::OnCreate is propagated. 0x007FA230 is absent from rebuild/manifest/functions.tsv.
- Matches earlier records: pending/2026-11-11_linux_handQ1 (NOT_A_FUNCTION), 2026-10-15_linux_hand79 NOTES (`cold`).
- Unblock (catalog, not B12B's authority): retire row 0x007FA26C and catalog 0x007FA230 std::__linear_insert<CThing **, CThing *,
  CThingCompare_BestForTargeting2> (90 bytes, __fastcall-like register args first/last as the neighbours 0x007FA0E0 / 0x007FA290);
  then it is an ordinary STLport instance row (sibling of the landed/catalogued sort helpers of the same comparator).
- 0x007FA230 has no xrefs found by xref.py: the __linear_insert identity rests on shape and callees only.
