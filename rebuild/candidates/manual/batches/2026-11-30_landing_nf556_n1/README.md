# NF556 landing (2026-11-30): 22 rows below and above CF (CBankFile, CQuestManager, CThingMapManager, script and inventory rows) + one owner edit

The hand-back is in `pending/2026-11-30_nf556_handback/`. Rulings NF556-1..4 are in BRIEF_NF_BATCH.md. 23 rows (22 pool rows plus the
owner edit 0x00637FC0); agree_pdb 32,515 -> 32,540, agree_std 5,336 -> 5,338 (28 moves: 22 rows to agree_pdb, 3 callees whose stand-in
lines go, 0x0040F0A0 is not one of them: the HAND rewitness keeps its stand-in line). Landed with `land_all.sh` against NF557's post
(post-pull) rec dump.

## Rows
- **16 strong-self header ports:** 0x00DA2A20, 0x009CBE10, 0x009CCCD0, 0x009CC410, 0x009CBC20, 0x006AFF00, 0x009BA9D0, 0x00A5ACA0
  (catalog relabel CBuyHouseDef::Copy -> CCachedVolumes::InitialiseNavigationContainmentVolumes; the landed caller 0x00821850 already
  binds that spelling), 0x004B19F0, 0x0077DBC0, 0x0063E3C0, 0x005FAE90, 0x0082A390, 0x00734050, 0x00D80BA0 (and 0x0071DE20 was pulled
  before landing: NF532-4).
- 0x004BD420: pick-any form (D556-1); the four landed emitters of the PDB spelling read EQ at 0x004BD420 on the coordinator's pk.
- 0x0083F9B0: Leaf comment completed only (object identical to HEAD).
- **Option S thin rows:** 0x00637B10 / 0x00637E70 (owner 0x00637FC0, reordered to retail address order), 0x004B1960 (0x004B2890),
  0x0059B79A (0x005A04F7), 0x005CD6B7 (0x005CE0E6).
- Table: 5 deletes, 4 replaces; HAND: 2 rewitnesses. Clang layout (R484-1, re-run on request): 39 pairings, all SAME_OFFSET.

## Checks
- land_all: pre / land / HAND / relabel / tracker (exactly the 28 expected moves) OK. **pk stopped by design** on 31 findings: 30 are
  the two thin rows' owners' NEQ pick-any copies (NF556-3: each thin object equals its owner's HEAD object in every non-debug section;
  owner debt), one is 0x0083F9B0's HEAD-identical leaf-referenced `??0LAddress` (HP31-1). Witness run by hand: 25 rows, 0 missing
  pairs, 30 of 30 control lines reproduced; the slot reader derives 2 own-vftable add lines (not applied here).
- T3: 4 lines closed into `naming/T3_CLOSED_NF556.tsv`; 20 pulled and restored.
