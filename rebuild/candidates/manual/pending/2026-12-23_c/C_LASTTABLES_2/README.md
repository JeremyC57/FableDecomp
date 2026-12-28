# C_LASTTABLES_2: three functions whose objects had wrong class tables stand on the shared classes

Account C kit (second builder machine). 3 changed rows, no changed header, no new row. Built with `respell_batch.py prep / build` at bbd2f385a9, gated at 8cec4f35e9.

**On top: what needs reading**

- **Three of the nine class tables that account A's comparison of 28 December still found wrong are right now:** 0x0124A970 and 0x0124A994 of `NUISystem::CRedefinerList`, 0x01264214 of `CCreatureAction_SummonerFlameSlice`. In every other object that writes them they were right already.
- **0x00557340 and 0x00557350, the two entries of the deleting destructor for the other bases of `CRedefinerList`, are thin rows of its constructor 0x00556350.** Their own files left out the switch `FABLE_RETAIL_CREDEFINERLIST_OVERRIDES`: five slots led to functions of a base class, and the deleting destructor had 30 bytes, not 70. The constructor stores the class tables, so its object holds both functions; its file does not change. 0x00557360, the deleting destructor, holds them too, but its file needs a helper that is not in Fable.exe and writes a copy of `~CRedefinerList`.
- **Two jumps use another name than their home.** 0x00557340 and 0x00557350 jump to `??_ECRedefinerList@NUISystem@@UAEPAXI@Z`; the landed row at that address, 0x00557360, is `??_GCRedefinerList@NUISystem@@UAEPAXI@Z`. The compiler writes the vector form for such an entry, and in its object that name is a weak alias of the scalar form. The address is right.
- **0x006F89F0, the copy constructor of `CCreatureAction_SummonerFlameSlice`, is the one that the compiler makes from the shared class.** It had classes of its own, a stand-in base `CBase_0062f3b0` and a table of one slot for 81. The base is `CCombatActionBase`, copy constructor 0x0062F3B0.
  - *The class record marks it:* the records of the class in the type streams of Ego_r.pdb (0x3C34F), FableWin.pdb (0x40FE3) and Ego_d.pdb (0x40FE3) list the method `(const CCreatureAction_SummonerFlameSlice&)` with the compiler-generated bit 0x100, beside two constructors without it.
  - *The name stands in* FableWin.pdb and Ego_d.pdb, not in Ego_r.pdb.
  - *The code fits:* it copies the base and the pointer `PObstruction`, and the only tables it stores are those of the class and of the pointer. A written constructor would give the same bytes, so the records decide.
- **0x006F89F0 becomes pick-any** (`HOME_CHANGE.tsv`), as a compiler-made function is. One instantiation of `std::_Construct` makes the compiler write it: scaffolding, not retail, in the same form as the landed 0x006EFF60. Fable.exe has one call, in `Clone` 0x006F89C0 at 0x006F89D7.
- **Used copies that differ from their home: 2 at HEAD, 0 now, 0 new.** Both were the deleting destructor of `CRedefinerList`. The kit gains no copy that differs.
- **Clean portable C++.** No assembler, no `volatile`, no pragma, no inlining keyword of its own. Flags as at HEAD.

## 1. What changes, and why

**Problem.** A link that took the tables of these objects would call functions of the base class for `ProcessEvent`, `Update`, `Initialise`, `OnActivate` and `OnDeactivate` of the key list, and would have a table of one slot for the flame slice.

**Change.** Section "On top". No function changes a byte.

## 2. Evidence

- All 3 rows are equal to Fable.exe.
- Unwind rows of renamed parents: 0.
- Slots and lengths were read from Fable.exe by the builder's table check and by gate step 6 on the finished objects: 2 OK, 1 BETTER.
- Checks before the gate, with the kit applied at bbd2f385a9: pre-check PASS; step 4: 3 of 3 rows; step 4c: 8 references, 0 BAD, 2 calls whose name is not that of the home (listed at the top); step 4d: 3 rows, 0 differ; step 6b: exit code 0, 0 clashes; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
- Behaviour tests, `logs/kit_tests.log`: 3 rows, 0 not PASS. Every row has a new test that links its own object; 4 deliberate errors in copies of the objects, 4 caught.

| Table | Class and part | Slots | Wrong at HEAD in these rows | Now |
|---|---|---|---|---|
| 0x0124A994 | `CRedefinerList` | 142 | 4: slots 1, 43, 140, 141 | all right |
| 0x0124A970 | `CRedefinerList`, part at +4 | 8 | 1: slot 1 | all right |
| 0x0124A968 | `CRedefinerList`, part at +0x18 | 1 | none | right |
| 0x01264214 | `CCreatureAction_SummonerFlameSlice` | 81 | one slot instead of 81, and that one wrong | all right |

**The used copy that this kit removes, checked against Fable.exe:**

| Copy at HEAD | In the rows | Fable.exe has there | Symbols of the name in the PDB files | Homes of the name |
|---|---|---|---|---|
| deleting destructor of `CRedefinerList`, 30 bytes | 0x00557340, 0x00557350: both functions jump to it, and slot 0 of 0x0124A994 holds it | 0x00557360, 70 bytes | one | one, 0x00557360 |

**The place.** Constructor and deleting destructor of `CRedefinerList` come from `ui_redefiner_list.obj` in Ego_r.pdb and FableWin.pdb. In FableWin.pdb the copy constructor of the flame slice and its `Clone` come from `creature_action_register.obj`.

## 3. Not checked, and open work

- **`Clone` 0x006F89C0 keeps a class of its own.** It could take the shared class, with 0x006F89F0 as its thin row, which is the place that FableWin.pdb shows. It then needs an inlining flag (`/d2inlT40` to `70` measured; without it `Clone` has 87 bytes for 34). A later kit.
- **The name of 0x00557350** has the offset of its table's base in Fable.exe, 0x18; the PDB builds have another offset there. So no PDB has exactly this name. It does not change.
- The order of functions in a linked image.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

None in the rows of this kit.

## Landing
- Queue subject: `land: three functions whose objects had wrong class tables stand on the shared classes (C_LASTTABLES_2)`
- Body: `Two entries of the deleting destructor of the key list and the copy constructor of the summoner's flame slice brought wrong class tables along: five slots led to a base class, one table had 1 slot for 81. All slots are Fable.exe's now. 3 rows change, no header. No function changes a byte.`
