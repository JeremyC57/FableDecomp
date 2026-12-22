# CTCCOMBAT_00733750: the const GetCombatAbilityData (OPEN_1 finding 4)
Problem: 00734c60 CTCCombat::SetStruck calls 00733750 (at 00734ce6, the only call) but defines a strong body of it itself, under the right name. The home 00733750 defines the same function over local iterator structs, a name nobody calls.

## Name
- Private const overload with the multimap's const_iterator: Ego_r 0074bdb0, FableWin 02504440 (`_Tree_const_iterator` there, STLport's _Rb_tree_iterator with _Const_traits in retail; the same reading as the landed 00733620).

## Rows to edit
- 00733750 becomes a thin row of 00734c60 (Option S; both are CTCCombat members, tc_combat.cpp). 00734c60's text stays: it already holds the two bodies in address order.
- tables.tsv: the self line of 00733750 and one reloc_bindings line.

## Relation to the other sheets
- It does NOT wait for CTCCOMBAT_1 / _2 or account A's 007355f0: neither row is in those sheets, and 00734c60's text does not change. It can go into any kit now.
- B_SELFLINES_1 left 00733750 out (its self there has the local-iterator name). Write this sheet's name instead.

## Claims
- 00733750 is claimed by B (self lines only): extend. 00734c60 is free: claim it if its comment block is edited, otherwise it is only regraded.

## Read or inferred
- Read: both sources, header engine/CTCCombat.h, xrefs, the retail bytes. Retail stores 0 in the iterator first (0073375b); STLport's default constructor does the same.
- Not known: whether the copy equals retail's 49 bytes; nobody graded it. Fallback: the home takes the shared header (define set of 00733620) and `iterator_guy(0)`, and 00734c60 only declares the member; its bytes must then be checked, because the local's address escapes.

STATUS: READY TO TRY (grade 00733750 from 00734c60's object)
