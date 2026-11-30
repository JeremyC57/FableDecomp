# HP21 landing (2026-11-30): 0x00724010's GetAirResistance opt-in, the CDrawHealth and CDrawPerceivers destructor pairs

The hand-back is in `pending/2026-11-30_hp21_handback/`, and rulings HP21-1..4 are in BRIEF_NF_BATCH.md.
- `_hp21_health_dtor/` and `_hp21_perceivers_dtor/` are the same landing.
- 8 rows in 3 units, 0 held. agree_pdb 31,939 -> 31,942.

## hp21_airres_724010 (this batch): 0x00724010 + engine/CTCPhysicsBase.h
- **Header:** a new add-only opt-in `FABLE_RETAIL_CTCPHYSICSBASE_GETAIRRESISTANCE`, in GETMASS's form on both branches, declares
  `float GetAirResistance() const;` (Ego_r / FableWin `?GetAirResistance@CTCPhysicsBase@@QBEMXZ`, 0x006AFDE0).
- **0x00724010** defines the opt-in and calls the member, so it now binds the PDB spelling.
  - The leaf is raw-equal, and the only symbol change is that one external reference.
  - equiv_check over the 783-row includer closure: 0 differ, and the planted token flags 768. The other 15 never open the header.
- **Table:** one replace of line 35045. The QBE pair also has line 25142, so it keeps two witness lines (HP21-2).
- **Tracker:** 0x006AFDE0 goes split_fixable -> agree_pdb. Research HOLDS line 49 and F513-1 close.

## The coordinator's checks (all three units)
- **Claim and staleness:** the claim is closed, and all 8 locks were released. orig/ (rows and tests) equals HEAD, and each unit's
  head/payload.json equals a fresh recheck.py payload (parsed JSON).
- **Headers:** both landed files equal HEADERS.diff line for line.
  - HEADERS_WAITING/ (the CDrawHealth ctor opt-in) is **not** landed: no row defines it yet (RHP20-2). It has a research HOLDS line
    beside HP20's STC opt-in.
- **Lander:** 1 + 3 + 4 landed, 0 held.
- **Strict count after landing:** exactly 8 landed rows flag `engine/NPlayerGui_CDrawPerceivers.h`, the same 8 as HP21's DEBT line
  (0x00439070, 0x0043A080, 0x0043B570, 0x0064499C, 0x0064A1AE, 0x0064A2DB, 0x0064D3A5, 0x0064ED06). Each already had another warning,
  so 0 flip.
- **Tracker** against the post-NF514 base: exactly 3 moves, with 0 new splits.
  - 0x006AFDE0: split_fixable -> agree_pdb.
  - 0x00442960: standin -> agree_pdb.
  - 0x00442D30: standin -> agree_pdb.
- **Re-witness** of all 8 rows: 8 RELOCATION_MATCH, 0 missing pairs, and the control reproduces 9 of 9.
