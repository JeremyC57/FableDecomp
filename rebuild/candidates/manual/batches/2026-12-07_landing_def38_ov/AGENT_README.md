# runs/ov (DEF38 scope 3, BEH45 HEADER_REQUESTS): 0x008B3350 vector<CCombatAction>::_M_insert_overflow onto stlport/fable_containers.h -- READY

| row | self (unchanged) | grade |
|---|---|---|
| 0x008B3350 (218 B) | `?_M_insert_overflow@?$vector@VCCombatAction@@V?$allocator@VCCombatAction@@@std@@@std@@IAEXPAVCCombatAction@@ABV3@ABU__false_type@2@I_N@Z` | strict headers + strict leaf RELOCATION_MATCH PASS (HEAD: the same, row-local) |

- **No header change was needed.** The shared vector's STLport stl/_vector.c body plus three existing opt-ins reproduce retail:
  FABLE_STLP_OUTOFLINE_UNINIT_COPY (__uninitialized_copy, same-TU noinline __fastcall, 0x008B24F0), FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
  (__uninitialized_fill_n, 0x008B2530) and FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL (__destroy_aux, 0x008B3010, through
  _M_clear's _Destroy). BEH45 tried the first two without the third. The leaf's bytes and relocations are identical to the row-local
  object's (x/ov probe: objdump -dr of the leaf, no difference). The row is the explicit instantiation, as before.
- **Gates (evidence/):** relsym 0 problems; pk_all: the three helpers EQ at their retail addresses (as at HEAD), 5 EQ / 15 NOADDR v HEAD's
  5 EQ / 14 NOADDR. At symbol level: the shared allocator's `allocate(n, const void*)` replaces the row-local `allocate(n)` (both NOADDR,
  inlined in the leaf) and one NOADDR copy is gained, the unreferenced `??$__destroy@PAVCCombatAction@@V1@@std@@YAXPAVCCombatAction@@00@Z`
  dispatch (leafref n, reach n; a note under R524-1). No verdict changed. The RELOC_NAME warnings (the three helper spellings unbound in reloc_bindings) are
  HEAD's too. ppcheck same. land_check pre: see evidence/land_check_*.txt.
- BEH45's PushAction 0x008B0B10 keeps OVERFLOW_DECL_ONLY (BEH lane); nothing else changes. No table change, no moves, no relabel.
