# runs/rsG (agent BEH13): two `??_G` thin rows (NAME_FIXES_QUEUE PRIORITY beh12), the rsG form of landings beh10_rsG / beh12_rsG
- 0x008FFF58 ??_GCAIStateGroup_CleanWork@@UAEPAXI@Z (FableWin + Ego_d): thin row on the landed CleanWork Alloc TU 0x008FFF34 (BEH12 b1).
- 0x008FFF18 ??_GCAIStateGroup_CleanHouse@@UAEPAXI@Z (Ego_d carved, one PDB set; FableWin has ??_E): thin row on the landed CleanHouse Alloc
  TU 0x008FFEF4 (BEH12 b2). Both were free ?..._ScalarDeletingDestructor@@YIPAXPAXHI@Z stand-ins (rename: name only, no model).
Gates: vland --recheck-landed strict headers + strict leaf: 2 RELOCATION_MATCH PASS (WARN only STANDIN_LEAF from the catalog label: relabel.tsv
first). vtgate2 GATE2 OK on each object (??_7CAIStateGroup_CleanWork 15 slots, ??_7CAIStateGroup_CleanHouse 15 slots). pk_all 0 NEQ (PK_new.tsv).
No reloc_bindings line names either stand-in (TABLE: none). Tracker (trksim): exactly the 2 EXPECTED_MOVES (rtti_identified -> agree_pdb).
land_check pre: PASS through every stage except the claim test (tools/land_check_noclaim.py). Order: relabel.tsv -> run. Independent of rsU.
