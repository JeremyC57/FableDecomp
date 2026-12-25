# C_VILLAGER_1: destructor and deleting destructor of CEventVillagerInteraction

Account C kit (builder CB3). 3 rows and 1 shared header; no compiler flag changes. Built with `respell_batch.py prep / build` (`--model`, `--hand`, `--headers`) at BASESHA, gated at GATEDSHA.

**1. The homes 0x009825C0 go from strong to pick-any** (`HOME_CHANGE.tsv`; one home). The four conditions of `EXTRA_RULES.md` (2026-12-19) hold:

- The type records of Ego_r.pdb and of FableWin.pdb both flag the destructor as compiler-generated (attribute 107).
- The bytes in Fable.exe store no class table of the class itself, only those of its bases. A destructor written by hand stores its own first.
- The implicit form gives the bytes and the calls of Fable.exe.
- The name is in FableWin.pdb (one PDB, `ghidra_out/fablewin_pdb_names.tsv` line 86310).

**2. Rows outside the kit that include 0x00981410**, so their objects are compiled from changed text: 0x0097E140, 0x0097E270, 0x0097E2D0, 0x0097E380, 0x0097E890, 0x0097EC00, 0x009804A0. JOINED

**3. 0x0097E140 stands in `MODEL.tsv` without a text change.** The changed header and the changed source both reach it, and the build tool then asks for its own function as a pair of its own. That is the tool's documented `--model` input.

## 1. What changes, and why

**Problem.** Slot 0 of the class table of `CEventVillagerInteraction` and the destructor that it calls were landed under made-up names.

**Change.** Both take their PDB names and include the source of 0x00981410, whose object holds both functions already.

| Row | Name at HEAD | Name now | PDB | `??_E` in | Class table | Row it includes | Bytes |
|---|---|---|---|---|---|---|---|
| 0x009825A0 | `?CEventVillagerInteraction_scalar_deleting_destructor@@YIPAXPAUCEventVillagerInteraction@@HI@Z` | `??_GCEventVillagerInteraction@NEntityEvents@@UAEPAXI@Z` | Ego_r, FableWin | Ego_d | 0x012995A8 | 0x00981410 | 30 |

| Row | Name at HEAD | Name now | PDB | Row it includes | Bytes |
|---|---|---|---|---|---|
| 0x009825C0 | `??1CEvent_009825c0@@QAE@XZ` | `??1CEventVillagerInteraction@NEntityEvents@@UAE@XZ` | FableWin | 0x00981410 | 43 |

**0x00981410** (`CAIStateGroupBase::AIAction_InteractWith`) keeps its name, bytes and calls. Its object emits the right copies now:

- It sets the two header switches of `CEventVillagerInteraction` and `CEventBase`, so the destructor is the compiler's.
- `engine/NEntityEvents_CEventHitBase.h` stands in a region compiled for size, and the existing switch `FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27` is set. The deleting destructors 0x0057A502 of `CEventBase` and 0x0041CCE4 of `CAnimFilterBase` end in `pop ecx` in Fable.exe; the object's copies are equal now and differed before.

**One shared header gets a switch, off by default.** `engine/NEntityEvents_CEventVillagerInteraction.h`, `FABLE_RETAIL_CEVENTVILLAGERINTERACTION_IMPLICIT_DTOR`: leaves the destructor to the compiler. Used by 0x00981410. With the switch off, every including row compiles the text it had. The switch for `CEventBase` in `engine/NEntityEvents_CEventHitBase.h` comes with C_NONAME_3, which lands first.

**Effect, measured on the objects before and after** (every section except debug data): EFFECT

**Records.** `RENAME.tsv`, `SELF_SYMBOLS.tsv` and the binding lines of the callers: the new names. DESCR

**Comments.** The two thin rows have a `// Leaf:` comment with the new name and a `// Name:` line with the PDB.

## 2. Evidence

- The class table 0x012995A8 has the RTTI name `CEventVillagerInteraction`. Its slot 0 is 0x009825A0, and that function has the only call of 0x009825C0, at 0x009825A3.
- **Bytes and calls**: every function of the kit equals Fable.exe at its address, call targets included.
- Checks before the gate, with the kit applied at PREBASE: STEPS
- Class tables, gate step 6: STEP6. Behaviour tests, `logs/kit_tests.log`: TESTLINE.

## 3. Counts by list entry

- The kit closes these lines of the list of names without a landed function: CLOSED

## 4. Not checked, and left out

- The object of 0x00981410 holds a copy of the deleting destructor of `CIntelligentPointer<const CThing>` (home 0x0048A4F0) that differs from its home. A class table in the same object uses it. It stands there at HEAD in the same bytes and is open work.
- The order of functions in a linked image was not looked at.

## Landing
- Queue subject: `land: the destructors of CEventVillagerInteraction take their PDB names (C_VILLAGER_1)`
- Body: `The deleting destructor of CEventVillagerInteraction and the destructor that it calls were landed under made-up names. Both take their PDB names and include the source of 0x00981410, whose object holds them. That object also emits the deleting destructors of CEventBase and CAnimFilterBase in the bytes of Fable.exe now. The homes 0x009825C0 go from strong to pick-any, because the original compiler wrote it. No function changes a byte.`
