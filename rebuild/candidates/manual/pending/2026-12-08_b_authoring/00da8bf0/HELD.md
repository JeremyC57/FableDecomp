# 0x00DA8BF0 CQ_MinionClifftopChaseScript::CMinionSpawnAdv::Main -- HELD (B12A run 18): R1 form compiles on c2's budget path

- R1 port done: v/r1.cpp + hdr/engine/CQ_MinionClifftopChaseScript.h (HEAD copy + add-only FABLE_RETAIL_CQ_MINIONCLIFFTOPCHASESCRIPT_MINIONSPAWNADV
  class block and, inside it, FABLE_RETAIL_CQ_MINIONCLIFFTOPCHASESCRIPT_MINIONSPAWNADV_INLINE: ctor (landed Alloc row's shape) + Alloc + Main in
  class, `// Inferred:` with FableWin's `marked inline`). Row source: the R2 nf88 Alloc-address helper only; no template<> specialisations,
  no __forceinline, no other scaffolding. Touches an A-area script header (CQ_*.h; not on DO_NOT_TOUCH, no A claim found).
- Grade: r1 stock DIFFER(1263v1447) 83 hunks (inlining cut back everywhere).
- Trace (binl/r1.txt, r1_T60.txt): 102/102 decisions on the B (budget) path, stock and /d2inlT60 alike. The out-of-class a0 is 63/63 H and
  with /d2inlT60 gives retail's ~vector split (DIFFER(1479v1447), colouring residue only). Retail's in-class Main took the H path, i.e. its
  callees were compiled before it in register_scripts.obj: compile order. Same verdict as 0x00D886B0. Only /d2inlT60 was measured here: its trace is identical to stock (0 differing decision lines); note
  (00daadd0 run 18) that on the B path the trace r column need not equal the object outcome, so this is "T60 only", not "no flag".
- The compile-order scaffolding that would put it on the H path is ruled out for new rows (EXTRA_RULES 2026-12-08). Waits for object mode
  (2026-11-24 owner decision; R2 last sentence).
- Best out-of-class evidence on record: v/a0.cpp + /d2inlT60 DIFFER(1479v1447) 32 hunks (not landable: R1).
