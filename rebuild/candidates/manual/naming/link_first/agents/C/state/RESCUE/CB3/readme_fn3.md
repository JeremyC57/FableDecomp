# C_TABFN_3: three more functions of class tables get their PDB names

Account C kit (builder CB3), the third of its kind after C_TABFN_1 and C_TABFN_2: the three rows that C_TABFN_2 left open because each needed a declaration in a shared header. 3 rows, two headers with one add-only switch each, off by default. No compiler flag changes.
Built with `respell_batch.py prep / build` (`--model`, `--hand`, `--headers`) at BASESHA, gated at GATEDSHA.

**No row is the plain pattern** (own class out, shared class in, new name): each also needs a new add-only switch in a shared header. 0x005D9BF0 keeps two small layout models and its argument becomes a reference; 0x00871250 loses a made-up argument type and moves into the namespace `NCreatureAction`.

## 1. What changes, and why

**Problem.** Each function is landed and stands in a slot of a class table of Fable.exe, but under a name that no PDB has. The tables that name the slot use the PDB name, so a link would find no function for it.

| Row | Name at HEAD | Name now | PDB | Slot | Header |
|---|---|---|---|---|---|
| 0x005D9380 | `?OnCreate@CTCInventoryItem_Methods@@QAEXXZ` | `?OnCreate@CTCInventoryItem@@UAEXXZ` | Ego_r, FableWin | 4 of 0x01240004 | `CTCInventoryItem.h` |
| 0x005D9BF0 | `?Persist@CTCInventoryItem_Persist@@QAEXPAVCPersistContext@@_N@Z` | `?OnSerialise@CTCInventoryItem@@UAEXAAVCPersistContext@@_N@Z` | Ego_r, FableWin | 1 of 0x01240004 | `CTCInventoryItem.h` |
| 0x00871250 | `?Dispatch@CActionEventCameraShake@@QAEXABUCActionEventContext@@@Z` | `?Dispatch@CActionEventCameraShake@NCreatureAction@@UAEXAAVCCreatureActionBase@@@Z` | Ego_r, FableWin | 1 of 0x0125C0FC | `NCreatureActionEvents.h`, `CCreatureActionBase.h` |

**Sources.** The three rows drop their own classes and take the class from its shared header.
- 0x005D9380 had a derived class `CTCInventoryItem_Methods` and models of `CThing`, `CDefClassBase` and `CDefPointer`. The body is one line now, on the shared classes.
- 0x005D9BF0 had a derived class `CTCInventoryItem_Persist` and a model of `CPersistContext`. The context is a reference, as in both PDBs. Two small layout models of its own stay: the owner of the inventory and its UID.
- 0x00871250 had a made-up `CActionEventContext` as argument. It is the acting `CCreatureActionBase`; its `PCreature` at +0x08 is what the row called `m_pThing`. The members are `Strength`, `Length` and `Global` of the PDBs, where the row had `m_strength`, `m_bone` and `m_boneFlag`.

**Headers.** Two switches, off by default. 223 landed rows see `CTCInventoryItem.h` and 2,249 see `CCreatureActionBase.h`; with the switches off none of these rows gets another preprocessed text.
- `engine/CTCInventoryItem.h`, `FABLE_RETAIL_CTCINVENTORYITEM_VTABLE`: the seven virtual functions that the class overrides, all public in both PDBs. The destructor is the compiler's and stays undeclared. The existing switch `FABLE_RETAIL_CTCINVENTORYITEM_VSLOTS` declares one of the seven; it gives way when both are set.
- `engine/CCreatureActionBase.h`, `FABLE_RETAIL_CCREATUREACTIONBASE_GETPCREATURE`: the inline accessor `const CThingCreatureBase* GetPCreature()`. FableWin.pdb has it as `?GetPCreature@CCreatureActionBase@@QAEPBVCThingCreatureBase@@XZ`, public and not const (one PDB). Fable.exe has no copy of its own; the row expands it.

**Tests.** The tests of 0x005D9BF0 and 0x00871250 use the new names and arguments; what they check is the same. That of 0x00871250 also passes the length and the global flag to `Create`, where it had them in a made-up `GetBonePosition`.

**Records.** `ORACLE_EDITS.tsv`: the candidate list's name of 0x005D9BF0. `SELF_SYMBOLS.tsv`, `RENAME.tsv`: the new names. No landed row calls one of the three by name.

**Comments.** Every row has a `// Leaf:` comment with the full new name.

## 2. Evidence

- **Slots**: `rebuild/manifest/rtti-vtables-full.tsv` (table above).
- **Names**: `pdb_sig_check.py` on `HAND.tsv`: 0 names with another PDB signature.
- **Bytes**: every row's own function equals Fable.exe, and calls what it called before.
- Checks before the gate, with the kit applied at PREBASE: STEPS
- Class tables, gate step 6: STEP6. Behaviour tests, `logs/kit_tests.log`: TESTLINE.

## 3. Counts by list entry

- Three of the seven open rows of C_TABFN_2, section 4. The other four (0x006922E0 0x00812EB0 0x00813860 0x008138A0) are rows that account A holds.

## 4. Not checked, and left out

OLDLINE
- The order of functions in a linked image was not looked at.

## Landing
- Queue subject: `land: three more functions of class tables get their PDB names (C_TABFN_3)`
- Body: `CTCInventoryItem::OnCreate and OnSerialise and the Dispatch of the camera shake event stand in class tables of Fable.exe but were landed under names that no PDB has. They take the PDB names and the shared classes, through one new add-only switch in each of two headers. No function changes a byte.`
