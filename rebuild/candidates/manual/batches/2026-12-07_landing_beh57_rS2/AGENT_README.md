# BEH57 run rS2 (land_scripted): respell 6 level-script constructors to their PDB selves (R56-3), signature only
| address | old self (made-up) | new self (PDB) | sets | only retail caller |
|---|---|---|---|---|
| 0x00D2A820 | ??0CQ_EndGameFocalSitesScript@NScript@@QAE@PAXPAVCGameScriptInterface@@@Z | ??0CQ_EndGameFocalSitesScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z | Ego_r + FableWin | 0x00D2F60B (Alloc 0x00D2F5F0) |
| 0x00DC2570 | ..CQ_OpeningGraveyardSecretPassageScript.. PAX.. | ..@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z | FableWin (one PDB) | 0x00DCBFE8 (Alloc 0x00DCBFD0) |
| 0x00E4F5B0 | ..CV_BeardyBaldyScript.. | same form | Ego_r + FableWin | 0x00E5427B (Alloc 0x00E54260) |
| 0x00E5D140 | ..CV_BodyGuardScript.. | same form | Ego_r + FableWin | 0x00E6274B (Alloc 0x00E62730) |
| 0x00D83400 | ..CQ_HeroSoulsMotherScript.. | same form | Ego_r + FableWin | 0x00D84B08 (Alloc 0x00D84AF0) |
| 0x00EA76E0 | ..CV_MazeResearchScript.. | same form | FableWin (one PDB) | 0x00EA86A8 (Alloc 0x00EA8690) |
- Change per row: the ctor's parameters (void* / CGameScriptInterface*) -> (CScriptDataBase* data, CGameScriptInterfaceBase& game), the local
  intermediate base's ctor and Game member type to match (stores the same words), `class CScriptDataBase;` forward declaration, the full PDB
  `// Leaf:` (was a prefix), a respell note. Nothing else: the rows' local models stay (narrow port on R37-2 / R51-C terms: strict headers fail
  as at HEAD, RULINGS_NEEDED line 3). Tests unchanged (self-contained; registered PassPattern `<addr>_TEST PASS` kept).
- Census: retail references to each ctor (logs/retail_callers.txt, rel32 call/jmp + dword scan): exactly one, the call in its tier-1 Alloc
  (unlanded). No landed source, test or reloc_bindings line names any old spelling (only self_symbols.tsv). No table change in this run; the
  PDB ctor bindings come with the Alloc batch nS2 (witness = the Alloc).

## Gates
- vland --recheck-landed, strict leaf, non-strict headers: RELOCATION_MATCH + PASS 6 / 6 (logs/vland_new.log). Strict headers too
  (logs/vland_strict_headers.log): 0x00D83400 RELOCATION_MATCH + PASS (HEAD: LEAF_MISMATCH on the prefix leaf); the other 5 HEADER_POLICY
  with the same SHARED_HEADER_AVAILABLE set as HEAD (logs/vland_head_strict.log).
- pk_all new vs HEAD: identical lines (PK_post.tsv = logs/PK_head.tsv; the 3 NEQ copies are HEAD's), no new NEQ (R41-1).
- vtgate2 / vtnortti: output identical to the HEAD objects' (logs/vtgate2*.txt, logs/vtnortti*.txt): the rows' local vftables are HEAD debt.
- Tracker (trksim2): 6 moves agree_unverified -> agree_pdb (EXPECTED_MOVES.tsv); multi-target 22 -> 22.
- Witness stage: 6 / 6 RELOCATION_MATCH; control 2 / 2 reproduced, 0 NOT_REPRODUCED; 4 rows miss one pair each: the class's own ??_7
  (0x012CBEB4 / 0x012D45F0 / 0x012E5790 / 0x012E6E4C), unbound at HEAD; derived, not applied (the rows' local vftable models are stand-ins).
- land_check pre: stock stops only at "no claim line starts with BEH57"; the no-claim copy PASSES (logs/land_check_pre*.log).
