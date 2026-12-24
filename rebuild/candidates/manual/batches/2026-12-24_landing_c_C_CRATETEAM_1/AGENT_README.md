# C_CRATETEAM_1: the crate team manager of CQ_OrchardFarmRaidScript gets its PDB names, and the quest's constructor the shared classes

Account C kit (builder CB3). 3 rows: 0x00CDB360 (constructor of `CCrateTeamManager`), 0x00CDB3C0 (its destructor), 0x00DCC040 (constructor of the quest script). One shared header gets two add-only switches, off by default. No compiler flag changes.
The two managers were planned for C_OWNNAMES_1. They are a kit of their own because 0x00DCC040 holds copies of both and must change with them.
Built with `respell_batch.py prep / build` (`--model`, `--hand`, `--headers`) at 2cbf45012b, gated at 98f78565db.

## 1. What changes, and why

**Problem.** The class `CCrateTeamManager` stands inside `NScript::CQ_OrchardFarmRaidScript`. The rows of its constructor and destructor had it as a class of its own, so their names were wrong. 0x00DCC040 had the right names, on local copies of the classes; its unused copy of the destructor had 28 bytes and not 141,
and its copy of `??_GCScriptThing@@UAEPAXI@Z`, slot 0 of the class table of `CScriptThing`, had 30 bytes and not the 87 of 0x004AB170.

**Own names**

| Row | Name at HEAD | Name now | PDB |
|---|---|---|---|
| 0x00CDB360 | `??0CCrateTeamManager@@QAE@XZ` | `??0CCrateTeamManager@CQ_OrchardFarmRaidScript@NScript@@QAE@XZ` | Ego_r, FableWin |
| 0x00CDB3C0 | `??1CCrateTeamManager@@QAE@XZ` | `??1CCrateTeamManager@CQ_OrchardFarmRaidScript@NScript@@QAE@XZ` | Ego_r, FableWin |

0x00DCC040 keeps its name.

**The rows.** All three take the classes from `engine/CQ_OrchardFarmRaidScript.h`; the local classes leave.
- 0x00CDB360: the constructor's text stands in the header, inline. Fable.exe has it expanded: 0x00DCC0C0 to 0x00DCC115 in 0x00DCC040 is the whole constructor, in a loop over the two managers. Nothing in Fable.exe calls 0x00CDB360.
- 0x00CDB3C0: the compiler makes this destructor, as in Ego_r and FableWin. No text for it stands anywhere in the kit.
- Both units have two small helpers that are not retail's, in an anonymous namespace. The first has the compiler make the destructor with its members expanded. The second may not expand calls (`#pragma inline_depth(0)`), so that the unit emits the constructor and the destructor. They are never called.
- 0x00DCC040: its copies of the two functions have 94 and 141 bytes now, equal to the homes, and `??_GCScriptThing` equals 0x004AB170. Its own function keeps its 242 bytes.

**Header.** `engine/CQ_OrchardFarmRaidScript.h`, two switches, off by default; 22 landed rows see them, and the 3 whose preprocessed text changes are all in this kit.
- `FABLE_RETAIL_CQ_ORCHARDFARMRAIDSCRIPT_CRATETEAMMANAGER_INLINE`: the inline constructor, and no destructor line for `CCrateTeamManager`. A unit that sets it defines the inline members of `CTimer` and `CScriptThing` that the two functions expand.
- `FABLE_RETAIL_CQ_ORCHARDFARMRAIDSCRIPT_DTOR_DECL`: declares `virtual ~CQ_OrchardFarmRaidScript()`, for 0x00DCC040. Fable.exe has it at 0x00DD1F40, and the deleting destructor 0x00DD1F20 calls it out of line.

**COMDAT selection.** 0x00CDB360 and 0x00CDB3C0 become pick-any (`HOME_CHANGE.tsv`), for the two reasons above: one is inline in retail, the other is made by the compiler. Account A has both on the list in `home_change.py`.

**Comments.** The `// Leaf:` lines of 0x00CDB360 and 0x00CDB3C0 have the full new names. At HEAD 0x00CDB360 had no such line and 0x00CDB3C0 only the bare name.

**Records.** `CATALOG_EDITS.tsv`: the class of the two managers. `ORACLE_EDITS.tsv`: the candidate list's name of 0x00CDB360. `DESCRIPTIVE.tsv`: the line of 0x00CDB360 goes, because both PDBs have the name.

## 2. Evidence

- Names: both PDBs, by symbol. `pdb_sig_check.py` on `HAND.tsv`: 0 names with another PDB signature.
- 0x00CDB3C0 is called once in Fable.exe, at 0x00DD1F55, in the destructor of the script.
- The rows' own functions: bytes equal to Fable.exe in all three.
- Checks before the gate, with the kit applied at 803927ed01: pre-check PASS; step 4: 3 of 3 rows; step 4c: 23 references, 0 BAD; step 4d: 3 rows, 0 differ; step 6b: exit code 0, 0 clashes.
- Class tables, gate step 6: 3 OK. Behaviour tests, `logs/kit_tests.log`: 3 rows, 0 not PASS.

## 3. Counts by list entry

- No plan list has these rows. Tracker: 2 predicted moves: `agree_descriptive` to `agree_pdb` 0x00CDB360; `split_fixable` to `agree_pdb` 0x00CDB3C0 (`EXPECTED_MOVES.tsv`).

## 4. Not checked, and left out

- The order of functions in a linked image.

## Copies that differ from their landed function at HEAD already

None in the rows of this kit.

## Landing
- Queue subject: `land: the crate team manager of CQ_OrchardFarmRaidScript gets its PDB names (C_CRATETEAM_1)`
- Body: `CCrateTeamManager stands inside NScript::CQ_OrchardFarmRaidScript; its constructor and destructor were landed without it. The constructor is inline in the shared header now, as Fable.exe expands it in 0x00DCC040, and the compiler makes the destructor, as in both PDBs. The script's constructor takes the shared classes, and its copies equal the homes. 3 rows, two add-only switches in one header.`
