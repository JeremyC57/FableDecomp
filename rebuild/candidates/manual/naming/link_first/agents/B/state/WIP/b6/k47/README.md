# B_DELDTOR_4: 21 rows, the local detail primitives' deleting destructor under its own name, two script functions on the shared classes, and 13 wrong copies of IS_THING_ALIVE cured

Account B link-first kit (B6), the rest of sheet OWNNAMES_DELDTOR_1, and account A's list of rows that call a wrong copy of `IS_THING_ALIVE<CThingPlayerCreature*>`. The three hit-location rows 0x0067F710, 0x0067F770 and 0x0067F7B0 went to GEN_HIT_0. Built at __BASE__. Gated at __GATED__. One header opt-in, off by default.

**Problem.** 0x00BDF720 carries the name of the root class whose class table it stores, so it shares a symbol with other bodies. Four rows define copies of it from local models. 0x00BFAC70 and 0x00BFB590 also emit a 30-byte copy of `??_GCLocalDetailPrimitiveMeshZSpriteBatch` where the home 0x00BFBD80 has 38 bytes; 0x00BFB590 comes before the home in the object list, and the class table reaches the copy. 0x00D408B0 has a local model of CScriptThing, and 0x00D9F6C0 defines CTimer's constructor and destructor strongly although their homes are pick-any.
13 more rows define `IS_THING_ALIVE<CThingPlayerCreature*>` 0x0043DBD0 from a local template and call that copy. It has 22 or 24 bytes, the home 21, so the link was right only because the home comes first in the object list.

**Fix.**
- **Local detail primitives.** 0x00BDF720 is `??_GCLocalDetailPrimitiveBase@@UAEPAXI@Z`. 0x00BDFB50, 0x00BFAA80, 0x00BFAC70 and 0x00BFBC50 take CMovableResource from its header, so their copies of 0x00BDF720 equal it.
- **CLocalDetailPrimitiveMeshZSpriteBatch.** Its class in 0x00BFAC70 (constructor) and 0x00BFB590 (destructor) gets the `operator delete` that 0x00BFBD80 expands: the block goes back to the landscape memory manager, FreeVirtual 0x00BD9B90. The old copies gave the block to the global `operator delete` instead, so an object from the landscape memory would have been returned to the wrong heap. Both copies of 0x00BFBD80 equal it.
- **CSpeedFriend::Main, 0x00D408B0.** CScriptThing, CIsThingConscious, the scripted-thing handle and the game interface come from their shared headers. The table 0x01238C8C has its 79 slots and its own name, as do 0x01231710 and 0x0127094C.
- **CFadeinSummoner::Main, 0x00D9F6C0.** The two CTimer members are `inline`, like their homes 0x00CD4450 and 0x00CD4470. The copies equal the homes.
- **IS_THING_ALIVE.** The 13 rows take the shared template of engine/ThingAlive.h with FABLE_RETAIL_IS_THING_ALIVE_PLAYERCREATURE_SPEED_OWNER, landed with B_THINGALIVE_1. Their copies are byte for byte 0x0043DBD0: 0x0047D21C, 0x0047D78B, 0x0062CF90, 0x0064B668, 0x0064D6A8, 0x0064D92A, 0x00659164, 0x0065AC0E, 0x0065B0B4, 0x0065C781, 0x00689DF0, 0x00690480 and 0x00896A30. Seven of them have a partial model of CThing without the flag byte at +0x91 or without `IsDead`; both are added there, under the names of engine/CThing.h.
- **Leaf lines.** 0x0047D21C, 0x0064B668, 0x0064D6A8, 0x00659164, 0x0065B0B4, 0x00896A30 and 0x00BFB590 had a short, cut or missing `// Leaf:` line. They have the full symbol now.

**Name.** 0x00BDF720 is slot 0 of 0x012A7DB0: FableWin.pdb; Ego_d.pdb has the ??_E alias.

**Inline control.** In 0x00D408B0 retail calls the copy constructor 0x004ABE90 and the destructor 0x004AA840 of the script thing inside the filter object, and expands the copy at the by-value call. `#pragma inline_depth` stands round the filter's constructor and destructor for that (EXTRA_RULES, owner 2026-11-08), with its `// Inline-budget:` line. The trials without it, size of the function in bytes:

| Row | Retail | plain inline | /d2inlT20 | T40 | T60 | T80 | T100 | T145 | /d2inlS5 | S10 | S15 | S25 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 0x00D408B0 | 292 | 356 | 243 | 324 | 308 | 356 | 425 | 444 | 356 | 356 | 356 | 356 |

**Header change.** engine/CLocalDetailPrimitiveMeshZSpriteBatch.h, opt-in FABLE_RETAIL_CLOCALDETAILPRIMITIVEBASE_RELOCATE_SLOTS: two overrides, declarations. Two size asserts are pinned to their old line numbers (FABLE_STATIC_ASSERT_AT), so the other includers see the text they saw before. @I@

**Homes.** No home changes from strong to pick-any; 0x00BDF720 is compiler-generated and was pick-any before.
Every landed row that defines the new name (5), the two copies of 0x00BFBD80 and the two CTimer copies of 0x00D9F6C0 were compiled and compared with the home (`logs/DEFINERS.tsv`). All are identical.

**Tests.** Unchanged. All 21 pass.

**Proof.** Every edited row grades RELOCATION_MATCH, and its graded function equals HEAD's under the respelt names (LEAFEQ.tsv).

**Debt.** @D@

**Copy without a landed row.** NOHOME_BOOK.tsv books `??_GCMovableResource@@UAEPAXI@Z` at 0x009D5110, slot 0 of the table 0x0129B860 that 0x00BDF720 stores. reloc_bindings.tsv has the address under the ??_E alias.

**Census.** The residual-text census was run for rows without a cache entry at HEAD: @C@.

**Left.**
- 0x007BDD77 is on the same list, but its copy equals its home 0x0040DCE0, so it needs no edit.
- 0x00659164 keeps its strong stand-in bodies of `GetDef<CThingBaseDef>` 0x0042AF3C and `GetSubDef<CVillagePeopleDef>` 0x00512FE0. They go with sheet GETDEF_CTHINGBASEDEF, which replaces the row's local def classes by the shared headers.
- 0x00A2F190, 0x00B8DA80, 0x00BB99A0, 0x00BC2280, 0x00BF73A0 and 0x00BF8D10 put `v00` into slot 0 of CMovableResource's table.

**Moves.** EXPECTED_MOVES.tsv (@M@).

## Landing
- Queue subject: `land: 21 rows, the deleting destructor of the local detail primitives takes its own name, two script functions use the shared classes and 13 rows no longer call a wrong IS_THING_ALIVE, @M@ tracker moves`
- Body: `Link-first (account B, B6, kit B_DELDTOR_4): 0x00BDF720 is the deleting destructor of CLocalDetailPrimitiveBase, four units emit it from the shared classes, two units emit the deleting destructor 0x00BFBD80 with its class operator delete, CSpeedFriend::Main drops its local model of CScriptThing, CFadeinSummoner::Main emits CTimer's constructor and destructor pick-any, and 13 rows take IS_THING_ALIVE<CThingPlayerCreature*> 0x0043DBD0 from engine/ThingAlive.h. One new header opt-in, off by default. Built at __BASE__.`
