# runs/vr: vector<NInventory::CItem>::reserve 0x005C2013

One row, strict headers + strict leaf, RELOCATION_MATCH PASS. No header change, no T3 line.

- Self from the made-up `?reserve@CRetailVector20@@QAEXK@Z` to Ego_r + FableWin `?reserve@?$vector@VCItem@NInventory@@...@QAEXI@Z`.
- **No header opt-in was needed.** DEF43 noted that reserve "has no body" in fable_containers.h; the body is there under the existing
  `FABLE_RETAIL_STLP_VECTOR_RESERVE` + `_RESERVE_ALLOCATE_AND_COPY` opt-ins (the 0x0077E580 form). With `_ALLOCATE_COPY_DECL` / `_CLEAR_DECL`
  (retail calls 0x005C10F7 / 0x005C1F1F) and allocate declared as an explicit specialization, it matched on the first compile.
- **TABLE_CHANGES.tsv:** add the target's landed leaf spelling of `_M_allocate_and_copy<NInventory::CItem*>` at 005c10f7 (witness 005c2013:
  it has no self_symbols line and no table line, and relsym flagged it UNDEF before the add); delete three made-up binders witnessed only by
  this row: `?_M_allocate_and_copy@CRetailVector20@@` (005c10f7), `?_M_clear@CRetailVector20@@` (005c1f1f, DEF43 NAME_FIXES),
  `?allocate@CAllocProxy20@@` (005c0436).
- Gates: relsym after tables 0 problems; pk 0 NEQ; ppcheck same; witness 0 lost. Census: no landed object defines a reserve<CItem> copy.
- Tracker: 3 moves. The caller 0x005BFB01 binds the made-up `?reserve@CItemVector@@` until runs/cf (land cf after vr).
