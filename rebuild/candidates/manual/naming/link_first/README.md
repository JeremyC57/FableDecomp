# Naming work: what the build needs and what is cosmetic

2026-12-18. Joins the naming tracker (`naming_status.py` NAMES.tsv at `0678a6ce2f`) with the full-link probe
(`docs/journal/2026-12/2026-12-18_full_link_probe.md`, tree `7d81a868`). Script: `classify.py S NAMES.tsv`.

## Refresh 2026-12-19 (fresh build at 6147f33c8e, tracker at d0e45ee6c1)

All 55,498 objects rebuilt at head (0 compile failures) and rescanned (`link_probe2`, COFF-only analysis, generated alias table
8,658 lines). Open addresses by group, same rules as below: **collision 3,520, wrong binding 1,651, unresolved no-alias 84**
(groups 1-3: 5,255), alias-fixes 5,777, identical copies 18, cosmetic 11,182 (cosmetic now includes the named-unproven addresses).
Done-status addresses still in groups 1-3: 139. Group 1 by status: standin 2,398, split_unknown 801, split_fixable 242, other 79.
Group 2: split_unknown 1,057, split_fixable 558, other 36. Link probe totals: 17,023 unique unresolved symbols before the alias
table; strong duplicate definitions at different addresses 384; pick-any copies that differ at different addresses 30.
`HOLDS.tsv` lists the link breakers the missing-code round found and left for this queue (caller respells, self respells that change
a signature, retypes onto shared headers that unblock a held unit). The tables in the sections below are the 2026-12-18 snapshot.

## Refresh 2026-12-19 b (link probe at c5f33c0efc, tracker at the same head)

After the small missing-code round (MC3, MC4) finished: 1,593 changed rows recompiled into `link_probe2` (0 failures, 55,636 objects),
COFF-only analysis rerun. Open addresses by group: **collision 3,518, wrong binding 1,651, unresolved no-alias 84** (groups 1-3: 5,253),
alias-fixes 5,779, identical copies 18, cosmetic 11,254. Done-status addresses in groups 1-3: 139. Link probe: 16,957 unique unresolved
symbols before the alias table (missing code 5, was 113 functions before the round); strong duplicates at different addresses 384;
pick-any copies that differ at different addresses 30. `HOLDS.tsv` now has 42 lines: the 24 earlier ones plus 18 renames the
missing-code agents handed back (kind `name_fix`, `respell`, `self_symbols`). The 0x00D4EFE0 row (MC2_WA_1) landed after this probe.

## The rule

The linker does not care whether a name is right. It cares about two things:
1. **One address, one spelling, one definition.** If several rows define the same spelling, link.exe reports a
   duplicate (LNK2005) or silently keeps one body, and the other callers run the wrong code.
2. **Every caller spelling has a definition.** If a caller uses a spelling that no row defines, the symbol is unresolved
   (LNK2001/2019). A generated `/ALTERNATENAME` table can cover this without touching code (tested, 11,296 of 11,300 worked).

A name that is consistent (definition and every caller agree, unique to one address) links and runs, even if it is a
stand-in like `CFoo_00412340`. Making it the retail name is cosmetic for the build.

## Groups (each address gets the first that fits)

| group | what it is | build effect | open tier addresses (T1–T3) | + named, unproven | already-done names |
|---|---|---|---:|---:|---:|
| 1 collision | one spelling is defined by several rows at different addresses (strong duplicate, a pick-any copy whose bytes differ, or another row's self) | LNK2005, or callers run another function | **3,584** | 31 | 125 |
| 2 wrong binding | the caller spelling resolves, but to a copy in another row or a header instance, not the target row | links, runs the wrong code | **1,662** | 22 | 39 |
| 3 unresolved, alias cannot fix | caller spelling with several targets, or a target row whose own symbol is defined nowhere | unresolved | **71** | 12 | 9 |
| 4 unresolved, alias fixes it | caller spelling differs from the row's spelling; the alias table maps it | unresolved without the alias table; fine with it | 5,584 | 225 | 825 (callers of a done row still use an old spelling) |
| 6 cosmetic | consistent spelling, no link effect | none | 5,519 | 5,596 | 41,938 |
| | **total** | | **16,420** | 5,886 | 42,936 |

"Named, unproven" = agree_descriptive + agree_unverified + unmeasured (counted as named, not done, by the tracker).

**For a game that links and runs correctly:** groups 1–3, about **5,300 open addresses** (3,584 + 1,662 + 71), plus 173 addresses the
tracker already counts as done whose callers collide or bind wrong (`LINK_BREAKING_DONE_NAMES.tsv`).
**For a link without the generated alias table:** add group 4 (5,584). **Cosmetic:** about 5,500 open-tier addresses and all
5,600 best-guess or unverified names.

The open-tier addresses split almost exactly into thirds: a third breaks the build (1–3), a third is covered by the alias table (4),
and a third is cosmetic.

Group 1 is mostly stand-in names shared by many rows: open stand-ins in group 1 number 3,630 (for example `?Get@T@@QAEHXZ` on
136 addresses, `?VecDel@T@@QAEPAXI@Z` and `??1T@@QAE@XZ` on 174 each). Each such address needs its own name: the retail name if
evidence allows, otherwise a best-guess one per address. Group 2 is mostly splits (split_unknown 1,008, split_fixable 567): the target row's
spelling and the callers' spelling differ, and the callers' spelling is defined somewhere else.

## Link breakers that are not naming

These need code or build work, not names (probe section 7):
- 2,976 strong local copies of another row's function (the D2 class: one row carries another row's function). This needs a TU merge or the
  "make the copy a declaration" edit. The owner approved that edit (EXTRA_RULES, "strong local copies", rules 1, 4 and 5) as long as the row
  stays clean portable C++ whose leaf byte-matches retail. Most group 1/2 renames also hit this wall: after a rename the new
  name is often already defined as a copy in a caller row (`link_chunk` report: 620 of 802 best-guess renames clash).
