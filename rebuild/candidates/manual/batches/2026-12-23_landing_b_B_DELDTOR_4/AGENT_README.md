# B_DELDTOR_4: 13 rows, 12 rows no longer call a wrong copy of IS_THING_ALIVE, and a deleting destructor frees to the right heap

Account B link-first kit (B6): account A's list of rows that call a wrong copy of `IS_THING_ALIVE<CThingPlayerCreature*>`, and one row of sheet OWNNAMES_DELDTOR_1. Built at 0e063804ec. Gated at aba2be7f5c. No rename and no header edit.

**Problem.**
- 12 rows define `IS_THING_ALIVE<CThingPlayerCreature*>` 0x0043DBD0 from a local template and call that copy. It has 22 or 24 bytes, the home 21, so the link was right only because the home comes first in the object list.
- 0x00BFB590 emits a 30-byte copy of `??_GCLocalDetailPrimitiveMeshZSpriteBatch` where the home 0x00BFBD80 has 38 bytes. It comes before the home in the object list, and the class table reaches the copy.

**Fix.**
- **IS_THING_ALIVE.** The 12 rows take the shared template of engine/ThingAlive.h with FABLE_RETAIL_IS_THING_ALIVE_PLAYERCREATURE_SPEED_OWNER, landed with B_THINGALIVE_1. Their copies are byte for byte 0x0043DBD0: 0x0047D21C, 0x0047D78B, 0x0062CF90, 0x0064B668, 0x0064D6A8, 0x0064D92A, 0x00659164, 0x0065AC0E, 0x0065B0B4, 0x0065C781, 0x00690480 and 0x00896A30. Seven of them have a partial model of CThing without the flag byte at +0x91 or without `IsDead`; both are added there, under the names of engine/CThing.h.
- **~CLocalDetailPrimitiveMeshZSpriteBatch, 0x00BFB590.** Its class gets the `operator delete` that 0x00BFBD80 expands: the block goes back to the landscape memory manager, FreeVirtual 0x00BD9B90. The old copy gave the block to the global `operator delete` instead, so an object from the landscape memory would have been returned to the wrong heap. The copy of 0x00BFBD80 equals it now.
- **Leaf lines.** 0x0047D21C, 0x0064B668, 0x0064D6A8, 0x00659164, 0x0065B0B4, 0x00896A30 and 0x00BFB590 had a short, cut or missing `// Leaf:` line. They have the full symbol now.

**Homes.** No home changes from strong to pick-any. The copy of 0x00BFBD80 was compiled and compared with its home (`logs/DEFINERS.tsv`): identical.

**Tests.** Unchanged. All 13 pass.

**Proof.** Every edited row grades MATCH or RELOCATION_MATCH, and its graded function equals HEAD's (LEAFEQ.tsv).

**Debt.** None.

**Census.** The residual-text census was run for rows without a cache entry at HEAD: 0x00D9F6C0.

**Left.**
- 0x00BDF720 should be `??_GCLocalDetailPrimitiveBase@@UAEPAXI@Z`, with its copies in 0x00BDFB50, 0x00BFAA80, 0x00BFAC70 and 0x00BFBC50. Their class tables name slot 4, `RenderUpdate` 0x00BDF6D0, as the shared header does, and the landed row 0x00BDF6D0 still has another signature. All six follow in B_LOCALDETAIL_DTOR.
- Until then 0x00BFAC70, the constructor of the same class, still emits the deleting destructor with the wrong `operator delete`.
- 0x00D9F6C0 (CFadeinSummoner::Main) defines CTimer's constructor 0x00CD4450 and destructor 0x00CD4470 strongly. Pick-any copies would equal the homes, but 13 other landed rows define one or both of them strongly as well, and seven call copies of their own that differ (0x00D00050, 0x00D8FA30, 0x00DAABD0, 0x00E5D110, 0x00E96110, 0x00E9FBA0, 0x00EA0B10). They go together.
- 0x00D408B0 (CSpeedFriend::Main) came out. On the shared classes its function matches, but its copy of `??_GCIsThingConscious` 0x00CDDB10 loses the store of CPredicateBase's class table: 39 bytes, where retail and HEAD's copy have 45. The switch that the function needs (FABLE_RETAIL_CPREDICATEBASE_NOVTABLE) drops that store.
- 0x00689DF0 (CInputProcessInventory::ProcessInput) also calls a wrong copy of IS_THING_ALIVE, and the cure matches retail. It waits for the lmap.py change that maps `goto` labels.
- 0x007BDD77 is on the same list, but its copy equals its home 0x0040DCE0, so it needs no edit.
- 0x00659164 keeps its strong stand-in bodies of `GetDef<CThingBaseDef>` 0x0042AF3C and `GetSubDef<CVillagePeopleDef>` 0x00512FE0. They go with sheet GETDEF_CTHINGBASEDEF, which replaces the row's local def classes by the shared headers.

**Moves.** EXPECTED_MOVES.tsv (0).

## Landing
- Queue subject: `land: 13 rows, 12 rows no longer call a wrong copy of IS_THING_ALIVE and a deleting destructor frees to the landscape heap, 0 tracker moves`
- Body: `Link-first (account B, B6, kit B_DELDTOR_4): 12 rows take IS_THING_ALIVE<CThingPlayerCreature*> 0x0043DBD0 from engine/ThingAlive.h in place of a differing local copy, and ~CLocalDetailPrimitiveMeshZSpriteBatch emits the deleting destructor 0x00BFBD80 with its class operator delete. No rename, no header edit. Built at 0e063804ec.`
