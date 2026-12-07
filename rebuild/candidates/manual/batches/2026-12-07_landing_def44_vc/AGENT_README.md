# runs/vc: 0x005C1474 `std::__copy_ptrs<const NInventory::CItem*, NInventory::CItem*>`

One row, strict headers + strict leaf, RELOCATION_MATCH PASS. No header change, no T3 line.

- Self from the made-up `?Forward_CForwarder_005c1474@CForwarder_005c1474@@QAEPAXPAX0@Z` to
  `??$__copy_ptrs@PBVCItem@NInventory@@PAV12@@std@@YIPAVCItem@NInventory@@PBV12@0PAV12@ABU__false_type@0@@Z`.
- **Name (template structure, DEF43 open point):** the bytes forward ecx / edx untouched plus a fresh random-access tag and `(int*)0` to
  __copy 0x005C132C, `ret 8`: STLport's `__copy_ptrs(..., const __false_type&)` and `__copy_aux(..., const __false_type&)` both have that
  shape. fable_containers.h's pointer copy() dispatches to __copy_ptrs; the only CItem TU that calls __copy (operator= 0x005C1F42, landed)
  emits a __copy_ptrs<const CItem*, CItem*> COMDAT and no __copy_aux; the landed out-of-line siblings (0x0046EFB8, 0x004EAF33, 0x004EBDB0 ...)
  carry the __copy_ptrs spelling. No PDB set has either spelling for this element; a plain std:: spelling, so no DESCRIPTIVE_NAMES line.
  Retail has no call or pointer to 0x005C1474 (an unreferenced COMDAT the linker kept).
- `FABLE_RETAIL_STLP_COPY_PTRS_FALSE_NOINLINE` (the 0x009F6890 opt-in) + `FABLE_RETAIL_STLP_COPY_NOINLINE`; the pick-any __copy reads EQ at
  0x005C132C. New self-contained behaviour test (the HEAD one modelled the stand-in forwarder); pass pattern unchanged.
- **TABLE_CHANGES.tsv:** delete `?Helper@CForwarder_005c1474@@...` (005c132c, witness 005c1474 only; DEF41 NAME_FIXES).
- Gates: relsym 0 problems; pk 0 NEQ, 1 EQ; ppcheck same; witness 0 lost. Census: no other landed object defines the YI __copy_ptrs<CItem>
  (only the 0x005C1F42 TU instantiates the chain, and it emits the default cdecl copy, a different spelling).
- Tracker: 2 moves.
