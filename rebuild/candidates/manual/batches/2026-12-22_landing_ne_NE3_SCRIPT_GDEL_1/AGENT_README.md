# NE3_SCRIPT_GDEL_1: deleting destructors and virtuals of script and definition classes take their PDB names

17 rows, 24 tracker moves: 7 split_fixable -> agree_pdb, 17 standin -> agree_pdb (0 descriptive lines, 0 placement lines).

**Problem.** The deleting destructors were landed under the name of whichever class has the same bytes, or as stand-ins (`T::VecDel`), so the class tables of the scripts pointed at names that do not exist.

**Names.** From the reviewed research list NR6 (link_first/agents/NR/NR6), checked again for each row.
- Every name is an exact symbol of the PDB name sets, and the class comes from the retail class table the function stands in.
- Class tables: 16 rows have a VT_ACCEPT line. These classes have no RTTI; each table was read slot by slot against retail (logs/vtnortti_<row>.txt) and every slot agrees.
- `Init` 0x00D80CC0 and 0x00E0B020 were planned for this kit. Another lane's kit has landed them as public virtual in the meantime, so they are not in it.
- `CLevelScriptBase<NScript::CQ_SunnyvaleMasterData>` appears in the tables of all level scripts: retail keeps one copy of that base table (0x012C2EEC).

**Edit.** **Headers.** Thirteen shared headers get opt-ins that are off by default. The size assertions keep their old line numbers (`FABLE_STATIC_ASSERT_AT`), so all 403 landed rows whose source or test reaches one of them preprocess to the same text as at HEAD (equiv_check.py: 0 differ).
**Scaffolding.** A deleting destructor is made by the compiler only where the class table is emitted. The files therefore construct an object through a scaffolding constructor, marked `// Fidelity: scaffolding, not retail`.

**Catalog names.** One row whose catalog name was a stand-in takes the class of its symbol there too (CATALOG_EDITS.tsv, with the manifest, oracle and label lines); without that the tracker would count it as catalog stand-in.

**Tests.** Unchanged unless the kit replaces one; all pass against the new objects.

