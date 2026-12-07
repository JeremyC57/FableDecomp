# runs/cf: 0x005BFB01 NInventory::CTCInventoryBase::ConfiscateItems (full header port of a narrow row)

One row, strict headers + strict leaf, RELOCATION_MATCH PASS, matched on the first compile. No header change, no T3 line. **Land after
runs/vr** (its reserve call binds 0x005C2013's new self).

- The narrow row (R37-2: PDB parameter, row-local CItemVector body model, an 86-slot local class) passed strict at HEAD; this replaces the
  local model with engine/NInventory_CTCInventoryBase.h's complete methods + CONFISCATED (the 0x005BF9B5 macro set with
  FABLE_RETAIL_STLP_VECTOR for reserve's declaration and PUSHBACK_OUTOFLINE), CTCInventoryItem::IsConfiscatable from its shared header,
  and the slot-79 call through the declared RemoveItemFromInventory(long, long). Self unchanged.
- **TABLE_CHANGES.tsv:** delete the two made-up binders this row was the only witness of: `?reserve@CItemVector@@QAEXK@Z` (005c2013) and
  `?push_back@CItemVector@@QAEXABUCItem@@@Z` (005c2996; DEF43 NAME_FIXES).
- Gates: relsym 0 problems (also against the vr + cf post-run table); pk 0 NEQ (3 NOADDR, as HEAD); ppcheck same; witness 0 lost.
  Census: the new object defines no new pick-any self (reserve / push_back are declared only).
- Tracker (vr then cf): 0x005C2013 split_fixable -> agree_pdb (evidence/TRACKER_MOVES_vr_then_cf.txt).
