# runs/sd: ~CTCInventoryStats 0x005CD2FE (T3 nf303 line 709, R44-1; nf334) and its map destructor 0x004518E1. Lands after sv. Rulings R45-1 / R45-2 / R45-4.

Two rows, strict headers + strict leaf, RELOCATION_MATCH PASS (evidence/GRADES.txt). No header changed.

| row | what | self |
|---|---|---|
| 0x005CD2FE | `CTCInventoryStats::~CTCInventoryStats`, full port onto engine/CTCInventoryStats.h | unchanged (`??1CTCInventoryStats@@UAE@XZ`) |
| 0x004518E1 | `std::_Rb_tree<unsigned long, pair<const unsigned long, long>, ...>::~_Rb_tree` (the 0x00579616 recipe) | placeholder `??1_Rb_tree_T_004518e1@std@@QAE@XZ` -> the STLport spelling |

- **The destructor** uses the ~CTCInventoryBase 0x005C00A0 complete-method set, `NHeroInformationScreens_CBase.h _PASS22_DTOR` (the inline
  ~CBase that restores 0x0123A3E0) and `FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY`.
  - **/Os is needed.** Under /O2 the emitted `??_GCTCInventoryStats` inlines the destructor (86 bytes). Under `optimize("s")` it is 28
    bytes, equal to retail 0x005D88FA, which calls 0x005CD2FE out of line.
  - **vtmi** (evidence/VTMI.txt): GATE2 OK on all three emitted tables:
    - the primary 0x01254ADC, 90 slots;
    - the CBase-in-Stats table 0x01254AC4, 4 slots;
    - CBase 0x0123A3E0, 4 slots.
  - **What vtmi simulated:** sv's and this run's SELF_SYMBOLS as VTG_EXTRA, plus the proposed vftable add line. That line goes through
    `gen/vtmi45.py`, which is vtmi.py plus a VTG_EXTRA7 reader for proposed `??_7` lines; NOTES F45-1 discloses it.
  - **Stock vtmi before the tables:** "retail vftable not found" (evidence/VTMI_stock_before_tables.txt).
  - **Stock vtmi.py with W at the tracker sandbox** (all five runs' after-tables): GATE2 OK (evidence/VTMI_stock_after_tables.txt).
- **0x004518E1's key / value types** come from its three callers' Ego_r member types: CTCInventoryStats::CreaturesKilled and
  CSpecialEffectsStringMap::ContainmentMap, both `map<unsigned long,long>`. Retail has five call sites (0x004533DE / 0x00453894 /
  0x0045464D / 0x0045C913 / 0x005CD328), all game code. No PDB carries the tree destructor, so the name is plain std (no DESCRIPTIVE line).
- **TABLE_CHANGES:**
  - delete `??1CCreatureKillMap@@QAE@XZ` (004518e1) and `??1CTCInventoryBase_Retail@@UAE@XZ` (005c00a0);
  - replace `??_7CTCInventoryStats@@6BCTCInventoryBase_Retail@@@` with `??_7CTCInventoryStats@@6BCTCInventoryBase@NInventory@@@` (01254adc;
    Ego_d carved, one PDB).
  All are witnessed by 0x005CD2FE only, and the census finds no other referencer.
- **T3_PULL.tsv** (no header line): nf303 line 709 and nf334 line 2454, both keyed 0x005CD2FE and each present once in the repo queue
  (`grep -cxF`).
  - line 709 retires under R44-1;
  - nf334's "destructor family ... class port" is this port; the precedent is DEF39 ad, 0x005F3CFE.
  - 0x005D88FA's `??_G` self stays the made-up free function (NAME_FIXES, R40-3).
  - lcrest was run with `REL=nf303,nf334` (the pull simulated) and PASSes. Stock pre stops at the claim line.
- **R41-1 census (R45-1, RULINGS_NEEDED):** the 0x004518E1 respell maps the `~_Rb_tree<unsigned long,...>` spelling to the 23-byte /Os body.
  - Four landed objects carry a 25-instruction /O2 pick-any copy of that spelling, which becomes NEQ: 0x00A96DA0, 0x00AD9F10, 0x00AD94F0
    and 0x00ADD020 (the CVertexGroupBlock family).
  - All four objects are already NEQ at HEAD, among them their copies of the same tree's `clear` (0x00451046) and `_M_erase` (0x004507A1).
    Each gains exactly one NEQ copy (2->3, 8->9, 4->5, 2->3; evidence/CARRIERS_PK.txt, a pk_all `--addrs` simulation), so no object is
    newly NEQ: an R42-2 case.
  - 0x00A90AE0's copy is identical, and it gains one EQ.
  - **Land sd only if the ruling accepts this.** Otherwise hold sd: sv, ic, mc and al do not depend on it.
- **The vftable add (R45-4):** 0x01254ADC keeps the constructor's made-up `6BCTCInventoryBase@@@` line beside the new one until 0x005CD2A6
  is ported.
- relabel: 0x004518E1 to its std class. EXPECTED_MOVES: 0x005C00A0 goes split_fixable -> agree_pdb (its last made-up binder is gone);
  0x01254ADC goes split_unknown -> split_fixable (the ctor 0x005CD2A6 still binds `??_7CTCInventoryStats@@6BCTCInventoryBase@@@`, NAME_FIXES).
