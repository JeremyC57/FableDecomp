# NF521 notes (2026-11-30): recipe round 1, T1 binder respells

Setup: NF520's tools/, tracker/ and hp18tools/ were copied, with agentNF520 -> agentNF521 and owner NF520 -> NF521. NF520's tracker evidence
was moved to tracker/nf520_ref/. witness501s.py was copied to tools/ but not needed. The base tracker run (tools/base512.sh -> work/trk_base0)
gives agree_pdb 31,996 on the working tree, which already carries NF520's landing (its three ?Xfer table lines and its row sources).

## Result: yield stop on batch R1. 0 respells, so no calibration was possible.
- R1 is pool lines 1-50 in file order, screened against HEAD (tools/scr521.py -> batches/R1/SCREEN.tsv). Status per line, with its
  reason, in T1_STATUS.tsv columns status / batch / note and in batches/R1/DECISIONS.tsv.
  - held: 10. Nine name a binder that T3 reserves in column 2 or 3 (T3_PULL.tsv): lines 3 5 10 14 15 21 24 33 49. Line 39 is stale:
    NF520's A1 already replaced that binder reference.
  - not_rename_only: 40 (class or scope change, or a signature that changes the code).
  - respelled / folded / needs_port: 0. Line 21 would be needs_port if it were not held.
- Only one R1 line has the name-only shape: line 3, LongToWideString -> GFIntToWideString. It is held, because T3 line 404 (nf296) lists
  its binder 0x00646010 as "Left ... skipped-held".
- Yield: 0 of 50, below 15, so the round stops after R1.
  - Calibration: 0 of 10 rows. There was no row to run the full gates on, so the full v reduced comparison is untested.
  - Nothing compiled, no locks were taken (LOCKS.txt), and the tracker was not dry-run for R1, because nothing moves.
- Folded guard: none of the pool's 1,923 binder spellings is an exact name in Ego_r, FableWin or Ego_d (tools/fold521.py ->
  evidence/fold.tsv). Every target_self_pdb is in at least one of those PDB sets.
- HP27 stay-off: pool line 1756 (binder 0x006542A4) is marked held; no other line touches HP27's rows.
- The HEAD move to 9d0d15f8bb was checked. The only pool line that names a changed row is line 39 (binder 0x00445370); it stays held
  (stale). None of the NF520 rows is a target.

## Pool-wide census (no compile; evidence for R521-2, no statuses written past line 50)
- Shapes (tools/cls521b.py -> evidence/shape.tsv, evidence/POOL_CENSUS.tsv), comparing the mangled target and binder:
  - name only: 10;
  - qualifiers only (const / access / virtual), with or without a rename: 59;
  - parameter or return types differ: 261;
  - scope or class differs: 936;
  - template scope: 460;
  - operators, ctors / dtors or C names (not parsed): 197.
- The 68 shape candidates outside R1 were prescreened (evidence/CANDIDATE_PRESCREEN.tsv):
  - 36 have a T3-reserved binder;
  - 24 are flagged needs_port?: a local model while engine/<Class>.h exists and the row lacks it. The prescreen checks only
    unnamespaced header names. The namespaced headers (NPlayerGui_CDrawQuestInfo.h, NCameraModes_CZTargetNew.h, NUISystem_CComponent.h)
    move 297, 635 and 197 into the same group, about 27 in all;
  - about 5 are tryable: orders 313 563 765 907 1789. In 907 and 1789 a QAE -> UAE change makes the call virtual unless it is
    class-qualified.
- So even a candidate-first reorder would give about 5 rows from the shape candidates. 69 is a floor: the 460 template-scope and
  197 unparsed lines were not tested for qualifier-only differences, and the 261 type-differ lines not for code-neutral changes.

## F520-2 count: rows that bind a ?Xfer_*@CPersistContext stand-in (no compile)
- **14 landed rows, 14 distinct stand-ins** (one each), all of the shape `class CPersistContext { public: void Xfer_<addr>(void* sub); };`
  (`?Xfer_<addr>@CPersistContext@@QAEXPAX@Z`):
  - rows 0x0046C294 0x00464B8A 0x00469C2E 0x0047989B 0x0047E186 0x00459353 0x0045C8C3 0x004E6248 0x004E7E36 0x004E9CAA 0x004E8987
    0x004EA20E 0x004EDE1B 0x004E55F1;
  - the other two hits (0x0046C284, 0x004EBF22) are comments in rows already ported;
  - no Xfer_ stand-in is under rebuild/include, and no landed row or test includes any of the 14 files, so 14 is every binding row;
  - source: grep of rebuild/src/compiled, excluding comment lines.
- **reloc_bindings.tsv has 5 of them**: 00459363 / 0046c2a4 / 00464b9a / 004798ab / 004e6258, the last three added by NF520's landing.
  The other 9 stand-ins are bound by landed objects but have no table line.
- **One recipe would not cover them.** The targets fall into three groups (tracker rec, HEAD):
  - 9 have a CPersistContext template self:
    - Transfer<T> at 00464b9a, 00459363, 0045c8d3, 004ea21e;
    - TransferMap<K,V> at 004e6258, 004e5601;
    - TransferVector<CDefString> at 004657f2;
    - TransferVectorOfSubComponents<T> at 004798ab, 004ede2b.
    Their statuses are split_unknown, agree_unverified or agree_std; none is agree_pdb. Looked up by name (the fold521 method) and by
    the rec dump's pdb_spelling, none of the nine self spellings is in Ego_r, FableWin or Ego_d, and the rec has no pdb_spelling for
    any of them. So the names need research first, before any recipe. A respell onto them declares a member template with a reference parameter of the element type (the class, std::map or
    std::vector must be declared). That is more than a rename, so it is a port recipe ("Xfer -> CPersistContext template member"), not T1.
  - 4 have a stand-in self of their own, TransferBinary_<addr>(SValue*): 0046c2a4, 00469c3e, 004e9cba, 004e8997. Those targets need
    naming first.
  - 1 is not a CPersistContext member: 00433df0, the agree_pdb (Ego_r + FableWin by name) std::vector<CWideString>::operator= (row 0x0047E186). That is a scope fix
    of its own.

## Departures
- None of the hard rules was broken. One cp in setup failed harmlessly: it copied the NF506 tools to a target that was not a directory
  (stderr suppressed). NF520's tools dir already holds those tools.
