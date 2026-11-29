# NF510 C3 (2026-11-29): CLoadingMemoryFailureHandler's ctor 0x009D5EB0 joins the D8S destructor unit as a second thin row

The shared checks are in `2026-11-29_landing_nf510_p5/README.md`.

- **The unit:** the ctor body goes into the D8S owner 0x009D5EE0. 0x009D5EB0 and the `??_G` row 0x009D8140 are its thin rows (`kind` S).
- **Why not a standalone ctor (R510-1):** NF510's C2 port emits a pick-any `??_G` that is NEQ at 0x009D8140 and makes name_gate worse
  (2 -> 4). Ego_r keeps the ctor, dtor and `??_G` in one object. C2 is kept as evidence only, in the hand-back.
- **The ctor's `??_7`:** it goes from the 1-slot stand-in to ALL_RETAIL, and the planted control turns NOT_RETAIL.
  DEBT `vtable_definers_not_switched` for 0x009D5EB0 closes.
- **Definer link:** 3 -> 3 duplicates (HEAD's own). The `?v00` stand-in unresolved goes.
- **New class debt (R510-6):** the owner gains a NOADDR `??0?$CRetailArray@PAVCBankFileAsync@@@@QAE@XZ` copy from the local CArray model.
- **T3:** nf334's 0x009D5EB0 line was pulled for the run and restored (0x00B3B240 still binds `??0CPoolAllocator` there). The row stays
  split.
- **s_unit_check:** owner 0x009D5EE0, members 0x009D5EB0 and 0x009D8140, DEF checked (`s_unit_check.log`).
