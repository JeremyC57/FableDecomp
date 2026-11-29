# Landing nf490 b1 / b3 / b4 / b5 (Account A, 2026-11-29): 75 self fixes onto their PDB spelling (agree_pdb 31,267 -> 31,336)

Hand-back: `pending/2026-11-29_nf490_handback/` (NOTES, STATUS, TRIAGE, ACCESS_TRIAGE, RESEARCH, RULINGS_NEEDED). Tools:
`naming_batch/agent_tools/nf490/` (port490 with the GEN_CRASH fix, access_fix490 with `--slot-identity` / `--inherited-slot` /
`--label-line` / `--base-clause` / `--ns-scope`, layout490, post490).

## Rows
- **b1 (5), R488-1, empty local models take the vfptr:** 0075EE00 0075C940 0075FC10 00903680 00B599C0. 00903680's landed test models the
  class too and gets the same `virtual` (R490-3, `tests/`). The three CTCCameraPoint rows (0075EE00 0075C940 0075FC10) are spelled by
  FableWin only (Ego_r / Ego_d silent, no rival spelling) plus their own-class vftable slot: registered in
  `rebuild/oracles/descriptive_names.tsv` (basis `one-source:FableWin+own-class-slot`), so the tracker counts them agree_descriptive.
- **b3 (49) / b4 (19), R488-3, access-only self fixes:** the self's access / virtual / const letters onto the one PDB spelling, identity by an
  own-class rtti-vtables slot plus both PDB sets where no RTTI label exists. Three census holds (008527F0, 00A63DB0, 00A64230: a landed
  row references the old self, so they are units) stay out.
- **b5 (2), R490-4 / R486-3, inherited slot:** 008ECBE0 (CTCDegradableBase::OnInitialActivate, slot 6 of CTCDegradableBarrier) and
  0055BF10 (NUISystem::CHoverable::UpdateHovering, slot 145 of CMenuEntry): neither PDB set has an override on the derived class, and the
  base's own vftable lists no other address at that slot.

## Gates (NF490)
Prechecks; vland HEAD v new at one path; objgate ALL_EQ under the self rename only; namegate484 NO_WORSE; pk OK; /FORCE link (every new self
defined, no old self, duplicates 0 -> 0) with planted control; xrcheck; strict check no PASS -> HEADER_POLICY; layout (no named field moves);
post490; self census with recall control.

## Coordinator checks at landing
- RESULTS 5 / 49 / 19 / 2 ACCEPT, the 3 census holds HOLD; no overlap with NF491; no table line keyed by an old / new self at another address.
- Old selves already virtual: the one header declaration found (UpdateOldRHSet) is CTCPhysicsBase's, not the self's class.
- The 75 old selves against every current cached object's symbol table (2,710): no other row names any of them.
- Whole-record layout HEAD v new on b3 / b4 / b5: 60 identical; 10 differ only where a `void* __vftable` field or 4 bytes of front pad
  becomes the real vfptr (sizeof equal, no named field moves: R484-3 / R484-4 shapes).
- land_scripted.py 5 / 49 / 19 / 2 PASS. self_symbols.tsv takes the 75 symbols. Tracker: agree_pdb 31,336, agree_descriptive +3, T1 1,683
  (+3: three split_unknown -> split_fixable whose callers still bind an older stand-in), T3 19,838.
