# runs/ia (DEF41 scope 1a): vector<NInventory::CItem>::operator= 0x005C1F42 with its callers 0x006255B0 / 0x005BFB96 and 0x00625820 -- READY (T3 nf374 pulled)

| row | old self | new self | grade |
|---|---|---|---|
| 0x005C1F42 (209) | `??4CItemVector@@QAEAAU0@ABU0@@Z` (row-local, made up) | `??4?$vector@VCItem@NInventory@@V?$allocator@...@std@@@std@@QAEAAV01@ABV01@@Z` (Ego_r + FableWin) | strict headers + strict leaf RM PASS |
| 0x006255B0 (120) | `??4CCategory@NInventory@@QAEAAV01@ABV01@@Z` (FableWin) | same (row ported) | strict RM PASS (HEAD: strict HEADER_POLICY) |
| 0x005BFB96 (250) | `?Copy@CTCInventoryBase@NInventory@@UAEXABVCTCBase@@@Z` | same (R40-1 stand-in dropped) | strict RM PASS |
| 0x00625820 (67) | `?Copy_CElement44_006255b0_00625820@@...` (made up) | `??$__copy@PAVCCategory@NInventory@@PAV12@H@std@@YI...PAH@Z` (STLport; the table binds it here, witness 00621a20) | strict RM PASS (HEAD: strict LEAF_MISMATCH) |

- 0x005C1F42: stlport/fable_containers.h `_vector.c` operator= (`FABLE_RETAIL_STLP_VECTOR_C`, the NF68 0x009F6890 recipe) with retail's
  out-of-line helpers: `_VECTOR_ALLOCATE_COPY_DECL`, `_VECTOR_CLEAR_DECL`, `_COPY_NOINLINE` (random-access `__copy` 0x005C132C, fastcall),
  `_DESTROY_AUX_FASTCALL_DECL` + `_DESTROY_DISPATCH_FORCEINLINE` (`__destroy_aux` 0x005C18C6), `FABLE_STLP_OUTOFLINE_UNINIT_COPY`
  (0x005C10CC). CItem from NInventory_CTCInventoryBase.h (`_CONFISCATED`). Every callee spelling is that callee's landed self or table line.
- 0x006255B0: engine/CCategory.h's complete CCategory (`FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22`, 0x2C) with
  `_CCATEGORY_ASSIGN_DECL`; inline CIntelligentPointer operator= (`FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN`) and CDefPointer operator=;
  `FABLE_RETAIL_STLP_VECTOR_ASSIGN` declares the vector operator=.
- 0x005BFB96: only the `reinterpret_cast<CItemVector&>` line and the stand-in struct go (R40-1 follow-up).
- 0x00625820: the header's random-access `__copy` explicitly instantiated over the shared CCategory. This retires T3 nf374's 0x006255B0 line
  (its binder 0x00625820 bound the made-up `??4CElement44_006255b0@@`; 0x00621720 already calls the PDB spelling): **T3_PULL.tsv**.
- No header change. Strict headers pass on all four (full ports, not narrow). Tests: the unchanged standalone mirrors.
- **TABLE_CHANGES.tsv:** 7 deletes (the six made-up spellings only 0x005C1F42 / 0x006255B0 emitted, grep-checked over every landed source,
  and `??4CElement44_006255b0@@` of 0x00625820) and 3 adds (the vector operator= onto 0x005C1F42, witness 006255b0; the STLport
  `_M_allocate_and_copy` and `__copy` selves of 0x005C144A / 0x005C132C, witness 005c1f42). **relabel.tsv**: 0x00625820.
- Gates: relsym (evidence/RELSYM.txt) shows 1 "problem": the STLport `??$_M_allocate_and_copy@...` call of 0x005C1F42 is not yet in the table
  (it is 0x005C144A's landed self); this run's add line binds it, so it clears at land. pk_all: no NEQ (HEAD 0x005C1F42 had 1 NEQ; now 3 EQ:
  `__copy`, `__uninitialized_copy`, `operator new`); vtgate: no vftables; ppcheck same x4.
- Carrier census (NOTES.md): `??$__copy@PAVCCategory@...` copies in 0x00621A20 / 0x00621C80 / 0x00621720, symeq vs this row's leaf.
- **Must land whole** (with nf374 pulled first): a partial land would leave 0x006255B0 or 0x005BFB96 calling the deleted `??4CItemVector@@`.
- land_check: evidence/land_check_pre.txt (claim stage), land_check_rest.txt (holds nf374 at 0x006255B0) and
  land_check_rest_release_nf374.txt (REL=nf374).
