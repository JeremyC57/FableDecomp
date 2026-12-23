# E1_CLEAR_1: clear() of STLport trees: the lower address is the tree's, the higher one the container's

Built at BASE with `respell_batch.py prep / build --headers` (edits: `logs/edits.patch`). No function byte changes, no shared header or compiler flag changes.

**Problem.** `map::clear` only calls the clear of its tree, so VC7.1 emits two functions with the same bytes. Nineteen landed pairs had the two names the wrong way round, and 18 more rows of this kit all carried one name of another class, `?CTCCarryable_OnKill@@YIXPAVCTCCarryable@@@Z`, so a call by that name could reach any of them.

**Rule** (EXTRA_RULES, corrected 2026-12-23): VC7.1 writes a called function before its caller into the object. The lower address is `_Rb_tree::clear`, the higher `map::clear` or `set::clear`. One clear alone is the tree's: a unit with `map::clear` always has the tree's too. Trials and the table of the landed pairs: account B's CLEAR_ORDER.md (link_first/agents/B/plans/O2_CLEARA).

**A. Nineteen landed pairs exchange their names (38 rows) and one caller follows.** The texts are account B's, read against today's landed files (none has changed since). The caller 0x006096E0 (CTCInventoryMap::ConstructLogbookListPC) calls `map::clear` 0x006166E0 now. Left out: 0x007560C0 / 0x007563E0 and its caller 0x00756D00 (they follow B_CALLERNAMES_4), and 0x009AACE0 / 0x009EF320 (account B's README).

**B. Eighteen rows leave the shared name, two more a stand-in.** The type is that of the `_M_erase` each body calls.

(Table below, with every clear() body.)

- Three pairs in one unit: 0x00528340 / 0x00528B40, 0x0052DE50 / 0x0052DFD0, 0x007ACE20 / 0x007ADAF0. The research patches (RS5) had all three the wrong way round, and two more (0x0047C880 / 0x0047CAE0, 0x00783D90 / 0x00783E20) that follow in E1_TYPED_1. The last pair has a second source: CPersistContext::TransferMap 0x007AE3D0 clears its map through 0x007ADAF0; its local model declares `map::clear` out of line now.
- Eight rows whose tree has its own clear at a lower address in an earlier unit: 0x00674790 (0x0043027A), 0x0067B160 (0x0045110C), 0x0067B2E0 (0x004DBA86), 0x006DAEC0 (0x004DB88A), 0x00801570 (0x004DBC3A), 0x008015B0 (0x004DBBED), 0x0082F310 (0x00824E40), 0x00638E50 (0x004AB570). The first six of those bodies are called by the tree's own functions (`~_Rb_tree`, operator= or erase); the last two have no caller, there the order decides. These eight are the container's clear.
- Left for E1_TYPED_1: 0x0047C880, 0x0047CAE0, 0x0056DFE0 (alone with its `_M_erase`: the tree's), 0x00783D90, 0x00783E20. Their `_M_erase` rows 0x0047C6A0, 0x0056DE50 and 0x00782FE0 do not carry the tree's name at HEAD; they land together there. For the other 58 rows the retail call target was compared with the landed name of that target: every one is an `_M_erase` of the row's own tree type.
- 0x0043027A (`?OnKill@T@@QAEXXZ`) is the tree's clear beside 0x00674790. Both rows called `_M_erase` 0x0043020A by invented names (`?BuildTreeArray_0043020a@T@@`, `?Detach_0043020a@CTCCarryable@@`); they use its landed name now. Three landed callers still call 0x0043027A by other names (0x004302CD, 0x00463334, 0x00463732); they stand in other lists.
- 0x004AB570 had a generated name ("T not determinable"): it is the tree's clear beside 0x00638E50.
- Four rows alone with their `_M_erase`. All four are the tree's clear, because `map::clear` contains the tree's clear and a unit that emits it always emits the tree's too; each lone body is therefore not the map's:
  - 0x004C3620, map<void*, CRGBColour>: one body; the map is a member of CTCGraphicAppearance, whose destructor 0x004C5DA0 clears it inline.
  - 0x004C4CD0, map<void*, CMeshEffectPriorityEntry>: one body; the second map of the same class, the same destructor.
  - 0x00630B20, map<NUISystem::ETableSprites, long>: one body; GFSerialiseMapBinaryIn 0x00632830 calls it, with map::clear inline.
  - 0x006F4CC0, map<unsigned __int64, CCombatantInfo>: one body; besides it only erase functions and destructors use the same `_M_erase`.

**Every clear() counted.** Fable.exe was searched for both forms of the body (51 bytes in speed units, 41 in size units) over each `_M_erase` of this kit and of the three trees that follow in E1_TYPED_1: 37 trees, 32 with two bodies, 5 with one, none with more. In every pair the lower one is the tree's.

| _M_erase | clear() bodies in Fable.exe, name after this kit |
|---|---|
| 0x0043020A | 0x0043027A tree (size); 0x00674790 map |
| 0x004507FB | 0x0045110C tree (size), not in this kit; 0x0067B160 map |
| 0x0047C6A0 | 0x0047C880 tree, 0x0047CAE0 map, both in E1_TYPED_1 |
| 0x004A9CB0 | 0x004AB570 tree; 0x00638E50 set |
| 0x004AA650 | 0x004ABB90 tree; 0x004C6790 map |
| 0x004ABA70 | 0x004AC190 tree; 0x00708DD0 set |
| 0x004AD690 | 0x004ADC70 tree; 0x006C3560 map |
| 0x004C2950 | 0x004C3620 tree |
| 0x004C4490 | 0x004C4CD0 tree |
| 0x004DA27F | 0x004DB88A tree (size), not in this kit; 0x006DAEC0 map |
| 0x004DA360 | 0x004DBA86 tree (size), not in this kit; 0x0067B2E0 map |
| 0x004DA43B | 0x004DBBED tree (size), not in this kit; 0x008015B0 map |
| 0x004DA468 | 0x004DBC3A tree (size), not in this kit; 0x00801570 map |
| 0x00527860 | 0x00528340 tree; 0x00528B40 map |
| 0x00527910 | 0x005284E0 tree; 0x006AE460 map |
| 0x0052DCA0 | 0x0052DE50 tree; 0x0052DFD0 set |
| 0x00553690 | 0x005537B0 tree; 0x00553BA0 map |
| 0x00567980 | 0x005680B0 tree; 0x00568890 map |
| 0x0056D440 | 0x0056D810 tree; 0x0056DC80 map |
| 0x0056DE50 | 0x0056DFE0 tree, in E1_TYPED_1 |
| 0x005E8C00 | 0x005E8E10 tree; 0x005E8F90 map |
| 0x00613AE0 | 0x00615250 tree; 0x006166E0 map |
| 0x006196D0 | 0x006199D0 tree; 0x00619C10 map |
| 0x00623560 | 0x00623A40 tree; 0x006240C0 map |
| 0x00630A10 | 0x00630B20 tree |
| 0x0067A7C0 | 0x0067AF20 tree; 0x0067B1C0 map |
| 0x0067A800 | 0x0067AF90 tree; 0x0067B220 map |
| 0x0067A840 | 0x0067B000 tree; 0x0067B280 map |
| 0x006F4C20 | 0x006F4CC0 tree |
| 0x00738EB0 | 0x00739510 tree; 0x007397C0 map |
| 0x00769650 | 0x00769F70 tree; 0x0076A620 map |
| 0x00776AA0 | 0x00776EF0 tree; 0x007774A0 map |
| 0x00782FE0 | 0x00783D90 tree, 0x00783E20 map, both in E1_TYPED_1 |
| 0x007ACC50 | 0x007ACE20 tree; 0x007ADAF0 map |
| 0x00824830 | 0x00824E40 tree, not in this kit; 0x0082F310 set |
| 0x00882BC0 | 0x008832C0 tree; 0x00883C20 set |
| 0x00A60A00 | 0x00A61210 tree; 0x00A61400 map |

**RS5 corrected.** RS5 gave 0x00674790 and 0x00638E50 the tree's name and had the five pairs reversed. `RS5_REPORT.patch` in this kit adds one line about it to link_first/name_risk/research/RS5/REPORT.md; the coordinator applies it (a kit stages rows and headers only).

STLport instances are in no PDB name set: every name has a line in descriptive_names.tsv (19 new, 39 replaced).

HOMES

**Tests.** Unchanged: they check a copy of the algorithm, not the row's own source.

**Checks.** CHECKS

## Landing
- Queue subject: `land: clear() of 34 STLport trees: the tree's and the container's function get the right names (E1_CLEAR_1)`
- Body: `Name-risk work, list RS5, and account B's plan O2_CLEARA. VC7.1 writes a called function before its caller, so the lower twin is the tree's clear. Nineteen landed pairs exchange their names, 18 rows leave a name of another class, two more a stand-in, two callers follow. No function byte changes.`
