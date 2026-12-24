# C_GROUP_1: member functions of the creature group under their PDB names

Account C kit (builder CB3), built from a draft of account A (GROUP_1). 9 rows; no shared header and no compiler flag changes. Built with `respell_batch.py prep / build` (`--model`, `--hand`) at 767bd1c9fe, gated at 008cf01e76.

**Two of the nine rows are not renames:**

- **0x009347B0** (`CAIStateGroup_MinionKidGroupTag::Cleanup`) calls `RemoveMember` through the class table, so its object holds no old name. But its local class had the function wrong: parameter `CThing*` and return type `void`, where both PDBs have `const CThingAICreature*` and `bool`. The row uses the shared headers now, with the define set of its sibling 0x00934120. Its random-number step stands in an inline function in an anonymous namespace. It reads the component with `GetTC(TCI_ENTITY_MODE_MANAGER, &out)`, as at HEAD: the form without the id leaves an unused copy of 0x005CC447 in the object that has other bytes than Fable.exe.
- **0x008137B0** (`SetTagger`) keeps its name and calls 0x00812F70 under the new name.

0x00934120 (`OnActivate`) calls `ActivateMember` through the class table too. It uses the shared headers with the right types already and is not in the kit.

No row is joined: `OWNERS.tsv` has the nine rows only, because the kit changes no shared header.

## 1. What changes, and why

**Problem.** The six member functions took a `CThing*` in their landed names, some as `const` and some not, and two of them were not `virtual`. Both PDBs have `const CThingAICreature*`, and the class tables name the functions with it. 0x006922E0 was landed as a free function, because nobody had read its class table.

| Row | Name at HEAD | Name now (Ego_r.pdb, FableWin.pdb) | Class table and slot | Bytes |
|---|---|---|---|---|
| 0x00813100 | `?RemoveMember@CTCCreatureGroup@@UAE_NPAVCThing@@@Z` | `?RemoveMember@CTCCreatureGroup@@UAE_NPBVCThingAICreature@@@Z` | 0x0124326C, 29 | 122 |
| 0x00812E20 | `?DeactivateMember@CTCCreatureGroup@@UAE_NPAVCThing@@@Z` | `?DeactivateMember@CTCCreatureGroup@@UAE_NPBVCThingAICreature@@@Z` | 0x0124326C, 30 | 144 |
| 0x00812EB0 | `?ActivateMember@CTCCreatureGroup@@UAE_NPAVCThing@@@Z` | `?ActivateMember@CTCCreatureGroup@@UAE_NPBVCThingAICreature@@@Z` | 0x0124326C, 31 | 97 |
| 0x00812F70 | `?IsActiveMember@CTCCreatureGroup@@QAE_NPBVCThing@@@Z` | `?IsActiveMember@CTCCreatureGroup@@QBE_NPBVCThingAICreature@@@Z` | not virtual | 72 |
| 0x00813860 | `?RemoveMember@CTCCreatureGroupTag@@QAE_NPBVCThing@@@Z` | `?RemoveMember@CTCCreatureGroupTag@@UAE_NPBVCThingAICreature@@@Z` | 0x012432F4, 29 | 55 |
| 0x008138A0 | `?DeactivateMember@CTCCreatureGroupTag@@QAE_NPBVCThing@@@Z` | `?DeactivateMember@CTCCreatureGroupTag@@UAE_NPBVCThingAICreature@@@Z` | 0x012432F4, 30 | 55 |
| 0x006922E0 | `?GetName_CARRYTHINGREMOVE@global_Methods@@QAE?AVCCharString@@XZ` | `?GetHook@CActionEventRemoveObject@NCreatureAction@@UBE?AVCCharString@@XZ` | 0x0125C1A0, 2 | 25 |

**The group rows** (the first six and 0x008137B0) had hand-written models of the group class, its members and a map node. They use `engine/CTCCreatureGroup.h`, `engine/CTCCreatureGroupTag.h`, `engine/CThingAICreature.h` and `engine/CWorld.h` now. The member list is the real `std::map<unsigned __int64, CGroupMemberData>`, and its `find` and `erase` calls bind the landed functions 0x00812790 and 0x00813640.

