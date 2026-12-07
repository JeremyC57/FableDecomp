# runs/cd: vector<NInventory::CItem>::_M_clear (0x005C1F1F) and __destroy_aux<NInventory::CItem*> (0x005C18C6, T3 nf409)

Two full ports (DEF41 NAME_FIXES 005c1f1f / 005c18c6), strict headers + strict leaf, RELOCATION_MATCH PASS (evidence/GRADES.txt). No header
change, no test change. Both new selves are the STLport spellings the table already binds at these addresses (witnesses 005c276c / 005c1ecc).

| row | was | now | model |
|---|---|---|---|
| 0x005C1F1F | `?_M_clear@CRetailVector20@@QAEXXZ` (generated stand-in) | `?_M_clear@?$vector@VCItem@NInventory@@...@IAEXXZ` | fable_containers.h vector + CONFISCATED CItem, the 0x005C1E30 macro set (DESTROY_AUX_FASTCALL_DECL + DESTROY_DISPATCH_FORCEINLINE); explicit instantiation |
| 0x005C18C6 | `?Destroy_range_flash@@YIXPAUCFlash@@0PAUAllocTag@@@Z` (made-up free) | `??$__destroy_aux@PAVCItem@NInventory@@@std@@YIX...@Z` | `FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL` + CItem with its implicit destructor (`FABLE_RETAIL_NINVENTORY_CITEM_TRANSFERIN`, the 0x005C1390 form): `p->~CItem()` compiles to retail's `push 0 ; call ??_GCItem` |

- **T3_PULL.tsv** (no header): nf409's 0x005C18C6 line, verbatim (worktree line 2895; present once in the repo's T3_PORT_QUEUE.tsv). Stock pre
  holds 0x005C18C6 on it; `land_check_rest_release_nf409.txt` (REL=nf409) PASS.
- **TABLE_CHANGES.tsv:** delete the made-up `?DestroyRange20@@` binder (witness 0x005C1F1F, the only emitter). No add: both calls bind
  existing lines or the target's self (the `??_GCItem` call resolves to the object's own pick-any copy, symeq-identical to 0x005C1390's leaf).
  The made-up `?_M_clear@CRetailVector20@@` binder of 0x005C2013 (reserve) stays: NAME_FIXES.
- pk_all: 005C1F1F 4 NOADDR; 005C18C6 2 EQ (`??_GCItem` at 005c1390, `~CCountedPointer<CPerItemData>` at 005c04bf) / 2 NOADDR. No NEQ.
- relsym 0 problems; ppcheck same x2. Strict grade: two WARN RELOC_NAME lines (label text only): 005C1F1F's call to 0x005C18C6 (labelled
  `_global::ForEachElem0x14__vector_deleting_destruct_005c18c6`, fixed by this run's relabel) and 005C18C6's `??_GCItem` call (label
  ``NInventory::CItem::`scalar deleting destructor'``, the right class; the warning compares text forms).
- R41-1 census (evidence/CENSUS.txt): 318 landed rows; the carriers of `__destroy_aux<CItem*>` (0x005BF91A, 0x005BF969, 0x005C1ECC) and of
  `??_GCItem` (those three + 0x005C1390) are symeq-identical to this run's copies; nobody else defines `_M_clear<CItem>`. The respell changes no
  address mapping (both spellings were already table-bound), so no object's pk status moves.
- Tracker: 1 move (0x005C18C6 split_unknown -> agree_std). 0x005C1F1F stays split (the 0x005C2013 binder).
