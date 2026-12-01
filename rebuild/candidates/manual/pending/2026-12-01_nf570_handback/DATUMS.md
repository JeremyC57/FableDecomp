# NF570 datums

HEAD bf1dcff62c (hp38_u1 landed), tracker base /tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/lh38a/post_trk/trk/after.json (agree_pdb 32,685).
The NF570 sandbox same-tree base run (tracker/base570_rec.json) reads agree_pdb 32,685 too; inputs md5 in tracker/*_inputs.md5
(reloc_bindings 3187ac2d..., self_symbols a9d02bc1...).
B1 orig/ copies and head/payload.json match the repo files at bf1dcff62c (payload source_cpp == orig, checked by script; the two
census-added rows 0x00814E10 / 0x00814F90 were copied from the repo at bf1dcff62c, landing marker absent).
Every B1 gate was run at bf1dcff62c: runpair (16/16 RELOCATION_MATCH HEAD and new), strictpair (STRICT_SAME), g570 objcmp / syms / callee /
pk, name_gate, old-spelling census (249 landed objects, work/cen_B1), laymove r3 (repo tool), definer link + planted control, vftable
slot read (witness501s slots_obj), tracker dry run b1v3, T3 scan (all columns).
