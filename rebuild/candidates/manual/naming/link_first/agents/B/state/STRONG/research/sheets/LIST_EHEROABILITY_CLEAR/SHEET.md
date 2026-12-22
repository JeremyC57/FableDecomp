# LIST_EHEROABILITY_CLEAR: std::_List_base<EHeroAbility>::clear

## Names
- 005f8197 ?clear@?$_List_base@W4EHeroAbility@@V?$allocator@W4EHeroAbility@@@std@@@std@@QAEXXZ. STLport form; its only caller 005f8908 is bound by landed 005eeff2 and 005f1b10 as ~_List_base<EHeroAbility>. No PDB has STLport list instances.

## Rows to edit (1; symbols and opt-ins: rows.tsv)
- 005f8197 (draft, NOT compiled: /opt/fable_lane/sr/sheets/LIST_EHEROABILITY_CLEAR/src/005f8197.cpp): explicit instantiation of the shared list base (form of landed 0042a18f); new self.

## Settled: do not decide again
- The five other rows that define a List::Clear stand-in are not this list.

## Read or inferred
- Read: the row, both binders of 005f8908, landed 0042a18f.

STATUS: READY (the home; 005f8908 follows when A has landed it)
