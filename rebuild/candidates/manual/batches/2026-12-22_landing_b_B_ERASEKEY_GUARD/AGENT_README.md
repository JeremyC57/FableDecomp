# B_ERASEKEY_GUARD: fable_map.h stops a row that would erase the wrong tree node, and seven harmless rows say so

Account B link-first kit (B6). Built at c01fbeee66. Gated at 020ca53d02. One header, gated alone.

**Problem.** Under FABLE_RETAIL_STLP_TREE_ERASE_KEY, `erase(first, last)` of the shared tree steps with `first++`. The iterator has `operator++(int)` only under FABLE_RETAIL_STLP_TREE_POSTINC. Without it VC7.1 takes the prefix form and only warns (C4620). The copy then erases the node after the one meant. The row's own function still matches, so no check saw it; ten rows had such a copy until B_TREE_BOUNDS_2 cured them.

**Fix.** A guard in stlport/fable_map.h stops the compile when ERASE_KEY is defined without FABLE_RETAIL_STLP_TREE_POSTINC and without the new FABLE_RETAIL_STLP_TREE_ERASE_KEY_UNUSED. A row takes the second only when it has no copy of `erase(first, last)`. The guard stands after the last code line of the header, so no line number of a row moves. When it is satisfied it adds no text.

**Form.** cl 13.10 hangs on `#error` under Wine and prints nothing (measured to 280 s). So the guard is an array whose size is an undeclared identifier; other compilers get `#error` with the same text. Trials with the real cl on the text of 0x004C6810, `erase(first, last)` itself:

| Defined with ERASE_KEY | Result |
|---|---|
| nothing | stops after 0.4 s at the guard |
| ERASE_KEY_DECL_ONLY | stops after 0.2 s at the guard |
| TREE_POSTINC | compiles, RELOCATION_MATCH |
| ERASE_KEY_UNUSED | compiles |

The message: `rebuild\include\stlport\fable_map.h(2026) : error C2065: 'FABLE_RETAIL_STLP_TREE_ERASE_KEY_needs_TREE_POSTINC_or_ERASE_KEY_UNUSED' : undeclared identifier`. A negative array size was tried too: it stops as fast, but C2118 prints only "negative subscript".

**DECL_ONLY is no way out.** The header reads FABLE_RETAIL_STLP_TREE_ERASE_KEY_DECL_ONLY only where ERASE_KEY is not defined (`#if defined(.._DECL_ONLY) && !defined(FABLE_RETAIL_STLP_TREE_ERASE_KEY)`, line 627), and the block with the bodies (line 797) does not look at it. Trial: 0x004C6810 with both and the guard silenced gives 187 bytes against 189 in retail, and `_Rebalance_for_erase` gets the node already stepped to. DECL_ONLY instead of ERASE_KEY is right.

**Rows.** The seven rows that define ERASE_KEY without POSTINC. None has a copy of `erase(first, last)`:

| Row | Why there is no copy |
|---|---|
| 0x005BAB9D, 0x00734320 | no call of erase(key) |
| 0x00639250 | only equal_range is instantiated |
| 0x009D5BF0 | only upper_bound is used |
| 0x0098EB20, 0x0098EFF0, 0x00990430 | _TREE_BOUNDS_OUTOFLINE leaves the erase bodies out |

**Search.** Pattern `^\s*#\s*define\s+FABLE_RETAIL_STLP_TREE_ERASE_KEY` (whole word) over all tracked files of c01fbeee66: 40 files in rebuild/src, 6 in rebuild/tests, none in rebuild/include, so no header defines it. The seven rows above and the tests of 0x0098EB20 and 0x0098EFF0 are the only ones of them without POSTINC. Everything else is archive: old drafts under rebuild/candidates and one tool file. An old draft that lacks POSTINC now stops at the guard when someone takes it up again, as it should. The builder's text comparison of all includers (below) is the second check: a row that hits the guard would show a different text.

**Proof.** Each of the seven rows was compiled with its HEAD text on HEAD's header and with its new text on the new header: the objects are the same byte for byte except the time stamp (`logs/SAMEOBJ.tsv`). So are those of 0x004C6810 and 0x00465C54, two includers outside the kit. The builder preprocessed every landed row that includes the header, source and test, against the old and the new header: 14,065 rows, and the text of none differs, the seven included.

**Names.** None changes. 0x00734320 (CTCCombat::ResetBlockPercentageChance) and 0x005BAB9D (the _List_base constructor of CDefPointer<const CAppearanceModifierDef>) have right selves; only their file names are old.

**Header.** stlport/fable_map.h: the guard and the new opt-in FABLE_RETAIL_STLP_TREE_ERASE_KEY_UNUSED, which changes no code.

**Home changes.** None.

**Tests.** The tests of 0x0098EB20 and 0x0098EFF0 define ERASE_KEY too and take the same line. All 7 pass.

**Debt.** None.

**Census.** The residual-text census was run for rows without a cache entry at HEAD: 0x009D6350.

**Left.** Nothing.

**Moves.** None (0).

**Line for GOTCHAS** (new entry, and a pointer to it from the entries that say cl hangs on `#error`):
- A header guard that must stop the compile under Wine cl 13.10: `#ifdef _MSC_VER`, `typedef char SomeGuard[NAME_OF_THE_MACRO_that_is_missing];`, `#else`, `#error ...`, `#endif`. `#error` hangs there without a message; C2065 ends at once and prints the name (first use: the end of stlport/fable_map.h).

## Landing
- Queue subject: `land: fable_map.h refuses the tree erase option without its post-increment, seven rows declare that they do not use it`
- Body: `Link-first (account B, B6, kit B_ERASEKEY_GUARD): FABLE_RETAIL_STLP_TREE_ERASE_KEY without FABLE_RETAIL_STLP_TREE_POSTINC gave a pick-any erase(first, last) that erases the wrong node while the row still matched. The header stops such a compile now; the seven rows without any copy of that member define FABLE_RETAIL_STLP_TREE_ERASE_KEY_UNUSED. All objects are unchanged. Built at c01fbeee66.`
