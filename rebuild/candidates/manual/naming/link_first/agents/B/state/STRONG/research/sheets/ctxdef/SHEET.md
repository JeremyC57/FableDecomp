# ctxdef

## Names
- 00593800 std::__uninitialized_copy and 0059382b std::__uninitialized_fill_n over std::pair<long, CDefPointer<const CContextSensitiveItemDef> >*: STLport 4.6 + the caller chain 00594d36, 00593e10, 00591b7f with GetSubDef<CContextSensitiveItemDef>. Ruling by main (SHARED.md, 00:47): the element is CContextSensitiveItemDef.
- 00592dfb is that pair's copy constructor. Its landed self says CHeroAbilityDef and changes. The byte twin 005f8578 keeps CHeroAbilityDef (called only from CTCInventoryAbilities code).

## Rows to edit (symbols and opt-ins: rows.tsv)
- 00593800, 0059382b: strong -> pick-any, drafts/ (SR1's graded home sources): explicit instantiations.
- 00594d36: SR1's recipe. Its self takes the full std::allocator spelling, so 00591b7f's pick-any copy of it now carries the same name: compare the two.
- 00592dfb (claim it): change the element type in its own source.
- 00591b7f (A holds it): add the last line of drafts/00591b7f.edit.txt. Its copies of the two homes are 46 v 43 and 41 v 38 bytes only because they are built with a frame pointer; retail's have none (read from the bytes). Same fix as 005f6e40 in the sheet ABILITY.
- 00594e15 (A holds it): binds 00592dfb and 00594d36 by stand-in names; no recipe exists.

## Settled: do not decide again
- 00591b7f is also in the sheet HDR_SIZE_VECDTOR (declaration only for 00594be8): do both edits in one kit, and compare all its template copies again, because the last-line pragma changes them all.
- 00594c10 is called by 00594d36 as that vector's _M_clear; its landed self OnReadFinished is wrong. A holds the row, so A renames it.
- 00594b59 and 0059474e also carry CHeroAbilityDef or stand-ins in their own selves. Follow-up; no recipe.

## Read or inferred
- Read: SR1's objects, the HEAD object of 00591b7f, retail bytes, A_INFLIGHT. Inferred: that the last-line pragma makes the two copies equal.

STATUS: WAITS (for A to release 00591b7f, 00594c10 and 00594e15); then READY TO TRY (00591b7f with the last-line pragma)
