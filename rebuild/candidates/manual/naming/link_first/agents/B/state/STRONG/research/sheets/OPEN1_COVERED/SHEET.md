# OPEN1_COVERED: OPEN_1 findings that a kit in progress already covers. Nothing to build from this sheet.
All were checked against 2b874258f3: each finding still exists at HEAD and goes away with the kit named here.

## B_GETSUBDEF_1 (B7, sources in p9_b7/kgs), findings 1, 7, 8, 9
- 0042b0a2 GetSubDef<CAppearanceDef>. Name ??$GetSubDef@VCAppearanceDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCAppearanceDef@@@@@Z, both PDBs.
  Wrong binders, all in the kit: 005cd767 00779d20 004bfd10 005b37f7 007502d0 007306c0 00730c00 00730dd0.
- 0042b248 GetSubDef<CAugmentationDef>, the same form, both PDBs. Wrong binders, all in the kit: 00766260 00766330 00766050 007660c0 00766140 00766400.
- Both homes become pick-any in that kit; the callers need the body visible (declared only, they differ).
- It waits for account A's NE3_NR6_A, because 0041e6d3 is in both. No new claim.

## B_STRONG_31 (B7, sources in p9_b7/k31x), findings 2, 6, 11
- 00778610 GFGetValPositionInLimitsLooping: unit FADE, owner 007786f0 (its only caller). Both PDBs, tc_time_appearance_fade.obj.
- 005bc99c is CCategory::GetSelectedItem, not GetHighlightedItem (Ego_r 0061f7c5, FableWin 023637cb): unit INVCATEGORY, owner 005bca87; 005beaf5 respelt.
- 005bc450 CItem::IsSameItemTypeAsDefIndex (Ego_r 0061f2d6, FableWin 0235f53c): unit INVITEM, owner 005c150b; 005bdec1 respelt.
- One row is missing there: 005bfd5e, see sheet INVSELECTED.

## Where the other findings are
- 3 INVENTORY_005BF482; 4 CTCCOMBAT_00733750; 5 FRONTEND_005955AB; 10 ANIMCOMP_005E29D0; 12 SCAN_008FC430; 13, 14 MODECTORS; 15 INVSELECTED; 16 to 19 GETEVENT_2.

STATUS: WAITS (B_GETSUBDEF_1 for account A's NE3_NR6_A; B_STRONG_31 is in B7's queue)
