# Kit P3_TCGA_1: CTCGraphicAppearance::SetMeshBank and SetGraphicBank move onto engine/NGraphicAppearance_CTCGraphicAppearance.h with their PDB names, and the graphic bank datum takes its PDB name

PLAN6 producer P3 (lane B), unit group:NGraphicAppearance::CTCGraphicAppearance (queue/P3.tsv order 25). The hport first pass (`hport.py plan`
then `run --until prove`) proved none of the unit's 13 decisions: route A left 0x004BBFD0 and 0x004BBFC0 on `compile` (the autoport kept the
stand-in body, a void* store of the new reference parameter), 0x004C0240 on `compile`, 0x004BFAE0 on `no_member_at_offset`; the seven binder
records went back (compile, binder_row_reserved, optin_type_not_declared, virtual_optin_refused). This kit is the hand port of the two setters
under the same gates. Proven and assembled by `respell_batch.py prep / build --headers --hand` (`logs/P3_TCGA_1.tsv`, `logs/HAND.tsv`,
`logs/edits.patch`). Built at b58b287640: 2 rows proven (object equal under the renames, RENAME.tsv), 4 renames, 3 table lines, 0 left;
tracker check matches (3 moves).
Gated at b58b287640: KIT_P3_TCGA_1_GATES_PASS in 78 s (logs/gate.log).

## Rows
- **0x004BBFD0 ?SetMeshBank@CTCGraphicAppearance@NGraphicAppearance@@SIXAAVCMeshDataBank@@@Z** (Ego_r.pdb), 7 bytes `mov [013B8A04h],ecx ; ret`.
  Was the stand-in `fn_004bbfd0(void*)` storing `g_thingmgr`; now `PMeshBank = &bank;` on the shared header. The datum 0x013B8A04 is
  PMeshBank, the spelling landed 0x004C08C0 already binds.
- **0x004BBFC0 ?SetGraphicBank@CTCGraphicAppearance@NGraphicAppearance@@SIXAAVCGraphicDataBank@@@Z** (Ego_r.pdb; landed binder 0x00416C8A already
  calls this spelling), 7 bytes `mov [013B8A08h],ecx ; ret`. Was the descriptive `SetCurrentThingManager(void*)` storing
  `g_CurrentThingManager`; now `PGraphicBank = &bank;`.

## Header
engine/NGraphicAppearance_CTCGraphicAppearance.h gains the guarded add-only opt-in FABLE_RETAIL_CTCGRAPHICAPPEARANCE_BANKS: global forward
declarations of CGraphicDataBank / CMeshDataBank (both global-namespace in the manglings), and in the class the two public static __fastcall
setters (mangling `SI`), the protected static PGraphicBank (mangling `1`), and PMeshBank where the existing HELPER_BODY + GRAPHIC_DUMMY_PASS29
opt-in does not already declare it. Static members only: no layout change, no vftable slot. Includers: 236 checked by `--headers`, 2 differ
(the two kit rows).

## Datum 0x013B8A08
?PGraphicBank@CTCGraphicAppearance@NGraphicAppearance@@1PAVCGraphicDataBank@@A is in the Ego_d name set only (ghidra_out/egod_carved_names.tsv,
PUB32): one PDB, used as proven (owner 2026-11-30). It is the only datum SetGraphicBank writes and sits beside PMeshBank (0x013B8A04).
TABLE_CHANGES swaps the reloc binding; DESCRIPTIVE.tsv deletes the style line `?g_CurrentThingManager@@3PAXA`; the tracker record moves
agree_descriptive -> agree_pdb. No DECISIONS line: decisions_check refuses the address as assigned to no lane (it was not an open record).

## Moves (3)
0x004BBFC0 split_fixable -> agree_pdb; 0x004BBFD0 split_fixable -> agree_pdb; 0x013B8A08 agree_descriptive -> agree_pdb.

Not in this kit: 0x013B8A04 PMeshBank stays split (SHARED_ROWS row 0x004BD160 of lanes A,C still binds it as g_pMeshDataBank).

## Landing
- Queue subject: land: P3_TCGA_1, CTCGraphicAppearance::SetMeshBank and SetGraphicBank move onto the shared header with their PDB names and the graphic bank datum takes its PDB name, 2 rows, 3 tracker moves (PLAN6 kit P3_TCGA_1)
- Body: Hand header port after a hport first pass that proved none of the unit. The two static bank setters 0x004BBFD0 and 0x004BBFC0 replace their void* stand-ins with the PDB static members on engine/NGraphicAppearance_CTCGraphicAppearance.h (guarded add-only opt-in, static members only) and prove object equal under the renames. The datum 0x013B8A08 takes the Ego_d name PGraphicBank (one PDB) in place of the style name g_CurrentThingManager. Built at b58b287640: 0x004BBFC0 and 0x004BBFD0 split_fixable -> agree_pdb, 0x013B8A08 agree_descriptive -> agree_pdb.