- 1,641 globals no row defines (a data TU), about 113 functions not in the catalog, 1,327 references from deleting dtors / vftables / static
  initializers whose targets were never recorded, 1,311 vftable placeholder slots, 268 anonymous-namespace names across TUs, 102 library symbols
  (SDK import libs).

## Caveats
- The probe is one day older than the tracker. Rows landed since 7d81a868 (about 60 moves) are counted with the old link data.
- Wrong bindings are a lower bound: 474 rows with a stale census cache were not checked, and 1,060 alias lines point at spellings
  shared by several rows.
- A further 2,051 open addresses share their tracker spelling with another address, but the COFF scan saw no collision (internal linkage
  such as `_$E1` static initializers, or EH funclets). They are tagged `C_shared_spelling_head` and not counted in group 1.

## Files
- `LINK_BREAKING_OPEN.part1-3.tsv`: every open address in groups 1–4 (address, tracker status, tier, group, tags).
- `LINK_BREAKING_DONE_NAMES.tsv`: done-status addresses in groups 1–3.
- Tags: `C_strong`, `C_pickany_differ`, `C_pickany_same` (identical copies, harmless), `W_other_row_self`, `W_nonrow_copy_pickany`,
  `W_nonrow_copy_strong`, `U_split_no_alias`, `U_split_alias_fixes`, `U_vslot_alias_fixes`, `C_shared_spelling_head`.

## LINK_OWN_NAMES.tsv (2026-12-22): the naming work that still blocks a correct link

695 landed rows that something in the link needs by name, while their name does not lead to them alone (most share it with other rows).
From the played link of snapshot 60702875d4 (`gen/check_link.py`), against the names on FullDecomp at 14:27; 137 rows respelt since are out.
`open_names` = names nobody defines that mean this row; `table_slots` = class tables that cannot be written because a slot is this row;
`wrong_uses` = uses that retail sends here and the link sends elsewhere (the linker does not report them). Sorted by the sum.
Of the rows that share a name at most one can have it right: that one keeps it, the others take their own. When the row listed here is the
right one, the row to respell is in `other_rows_with_this_name`. File-private names (`?A0x`) of two retail files stay as they are.
About 3,400 more rows share a name without blocking anything; they are readability work for later.

## DATA_VALUES.tsv

Landed rows whose object holds a constant or variable with another first value than retail has at that address (`gen/gen_data.py`, 2026-12-22,
snapshot 60702875d4). The row check compares code bytes and the address of the use, not the value behind it, so these rows count as matching. The
`__real@<value in hex>` lines are float constants the source spells wrong: some are slightly off, others are another number altogether (0x006D72D0 and seven
more experience functions add 0.5 where retail adds 1.0; 0x00657240 compares with 10, retail with 25). Read the right one at the retail address, as float or
double by the instruction; such a repair changes what the function does, so its test must be checked too. The others are
variables that the row's file defines with a value or a type of its own.

## CALL_TARGETS.tsv

Landed rows whose code uses a name that stands for another address than retail holds at that place (`kit/calltargets.py` over all 54,946 landed rows of snapshot
60702875d4, 413,430 references; the rows still wrong were compiled again at HEAD on 2026-12-22 16:40). The row check masks the address, so these rows count as
matching, but a link would call the wrong function or store the wrong class table. A second run read the 764 rows the first one could not
(anonymous-namespace hashes, thunk names, 425 rows whose recorded name is not the one the object defines) and found one more place and one more constant (0x0080C140).
Two anonymous functions of one name count as one name (17 names), so a mix-up between them is not seen. The same run found two more wrong constants (0x00C9DD40, 0x00C9EF70, now in DATA_VALUES.tsv).
