# B_THINGALIVE_1: 20 rows, one shared IS_THING_ALIVE instead of strong and wrong copies, and two crossed vector names

Account B link-first kit (B6), sheet IS_THING_ALIVE. Built at 9b102b08b1. Gated at d0558636c3. Header opt-ins, off by default.

**Problem.** Six landed rows define `IS_THING_ALIVE<CThing*>` 0x0040DCE0 or `IS_THING_ALIVE<CIntelligentPointer<CThing> >` 0x004CC340 a second time as strong functions, so the link has duplicate definitions. Two more rows emit a copy that calls `IsAlive(const CThing*)`, a made-up name nobody defines. Ten rows call a pick-any copy of 0x0040DCE0 with other bytes than the home, so the link was right only because the home comes first in the object list.
Two `_M_insert_overflow` homes have crossed names: 0x008258D0 carried the name that belongs to 0x007A91A0, and 0x007A91A0 had a placeholder.

**Fix.**
- **IS_THING_ALIVE.** The rows take the shared template of engine/ThingAlive.h. Their copies are pick-any and equal the homes 0x0040DCE0, 0x004CC340, 0x005C05C0 (CThingCreatureBase*) and 0x0043DBD0 (CThingPlayerCreature*).

| Row | Before |
|---|---|
| 0x0047D9E3, 0x0047E941 | strong copy of 0x0040DCE0 over `IsAlive` |
| 0x008E7040 | strong copy of 0x0040DCE0 over `IsThingAliveImpl`, made up as well |
| 0x005C36C2, 0x005C552C | strong copy of 0x004CC340; pick-any copy of 0x0040DCE0 in size form |
| 0x00788229 | strong copies of 0x0040DCE0 and 0x004CC340 |
| 0x00583A92, 0x005BE119 | pick-any copies over `IsAlive` |
| 0x0041E6D3, 0x0056FBED, 0x00570009, 0x005701DA, 0x007BE05C, 0x007BE3E0, 0x007BE4E0, 0x00CBFB7D | called pick-any copy of 0x0040DCE0 in size form; cured |
| 0x00667450, 0x00667D30 | called pick-any copy of 0x0040DCE0, 24 bytes against 21; cured |

- The last ten rows defined the template themselves; that text is gone. 0x00667450 is a speed row that expands the function in places, so it takes the plain template without an opt-in.
- 0x005C36C2 never calls the pointer form; its copy is gone.
- 0x00788229 also defined CThing::GetTCDriver for CTCDExplosion 0x007512C0 and CTCDPhysicalObstruction 0x007890EA as strong functions. Both are pick-any now and equal their homes. The row uses engine/CThing.h and engine/CIntelligentPointer.h instead of local models.
- **Vectors.** 0x007A91A0 is `std::vector<CThingPhysical*>::_M_insert_overflow`, 0x008258D0 the same member of `std::vector<const CThingPhysical*>`.

**Names.** 0x0040DCE0 and 0x004CC340 keep their names; both are in FableWin.pdb only (one PDB). `_M_insert_overflow` of these two vectors is in no PDB name set, so both homes take a descriptive line, basis one-source:caller-binding. The containers are in the PDB names of the callers: 0x007A7D20, 0x007A9300 and 0x007A9580 fill a vector<CThingPhysical*>, 0x008266E0 a vector<const CThingPhysical*>. All these callers use the right names already.

**Header.**

| Header | Opt-ins | Effect |
|---|---|---|
| engine/ThingAlive.h | FABLE_RETAIL_IS_THING_ALIVE_THING_SPEED_OWNER, _CONSTTHING_, _CREATUREBASE_, _PLAYERCREATURE_, _THINGPTR_ | an inline specialization of the shared body in the home's speed mode |

VC7.1 takes the mode of a template instance at the end of the file, so in a size-mode row the plain template gives other bytes than the home. This is scaffolding for the split into single rows, and the header says so. The builder preprocessed all 1,137 landed rows that include the header, source and test, against the old and the new header; the text of 16 differs, and all 16 are rows of this kit. No row outside the kit defines an opt-in, so each sees the text it saw before. This kit does not use _CONSTTHING_; the row 0x005B4EBA of another kit needs it.

**Homes.** No home changes from strong to pick-any. Every landed row that defines one of the two new names was compiled and compared with its home (`logs/DEFINERS.tsv`, 5 pairs). All are identical.

**Tests.** The tests of 0x007A91A0 and 0x008258D0 take the right element type. The others are unchanged. All 20 pass.

**Proof.** The ten rows with a cured copy were compared with HEAD function by function: only their copy of 0x0040DCE0 differs. In 0x00CBFB7D the unused copy of CThing::IsAlive gives way to one of CThing::IsDead, which the shared template calls. Every edited row grades RELOCATION_MATCH, and its graded function equals HEAD's under the respelt names (LEAFEQ.tsv).

**Debt.** None.

**Census.** The residual-text census was run for rows without a cache entry at HEAD: 0x0041E6D3 0x00667450 0x008E6FB0 0x008E7040 0x00CBFB7D.

**Left.**
- 0x0040DCE0 and 0x004CC340 need no edit.
- 0x005B4EBA has a strong copy of `IS_THING_ALIVE<const CThing*>` 0x00436380; it belongs to sheet GETDEF_CTHINGBASEDEF.
- 15 more landed rows hold a pick-any copy of 0x0040DCE0, 0x004CC340 or 0x007890EA with other bytes than the home. Each is as at HEAD, no code in its object refers to it, and the home comes first in the object list (`DIFFCOPY_OK.txt`).
- 0x0041E6D3 keeps its two copies of std::list::size (homes 0x0042B636 and 0x0042B677) as at HEAD.
- 0x00932990, 0x00658F41, 0x0065935E, 0x0065FBE1, 0x0065AC83, 0x0065C36E, 0x0065C781 and 0x00933310 spell sibling homes wrongly, and 0x004AB8F0 has a stand-in name.

**Moves.** EXPECTED_MOVES.tsv (2).

## Landing
- Queue subject: `land: 20 rows, IS_THING_ALIVE comes from the shared header instead of strong and wrong copies and two vector inserts get their right names, 2 tracker moves`
- Body: `Link-first (account B, B6, kit B_THINGALIVE_1): eighteen rows drop their own IS_THING_ALIVE for the shared template of engine/ThingAlive.h, which removes the duplicate strong definitions of 0x0040DCE0 and 0x004CC340 and two made-up callees, and cures ten wrong copies that their rows call; vector<CThingPhysical*> and vector<const CThingPhysical*>::_M_insert_overflow 0x007A91A0 and 0x008258D0 had crossed names. Five header opt-ins, off by default.`