| address | verdict | name | evidence |
|---|---|---|---|
| 0x00CEF9A0 | proven | `??_GCGameflowScript@NScript@@UAEPAXI@Z` | slot 0 of the class table 0x012C3FA4, whose 5 slots all read as retail; the PDB name sets list the spelling |
| 0x00D27270 | proven | `??_GCQ_DragonBossFightScript@NScript@@UAEPAXI@Z` | slot 0 of the class table 0x012CB70C, whose 5 slots all read as retail; the PDB name sets list the spelling |
| 0x00D2F620 | proven | `??_GCQ_EndGameFocalSitesScript@NScript@@UAEPAXI@Z` | slot 0 of the class table 0x012CBEB4, whose 5 slots all read as retail; the PDB name sets list the spelling |
| 0x00D83330 | proven | `??_GCQ_HeroSoulsBriarScript@NScript@@UAEPAXI@Z` | slot 0 of the class table 0x012D41BC, whose 5 slots all read as retail; the PDB name sets list the spelling |
| 0x00D87AB0 | proven | `??_GCQ_HeroSoulsGuildmasterScript@NScript@@UAEPAXI@Z` | slot 0 of the class table 0x012D4804, whose 5 slots all read as retail; the PDB name sets list the spelling |
| 0x00DC2540 | proven | `??_GCQ_OakValeBanditRaidScript@NScript@@UAEPAXI@Z` | slot 0 of the class table 0x012D9E18, whose 5 slots all read as retail; the PDB name sets list the spelling |
| 0x00DD1F20 | proven | `??_GCQ_OrchardFarmRaidScript@NScript@@UAEPAXI@Z` | slot 0 of the class table 0x012DAF78, whose 5 slots all read as retail; the PDB name sets list the spelling |
| 0x00DEF730 | proven | `??_GCSP_UndeadTrigger@CQ_SecretPassageScript@NScript@@UAEPAXI@Z` | slot 0 of the class table 0x012DDF3C, whose 7 slots all read as retail; the PDB name sets list the spelling |
| 0x00DFA080 | proven | `??_GCQ_TraderConflictEvilScript@NScript@@UAEPAXI@Z` | slot 0 of the class table 0x012DE6A4, whose 5 slots all read as retail; the PDB name sets list the spelling |
| 0x00E0E7B0 | proven | `??_GCQ_UndeadRisingScript@NScript@@UAEPAXI@Z` | slot 0 of the class table 0x012DFD3C, whose 5 slots all read as retail; the PDB name sets list the spelling |
| 0x00E5DE50 | proven | `??_GCBodyGuard@CV_BodyGuardScript@NScript@@UAEPAXI@Z` | slot 0 of the class table 0x012E701C, whose 7 slots all read as retail; the PDB name sets list the spelling |
| 0x00E95740 | proven | `?Init@CM_UndeadHere@CV_HauntedHouseScript@NScript@@EAEXXZ` | slot 2 of the class table 0x012ECCBC, whose slot 0 is the deleting destructor 0x00E95750 and slot 1 Main 0x00E95770; FableWin.pdb lists the private virtual function. Counter +0x1C (Ego_r.pdb). |
| 0x00EA86C0 | proven | `??_GCV_MazeResearchScript@NScript@@UAEPAXI@Z` | slot 0 of the class table 0x012EE444, whose 5 slots all read as retail; the PDB name sets list the spelling |
| 0x00EAE8E0 | proven | `??_GCV_MurderTwistScript@NScript@@UAEPAXI@Z` | slot 0 of the class table 0x012EE634, whose 5 slots all read as retail; the PDB name sets list the spelling |
| 0x00F270B0 | proven | `??_GCHeroSoulsCreatureDef@@UAEPAXI@Z` | slot 0 of the class table 0x012FB500; egod + egor + fablewin list the spelling. Compiler-generated: the copy of the unit of 0x00F27060, which stores the table. |
| 0x00F29510 | proven | `??_GCScriptDef@@UAEPAXI@Z` | slot 0 of the class table 0x012FB5C8, which the landed constructor 0x00F28F90 stores; Ego_r.pdb and FableWin.pdb list the function. |
| 0x00F2D300 | proven | `??_GCFeatDef@@UAEPAXI@Z` | slot 0 of the class table 0x012FB778, which the landed copy constructor 0x00F2D270 stores; FableWin.pdb and Ego_d.pdb list the function. The class destructor is |

**Copies.** Every draft object was checked for pick-any copies that differ from their retail home, with the corrected check (pk.sh from 2026-12-22 02:40 UTC on, which names the row's own function): 17 rows, none new.

**Names still open at the link.** 1 row(s): the callers in this kit take the right name, and the row's own source still defines a made-up one. The name did not resolve before the kit either.
| row | who changes it | callers in this kit |
|---|---|---|
| 0x007ADD50 | kit NE3_SELF_1 | 0x00D87AB0, 0x00EA86C0 |

**Definers.** Gate step 6b reads 28 landed objects that define one of the new selves: 13 copies are identical. The other 15 are in landed rows of the same script classes (the constructors, the Alloc functions and their neighbours: 0x00CE6CB0, 0x00CEF950, 0x00D25410, 0x00D2A820, 0x00D84B50, 0x00DBF190, 0x00DC24E0, 0x00DF5C90, 0x00DFA020, 0x00E0AFE0, 0x00E0E760, 0x00EA76E0, 0x00EA80A0, 0x00EA86F0, 0x00EAE890): each differs from the home, and each is the copy that the unit already has at HEAD under the same name (OUTSIDE_COPIES.txt). The kit does not touch these units and makes no new differing copy; shipdry.sh stops there for that reason (28 v 13).

**Callers left behind.** lostcall.py (census of HEAD plus bindnow.py on the present texts) looked for callers outside the kit that still use a name a row of the kit drops: none.

## Landing
- Queue subject: `land: deleting destructors and virtuals of script and definition classes take their PDB names, 24 tracker moves (kit NE3_SCRIPT_GDEL_1)`
- Body: `level scripts, their entity scripts, CHeroSoulsCreatureDef, CScriptDef and CFeatDef; the class tables read complete against retail.`
