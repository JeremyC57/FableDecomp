# ENEMYLIST

## Names
- 0076d5d0 std::__find<list<CIntelligentPointer<const CThing> >::iterator, const CThing*>: right at HEAD, no edit.
- 0065617d std::list<CIntelligentPointer<const CThing> >::push_back(const CIntelligentPointer<const CThing>&). Sources: landed 0064a2db already binds exactly this spelling; the chain 0065617d -> 00655f8b -> 00655c13 ends in 00654d58, whose landed self is ??0?$CIntelligentPointer@$$CBVCThing@@@@QAE@ABV0@@Z (FableWin name, engine/CIntelligentPointer.h line 158 names the address).
- 00655f8b the same list's insert(iterator, const T&); 00655c13 the same list's _M_create_node(const T&) (protected: IAE). Same two sources.
- 0076d6f0 std::find<the same iterator, const CThing*>(first, last, const T&): its one callee is __find 0076d5d0 with an input-iterator tag made in place; its caller is CTCEnemy::RemoveEnemyThing 0076cc00.

## Rows to edit (symbols, recipe path and opt-ins: rows.tsv)
- 0076d1b0 (recipe that graded: /opt/fable_lane/p9_b5/handoff_ENEMYLIST/src/0076d1b0.cpp): use the recipe. AddEnemyThing on engine/CTCEnemy.h, std::find and a declared push_back; its own strong __find copy goes.
- 0065617d (draft, NOT compiled: /opt/fable_lane/sr/sheets/ENEMYLIST/src/0065617d.cpp): replace the whole file body by one explicit instantiation of the shared list (size mode). Same form as landed 006605a1, whose 26 retail bytes are the same apart from the call target. [no claim line yet: claim it]
- 00655f8b (draft, NOT compiled: /opt/fable_lane/sr/sheets/ENEMYLIST/src/00655f8b.cpp): same: explicit instantiation of insert. Same form as landed 0065fdcd (37 bytes, same apart from the call target). [no claim line yet: claim it]
- 00655c13 (draft, NOT compiled: /opt/fable_lane/sr/sheets/ENEMYLIST/src/00655c13.cpp): same: explicit instantiation of _M_create_node; the element's copy constructor stays declared only (FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_OUTOFLINE), because retail calls 00654d58. [no claim line yet: claim it]
- 0076d270 (no source written): `push_back` and `_M_create_node` of its row-local std::list become FABLE_FORCEINLINE (include fable_compiler.h). Its object holds speed-mode copies of both under the right names, with the copy constructor expanded; they are not 0065617d / 00655c13. Code of AddAllyThing must stay the same. [no claim line yet: claim it]
- 0076d6f0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/ENEMYLIST/src/0076d6f0.cpp): replace the body by one explicit instantiation of std::find (stlport/fable_algorithm.h, FABLE_RETAIL_STLP_FIND_INPUT_NOINLINE_FORWARDER). [no claim line yet: claim it]
- 0076cc00 (no source written): respell its call of 0076d6f0 to std::find on the real list. Port EnemyThings to engine/CTCEnemy.h with the opt-ins of the 0076d1b0 recipe; `remove` 0076d7b0 stays a declared member. Hardest row of the group: if it does not match in three tries, take 0076d6f0 and 0076cc00 out together, the other five rows stand without them. [no claim line yet: claim it]

## Settled: do not decide again
- 0065617d's label Lua_CreateCClosure and 00655f8b's luaV_Cclosure are propagated and wrong.
- The three list homes are explicit instantiations of a shared-header template: allowed outside rule 3, pick-any.
- 0064a2db (?push_back@?$list@...) and 0065a852 0089c000 008a0260 (AddEnemyThing) are right already. Sheet PERCEIVERS_FIND lists 0064a2db without an edit: no conflict, any order.
- PERCEIVERS_FIND's homes 00655cdc / 0065575f are the CThing* instantiations of find / __find in size mode. They are other functions than 0076d6f0 / 0076d5d0 (const CThing*).
- 0059330e binds 0059256c, not this chain; leave it.

## Read or inferred
- Read: sources, landed siblings, retail bytes of 0065617d v 006605a1, 00655f8b v 0065fdcd, 00655c13 v 0065f3fe (equal apart from call targets), binder and object indexes.
- Read: 00655f8b, 00655c13 and 0065617d stand in LINK_BREAKING_OPEN.part1.tsv.
- Inferred: that the drafts match; that FORCEINLINE leaves 0076d270's code unchanged.
- 0076d1b0's recipe graded RELOCATION_MATCH on 5d16e89af8 plus the header stage.

## Check against the present HEAD (SR26)
- 0076d7b0 (list<..const CThing..>::remove) is a home of STLHOMES_1, not of this sheet; 0076cc00 keeps `remove` declared, any order.
- 0064a2db changed with B_SH_FIND_LONG and binds the same names; 0051fa00 calls 0076d1b0 (no binding in the index), not looked into. No row is held.
- By the alias rule the link needs the homes 0065617d, 00655f8b, 00655c13 and 0076d6f0; 0076d1b0, 0076d270 and 0076cc00 are optional.

STATUS: READY TO TRY (compile 0065617d 00655f8b 00655c13 0076d6f0 from src/, the FORCEINLINE edit of 0076d270, and a port of 0076cc00)
CHECKED AT 5af3fec296
