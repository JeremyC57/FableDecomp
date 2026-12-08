# B12B run-13 landing, 2026-12-08 (Account B): 0x00970DF0 and 0x00828710

Both RELOCATION_MATCH + test PASS under strict headers, no WARN. Neither row changes a shared header.

**0x00970DF0 CAIStateGroup_CreatureUseCoverBase::GetCoverThingList**, 9 grades, stock flags.
- It follows FableWin 0x02B85110's statement form on shared headers, with the opt-in set of twin row 0x00746560.
- The search body has to be visible in the same TU so the Bind2 temporary shares a stack slot (frame 0x50; declared-only gives 0x58).
- Pick-any: every copy is EQ, including 0x00971530.
- The row has one row-local filter class, CThingFilter_MakesLineWithPosInDirectionOfLine.
- Note: the match depends on five opt-ins in engine/CThingSearchTools.h (an A-claimed header); recheck it when that header changes.

**0x00828710 CRegionConnectionGraph::InitialiseGraph**, 7 grades, `/Gr`.
- Rewritten from scratch: the old draft included a header that does not exist.
- It follows FableWin 0x027DABF0 statement for statement on shared headers (CCountedPointer, CVectorMap, CStringParser, NProgressDisplay, CWorldMap,
  stlport/fable_containers).

**Pick-any debt (2026-11-24 advisor rule, all four conditions checked by the lander):**
The leaf calls vector<long>::operator= (??4?$vector@JV?$allocator@J@std@@@std@@QAEAAV01@ABV01@@Z, owner 0x00454886), and that copy is NEQ.
1. Same copy already landed: the lander compared the COFF objects of this row and of the landed 0x00F37660. The COMDATs are equal in bytes
   (243), in their 5 relocation symbols and types, and in COMDAT selection (2).
2. No fix on record: NOTES_00828710.md records the probes, none copy-EQ. A size-pragma copy (167 B) is still NEQ, inline_depth(0) is worse, and a
   declaration-only form moves the leaf to 1309v1289. The fix is a port of the owner 0x00454886 onto the shared STLport header, which is not row
   work.
3. Nothing else: every other leaf-called copy is EQ under both checkers (PICKANY_00828710.log, PKLEAF_00828710.log). The 5-byte
   ~list<CStringParserCommentBoundaries> folded alias 0x004046B0 is not leaf-referenced; it is EQ at its real address 0x00404710, as
   0x009BBCC0 notes.
4. Booked: the source has a `// Pick-any:` line, and T3_PORT_QUEUE has a new line acctB_b12b13 0x00454886 listing the emitters 0x00F37660 and
   0x00828710.

Names (NAME_FIXES_00828710.tsv, queued as acctB_b12b13). These are stand-in spellings in other rows, so there are no RELOC_NAME warnings here:
- 0x009E9F40 is ?DisplayProgress@NProgressDisplay@@YIXABVCCharString@@M_N1@Z (Ego_r 0x00B3BFE0 + FableWin 0x02FB35A0). It replaces
  ReportStaticMapProgress (binder 0x00B428E0) and a global DisplayProgress (binder 0x00A25530).
- 0x008298F0 is the STLport sort used by CVectorMap::Update. It replaces SetGuiBoolValue (binder 0x00829950).
- 0x00454886 is vector<long>::operator=. It replaces the stand-ins SArray0C_00454886 (binder 0x00517200) and CLongVector (binder 0x004EC174).
