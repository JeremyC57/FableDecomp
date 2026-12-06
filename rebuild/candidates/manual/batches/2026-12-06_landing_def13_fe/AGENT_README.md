# runs/fe (agent DEF13, 2026-12-06): 0x00431DF0 ??0CFrontEndDef R1 form (PRIORITY def14, def12_pdcbG ruling 4)

1 row, wt_DEF13 3e0ee609b4. Ego_r.pdb and FableWin.pdb both mark CFrontEndDef's default ctor compiler-generated (CFrontEndDef(0) [public compiler-generated];
its virtual dtor is user-declared). Option S thin row of the landed CFrontEndDef::Alloc 0x00433080 (no ctor declaration), whose `new CFrontEndDef` emits the
implicit ctor's COMDAT ??0CFrontEndDef@@QAE@XZ in retail's form. The header opt-in FABLE_RETAIL_CFRONTENDDEF_CTOR_DECL (DEF12) has no user after this row; I
left engine/CFrontEndDef.h untouched (the coordinator may drop the block: nothing defines it).
Census (evidence/CENSUS.tsv): 10 HEAD sources; ??0CFrontEndDef copies: the Alloc 0x00433080 and DEF12's row f71e01d6001a (= this row), and a pre-existing
11-insn copy c5335120e514 from the landed ??_GCFrontEndDef row 0x00431E40 (row-local model; not this run's: NOTES follow-up).
Checks: HEAD and new strict RELOCATION_MATCH PASS; HEAD test PASS; pk 2 NEQ in HEAD and new, the same lines (the ??_GCCharString EQ_AMBIG pair accepted by
def12_pdcbG ruling 2; newonly 0); relsym 0; vtgate 0 unbound; ppcheck same; no tracker move; land_check pre to the claim, lcrest PASS.
