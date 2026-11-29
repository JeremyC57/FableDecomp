# Witness pass over the predicted high-miss group (coordinator, 2026-11-29): 139 table lines

The procedure is NF501's (`pending/2026-11-29_nf501_handback/`, witness501.py), run over the group that NF503's BLINDSPOT_READ.md
predicted would miss most table lines: restart-era rows with 1-2 witness lines and stand-in text, 4,092 rows. The rows were compiled
from HEAD in 9 chunks under COORD locks, merged into one tag (`wp_all`), and derived once against the tracker after the HP10 landing.

## Result
- **Grades:** 4,071 RELOCATION_MATCH, 1 MATCH, 6 SKIP_FUNCLET, 1 SKIP_TOOLCHAIN. 13 rows are residue (`RESIDUE.txt`):
  - 9 fail witness501's clang precheck;
  - 2 were under NF505's locks (0x012299E0, 0x012299F0): run them after NF505;
  - 0x00BE8920 is DIFFER in the catalog too;
  - 0x005BC0D3 grades RELOCATION_MATCH only under the size-optimised flag set (`["s"]`), which witness501 does not try.
- **Hit rate:** 402 of 4,092 rows (9.8%) have at least one missing pair, and 123 rows (3.0%) yield a line. The other missing pairs are
  256 `_$E` references (not table material, R501-5) and ones the derive classifies as no line. The sample predicted 39% on the same
  definition, so the predictor missed four-fold on its best group. **The pass is not extended to the rest of the pool.**
- **Lines:** 142 `add` lines derived (`summary.txt`, `PAIRS_missing.tsv`). They were re-derived from a fresh compile of their 123
  witnesses at HEAD, and the same 142 came out. Neither DIFFER row is a witness.
  - **139 land** (`HAND_TABLE_CHANGES.tsv`), applied with the stock apply_table.py: 0 misses.
  - **3 held** (`HELD_LINES.tsv`): their targets 0x012B5CD0, 0x012F3428 and 0x012F3ECC are untracked addresses with no RTTI
    vftable, bound by `??_7` names of classes that RTTI does not know (C3DAnimationUtil, CV_TalentlessBardScript, CSpawnedFuncAmbush).
    The tracker would have made them agree_std / agree_pdb on a borrowed name.

## Tracker (`TRACKER_COMPARE.txt`, against the run after the HP10 landing at the same tree)
- 77 addresses move, and every one is a target of a landed line. agree_pdb goes 31,732 -> 31,707: hidden splits surface, as NF501's
  lines did.
  - agree_pdb -> split_fixable: 27; standin -> split_unknown: 22; agree_std / agree_descriptive / agree_unverified -> split_unknown:
    6 / 6 / 4.
  - 5 new tracked addresses, exactly the untracked targets kept: 0x0129B54C ??_7CBankFile and 0x0129CA38 ??_7CInputProcessManager
    (both RTTI vftables of those classes, agree_pdb), two stand-in datums, one import thunk.
- **Multi-target:** 20 symbols now bind two or more retail addresses (1 before). No address that a symbol already bound moves.
  `MULTI_TARGET.tsv` classifies each line: the `??_7` lines against the RTTI class at the target, the functions against the target's
  self. Most are landed witness rows that borrow another class's name, which is the follow-up list.
  - `_vorbis_ftoi@8` binds 0x00CA3B10 and 0x00C89BE0. Two file-static copies are possible, but 0x00C89BE0's self is the made-up
    `_FtoL@8`, so its split is a real naming disagreement and the line stays. Follow-up: respell that row's self.
