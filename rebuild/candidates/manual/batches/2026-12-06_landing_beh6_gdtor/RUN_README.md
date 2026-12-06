# runs/gdtor -- Talk / ThrowGameObject deleting destructors (NAME_FIXES_QUEUE PRIORITY beh5; agent BEH6, 2026-12-06; wt_BEH6 1d6ab4d391)

| row | old self | new self | sources |
|---|---|---|---|
| 0062e0b0 | ?CCreatureAction_Talk_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z (free stand-in) | ??_GCCreatureAction_Talk@@UAEPAXI@Z | FableWin.pdb ??_G (one PDB for this spelling, used as proven); Ego_d carved names give the slot alias ??_E (tracker pdb_sets egod,fablewin) |
| 0062d920 | ?ScalarDeletingDestructor@CCreatureAction_ThrowGameObject@@QAEPAXI@Z (member stand-in) | ??_GCCreatureAction_ThrowGameObject@@UAEPAXI@Z | FableWin.pdb ??_G (one PDB for this spelling); Ego_d carved ??_E (tracker egod,fablewin) |

- Form: the landed 0x00B3ECA0 harness (NF526-1 / NF528-2): engine/CCreatureAction_Talk.h / _ThrowGameObject.h (BEH5, landed; dtor / copy implicit),
  an anonymous-namespace `delete new X(*p)` (implicit copy ctor = the vptr store) makes VC7.1 emit the vftable and its slot-0 ??_G, the leaf.
  `FABLE_RETAIL_CCREATUREACTIONBASE_COPYCTOR` (existing opt-in: the base copy ctor 0x0062EBC0 is referenced, not emitted) in both rows;
  `FABLE_RETAIL_CINTELLIGENTPOINTER_COPY` (existing opt-in) in the Talk row, so the emitted copies are retail's: without it the
  CIntelligentPointer<CThing> copy COMDAT read NEQ at 0x004A9730 (27 v 37 bytes) and the Talk copy ctor NEQ at 0x0062F330 (59 v 67): a hold under
  NF532-4; with it every gained copy at a table address reads EQ (0x004A9730 / 0x006A2BA0 / 0x0080DEC0 / 0x0080E1A0, 0x0062F330, 0x0062F2C0).
- Emitted vftables (evidence/vtslots_*.txt, tools/vtslots_obj.py: COFF DIR32 relocations by offset, mapped through self_symbols / the table; not the
  witness501 reader): 70 slots each, 68 map to retail's slot values; slot 0 is `??_E` (the weak alias of ??_G) and slot 3 the unlanded
  PerformAction (0x00846660 / 0x00846090): unmapped, not different.
- Table: no change (neither old self is a table line; the HEAD Throw row's `?Dtor@CCreatureAction_ThrowGameObject@@QAEXXZ` stand-in was never a line).
  Census: no other landed source emits either old self or the Dtor stand-in.
- relabel.tsv (checked: tools/decomp_pipeline/standin_leaf.py decodes only "scalar deleting" with a space): the catalog name "`scalar_deleting_destructor'" -> "`scalar deleting destructor'" (the precedent spelling, e.g. 0x008CFAC0); vland's
  STANDIN_LEAF WARN on both rows reads the underscore form (HEAD had it on 0x0062D920 only: Talk goes 0 -> 1 WARN until the relabel). Tracker dry run re-run with the relabel in the shadow: the same 2 moves.
- land_check pre PASS.