**0x00813100**: `find` and `erase` each take the result of `GetUniqueID()` directly, which gives the two writes of the key in Fable.exe. The two helper functions with `__forceinline` that the row had for this are gone.

**0x006922E0** comes from `engine/NCreatureActionEvents.h`. Its class table is the one of `CActionEventRemoveObject`.

**Switches.** The rows set existing switches of the shared headers only: those that select the retail layouts of the classes, and for the map `FABLE_RETAIL_STLP_MAP`, `FABLE_RETAIL_STLP_TREE_CLEAR_OUTOFLINE`, `FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY` and `FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE`. 0x00812F70 adds `FABLE_RETAIL_STLP_TREE_CONSTFIND` (its `find` is the `const` one), and 0x00813100 adds `FABLE_RETAIL_STLP_TREE_ERASE_KEY_DECL_ONLY` (its `erase` by key is a call).

**Effect, measured on the objects before and after** (every section except debug data):

- 0x006922E0, 0x00813860, 0x008138A0: one function each, same bytes, new name.
- 0x00812E20, 0x00812EB0, 0x00812F70, 0x00813100: the row's own function has the same bytes and its new name. The short inline functions of the hand-written models leave (`GetUID`, and the helpers `FindMember`, `EraseMember`, `end` and `size` where the row had them). In their place come `CThing::GetUniqueID()` and the small inline members of the real map, 16 or 17 in each object, among them the map's search `_M_find`, which equals the landed 0x00812790. 0x00812F70 also takes `CThing::IsDead()` from the header.
- 0x008137B0: no byte changes; the call to 0x00812F70 has its new name.
- 0x009347B0: the row's own function has the same bytes. `RandomFramesWithin`, a made-up member of the state group, leaves; the same step stands in the inline function `RandomBelow` in an anonymous namespace. Two inline `GetCreature` functions of the shared headers come in.

**Records.** `RENAME.tsv`, `SELF_SYMBOLS.tsv` and the binding lines of 0x008137B0, 0x00813860 and 0x008138A0: the new names. `DESCRIPTIVE.tsv` removes the line of 0x00812790 from `descriptive_names.tsv`: it is the compiler's name of a container member, and the rows of this kit call it by that name.

**Comments.** All nine rows have a `// Leaf:` comment with the full name. Comments that described the hand-written models are corrected, and so are two lengths: 0x00812EB0 has 97 bytes (the comment said 95), 0x009347B0 has 180 (it said 171).

## 2. Evidence

- **Names**: both PDBs have all seven, with the same access and parameters.
- **Places**: the class tables in the table above (`rebuild/manifest/rtti-vtables-full.tsv`, with the class's RTTI name). 0x00812F70 is not virtual; its only caller is 0x008137B0 (`SetTagger`), which asks it about the new tagger.
- **0x006922E0**: slot 2 of the class table 0x0125C1A0 is the place of `GetHook` in the virtual list of the base class `CActionEventBase`. The function returns the event's name, "CARRYTHINGREMOVE".
- **Bytes and calls**: every function of the kit equals Fable.exe at its address, call targets included.
- Checks before the gate, with the kit applied at e5e988fb48: pre-check PASS; step 4: 9 of 9 rows; step 4c: 23 references, 0 BAD; step 4d: 9 rows, 0 differ; step 6b: exit code 0, 0 clashes; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
- Class tables, gate step 6: 9 OK. Behaviour tests, `logs/kit_tests.log`: 9 rows, 0 not PASS.

## 3. Counts by list entry

- The seven renames are the rows that C_TABFN_2 left out in its section 4. The two other rows close no entry.

## 4. Not checked, and left out

- The other member functions of the two classes were not looked at.
- The order of functions in a linked image was not looked at.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

None in the rows of this kit.

## Landing
- Queue subject: `land: member functions of the creature group take their PDB names (C_GROUP_1)`
- Body: `Six member functions of the creature group had a parameter of the wrong class in their names, and one function of an action event was landed without its class. The class tables and both PDBs name them. The rows use the shared classes and the real map now; two callers change with them. No function changes a byte.`
