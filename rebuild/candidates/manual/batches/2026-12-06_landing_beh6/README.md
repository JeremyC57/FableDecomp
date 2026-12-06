# BEH round six: 20 CAIStateGroup_OpinionReactionRoot wife-attitude wrappers (2026-12-06, Account A)

The twenty private `Wife<Kind><Attitude>Update` handlers (0x00982FD0..0x009830B0, 0x00986010..0x00986050): each is
`return Wife<Kind>Update(OPINION_ATTITUDE_TYPE_WIFE_<A>);` (retail `push 13..17; call; ret`). 20 RELOCATION_MATCH strict, tests passing;
the only relocation of each row is its callee, one of the landed Wife<Kind>Update rows (0x00982EB0 / F10 / F70, 0x00985F40), whose
`// Leaf:` equals the referenced spelling. Names in Ego_r + FableWin.
Header: engine/CAIStateGroup_OpinionReactionRoot.h, add-only opt-in `FABLE_RETAIL_CAISTATEGROUP_OPINIONREACTIONROOT_WIFEATTITUDEUPDATES`
(the twenty declarations), unchanged since the agent's base; 18 includers regrade RELOCATION_MATCH PASS. No new second spelling in
reloc_bindings.tsv.
Not done (agent budget): CThing::HasTC, CThingCreatureBase::IsDemonDoor, three more OpinionReactionRoot members, WaitForBoasts; the 15
no-header state-group Allocs; the 8 hold-out ctor units; the CModeBase port (owner draft passes strict: agent workspace port/src).
