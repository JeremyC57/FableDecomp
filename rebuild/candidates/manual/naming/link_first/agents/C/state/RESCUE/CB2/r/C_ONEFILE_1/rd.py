TITLE='four strong copies of other rows go out: CSlider in one file, a private combat function by its real name, 10 rows'
SUBJECT='~CSlider stands in one file with its deleting destructor and its two thunks, and three more rows call the real function where they had a copy of it; DeregisterAttackedCombatant gets its PDB name (10 rows)'
BODY='Seven rows defined a function a second time that has a row of its own, strong, so a linker stops on it. ~CSlider 0x0054B360 stood in four files; the deleting destructor and the two thunks that the compiler writes beside it are built from its file now. 0x0047A9F0 had a second ~CWideString, 0x00B2A010 a stand-in body of DisplayProgress and 0x006ED8C0 one of DeregisterAttackingCombatant; the three call the real function now, as Fable.exe does. 0x006ED8C0 stands on engine/CCombatManager.h and has its PDB name, private and by reference; its two callers declare it so. The list's clear 0x005356A0, which ~CSlider calls, gets the name that its callers use. Seven rows get a new test that links the object of the row.'
PROBLEM='Four functions had more than one strong definition: ~CSlider four, ~CWideString, DisplayProgress and DeregisterAttackingCombatant two each. Where the second body was a stand-in, a linker that takes it runs the wrong function.'
FROM=", from A's list of double definitions"
SLOTLINE=''
WHAT={'FABLE_RETAIL_CCOMBATMANAGER_DEREGISTERATTACKCOMBATANT':'CCombatManager.h: the private functions DeregisterAttackingCombatant and DeregisterAttackedCombatant, declared only'}
TOP='''**On top: what needs reading**

- **Every copy was looked up before it was called wrong** (owner's rule: does the name have more than one function in Fable.exe?). The call was read in Fable.exe at the row's own place, the overloads in the PDBs, the homes in the list of rows:

| Row | Copy at HEAD | What Fable.exe calls there | Overloads in the PDBs | Homes of the name | Verdict |
|---|---|---|---|---|---|
| 0x0047A9F0 | `~CWideString` | 0x0099B510 | none | one | a second strong definition; goes |
| 0x006ED8C0 | `CCombatManager::DeregisterAttackingCombatant`, a stand-in of 17 bytes | 0x006ED510 | none | one | wrong function; goes |
| 0x00B2A010 | `NProgressDisplay::DisplayProgress`, a stand-in of 18 bytes | 0x009E9F40 | none | one | wrong function; goes |
| 0x0054C1B0 | `~CSlider` | 0x0054B360 | none | one | the right body a second time; the row is built from the file of 0x0054B360 |
| 0x0054C140, 0x0054C150 | `~CSlider` | 0x0054B360, by way of the deleting destructor 0x0054C1B0 | none | one | the same |

- **0x006ED8C0 gets another name.** HEAD had `DeregisterAttackedCombatant(CThingCreatureBase *)`, public. The three PDBs have `?DeregisterAttackedCombatant@CCombatManager@@AAEXAAVCThingCreatureBase@@@Z`: private, by reference, no overload. Fable.exe calls it from two places, 0x006ED707 in 0x006ED510 and 0x006EDA67 in 0x006ED9E0. Those two rows are in the kit for their declaration and their call; their bytes do not change.
- **0x006ED9C0 and 0x006EDA80 stay out.** They call DeregisterAttackingCombatant 0x006ED510 too, but its name does not change.
- **0x005356A0 gets a name from its callers, not from a PDB.** It was landed as `?clear@CRetailList_CountedPointer@@QAEXXZ`, a local class. ~CSlider 0x0054B360 and ~CEditBox 0x005408F0 call it as `std::_List_base<CCountedPointer<NUISystem::CAction> >::clear`, and in that class STLport 4.6 has it (stl/_list.h). The PDBs spell the function of the debug list, `list<..>::clear`. One source, so it has a line in DESCRIPTIVE.tsv, as 0x00719280 has. The row is now an instantiation of the shared template and becomes pick-any.
- **The three CSlider rows get /Gr** (CATALOG_EDITS.tsv). They are built from the file of 0x0054B360, and that file needs it; a source file has one set of flags. Their own bytes are the same with it and without it.'''
ITEMS=['''**0x006ED8C0 on the shared headers.** Its local classes, CCombatManager and CIntelligentPointer among them, are gone. The body is written as FableWin.pdb's: look up the record, walk the attackers while there are some, else clear the last attacker, the attack pattern and its index. With the shared tree the file no longer has its own stand-ins of `_M_find` 0x006F0250 and `erase` 0x006F50B0: `_M_find` has the bytes of its row, and `erase` is called at 0x006F50B0.''',
'''**The compiler did not need the stand-in bodies.** The comment in 0x00B2A010 said that the body has to be in view so that the compiler knows that the text does not escape. The row is equal with a declaration only. The same holds for 0x006ED8C0.''',
'''**0x00B2A010 keeps its local classes** CCharString, CEngine, CEngineComponent and CEnginePrimitiveRenderer. It is one of twenty functions of the same template, 0x00B29930 to 0x00B2A980, and all of them stand on this model. engine/CEngineComponent.h has no declaration of SetupEnableConsoleVariable yet. The twenty belong into one kit.''',
'''**0x006ED510 and 0x006ED9E0 keep their local classes too.** Only the spelling of DeregisterAttackedCombatant changes in them.''']
TESTS='Seven rows get a new test: 0x005356A0, 0x006ED8C0, 0x00B2A010, 0x0054B360, 0x0054C140, 0x0054C150 and 0x0054C1B0. Each links the object of its row and runs the function; what the row calls is a stub that writes down its arguments and the order. 64 controls were run, each with one error in the function, and the tests failed on every one of them. The catalog had the test of 0x0054C1B0 under the name of another class; CATALOG_EDITS.tsv puts that right. The tests of 0x0047A9F0, 0x006ED510 and 0x006ED9E0 stay as they are.'
COMMENTS='The head comments of 0x005356A0, 0x006ED8C0 and of the four CSlider rows are written anew.'
OPEN='''- The tests of 0x0047A9F0, 0x006ED510 and 0x006ED9E0 run a copy of the text, not the object of the row.
- 0x0047A9F0 still writes pick-any copies of functions that have a strong home; they are the same as at HEAD.
- The twenty AddEngineComponent rows on the shared headers (0x00B29930 to 0x00B2A980).'''
