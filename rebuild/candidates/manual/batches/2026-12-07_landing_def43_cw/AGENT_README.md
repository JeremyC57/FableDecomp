# runs/cw: 0x005C99BE CTCInventoryWeapons::GetTimeWieldedWeapon (T3 access2 / nf317 / nf321; a ??1CItemVector emitter of nf303)

One full port, strict headers + strict leaf, RELOCATION_MATCH PASS (HEAD failed strict headers: HEADER_POLICY). No header change: engine/
CTCInventoryWeapons.h's existing `FABLE_RETAIL_CTCINVENTORYWEAPONS_METHODS` declares the Ego_r.pdb + FableWin.pdb public const spelling, over
NInventory_CTCInventoryBase.h's complete-method model + PERITEMDATA, `~vector<CItem>` explicit specialization. Self respelt from the non-const
`?GetTimeWieldedWeapon@CTCInventoryWeapons@@QAEJJ@Z` to `?GetTimeWieldedWeapon@CTCInventoryWeapons@@QBEJJ@Z` (what access2 measured).

**Land after ca** (independent of cb and cd).
- **T3_PULL.tsv** (no header): the three 0x005C99BE lines verbatim (access2, nf317, nf321; each present once in the repo's queue). Stock pre
  holds the row on them; `land_check_rest_release_access2_nf317_nf321.txt` PASS.
- No nf303 work here: runs/cb re-keys line 851 and rewitnesses `??1CItemVector@@QAE@XZ` straight onto 0x005C00A0. This row's port drops its
  `??1CItemVector` reference (the line's witness is 0x005BFAC6 at HEAD, 0x005C00A0 after cb).
- **TABLE_CHANGES.tsv:** delete the pointer-form made-up `?GetAllInventoryItemsOfType@CTCInventoryBase_Retail@@QAEXJPAUCItemVector@@@Z` (this
  row its only emitter); the call binds the target's PDB self (runs/ca's add).
- Gates: relsym 0 problems; pk 12 NOADDR, no NEQ (HEAD 3 NOADDR); ppcheck same. The self is an out-of-line member: no pick-any carrier.
- Tracker: after ca, 2 moves (EXPECTED_MOVES.tsv); alone it would move 0x005BFA69 to standin, hence the order.
- Strict grade warnings: none.
