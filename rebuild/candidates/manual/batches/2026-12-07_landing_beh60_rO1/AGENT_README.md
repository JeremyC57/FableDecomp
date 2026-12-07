# BEH60 run rO1 (land_scripted): CAIStateGroup_MinionSitOutside slot 5 to its PDB spelling (unblocks nO1 0x00902D95)
| address | old self (made-up) | new self (Ego_r + FableWin) | retail references |
|---|---|---|---|
| 0x00939060 | ?IsStillValid@CAIStateGroup_MinionSitOutside@@UAEEXZ (access, constness, unsigned char) | ?IsStillValid@CAIStateGroup_MinionSitOutside@@MBE_NXZ | 1 vftable dword (0x0128D00C slot 5) |
- Narrow respell (R57-3): the row-local class declares it protected virtual const bool. The bool tail written `if (frame > stop) return false; return true;` gives retail's
  bare `setle al` (`return frame <= stop;` zero-extends through edx: the reason HEAD used unsigned char). Object byte- and relocation-identical to HEAD's but the
  self (objsec ALL_EQ).
- Census: the old self only in the HEAD row (rec). Retail callers: none (the vftable dword). TABLE_CHANGES: none.
- T3: access4 (the measured MBE_N respell: a GetWorld relocation diff) and nf317 (the return-type edit) are both 0x00939060 lines this port resolves: retire them
  (T3_PULL.tsv).
## Gates
- vland --recheck-landed strict leaf: RELOCATION_MATCH + PASS. Strict headers: HEADER_POLICY, as HEAD (the row-local models, unchanged).
- pk_all: EQ 3, NEQ 0. vtgate2: GATE2 OK. Tracker: 1 move rtti_identified -> agree_pdb. Witness with nO1 (logs/sim_O1): 2 / 2 RELOCATION_MATCH, 0 missing pairs.
- land_check pre: no-claim copy with T3PORT="00939060:access4 00939060:nf317" PASSES; the stock one stops at the claim line.
