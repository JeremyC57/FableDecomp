# C_CLEAN_3: the pair of 0x004CBBB0 has its real type, and three names of the list are those of their sources

Seven rows, no header change. One function gets another name, 0x004CBBB0. Six unwind rows get another comment line. Three more addresses get their name in the list of addresses, without a change in their files.

## Read this first

- **Each address keeps a function of its own.** Seven addresses have a function before the kit and seven after it.
- **No call gets another target.** 0x004CBBB0 has no caller in Fable.exe and no stored address.
- **0x004CBB80 and 0x004CBBB0 are two functions of one pair.** 0x004CBB80 makes the pair from its two parts, 0x004CBBB0 copies a pair.

## Names

| Address | Was | Is |
|---|---|---|
| 0x004CBBB0 | `pair<CIntelligentPointer<CThing>, CUnprovenDword_004cbbb0>::pair(const pair&)` | `pair<CIntelligentPointer<CThing>, CTCBase*>::pair(const pair&)` |

What proves `CTCBase*`:

- In FableWin.pdb thing.obj has this pair with `CTCBase*` and with no other second type. `long`, `int` and `float` stand in other objects: tc_register.obj, tc_trap.obj, tcd_explosion.obj and tcd_explosive_trail.obj.
- The address stands among the functions of thing.obj: behind the CThing functions 0x004C9D60 to 0x004CAA00, the deleting destructor of this pair 0x004CB450 and its other constructor 0x004CBB80, and before the clear of the list of these pairs 0x004CC370. The pairs with `int`, `long` and `float` have their constructors at 0x0080DEF0, 0x0080DF20 and 0x00788DA3.
- Three landed rows make the copy constructor with `CTCBase*` already, and each copy is equal to 0x004CBBB0: 0x004C9840, 0x004CCC80 and 0x004CD2D0 (logs/copies.txt).

The name is descriptive (DESCRIPTIVE.tsv), because no PDB has STLport. The made-up type with the address in its name is gone from the code; it is still in the name of the two files, which the kit does not change.

## Names in the list of addresses only

MANIFEST_RELABEL.tsv. The landed sources and self_symbols.tsv have these names already, and FableWin.pdb has all three.

| Address | Was in the list | Is |
|---|---|---|
| 0x0042FC66 | `CIVCountedPointer_Attach_0042fc66` | `CDefPointer<const CFrontEndDef>::Reset` |
| 0x00655230 | `CIVCountedPointer_Attach_00655230` | `CDefPointer<const CMeleeCombatAbilityDef>::Reset` |
| 0x00CD23DA | `CIVCountedPointer_Attach_00cd23da` | `CDefPointer<const CScriptDef>::Reset` |

The same file gives 0x004CBBB0 the name of its class in the list.

## Six unwind rows, one comment line each

Their `// Leaf:` line names the parent function, and it was old. self_symbols.tsv and the parent's own source have the right name. No code and no table line of these rows changes.

| Rows | Parent | Was | Is |
|---|---|---|---|
| 0x01212EE0, 0x01212EEB, 0x01212EF3 | 0x00C239B0 | `??0?$PKCFrallocStatic@VCSoundEvent@@@@QAE@K@Z` | `??0?$PKCFrallocStatic@UCSoundEvent@@@@QAE@K@Z` |
| 0x01213050 | 0x00C24940 | `?ForEach@?$PKCTRList@UCSoundEventEntry@@@@UAEXPAX@Z` | `?ForEach@?$PKCTRList@UCCodaPlayback@@@@UAEXPAX@Z` |
| 0x01213690 | 0x00C2B0D0 | `?ForEach@?$PKCTRList@UCResourceEntry@@@@UAEXPAX@Z` | `?ForEach@?$PKCTRList@UCResourceWorld@@@@UAEXPAX@Z` |
| 0x01216318 | 0x00C5D790 | `??1CCreatureAction_SummonerFlameSlice@@QAE@XZ` | `??1CSalOutputMM@@UAE@XZ` |

## The source of 0x004CBBB0

It is written like 0x004CBB80: stlport/fable_containers.h and engine/CIntelligentPointer.h in place of local classes.

## Test

0x004CBBB0 has a new test on the row's object; the landed one ran a model. It compares the order of the calls, the class table, both members, the source, the places around the pair, the result, the stack and the registers. It does not link without the object. logs/variants.txt: 11 planted mistakes, 11 rejected.

The six unwind rows keep their tests. Those tests run a model and not the object.

## Checks

```
build: 7 rows proven, 1 renames, 0 leafeq, 1 self respells, 1 table lines, 1 predicted moves (tracker check: matches (1 moves)), 0 lines left
3d: orphan_check rc 0
orphan check: 0 symbols lose their last address
strong-definition pre-check: 7 row objects, 17 self hits compiled, 0 clashes, 0 HEAD debt, 0 with a declared definer (judged by the link), 0 identical copies of a NODUPLICATES home fixed next (STRONGDEF.txt)
new-self check (S2_CST-2): 1 new selves (0 homes define no copy, 0 anonymous-namespace), 9 candidate objects read (3 landed compiled, 0 not compilable), 3 define the self: 3 identical pick-any copies, 0 T3 pick-any debt, 0 pre-existing outside copies listed (OUTSIDE_COPIES.txt)
OWNLINK C_CLEAN_3: 7 owner objects: new rc=0 LNK2005/LNK1169 lines=0; HEAD rc=0 LNK2005/LNK1169 lines=0; gained 0
CALLTARGETS C_CLEAN_3: 4 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 6 funclet rows left out
SLOT_CHECK OK: 0 generated rows, 0 in class-table slots, 0 with a real or possible name
class tables with the kit's name tables: 7 objects, 0 bad
strict leaf + headers: 7 / 7 MATCH or RELOCATION_MATCH with PASS
KIT_TESTS C_CLEAN_3 7 rows, 0 not PASS
PKGATE C_CLEAN_3 PASS
alignment: 1 rows, 0 differ
KIT_C_CLEAN_3_PRECHECK_PASS
```

- home_change.py --report, both directions: 1 rows measured, 1 unchanged, 0 changed, 0 not measured. logs/home_change.txt. The line counts 0x004CBBB0, the only row whose code text changes.
- EXPECTED_MOVES.tsv was written before the build, from the names: four lines. logs/moves_expected.txt is that list, logs/moves_tracker.txt is what the tracker printed: the two lists are equal.
- HAND.tsv has one line, the name of 0x004CBBB0.
- Stage hash e01477e4ea4f6f3a656cc0b6e431cb89c0a44430 (8 files), the sha1 of the lines "path, tab, sha1" in FILES.tsv.

## Not checked

- The game was not built or started with these files, and no plain link of all objects was made.

## Landing

- Queue subject: `land: the pair of 0x004CBBB0 holds a CTCBase pointer, and three names of the list are those of their sources`
- Body: `0x004CBB80 and 0x004CBBB0 are two functions of one pair. Six unwind rows name their parent as the tables do.`
