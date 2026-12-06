# runs/scratchpad -- gates (agent DEF, 2026-12-06)
| gate | HEAD | new |
|---|---|---|
| vland --recheck-landed non-strict (evidence/grades.txt) | RELOCATION_MATCH PASS | RELOCATION_MATCH PASS |
| vland strict headers + leaf (overlay = headers/) | HEADER_POLICY (SHARED_HEADER_AVAILABLE CAIScratchpadDef, CResource) | RELOCATION_MATCH PASS, 0 WARN |
| pk_all --leaf (evidence/pk_head.tsv / pk_new.tsv) | 1 NOADDR | 0 NEQ: 6 EQ (the inline base ctors / ??_G copies at their retail addresses), 5 NOADDR; all leafref n / reach n |
| relocations v table (evidence/relocs_new.tsv) | - | 6 of 6 bound |
| hdrcheck2 on the header list | - | default + every existing macro =same |
| old-spelling census | - | no landed source or table line binds ??0CAIScratchpadDef@@QAE@XZ |
| tracker dry run (sandbox, no git) | agree_unverified | agree_pdb (only move) |
Not run: land_check land/post (coordinator), witness501s, leafcmp.
