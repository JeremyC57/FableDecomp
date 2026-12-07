# runs/st (DEF48): nf334, the CTCInventoryStats `??_G` at 0x005D88FA (PRIORITY def48 scope 2)

One row, no header change. Lands **only on ruling R48-1** (RULINGS_NEEDED: the Option S unit and R52-1).

| row | was | now |
|---|---|---|
| 0x005D88FA | self `?CTCInventoryStats_ScalarDeletingDestructor@@YIPAXPAXHI@Z` (made-up free function, row-local) | self `??_GCTCInventoryStats@@UAEPAXI@Z` (FableWin.pdb 0x021A895D, one PDB; Ego_r.pdb has the slot spelling `??_E`), the Option S thin row of the ctor 0x005CD2A6 (`#include` of its landed file, no code of its own; precedents 0x00453BA8, 0x0044F65A) |

## Why the Option S form
- The ctor 0x005CD2A6 and dtor 0x005CD2FE objects already emit `??_GCTCInventoryStats` EQ to 0x005D88FA (DEF47).
- The nf88 copy-ctor helper does not compile: CTCInventoryStats is not copyable (CTCBase : CBaseClassNonCopyable).
- A constructing helper with a forced-inline ctor body (probe, not handed back) still emits `??0CTCInventoryStats@@QAE@AAVCThing@@@Z` as a
  COMDAT and fails a link with 0x005CD2A6 exactly as the thin row does, so it buys nothing.
- **R52-1:** the thin row's object is the ctor's object, so linking the two together fails with LNK2005 on the strong ctor
  (evidence/LINK_R52_owner.txt). The landed precedent pair 0x0044F65A / 0x0044C108 does the same at HEAD
  (evidence/LINK_precedent_0044f65a_0044c108.txt). Against every other definer (0x005CD2FE and the map<unsigned long,long> owners), 0 LNK2005
  in both orders (LINK_R52*.txt).

## Tables
- T3: pull nf334 0x005D88FA (`T3_PULL.tsv`, the exact line; this run resolves it).
- TABLE_CHANGES: none (no table line binds 0x005D88FA, and its object's only witnessed line, `??1CTCInventoryStats@@UAE@XZ` -> 005cd2fe, is
  reproduced by the thin row).
- **HAND_TABLE_CHANGES (apply before post):** the derived slot line `??_ECTCInventoryStats@@UAEPAXI@Z` -> 005d88fa, witness 005cd2a6
  (landing def47_ab DERIVED_skipped.tsv). Its witness is outside the run, so the lander would drop it from TABLE_CHANGES.
- relabel: 0x005D88FA -> CTCInventoryStats::`scalar deleting destructor' (the decoded form; it clears the STANDIN_LEAF warning).

## Gates (evidence/)
- Grades: RELOCATION_MATCH PASS non-strict and strict headers + strict leaf (GRADES.txt; HEAD was HEADER_POLICY strict). The STANDIN_LEAF
  WARN is the catalog name `scalar_deleting_destructor`; the relabel above clears it.
- Stock vtmi (MI): GATE2 OK, both vftables (0x01254ADC 90 slots, 0x01254AC4 4), slot 0 `??_G` bytes EQ 28 (VTMI_stock.txt).
- relsym 0 problems (RELSYM.txt); ppcheck same.
- pk_all: 4 EQ, 12 NOADDR, 0 NEQ (pk_new_005d88fa.tsv). The other definers of `??_GCTCInventoryStats` (0x005CD2A6, 0x005CD2FE HEAD objects)
  with `--addrs` it -> 005d88fa: EQ (PK_ADDRS_SIM.txt).
- R41-1 census: the 138 landed sources naming CTCInventoryStats; only 0x005CD2A6 and 0x005CD2FE define `??_GCTCInventoryStats` (both EQ
  above) (CENSUS_raw.txt).
- Tracker (`trkrun.sh st st`, the HAND line applied): exactly EXPECTED_MOVES.tsv (005d88fa agree_unverified -> agree_pdb).
- Witness (gen/wit2.sh with EXTRA=005cd2a6, F47-2 simulation copy): 5 of 5 table lines reproduced, 1 through the slot (the HAND line);
  0 missing pairs over 2 rows (WITNESS_*.txt). At post, pass `--rewitness-extra 005cd2a6`.
- land_check pre: evidence/land_check_pre.txt (stops at the claim line); lcrest with REL=nf334 PASS.

## Test
HEAD test kept (standalone; its PassPattern unchanged; F47-1).
