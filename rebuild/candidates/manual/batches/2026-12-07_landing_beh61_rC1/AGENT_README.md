# BEH61 run rC1 (land_scripted): NScript::CalextestData slots 1 / 2 to their PDB spellings (unblocks nC1 0x00CD4A60)
| address | old self (made-up gap-scan stand-in) | new self (FableWin.pdb; one PDB) | retail references |
|---|---|---|---|
| 0x00CD4640 | ?Hook@T@@QAEXH@Z | ?OnPersist@CalextestData@NScript@@UAEXAAVCPersistContext@@@Z | vftable 0x012C2718 slot 1 |
| 0x00CD4650 | ?Hook@T@@QAEXXZ | ?Init@CalextestData@NScript@@UAEXXZ | vftable 0x012C2718 slot 2 |
- Defined on the shared engine/CalextestData.h (declares both overrides; CScriptDataBase declares them pure). Bodies `ret 4` / `ret`. No header edit.
- Census: no reloc_bindings line names either old spelling; the old ?Hook@T@@QAEXH@Z / QAEXXZ selves stay on 0x00CD4680 / 0x00CD4690 (CEmptyData's slots,
  same made-up spelling at two addresses: a NAME_FIXES line, not this run). TABLE_CHANGES: none. T3: no queue line names either address.
## Gates
- vland --recheck-landed strict headers + strict leaf: MATCH + PASS x2 (no HEADER_POLICY).
- pk_all: EQ 0, NEQ 0. vtgate2: GATE2 OK 2 / 2. Witness sweep 0 missing. Bindings multi-check 22 -> 22.
- Tracker: 2 moves standin -> catalog_standin (the catalog label is still the gap-scan sub_00cd4640 / sub_00cd4650: relabel line in NAME_FIXES).
- land_check pre: the no-claim copy PASSES.
