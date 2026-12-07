# runs/mc (DEF47): R41-1 carrier 0x00A96E40 for runs/mp

One row, no header, no table change, no tracker move. Lands **before runs/mp**.

0x00A96E40 `map<unsigned long,long>::map(const map&)` is a row-local STL model (/O2). It expands `_Rb_tree_base`'s constructor inline (as
retail does) but VC7.1 also emits a pick-any /O2 copy of it (`movl $0,(%esi)` / `add esp,4`). At HEAD that copy is NOADDR; once runs/mp
respells 0x0045106F to `??0?$_Rb_tree_base@U?$pair@$$CBKJ@std@@..@QAE@ABV?$allocator@..@1@@Z` it would read NEQ there (R41-1;
evidence/PK_ADDRS_SIM.txt: HEAD object NEQ, new object EQ, with mp's three selves passed as `--addrs`).

Fix (the R46-1 form, accepted for 0x00AD94F0's cw at landing def46): one explicit specialization of that constructor on the local model's own
text, `inline` (pick-any COMDAT), between `#pragma optimize("s", on)` and `#pragma optimize("", on)`, before the explicit instantiation. The
owner row 0x0045106F sets optimize("s").
- Leaf and every other COMDAT unchanged (evidence/COMDAT_CMP.txt: 18 SAME, 1 CHANGED = that constructor); symbol set identical.
- Grades (evidence/GRADES.txt): RELOCATION_MATCH PASS non-strict before and after; strict verdict line identical to HEAD's (LEAF_MISMATCH on
  the row's prefix leaf `??0?$map@`): narrow, fails strict in no new way.
- relsym 0 problems; ppcheck same; R52-1: link.exe with runs/mp's and ct's objects, both orders, 0 LNK2005 (runs/mp/evidence/LINK_R52*.txt).

## T3 (RULINGS_NEEDED R47-2)
T3 line nf303 0x00A96E40 (repo line 816; `T3_REKEY_old.tsv` / `T3_REKEY_new.tsv` hold the same line: pull, then restore) names this row, so the stock holds stage stops it. The line concerns other
witnesses' made-up binders **to** 0x00A96E40 (four lines, witnesses 00adc330 / 00ad9720 / 00adce60 / 00ad9b20); this run changes no table
line and not the leaf, so nothing in it is resolved. Proposed: pull the line for the land and restore it unchanged afterwards (as R45-2
offered for nf334). If that is refused: hold mc, and runs/mp either waits or lands with 0x00A96E40 taking one NEQ `_Rb_tree_base` copy
(R42-2 debt).

land_check pre (stock): stops at the missing DEF47 claim line; lcrest with REL=nf303 (simulating the pull) PASSes.
