# C07 naming porter (W3C07): pool C07, 36 STL units

## Hand-back
- Run dir: `batches/C07/` (land_scripted shape), 3 binder rows, all `ACCEPT`, selves unchanged (agree_pdb):
  - 0x0056F597 SExpSpendUndo::SaveAfter (u10, target 0x0042B687 list<long>::push_back)
  - 0x0056F4BA SExpSpendUndo::RevertExperiencePoints (u15, target 0x005791B5 list<long>::pop_back)
  - 0x0051A900 CRegion copy ctor (u24, target 0x00518E80 map<CCharString,C2DVector> copy; narrows 0x00514160 6 -> 5)
- Verdicts: 3 ported, 17 held, 16 header_lane (`VERDICTS.tsv`, one reason each). Header-lane declarations in `FOLLOWUPS.tsv` (F1-F14).

## Gates (all in `batches/C07/evidence/`)
- vland HEAD and new: RELOCATION_MATCH / PASS for all 3. Strict: HEAD has 0x0051A900 HEADER_POLICY, new has none (better).
  The grade lines are in evidence/vland_strict.txt. The work folder holds objects and logs and is not part of the hand-back.
- objcmp: leaf RAW_EQUAL (126/126, 221/221, 166/166), relocation offsets equal, `.drectve` equal. name_gate FAIL -> PASS on all 3.
- pk_all --leaf on each new object: 0 NEQ. Gained reach y copies on 0x0056F597 (_M_create_node 0x00429FE3, insert 0x0042AB33,
  push_back 0x0042B687) read EQ; the rest are leafref n / reach n (NOADDR allowed, R524-1).
- purity genuine on both sides. Callee pairs: differential (callee/*_diff.txt) and absolute (callee_abs.txt): every renamed callee binds
  its target's self (landed y).
- Definer link (expectation written first, link_C07_expected.txt): 0 / 0 duplicates; planted 0x0051A900 copy 1 / 1, over 11 landed
  definers: the renamed callees' rows (0x0042B687 and 0x005791B5 are explicit-instantiation rows absent from self_symbols.tsv), 0x0064A3A1,
  and the six landed rows at the addresses of copies the new objects define (0x00405C10, 0x0041C780, 0x0041C7B0, 0x00429FE3, 0x0042AB33,
  0x00CD2D0B), all census-compiled at HEAD.
- Old-spelling census (all landed emitters): each stand-in token has no other landed emitter; table deletes 2, replaces 2;
  apply_table --dry: misses 0, multi-target 21 -> 21.
- Tracker dry run (EXPECTED_MOVES written first; repo stamp unchanged base -> run): exactly the 3 moves split_fixable -> agree_pdb, the
  0x00514160 narrowing, 0 new splits (trkdiff_C07.txt).
- laymove r3: 44 / 44 SAME_OFFSET with numeric offsets (layout/).
- T3: lines 1093 / 1094 / 2887 close; 896 (0x00514160) and 272 (0x0099EC30) pull_and_restore (T3_PULL.tsv).

## Held and why (short)
- u20 0x00BBCE10 and u31 0x00739760: grade RELOCATION_MATCH but gain header-inline NEQ copies at table addresses (NF532-4); ruling C07-1.
- u1, u4-u9: NF520 element mismatch / fill family. u25, u27: T3 2763 and multi-target. u29, u30, u35: self research / emit fix.
  u33: 5 spellings. u34: T3 1016. u36: the port would open 4 new splits.

## Method notes
- self_symbols.tsv misses explicit-instantiation definers (0x0042B687, 0x005791B5): find definers from the rec dump (`landed`, `self_leaf`)
  and census-compile them for the link.
- Size-optimised rows: put `#pragma optimize` after the includes (F519-3), which fixed u15's NEQ frame-pointer copies.
- No catalog change: relabel.tsv is empty and the run dir has no CATALOG / CATALOG_FIELDS files. All six W3C07 locks are released (LOCKS.txt).
