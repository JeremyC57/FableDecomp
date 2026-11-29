# Landing nf488 b1 + b2 (Account A, 2026-11-29): 23 self flips onto the PDB virtual spelling (agree_pdb 31,232 -> 31,255)

Hand-back: `pending/2026-11-29_nf488_handback/` (NOTES, TRIAGE, TRIAGE_GEN_SPLIT, ACCESS_TRIAGE, STATUS, RULINGS_NEEDED). Tools:
`naming_batch/agent_tools/nf488/` (bcheck488, layout488, split488, port488 with BASEDROP, linkgate488, access_fix488, acctriage488, ...).

## Rows
- **b1 (20), R486-1:** `virtual` added to the self in the row's own model of its class: 00540E50 00540EC0 00540F50 0055C810 0055C860
  008DC660 008E07F0 0066EEE0 008D99B0 008DFF50 008DFFD0 008E06E0 008E0730 008E0D20 008E10E0 008E7600 008E8940 00BE5D80 00BF9B40 00BF9B90.
  Every pool slot entry names the self's own class; no added `??_7` / `??_G` / `??_E` or other COMDAT. **Coordinator layout check:** clang
  record layout of each self's class HEAD v new: 20 / 20 identical.
- **b2 (3), R488-5 route B with the base-callee drop:** 00581AE1, 00587749 (CTCInventory on `NInventory_CTCInventoryBase.h`, unused pad
  split per R484-3; both in CTCInventory's primary vftable 0x01250DE4, slots 60 / 62) and 00A5B0A0 (CCachedFile on `CAFile.h`, its direct
  base per rtti_bases.tsv, with a header-chain drop of the local CCharString, R486-6).

## Gates (NF488)
Prechecks; vland HEAD v new at one path; objgate ALL_EQ under exactly the self rename (`.drectve` and COMDAT set equal, UND delta empty);
namegate484 NO_WORSE; pk OK; /FORCE link with the self flips in the watch set (every new self defined, no old self, duplicates 0 -> 0) and a
planted control; strict check no PASS -> HEADER_POLICY; post483; self census NONE with a recall control.

## At landing
No overlap with NF489's batch rows; no reloc_bindings line keyed by any old / new self spelling; no `; target`; every new self is the pool's
`both`-sets PDB virtual. 23 locks released; land_scripted.py 20 / 20 and 3 / 3 PASS. self_symbols.tsv takes the 23 new symbols. Tracker:
agree_pdb 31,255, T3 19,863 (NF488's dry run).
