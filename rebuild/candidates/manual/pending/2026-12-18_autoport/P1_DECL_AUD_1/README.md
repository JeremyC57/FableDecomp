# Kit P1_DECL_AUD_1: 1 rows stop defining their own copy of a function another row defines (declaration edit, 1 copies, 0 tracker moves)

Gated at a37790d255: `KIT_P1_DECL_AUD_1_GATES_PASS`, 33 s (`logs/gate_P1_DECL_AUD_1.log`). Built by pipeline5 `pl_decl.sh` (decl route v3, respell_batch `build --decl`). Owner rule: EXTRA_RULES "2026-12-18 owner decisions: strong local copies" rule 1; rules (c) / (d) per row in DECL.tsv. Gate step 7b (owner link): 1 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0

Rows proven: 1; lines left: 0 (LEFT.tsv); predicted moves: 0; tracker check: matches (0 moves).

**Declaration edits (owner 2026-12-18, strong local copies rule 1).** 1 copy rows (1 copies: 1 strong) turn their own copy into the shared declaration. Per row: the leaf is byte- and relocation-identical (LEAFEQ.tsv); the rest of the object is unchanged except that the copies, the pick-any COMDATs only they used (inline helpers, literals, vftables) and file-static data only they read are gone (decl_check.rest_equal); the home object defines the symbol, and the row + home link (rule b, no /FORCE:MULTIPLE) has no LNK2005 or unresolved error on the symbol and gains no LNK2005 over the HEAD row (other clashes the two objects already had at HEAD stay, logs/checks); the census reference calls the home or the copy is comdat_cmp IDENTICAL (rule c, DECL.tsv columns); no Option S row includes the source and no emitter booking names it (rule d).

duplicates cleared: 1 of 1 symbols. Planned from a HEAD COFF scan of every row that defines the symbol (DEFINERS_HEAD.tsv): a symbol counts as cleared when every non-home definer is a copy row of this kit, so after the kit only its home defines it.

**Supersedes** the ov_read / res1_forward lines of P1_DECL_F_1 (never built to a passing kit): main must not land both.

**Addresses taken.** None claimed (no rename, no move). Copy rows: 00ca1360. No producer owns them (plan6/queue) and none is in hp_samples/active.txt.

**Rest of the libvorbis / audio unit (not in this kit, every copy stays):** a first build of the 15 planned copies left 6 (00c6cc60, 00c9fea0 and 00c9ff80: the source does not compile without the copy, it needs a declaration first; 00c8bee0, 00c95c60 and 00c95c80: a file-static helper only the copy used would go, which rest_equal refuses), and gate step 4 dropped 00c41fb0 (RELOCATION_MATCH LINK_FAIL). The 00c95a10 copies of vorbis_book_codeword / vorbis_book_codelen proved, but the other copies of both symbols did not, so they are left out to keep every symbol of the kit fully cleared. The mdct pair (00c9c620 / 00c9c870) is left out because removing a copy changes the row's pick-any _mdct_butterfly_32 debt copy (gate step 5 NEQ).

## Landing
- Queue subject: `land: 1 rows drop their own copy of a function another row defines and use its declaration, leaves unchanged, 1 duplicate symbols cleared, 0 tracker moves (pipeline kit P1_DECL_AUD_1)`
- Body: `Declaration edit (owner 2026-12-18, strong local copies rule 1): each row leaf is byte- and relocation-identical (gate 7d, LEAFEQ.tsv); the copied function is no longer defined in the row object, and the HEAD COFF scan finds no definer of a cleared symbol outside its home and this kit (gate 6b owner link: 1 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0).`
