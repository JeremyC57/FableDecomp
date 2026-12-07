# runs/mg (DEF38 scope 2, F37-1): AddItemToInventory slot order in NInventory_CTCInventoryBase.h's two PASS22 models -- READY (R38-2)

Retail slot 80 of NInventory::CTCInventoryBase's table (0x01253DBC) and of CTCInventoryMagic's primary table (0x012668EC) is the `CThing&`
AddItemToInventory (0x005BF654, `ret 14h`), slot 81 the index one (0x005BF32D, `ret 18h`); CTCInventoryTrade's 0x01253034 the same
(0x0059C6DD `ret 14h`, 0x0059C710 `ret 18h`). VC7.1 reverses an adjacent virtual overload pair, so the declaration must be index-first
(as `_VTABLE`'s `#else` branch already is). Both PASS22 models declared CThing& first, so both CTCInventoryMagic objects emitted the pair
swapped: the dtor 0x0072DBE0 (`_PASS22_DTOR`, F37-1) and, found here, the ctor 0x0072DB90 (`_ORIGINAL_COMPLETE_METHODS_PASS22`).

- **Header (HEADERS/ + NInventory_CTCInventoryBase.h.diff):** the `_PASS22_DTOR` branch and the `_ORIGINAL_COMPLETE_METHODS_PASS22`
  declaration list declare the index overload first (each overload keeps its access: index public, CThing& protected); the `#else`
  branch's comments now name the right slot / address / `ret` per overload; the COMPLETE block's "overload order is a hypothesis" line
  records the fix. Line count unchanged (779; the trailing FABLE_STATIC_ASSERT_AT is not moved).
- **Not add-only (R38-2):** hdrcheck2 default and every macro `=same` except `FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22=DIFF`
  (expected: the overload order); `_PASS22_DTOR` alone reads `=same` because it is nested in `_VTABLE`. The preprocess compare of every
  landed file that defines either macro (evidence/INCLUDERS.txt: 24 rows + 5 tests) is DIFF x29. 22 of the 24 rows are in this run,
  unchanged except two comment lines in 0x0072DBE0 / 0x0072DB90; 0x004B1D30 (T3 nf303) and 0x005BF91A (T3 nf289) are reserved by
  unrelated T3 lines, so they are left out of the run (land_check would hold them) and only regraded here: unchanged MATCH / RM PASS
  and pk_all with the new header (evidence/grade_*, pk_new_004b1d30.tsv / pk_new_005bf91a.tsv). The 5 tests are standalone behaviour tests.
- **Grades (evidence/):** HEAD and new, non-strict: 24 / 24 (the 22 run rows + the two T3-held includers) MATCH or RELOCATION_MATCH PASS; strict (headers + leaf): identical lists
  at HEAD and new (22 PASS, 2 HEADER_POLICY at HEAD too: 0x00581AE1, 0x00587749). pk_all new = HEAD on all 24 objects (same verdicts per
  copy; nothing gained). relsym: 1 problem, the anonymous-namespace `?TITLE_NAME@?A0x...` global of 0x00590235 (unchanged source, HEAD too).
- **vftables (vtmi.py):** 0x0072DBE0 and 0x0072DB90: slots 80 / 81 BAD at HEAD, OK after; every other slot line identical (the other BAD
  lines are R37-1's slot owners, fixed by runs sa / sb, and 0x0072DAC0 / 0x005BFB96 / 0x0072DD10 / 0x0057A233 stand-in selves of other
  rows). Both leaves are byte- and relocation-identical before and after.
- **EXPECTED_MOVES:** none. No table change, no relabel, no T3 line. A rewitness of 0x0072DBE0 / 0x0072DB90 after landing now derives
  the right pair (0x005BF654 = its CThing& self; 0x005BF32D = the index spelling its binders use).
