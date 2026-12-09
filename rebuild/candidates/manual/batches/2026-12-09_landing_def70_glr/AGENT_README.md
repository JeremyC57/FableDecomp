# run glr (agent DEF70, 2026-12-09): 0x004FB150 self respell to CWorldMap::GetLoadedRegion (queue lines 561 / c648 / cg10 / land1011di)

One row, 004fb150 (rowchk 2026-12-09: UNMATCHED 0, B pools 0, acctB rows.txt 0, T3 none, no claim). Base wt_T1B2 at 1778ef2e76.
Self: `?DrawGetEnvironment@@YIHPBE@Z` (free stand-in, a propagated manifest label) -> `?GetLoadedRegion@CWorldMap@@QBEJXZ`
(Ego_r.pdb 0x004CE7C0 + FableWin.pdb 0x01C82DE0). The row is now the member on engine/CWorldMap.h (`return LoadedRegion;`, +0x9C), 7 bytes, unchanged.
No table change (the binding table already holds only the GetLoadedRegion spelling for this address, witness 0049ea40), no header change. relabel.tsv: CWorldMap / GetLoadedRegion.
HAND_TABLE_CHANGES is empty. Test unchanged (a self-contained model of the old free function).

Gates (evidence/): MATCH PASS at new and after, non-strict and strict (head strict reads LEAF_MISMATCH against the new leaf, as expected for a self respell);
relsym 0 problems; pk nothing to compare (no relocations, no extra COMDAT); postsim 0 holds, leaf-line OK; purity genuine; passchk 0 bad; ppcheck same;
land_check pre PASS, rest PASS; witness 0 missing pairs. Tracker (main, fresh before): 004fb150 split_fixable -> agree_pdb.
Found through run ora2's witness (other-spelling pair from 0x0093D720).
