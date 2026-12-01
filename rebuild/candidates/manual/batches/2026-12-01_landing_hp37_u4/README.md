# HP37 landing (2026-12-01): F567-2 (carries F559-5), CDriveManager Initialise opt-in with the ??_G / ??1 selves

Hand-back: `pending/2026-12-01_hp37_handback/UNITS/hp37_u4`. agree_pdb 32,656 -> 32,659 (0x009E4D90 standin -> agree_pdb, 0x009A6E80
rtti_identified -> agree_pdb, 0x009E4AD0 split_fixable -> agree_pdb).

## Header
engine/CDriveManager.h, PATH branch: `FABLE_RETAIL_CDRIVEMANAGER_INITIALISE` declaring `ESystemCode Initialise(CSystemManager*)` (0x009E4AD0);
add-only, no assert moves.

## Rows (unit 009a6610)
0x009A6610 (self unchanged, F559-5) calls the PDB Initialise spelling; 0x009A6E80 -> `??_GCDriveManager@@UAEPAXI@Z` (address helper
MakeOne_009a6e80 only forces the owner copy, nf88 form, RHP35-1); 0x009E4D90 -> `??1CDriveManager@@UAE@XZ` (self_symbols line added).
Table: 1 replace (Initialise), 1 add (??1), 2 slot adds (??_ECDriveManager -> 0x009A6E80, respelled in this run; base
??_E?$CTBaseSingletonNoDefaultAlloc -> 0x009A6B70, whose self is the matching ??_G, E/G folded).

## Coordinator checks
- Includers: the header reaches 7 landed rows outside the unit; graded with HEAD's header and with the overlay: 7 / 7 wins both sides, all
  14 row and test objects SYMS_EQUAL / SECTIONS_EQUAL.
- NF532-3 (HP37): no HEAD object defines ??_G / ??_E / ??1 CDriveManager; pk --addrs: ??_GCDriveManager EQ at 0x009A6E80, the base ??_G EQ at
  0x009A6B70.
- land_all: pre, lander 3 landed / 0 held, multi-target 21 -> 21, tracker exactly the 3 expected moves, pk clean, witness clean.
  T3: nf303 / nf404 0x0099B510 and nf297 0x009BF7E0 pulled and restored.
