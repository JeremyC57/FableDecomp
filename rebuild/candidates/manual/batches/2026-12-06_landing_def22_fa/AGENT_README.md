# runs/fa (DEF22): DEF19's held 0x00530F30 FindAllChildren / 0x00531000 FindAllChildrenOfType (CComponent slots 5 / 6)

Rows and tests are DEF19's held/ ports onto engine/NUISystem_CComponent.h (unchanged; no header changed). Ruling 2 (landing def19_s1):
"land when the gained copies are EQ or each NEQ copy is already NEQ in a landed object". Met; the R-LINKORDER-1 record as well:
1. Owners: retail FindAllChildren / FindAllChildrenOfType inline push_back (no call to 0x0042B6B8; malloc is called directly). The two
   gained COMDATs belong to the /Os owners 0x0042B6B8 push_back (agree_pdb, FableWin) and 0x0042AB8A insert (agree_std), landed under the
   STLport spellings these rows emit, in the 0x0042xxxx /Os block (outside the CComponent span). Step 1 lands nothing.
2. Census (evidence/CENSUS.tsv: 191 landed rows that mention list<CComponent*> / a NUISystem header and push_back / insert, compiled with
   their Flags line, the 10 clang-gate rows re-run without the gate; confirmed with catalog flags by recheck for 0x0042BEAD, 0x00626E40 and
   both owners): the gained push_back copy (symeq 1ff2759bb648, 45 v 26) and insert copy (4ced527b6653, 53 v 37) are already emitted by
   the landed 0x0042BEAD (pk there: both NEQ, push_back leaf-referenced); insert also by 0x00626E40, 0x00622A00, 0x00607330, 0x00531EC0,
   0x005E5F30, 0x0061B610, 0x006276F0. Retail-EQ definers: DEBT.tsv.
3. Link (evidence/LINK.txt): retail object order {0x0042AB8A, 0x0042B6B8, 0x0042BEAD, 0x00530F30, 0x00531000} keeps the owners' 37 / 26-byte
   copies; reversed (control) keeps the rows' 53 / 45. 0 LNK2005.
4. pk (FABLE_ROOT = worktree; the run adds no table line, so post-land = new): HEAD 0 NEQ; new 2 NEQ each (the two copies above, not
   leaf-referenced). One DEBT line each.
Grade strict RELOCATION_MATCH PASS x2; relsym 0 problems; ppcheck same; no ??_7 emitted; leafs in Ego_r + FableWin. No reloc_bindings line
targets either row (vtable-only). EXPECTED_MOVES two agree_unverified -> agree_pdb. land_check pre: claim line only; rest PASS.

Addendum (DEF22, after review): retail call scan (evidence/retail_calls.txt, address + mnemonic): no direct caller of 0x00530F30 / 0x00531000
(vtable-only), so no landed row binds an old self through self_symbols. Derived slot lines (evidence/SLOTS.txt): the landed vftable emitters
0x005334A0 (CComponent), 0x0053E950 (CScrollingViewport), 0x0054C050 (CSlider) name these selves at slots 5 / 6: SELF after the run (CONFLICT
at HEAD), so no table line is needed; moves unchanged.
