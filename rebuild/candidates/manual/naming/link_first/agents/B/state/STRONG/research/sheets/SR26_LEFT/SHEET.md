# SR26_LEFT: where the 51 rows of list SR26 stand (no row is left without a sheet, none needs a ruling)

## Held or waiting
- 00c716c0 (1 block): sheet SAL_SYSMIXERCTRL is complete, but its caller 00c56370 is in A's kit NE3_NR6_D. Build after that landing.
- 004da6f7 (1): sheet FWD_LIGHTNING is complete; it lands after B_SH_RANGEHOMES_1 and may ride in the FWD_GAME kit.

## Rows of the list that other sheets or kits build (not planned by SR26)
- 004dbe73, 00594697: kit B_SH_RANGEHOMES_1 (B4). 00450edf: TREE_ERASE_2, 00430046 and 004e4108: TREE_ERASE_4 (both SR23).

## Rows with no provable type
- None. Two weak points, for the reviewer: 00787120 rests on its one caller (landed under a PDB name) and the PDB element layout; 00c763d0 has one source (GameCODA SDK) and a descriptive line.

## Later work seen on the way (nobody's row here, no own-name block found by SR26)
- 00535950 and 007a3a50 are the 25-byte ~list twins of the lists of 005356a0 and 007a3910 (no caller in the index); 007a3c80 is ~_List_base of the list of 007a3910 (A holds it).
- 0045c523, 00455e90, 00419365, 0041977d: deleting destructors with stand-in names; PDB names in MEMBERHOMES_1.
- 00786e40: __uninitialized_copy of CTCSkeletalMorph::CSkeletalMorph (called by 007871d0) has a stand-in name.

STATUS: OPEN (list only, nothing to build)
CHECKED AT 5af3fec296
