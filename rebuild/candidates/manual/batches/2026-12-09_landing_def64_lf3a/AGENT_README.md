# run lf3a (agent DEF64, 2026-12-09): 5 long-key find binders onto std::map and the member-template find (PRIORITY nfb21, D-NFB17-1 sub-run 1)

HAND_TABLE_CHANGES is empty. No header change, no test change, no self change. 5 rows, all ACCEPT.

Each row drops its local map / node / iterator model for `std::map<K,V>` on stlport/fable_map.h with the existing opt-in
FABLE_RETAIL_STLP_TREE_FIND_TEMPLATE (declaration only), so it calls the STLport const member-template find that longfind1 gave the target as self.

| row | function | find called (self) | key / value |
|---|---|---|---|
| 0x004CE4E0 | CSubtitledMessage::AddCameraTagFromIndex | 0x004D0980 | long / CCharString |
| 0x006C58F0 | CTCHeroOpinionDeedLog::GetDeedFromHandle | 0x006C7830 | long / COpinionDeed* |
| 0x00701940 | COpinionReactionManager::GetToleranceToBeingHit | 0x00701FC0 | EOpinionAttitudeType / float |
| 0x007F98E0 | CTCTargetingSpirit::OnInitialActivate | 0x007F9830 | ETargetingType / float (the model had long; key 0x10 cast to the enum) |
| 0x00802890 | GetTargetingRange (fastcall wrapper) | 0x007F9830 | ETargetingType / float |

## Tables (TABLE_CHANGES.tsv: 5 deletes, 2 adds; one add per (symbol, target), none already in main)
- delete `?find@CIndexTextMap@@QBE?AUCTagIterator@@ABJ@Z` 004d0980 (witness 004ce4e0); add the self spelling at 004d0980, witness 004ce4e0.
- delete `?find@COpinionDeedMap@@QBE?AUCOpinionDeedIterator@@ABJ@Z` 006c7830 (witness 006c58f0); add the self spelling at 006c7830, witness 006c58f0.
- delete only (main already binds the template pair, witnesses 007735d0 / 008028d0):
  - `?find@CToleranceMap@@QBE?AUCToleranceIterator@@ABW4EOpinionAttitudeType@@@Z` 00701fc0 (witness 00701940);
  - `?find@CDistanceMap@@QBE?AUiterator@1@ABJ@Z` 007f9830 (witness 007f98e0);
  - `?find@CTargetingRangeMap@@QBE?AUCRangeConstIterator@@ABW4ETargetingType@@@Z` 007f9830 (witness 00802890).
- SELF_SYMBOLS / relabel / T3_PULL / CATALOG_CHANGES: none.

## Gates (evidence/)
- Grades: HEAD, new and after-tables sandbox, non-strict and strict: 5 RELOCATION_MATCH PASS each. Strict new is identical to strict HEAD
  (the same SHARED_HEADER_AVAILABLE warnings; R-NFB11-3 not needed beyond that).
- relsym: HEAD 1 problem, after tables 1 problem: the same one, 0x007F98E0's stand-in callee `?FindDef_CDefClassBase_GetSubDef_0@@YAPAXXZ` (HEAD's).
- pk_all, worktree tables and main tables + this run (PK_WORKTREE.txt, PK_AFTER_MAIN.txt): no new NEQ. Every gained copy is NOADDR (the inline
  iterator / end / map::find wrappers). The one NEQ, 0x007F98E0's stand-in GetSubDef at 0x007EA960, is HEAD's.
- Post simulation: 0 holds, 5 leaf lines OK. ppcheck 5 same. vtgate2 / vtmi OK. purity genuine / genuine. passchk 0 bad (tests unchanged).
- land_check pre: screen OK, stops at the claim check. lcrest PASS.
- Witness: control 5 / 5 reproduced. The two `other_spelling` pairs are 0x007F98E0's HEAD stand-ins (CTCTargetingBase::OnInitialActivate,
  the stand-in GetSubDef), not from this run.
- Tracker against main, fresh before (TRACKER_main.txt), same at the worktree: 4 moves, as EXPECTED_MOVES.tsv
  (004d0980, 006c7830, 00701fc0, 007f9830: split_unknown -> agree_std).

## reloc_bindings lines deleted
The 5 delete lines above (full text in TABLE_CHANGES.tsv). None respelt.
