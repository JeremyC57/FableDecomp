# runs/da: 0x005C00A0 ~CTCInventoryBase (nf303) with its callee chain and its vftable's slot 77

Four rows, bottom up, all strict headers + strict leaf, RELOCATION_MATCH / MATCH PASS (evidence/GRADES.txt). No header change.

| row | what | self |
|---|---|---|
| 0x005C2A8E | `std::__destroy_aux<NInventory::CCategory*>` (the 0x005C18C6 recipe) | made-up free `?_Destroy_range@@YIXPAUAnimPair@@0PAUAllocPair@@@Z` -> the STLport spelling the table already binds here (witness 00621a20); template structure, no PDB set |
| 0x005C2C1F | `std::vector<NInventory::CCategory>::~vector` (the 0x005C1E30 recipe) | made-up free `?OnReadFinished@@YIXPAUAutoTinyActiveFile@@@Z` -> FableWin `??1?$vector@VCCategory@NInventory@@...@std@@QAE@XZ` (one PDB) |
| 0x0057A233 | `NInventory::CTCInventoryBase::ConstructScreen` (`xor eax,eax ; ret 4`, base vftable slot 77) | made-up `?ConstructScreen@CTCInventoryBase@@QAEHH@Z` -> FableWin `?ConstructScreen@CTCInventoryBase@NInventory@@UAEPAVCComponent@NUISystem@@PAV34@@Z` (one PDB) |
| 0x005C00A0 | `NInventory::CTCInventoryBase::~CTCInventoryBase`, full port onto the complete-method model (the 0x005BFB96 Copy macro set) | unchanged (Ego_r + FableWin) |

- **The destructor** matched on the first compile: every member typed by the shared header, the two vector destructors declared as explicit
  specializations (retail calls 0x005C1E30 / 0x005C2C1F), ReleaseData out of line. It emits the base vftable: **vtmi GATE2 OK**, 86 slots,
  slot 0 `??_G` bytes EQ at 0x005C2D16 (evidence/VTMI.txt, with this run's SELF_SYMBOLS as VTG_EXTRA). Without the 0x0057A233 respell slot 77
  is BAD (the table binds 0x0057A233 only to the made-up self), which is why that row is in this run. `FABLE_RETAIL_CTCINVENTORYBASE_PASS22_DTOR`
  is not used: it belongs to the non-complete branch (CTCInventoryMagic's 0x0072DBE0); the complete-method block declares the dtor itself.
- **0x005C2A8E** instantiates CCategory's implicit destructor as its pick-any 0x005C2739 copy (EQ); `template<> vector<CItem>::~vector();`
  keeps that copy calling 0x005C1E30 out of line, so no CItem / vector<CItem> copy is emitted (without it: three NEQ copies, the F43-1 set).
- **Tests:** 0x005C2A8E's HEAD test called the made-up `_Destroy_range` (LINK_FAIL against the new object), so both destroy rows get new
  self-contained behaviour tests (`tests/`); pass patterns unchanged.
- **TABLE_CHANGES.tsv:** delete `??1CItemVector@@QAE@XZ` (005c1e30) and `??1CCategoryVector@@QAE@XZ` (005c2c1f), both witnessed by 0x005C00A0
  only; the census (evidence/CENSUS.txt) finds no other landed object referencing either (0x005BF77D only *defines* a same-named inline copy
  of its stand-in vector).
- **HAND_TABLE_CHANGES.tsv:** rewitness `?AutoTinyFinishRead_005c2a8e@@YIXPAX0PAD@Z` 005c2c1f -> 005c2c42 (0x005C2C42, vector<CCategory>
  `_M_clear`, outside the run, still references it).
- **T3 (RULINGS_NEEDED R44-1):** both nf303 lines are keyed at 0x005C00A0 and hold the row in stock pre. Replace `T3_REKEY_OLD.tsv` (lines
  709 and 851, verbatim) with `T3_REKEY_NEW.tsv`: 709 (census entry 468: the callers' stand-in binders of the destructor) onto 0x005CD2FE
  ~CTCInventoryStats, the last witness of `??1CTCInventoryBase_Retail@@UAE@XZ` (the FREE binder of that entry is gone from the table);
  851 onto 0x005BF77D GetResurrectionItemInInventory (held: HELD.tsv), which still defines a same-named copy. No new text carries a 0x
  address but the key. `land_check_rest_release_nf303.txt` (REL=nf303) PASS.
- **relabel.tsv** (no header): 0x005C2A8E and 0x005C2C1F to their std labels (the grade's RELOC_NAME warnings are label text only).
- Gates: relsym 0 problems, 0 vftables unbound; pk 0 NEQ in every new object (no NEW NEQ; 0x005C00A0 gains a pick-any ~vector<long> EQ at
  0x00CD2D0B); ppcheck same x6; witness 0 lost (evidence/WITNESS.txt).
- Census (R41-1, 571 rows): no landed object defines a ~vector<CCategory> or FableWin ConstructScreen copy, so the two new spellings remap
  nothing; `__destroy_aux<CCategory*>` / ~CCategory are already table-bound (0x00621A20's NEQ copies are the listed F42-1 debt, unchanged);
  0x005BFF07 defines a `~CTCInventoryBase` copy whose spelling is unchanged. The CTCInventoryMagic vftable emitters 0x0072DB90 / 0x0072DBE0
  reference the FableWin ConstructScreen spelling, which binds the new self.
- Tracker: 3 moves (EXPECTED_MOVES.tsv). 0x005C2A8E has no move: its made-up binder ?AutoTinyFinishRead_005c2a8e@@ stays (rewitnessed to 0x005C2C42).
