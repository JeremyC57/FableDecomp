
## R-B1-1 (2026-12-20, kit B_BANKSTATEGDEL_2, built on 90c337f095 with B_BANKSTATEGDEL_1's CBankStateBlock hunk carried)
Gate step 6 stops: `vtgate2 owner 00a63630 differs from its HEAD verdict`. 0x00A63630 (CFontDataBank::CFontDataBank) is an identical-copy
includer edit: its HEAD local one-slot CFontBankStateBlock model emits a DIFFERENT ??_GCFontBankStateBlock (stores 0x0129DA5C, not the base
0x0129C82C retail's 0x00A63320 stores), which 6b stops as referenced from code in its object, so the row moves to the shared header
(engine/CFontBankStateBlock.h, the same opt-ins as the kit rows; try.sh RELOCATION_MATCH on its own leaf). Its vtgate2 verdict changes by
an improvement only: HEAD `??_7CFontBankStateBlock retail 0129da5c slots 1 BAD (RETAIL_LONGER / RTTI_SLOTS short table)` becomes
`slots 4 OK`, and a new `??_7CBankStateBlock retail 0129c82c slots 4 OK` line appears (the header's base table, every slot OK); the one
remaining BAD table (??_7CFontDataBank, ??_G NEQ at 0x00A63B30) is identical to HEAD's. The VT_ACCEPT rule (2026-12-16) does not cover
it as written: the kit's rename map holds ??_G symbols and the change adds (OK) lines. Ask: may this kit carry VT_ACCEPT.tsv +
logs/vt_00a63630.expected for an improvement-only change (removed BAD lines, added lines all OK, remaining BAD identical), or should
0x00A63630 stay out and the kit wait (it cannot gate without it)? Kit files are ready in $S/p9_b1/kits/B_BANKSTATEGDEL_2; rehearsal
without 0x00A63630 passed everything up to 6b.

## R-B1-2 (2026-12-20, family ??1CRetailTree_erase<addr>@@QAE@XZ, 58 rows on B_LIST group 1)
27 pairs and 2 triples of landed rows share one made-up spelling per pair, `??1CRetailTree_erase<callee>@@QAE@XZ` (strong, LNK2005).
Each pair is two byte-identical STLport tree destructors (66 bytes: _M_erase(root) through the same callee, head reset, free(head))
at different addresses, both unreferenced in retail (no E8/E9 caller, no dword reference). The callee's landed spelling gives the tree
type for most pairs (e.g. 0x0098FD40 `_Rb_tree<CThreadedFileManager::CPendingObjectSortKey, pair<const ..., CFileObject*>, ...>::_M_erase`),
so each pair is two instantiations over the same T: most plausibly `_Rb_tree<...>::~_Rb_tree()` and the implicit `map<...>::~map()`
(or `set<...>::~set()`), but the bytes cannot say which address is which, and the triples need a third member. Ask: may a pair take
`??1?$_Rb_tree@<T>@std@@QAE@XZ` on the lower address and `??1?$map@<K,V,...>@std@@QAE@XZ` on the higher (best guess, descriptive lines,
basis "callee spelling + address order"), or should the family stay held (no evidence orders the pair)? Held meanwhile.

## R-B1-3 (2026-12-20 13:20Z) B_BANKSTATEGDEL_2 pilot: gate 6b stops on a pre-existing ??0CFontDataBank strong/pick-any clash
Fresh-base regate (base e78f21ef10, R-B1-1 conditions met: vtgate2 "3 objects with a vftable, 2 OK, 1 as recorded in VT_ACCEPT.tsv")
now passes census (after a census-cache refresh of kit 1's three rows 0x00A61F70 / 0x00A00920 / 0x00B43B30 with $S/census/drv.py,
which proved none binds ??_GCBankStateBlock) and stops at 6b S2_CST-2:
`0x00A63630 new self (strong) v 0x00A63B30 (pickany): ??0CFontDataBank@@QAE@XZ`.
Cause: 0x00A63630 (??0CFontDataBank, the includer the kit must edit so its ??_GCFontBankStateBlock copy equals the new home) has NO
self_symbols line at HEAD; the HAND identity line that makes it a kit owner adds one, so the check reads it as a new self. The landed
0x00A63B30 (??_GCFontDataBank, in band, not on B_LIST) defines a NEQ pick-any ??0CFontDataBank through its row-local model's inline
constructor (`Create_CFontDataBank() { return new CFontDataBank; }`). That clash exists at HEAD already (the kit does not change it).
Tried: (1) 0x00A63B30 rewritten to declare the constructor out of line and reach the vtable through an explicit inline-destructor call
(grades RELOCATION_MATCH, no ??0 copies left) - but bringing it into the kit gives it a new self ??_GCFontDataBank, and 0x00A63630
emits a DIFFERENT, vtable-referenced copy of that (the known BAD follow-up), which 6b also stops on. A real fix ports both rows onto
engine/CFontDataBank.h + engine/CBankFile.h (generated opaque header; a separate unit).
Options: (a) keep 0x00A63630 out of SELF_SYMBOLS (as at HEAD) via POST_BUILD, README names the clash as HEAD debt;
(b) hold the kit until the CFontDataBank port (separate unit, not on B_LIST); (c) A/main extend the 6b HEAD-debt rule to a new self
line whose owner's HEAD object already defined the symbol strongly with the same landed pick-any definer.
B1 holds B_BANKSTATEGDEL_2 meanwhile (INFLIGHT kept).
