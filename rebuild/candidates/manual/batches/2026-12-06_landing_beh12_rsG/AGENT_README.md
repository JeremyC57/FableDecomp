# runs/rsG -- six thin rows in the rsG form (agent BEH12, worktree wt_BEH12 = HEAD c566cd6a43)
land_scripted run dir. **Landing order: apply relabel.tsv first (relabel_tab.py: catalog labels `scalar deleting destructor'` / the CrowdBase dtor),
then this run with TABLE_CHANGES.tsv (two deletes, witnesses 0x00900A51 / 0x00902885).** No header change.

| row | orig -> rows | kind |
|---|---|---|
| 0x008FEB97 ??_GCAIStateGroup_GoToBed (PRIORITY beh10) | free stand-in -> `#include` of the landed MinionSleep Alloc 0x00901F0D TU (as 0x008FEBC5) | rename (thin row) |
| 0x008FF271 ??_GCAIStateGroup_MinionSitOnSeatBase (beh11) | free stand-in -> TU of the landed MinionSitAtWork Alloc 0x0090215C | rename (thin row) |
| 0x008FF36F ??_GCAIStateGroup_MinionSitAtHome (beh11) | free stand-in -> TU of the landed Alloc 0x009021F9 | rename (thin row) |
| 0x00900A51 ??_GCAIStateGroup_MinionBehaviourCrowdBase (beh11) | free stand-in -> TU of the landed Podium Alloc 0x00902E3B | rename (thin row) |
| 0x00902885 ??_GCAIStateGroup_MinionBehaviourPodiumEmoteNeutral (beh11) | free stand-in -> TU of 0x00902E3B | rename (thin row) |
| 0x00900A2E ??1CAIStateGroup_MinionBehaviourCrowdBase@@UAE@XZ (FableWin, one PDB set) | generated ??1CAggregate_00900a2e -> the implicit-dtor COMDAT of the 0x00902E3B TU; callee of the two ??_G above | rename (thin row) |

## Gates
| gate | result |
|---|---|
| vland --recheck-landed new_payload.json, STRICT_HEADERS=1 + STRICT_LEAF=1 (logs/vland_new.log) | 6 RELOCATION_MATCH, test PASS x6; WARN only STANDIN_LEAF / RELOC_NAME (catalog labels: relabel.tsv) |
| vtgate2 on every object (../vtgate_runs.txt) | GATE2 OK x6; each row's ??_G / ??1 bytes EQ retail (relocations masked) |
| pk_all --leaf=<new self> (PK_new.tsv) | 0 NEQ x6 |
| tracker (trksim + relabel.tsv applied in the shadow) | exactly EXPECTED_MOVES.tsv (5 rtti_identified -> agree_pdb; 0x00900A2E split_unknown -> agree_pdb). Without relabel 0x00900A2E reads catalog_standin |
| land_check pre (../../lc/rsG.log) | screen OK; stops at the claim check. holds.py: no T3 / lock / claim; orig/ == repo x6; the four host Alloc sources unchanged at the repo |
