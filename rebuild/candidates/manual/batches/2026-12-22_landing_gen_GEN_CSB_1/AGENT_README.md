# GEN_CSB_1: the steering-behaviour classes (CSB and the five classes on it) get their real tables: six deleting destructors and nine slot functions take their PDB names

Hand kit: each new source is compiled at the row path, and its leaf equals the landed leaf (bytes and relocation shape). Third kit of the deleting-destructor family (GEN_GDEL_1, GEN_GDEL_2); it shares no file with them.

**What was wrong.** Six rows are slot 0 of the vftable of ONE class each (RTTI), but all carried the name of the root class whose vftable their body stores, `??_GCSB@@UAEPAXI@Z` (0x00A19D00). One name at several addresses breaks the link. Slots 2 to 5 of the same tables carried stand-in names, so no unit could emit a full table.

**Names.** All 15 spellings are in FableWin.pdb or Ego_d.pdb; the RTTI table and slot give the class, and the FableWin.pdb type records give the order of the virtual functions.
- Deleting destructors: 0x00A20870 CSBGoal (FableWin.pdb); 0x00A208A0 CSBInput, 0x00A208D0 CSBConstraint, 0x00A20920 CSBCAgents, 0x00A211E0 CSBIAgents, 0x00A88920 CSBAgents (Ego_d.pdb).
- Slot functions (FableWin.pdb): 0x00A19CE0 CSB::CreateLineList (slot 3), 0x00A19CF0 CSB::Reset (slot 4), GetType (slot 2) 0x00A20860 CSBGoal, 0x00A20910 CSBCAgents, 0x00A211D0 CSBIAgents, 0x00A88910 CSBAgents, 0x00A21F90 CSBCCorridor, 0x00A211C0 CSBIAgents::Display (slot 5).
- 0x00A87580 (slot 1, Ego_r.pdb and FableWin.pdb) was `Process` of a file-local class CSBGoalImpl; it is now `CSBGoal::Process(const CSteeringAgent*)` on the shared headers, with no local model and no local helper.

**Headers (guarded, default off).** One opt-in, FABLE_RETAIL_CSB_TABLES:
- CSB.h: the five retail slots and the inline destructor (both PDBs: user-written; retail expands it everywhere).
- CSBCAgents.h, CSBIAgents.h: the slots these classes override or add.
- CSBGoal.h, CSBAgents.h: the polymorphic class over the shared CSB, beside the flattened default layout.

**The old name in the new objects.** Each of the six rows stores CSB's vftable, so VC7.1 also emits that table and CSB's OWN deleting destructor, which is another function (0x00A19D00). All 10 copies of other deleting destructors in the six objects equal retail at their own address. HAND.tsv names the rename pair for each row; leafeq and pk_all judge every row as usual.

**Repaired emitters (gate step 6b).** 0x00A1C700 and 0x00A21F50 emitted copies of the new selves with other code, because their local CSB model declared the destructor out of line; it is inline now. The model in 0x00A1C700 also had slots 3 and 4 of its tables swapped (wrong at HEAD too); six vftables now name CreateLineList (0x00A19CE0) in slot 3 and Reset (0x00A19CF0) in slot 4, as retail's tables do: 0x0129CC1C, 0x0129CC34, 0x0129CC4C, 0x0129CC64, 0x0129CC7C, 0x0129CC94 (slot addresses +0x0C and +0x10). They keep their names and their own functions keep their bytes. DECLDIFF.tsv (kit input; coordinator ruling 2026-12-22) names every symbol that differs from HEAD's object, 21 in all, and the build stops on any other. `logs/declcopies.log` grades each added or changed copy.

**One table line.** The root class's own deleting destructor is 0x00A19D00 (slot 0 of 0x0129CC1C, leaf `??_GCSB@@UAEPAXI@Z`). Its only table line had the `??_E` spelling, so once the six rows give the name up nothing says where it lives. The kit adds a reloc_bindings.tsv line under the exact spelling; the row itself does not change.

**Scaffolding.** The units of 0x00A208A0 and 0x00A208D0 hold the scaffolding classes CConcrete_00a208a0 and CConcrete_00a208d0, not retail: VC7.1 emits the deleting destructor of an abstract class only when something constructs a class derived from it. Nothing else defines these names, and no vftable of them exists in retail.

**Tests.** Unchanged: the rows' behaviour tests are standalone.

**Undefined names.** Names that the kit's objects refer to and nothing defines: 20 at HEAD, 11 after the kit. New to the link: 0.

**Definer comparison (gate step 6b, both directions).** Run on the built objects with `strongdef_check.py` and `comdat_cmp.py`; log `logs/kit_6b.log`.
- New selves: 15. Landed units that define one of them: 0 copies.
- Functions of other landed rows that the kit's objects emit: 12:

| row | function | selection here | home | selection of the home | code identical | origin |
|---|---|---|---|---|---|---|
| 0x00A1C700 | `??2@YAPAXIPAX@Z` | pick-any | 0x00405C10 | pick-any | yes | HEAD had it |
| 0x00A1C700 | `??_GCSBCAgents@@UAEPAXI@Z` | pick-any | 0x00A20920 | pick-any | yes | new |
| 0x00A1C700 | `??_GCSBConstraint@@UAEPAXI@Z` | pick-any | 0x00A208D0 | pick-any | yes | new |
| 0x00A1C700 | `??_GCSBGoal@@UAEPAXI@Z` | pick-any | 0x00A20870 | pick-any | yes | new |
| 0x00A1C700 | `??_GCSBIAgents@@UAEPAXI@Z` | pick-any | 0x00A211E0 | pick-any | yes | new |
| 0x00A1C700 | `??_GCSBInput@@UAEPAXI@Z` | pick-any | 0x00A208A0 | pick-any | yes | new |
| 0x00A208D0 | `??_GCSBInput@@UAEPAXI@Z` | pick-any | 0x00A208A0 | pick-any | yes | new |
| 0x00A20920 | `??_GCSBConstraint@@UAEPAXI@Z` | pick-any | 0x00A208D0 | pick-any | yes | new |
| 0x00A20920 | `??_GCSBInput@@UAEPAXI@Z` | pick-any | 0x00A208A0 | pick-any | yes | new |
| 0x00A211E0 | `??_GCSBInput@@UAEPAXI@Z` | pick-any | 0x00A208A0 | pick-any | yes | new |
| 0x00A21F50 | `??_GCSBConstraint@@UAEPAXI@Z` | pick-any | 0x00A208D0 | pick-any | yes | new |
| 0x00A21F50 | `??_GCSBInput@@UAEPAXI@Z` | pick-any | 0x00A208A0 | pick-any | yes | new |

## Landing
- Queue subject: `land: the steering-behaviour classes get their real tables: six deleting destructors and nine slot functions take their PDB names, with two units that emitted differing copies (GEN kit GEN_CSB_1)`
- Body: `Six deleting destructors carried the root class's name, one name at several addresses. The CSB headers gain one guarded opt-in with the retail slots; every row keeps its bytes.`
