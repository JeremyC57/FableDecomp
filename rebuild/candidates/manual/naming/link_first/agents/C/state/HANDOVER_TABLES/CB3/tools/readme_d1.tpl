# C_DEL1_1: {NGD} deleting destructors and {NDT} destructors become thin rows of the constructors

Account C kit (builder CB3), from the lists DEL_1 and DTOR_2 of A's editor ED1. {NR} rows: {NT} thin rows, {NP} constructors whose text changes, and {NO} more rows with their own text. Four shared headers get one opt-in switch each, off by default. No compiler flag changes. Built with `respell_batch.py prep / build` (`--model`, `--hand`, `--headers`) at BASESHA, gated at GATEDSHA.

**Not the plain pattern, please read first:**

**1. The homes {HCL} go from strong to pick-any** (`HOME_CHANGE.tsv`, {NHC} lines). All outside objects are identical: OUTSIDE. Each is flagged as compiler-generated in Ego_r.pdb and FableWin.pdb, stores no class table of its own class, and has the bytes of Fable.exe in the implicit form.

**2. Taken from ED1 by agreement with A**: 0x004DE8C2 (list DTOR_2), 0x007B7BC0, 0x007EEBE0 and 0x008EC850 (list TABDTOR_2).

**3. 0x008116D0 `~CEventShownItem` stays a strong function**: both PDBs flag it as written by hand. The row uses the namespace `NEntityEvents` and a virtual destructor now. 0x0084AEE0, the constructor, only declares it.

**4. 0x0045645D `~CSoundMap`: the name stands in FableWin.pdb only (one PDB).** The function has three callers: 0x0045CE22 (a thin row here), 0x0045D2D1 and 0x00470301. 0x0045D2D1 called it by a made-up name and had a made-up name itself: slot 0 of the class table 0x01233AAC holds it, and the RTTI name of that table is `CRegionDef`. It is a thin row of the constructor 0x004564B5 here. 0x00470301 has the right name already and is not in the kit.

**5. 0x0084B670 and 0x0084B690 include 0x009041A0, which does not change.**

**6. Names.** In no PDB: {NOP}. Both are template members: the name is the one that the compiler gives them in the included file. In one PDB only: {ONEP}.

JOINED

## 1. Problem and change

**Problem.** The deleting destructor of a class and, where nobody wrote one, its destructor are made by the compiler in every file that stores the class table. These rows had files of their own with wrappers and made-up classes, often named after an address. The constructors that store the tables used local copies of base classes and containers, so their objects did not hold the real functions.

**Change.** The constructors use the shared headers. Their objects then hold the compiler's functions with the bytes and call targets of Fable.exe, and the thin rows include them.

| Constructor | Local text that leaves | Thin rows |
|---|---|---|
{PTAB}

| Row | Name at HEAD | Name now | PDB | `??_E` in | Included row |
|---|---|---|---|---|---|
{TTAB}

**Rows with their own text.** 0x004E0701 and 0x004E088A, `GetSizeofClass` of `CShopDef` and `CExperienceDef`, are member functions on the shared headers and return `sizeof` in place of the numbers 208 and 80. 0x007B4420, `_M_initialize_map` of the deque of `CCrimeWaitingForBribe`, is protected, as in the shared container header. 0x008116D0 is point 3.

**Switches.**

| Header | Switch | What it does | Used by |
|---|---|---|---|
| `engine/CShopDef.h` | `FABLE_RETAIL_CSHOPDEF_IMPLICIT_DTOR` | leaves the destructor to the compiler | 0x004E06C3, 0x004E0701 |
| `engine/CTCSmashableBase.h` | `FABLE_RETAIL_CTCSMASHABLEBASE_DTOR_DECL` | declares the destructor, which the deleting destructor 0x007EEF60 calls at 0x004DB004; that function comes from another module, compiled with other settings, so this file must not expand it | 0x007EEBE0 |
| `engine/CTCDegradableBase.h` | `FABLE_RETAIL_CTCDEGRADABLEBASE_CTOR` | declares the constructor and the slot-6 override `OnInitialActivate` | 0x008EC850 |
| `engine/CAnimFilterOf2Groups.h` | `FABLE_RETAIL_CANIMFILTEROF2GROUPS_CTOR_BODY` | gives the constructor its inline body | 0x0073FEA0, 0x009380E0, 0x009381B0 |

`engine/CAnimFilterOf2Groups.h` stood on the list of A's editor ED1: taken from ED1, no edit found (the kit MODES_1 only includes it).

**Effect, measured on the objects before and after** (every section except debug data): EFFECT

**Records.** `RENAME.tsv`, `SELF_SYMBOLS.tsv` and the binding lines of the callers: the new names. `CATALOG_EDITS.tsv` and `ORACLE_EDITS.tsv`: the class in the catalog and the name in the candidate list, where made-up ones stood.

## 2. Evidence

- **Bytes and calls**: the copy in the included row's object equals Fable.exe at the row's address, call targets included.
- **Deleting destructors** ({NGD}): each address stands once in Fable.exe's data, in slot 0 of the class table that the included constructor stores; the RTTI name in front of the table is the class.
- **Destructors** ({NDT}): each is called by the deleting destructor of its class; 0x0045645D is point 4.
- Checks before the gate, with the kit applied at PREBASE: STEPS
- Class tables, gate step 6: STEP6. Behaviour tests, `logs/kit_tests.log`: TESTLINE.

## 3. Counts by list entry

CLOSED

## 4. Not checked, and left out

- **0x007B4D60** (`~deque` of `CCrimeWaitingForBribe`) is in account C's kit C_R3PLAIN_3, which lands first. 0x007B5130 calls it by its new name.
- **0x004DF92A, 0x004DD3C4 and 0x004DBAAF** (the constructors of `std::map<EOpinionAttitudeType, float>` and of its two base classes) keep their made-up names for now. The object of 0x00679560 holds a copy of the last two under their real names with other bytes than Fable.exe (56 and 27 bytes), because that file is compiled for speed. Nothing uses the copies, but the homes would turn to pick-any beside them. Two cures were measured. A size setting at the end of the file makes both copies equal, but four copies that code uses then differ (0x0067AF20, 0x0067AF90, 0x0067B000, 0x004AB420). An explicit instantiation of the two members under a local size setting changes nothing. The three rows and 0x00679560 are open work for a small kit of their own.
- **`CTCPhysicsBase` and `CTCPhysicsLight`** (0x006B0730 and 0x00723400 with their destructors) go into C_DEL1_2, after C_SIG_2: one of their table slots waits for a function of that kit.
- The order of functions in a linked image was not looked at.

## Landing
- Queue subject: `land: {NGD} deleting destructors and {NDT} destructors come from the constructors' files (C_DEL1_1)`
- Body: `These functions are made by the compiler, but had files of their own with made-up names. They include the constructor that stores the class table now, and take the names of the PDBs. The constructors use the shared classes and containers in place of local copies. No function changes a byte.`
