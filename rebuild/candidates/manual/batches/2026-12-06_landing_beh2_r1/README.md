# BEH2 round one, new rows: 20 tier-1 rows (2026-12-06, Account A)

Agent BEH2 (replacing BEH) b13 / b14: 20 rows, MATCH 2 / RELOCATION_MATCH 18, strict headers + strict leaf, tests passing.
- **b13 (5):** CThing::HasTC 0x004118C0 (CThing.h's in-class body, emitted through an anonymous-namespace address-taking helper),
  CThingCreatureBase::IsDemonDoor 0x005FA7F0 (existing ISDEMONDOOR opt-in + helper), CAIStateGroup_OpinionReactionRoot
  HeroImitationPlayIsRunnable / HideUpdate / CommentAtHeroIsRunnable (new add-only `_BEHAVIOURHANDLERS` opt-in, names in Ego_r + FableWin).
- **b14 (15):** the no-header `tailjmp` CAIStateGroup Allocs, each class declared in the row on its RTTI direct-base header, Ego_r members
  at retail offsets, sizeof asserted = the retail push; 14 compiler-generated ctors carry the R1 marker.
- Header unchanged since the agent's base; 38 includers PASS. Object check: leaves in PDB sets, externals PDB or already bound, every ctor
  reference equals the landed ctor row's `// Leaf:`; no address gains a second spelling.

## Coordinator rulings on BEH2's questions
1. 0x00EEF510 NScript::CTestQuestCard1Script::WaitForBoasts is **held**: FableWin puts level-script members in the class `.hpp` (the
   SCRIPT_ALLOC_FORM evidence used for the script Allocs), so it is redone in the in-class form.
2. IceTroll 0x00743BE0 / JackOfBladesFlash 0x008D7E60 wait: their landed dtor rows define the PDB ctor as a vftable harness (header lane).
3. Intangible / DragonFlying / HoverNormal wait for their base owners (T3 nf298 CModeBase port, the CModeHoverBase respell).
4. Mode vftables modelled with 3 slots (GetAnimFilter at 2, retail 4) through the NO_CONTAINERS CModeStandBase view: booked as debt (no
   row's bytes depend on it; the 30 modeunits rows share it).
