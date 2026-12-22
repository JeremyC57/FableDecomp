# NE3_SCRIPT_GDEL_2: five more script deleting destructors take their PDB names

8 rows, 5 tracker moves: 5 standin -> agree_pdb (0 descriptive lines, 0 placement lines).

**Problem.** The deleting destructors were landed under the name of another class with the same bytes (CEngineSubPrimitiveText, CThingSwitch), so slot 0 of the script class tables pointed at names that do not exist.

**Names.** From the reviewed research list NR6 (link_first/agents/NR/NR6), checked again for each row.
- Every name is an exact symbol of the PDB name sets, and the class comes from the retail class table the function stands in. The table is the one that the class's landed constructor stores.
- Class tables: the five rows have a VT_ACCEPT line. These classes have no RTTI; each table was read slot by slot against retail (logs/vtnortti_<row>.txt) and every slot agrees.


**Edit.** The constructors 0x00D7ACB0, 0x00D83400 and 0x00E64D90 give up their row-local STLport and script base models for the shared headers and declare the virtual functions of their class table; the destructor is no longer declared, because retail expands the implicit one in the deleting destructor. Their objects keep retail's bytes and now also hold the deleting destructor. The rows 0x00D7C6D0, 0x00D84B20 and 0x00E64F80 only include them.
0x00EB62B0 and 0x00EB62E0 use engine/CV_MurderTwistFinalScript.h with a new opt-in (FABLE_RETAIL_CV_MURDERTWISTFINALSCRIPT_SHERIFFS_EMIT_VFTABLE, off by default): a scaffolding constructor, marked as such, so that the unit emits the class table and with it the deleting destructor. All 24 landed rows that reach the header preprocess to the same text as at HEAD.

**Constructor rows with declared differences.** 0x00D7ACB0, 0x00D83400 and 0x00E64D90 take the shared containers and the real virtual functions of their class, because the row of the deleting destructor compiles their source. Their own function is equal to HEAD's; every other symbol that changes is listed in DECLDIFF.tsv, and the build stops at an undeclared one. declcopies.py grades the new copies.

**Tests.** Unchanged; all pass against the new objects.

| address | verdict | name | evidence |
|---|---|---|---|
| 0x00D7ACB0 | caller | `??0CQ_HeroSoulsThunderScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z` | the unit that stores the class table 0x012D3488; its destructor is implicit now, so its object holds the deleting destructor 0x00D7C6D0 as retail has it |
| 0x00D7C6D0 | proven | `??_GCQ_HeroSoulsThunderScript@NScript@@UAEPAXI@Z` | slot 0 of the class table 0x012D3488, whose 5 slots all read as retail; in both PDB name sets |
| 0x00D83400 | caller | `??0CQ_HeroSoulsMotherScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z` | the unit that stores the class table 0x012D45F0; same change for 0x00D84B20 |
| 0x00D84B20 | proven | `??_GCQ_HeroSoulsMotherScript@NScript@@UAEPAXI@Z` | slot 0 of the class table 0x012D45F0, whose 5 slots all read as retail; in both PDB name sets |
| 0x00E64D90 | caller | `??0CChickenSign@CV_ChickenKickingScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z` | the unit that stores the class table 0x012E7648; same change for 0x00E64F80 |
| 0x00E64F80 | proven | `??_GCChickenSign@CV_ChickenKickingScript@NScript@@UAEPAXI@Z` | slot 0 of the class table 0x012E7648, whose 7 slots all read as retail; in the PDB name sets |
| 0x00EB62B0 | proven | `??_GCMurderTwistSheriff@CV_MurderTwistFinalScript@NScript@@UAEPAXI@Z` | slot 0 of the class table 0x012EFA0C, whose 7 slots all read as retail; in the PDB name sets |
| 0x00EB62E0 | proven | `??_GCMurderTwistSheriffGuard@CV_MurderTwistFinalScript@NScript@@UAEPAXI@Z` | slot 0 of the class table 0x012EFEE8, whose 7 slots all read as retail; in the PDB name sets |

**Copies.** Every draft object was checked for pick-any copies that differ from their retail home, with the corrected check (pk.sh from 2026-12-22 02:40 UTC on, which names the row's own function): 8 rows, none new.

**Callers left behind.** lostcall.py (census of HEAD plus bindnow.py on the present texts) looked for callers outside the kit that still use a name a row of the kit drops: none.

## Landing
- Queue subject: `land: five more script deleting destructors take their PDB names, 5 tracker moves (kit NE3_SCRIPT_GDEL_2)`
- Body: `five script deleting destructors take their PDB names.`
