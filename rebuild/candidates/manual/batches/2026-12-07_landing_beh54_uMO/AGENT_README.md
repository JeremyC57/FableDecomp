# BEH54 run uMO: the three made-up `??1CMemoryDataOutputStream@@QAE@XZ` emitters ported onto the shared headers (3 rows)

This is landing beh53's first lead. 0x006F92A0, 0x004FBDE0 and 0x009B08C0 modelled the memory stream, the disk file and their own class locally, with a
non-virtual stream dtor (the made-up `??1CMemoryDataOutputStream@@QAE@XZ`). All three now sit on the shared headers and destroy the polymorphic retail
stream through the PDB `??1CMemoryDataOutputStream@@UAE@XZ` (0x00996B30, Ego_r + FableWin). The made-up line is deleted. A census of 196 landed objects
finds no other emitter.

| row | what |
|---|---|
| 0x006F92A0 | NAnimationEvents::CManager::SaveBinary on engine/NAnimationEvents_CManager.h (AnimToExtraEventsMap, PASS29), CSmallVector CONST_ACCESS, the CEvent bitfields with `== 1` compares (FableWin 0x023F9744 `cmp ecx,1 ; sete`), CDiskFileWin32.h and CMemoryDataOutputStream.h. Source shape from FableWin's debug body 0x023F9650 |
| 0x004FBDE0 | CWorldMap::SaveWorldToBinaryFile on the CWorldMap.h retail branch (Maps +0x20, Regions +0x2C), CMapInfo.h and CRegion.h. Its leaf_given was the bare `SaveWorldToBinaryFile`; it is now the mangled self (the same symbol) |
| 0x009B08C0 | CDefinitionManager::Compile on CDefinitionManager.h (COMPILE + PATHLISTS + the new COMPILE_BODY), CDiskFileWin32 DEFAULTCTOR and CFileDataInputStream.h. EQ on the first compile |

Every row defines FABLE_RETAIL_TGA_DISK_POSITION_PASS29 (0x006F92A0 gets the same effect from ANIMATION_EVENTS_LOAD_PASS29). That selects the header's
out-of-line GetPosition: retail vftable slot 7 is 0x0099ABD0, and no object defines the header-inline copy. Each row also defines
FABLE_RETAIL_CAFILE_DTOR_DECL_ONLY (precedent NF275 / GFMain 0x00402510). Without it each object gains a NEQ header-implicit `??1CAFile@@UAE@XZ` copy at the
folded 0x0099A300 table address. With it the inline ~CDiskFileWin32 calls `??1CAFile@@UAE@XZ`, which is bound to 0x0099A300; the grade prints WARN
RELOC_NAME for that folded label, as it does for GFMain.

## Headers (`HEADERS/`, add-only; none is in BRIEF_DEF46's set)
- engine/CMapInfo.h: `FABLE_RETAIL_CMAPINFO_SAVEBINARY` declares ?SaveBinary@CMapInfo@@QAEXAAVCDataOutputStream@@@Z (Ego_r 0x004CEA50 + FableWin
  0x01C9FCF0). The size assert, which had no pin, is pinned at its old line 34.
- engine/CRegion.h: `FABLE_RETAIL_CREGION_SAVEBINARY` declares ?SaveBinary@CRegion@@QAEXAAVCDataOutputStream@@@Z (Ego_r 0x00557E10 + FableWin 0x01F70650).
- engine/CWorldMap.h: `FABLE_RETAIL_CWORLDMAP_SAVEWORLDTOBINARY` declares ?SaveWorldToBinaryFile@CWorldMap@@QAEXAAVCWideString@@@Z (Ego_r 0x004CF6E0 +
  FableWin 0x01C7FD20).
- engine/CDefinitionManager.h: `FABLE_RETAIL_CDEFINITIONMANAGER_COMPILE_BODY`.
  - Declares the four protected callees CheckDependencies, CreateSymbolsFromPathList, DoCompilePathList and RemoveUnusedMemory (the Ego_r IAE spellings),
    and Save/LoadBinaryDefinitions unless PASS23 / PASS29 already declare them.
  - Also retypes CompiledFileName as CWideString: same offset and size, in a new nested branch inside the existing `#else`, with every existing line kept.
    This is the one non-declaration change.
hdrcheck2 (`logs/hdrcheck2.txt`): default and every pre-existing macro `=same`. Only the new SAVEBINARY macro reads DIFF on its own (R51-B).
Includer proof (`logs/incproof_pp.txt`): 1775 includers, 1775 SAME / 0 DIFF / 0 ERR.

## Gates
- Grade (`logs/vland_strict.log`, strict headers + strict leaf): 3 of 3 RELOCATION_MATCH + PASS (tests unchanged and self-contained), no RELOC_IDENTITY.
  The policy check (verify_and_land shared_header_redefinitions) finds no local model in any row.
- pk_all (`PK_post.tsv`): 0 NEQ in all three objects. The gained pick-any copies at table addresses are EQ: ??_7 / ??_E CDiskFileWin32, plus ??_7 / ??_E
  CAFile in 0x009B08C0.
- vtgate2 (`logs/vtgate2.txt`):
  - ??_7CDiskFileWin32@@6B@ reads BAD at slot 7 only: `?GetPosition@CDiskFileWin32@@UBEJXZ`, where the gate wants 0x0099ABD0's made-up self
    `@GetPosition_0099abd0@4`.
  - This is HEAD's state: the landed 0x006FA4E0 reads the same BAD (`evidence/vtgate2_head_006fa4e0.txt`), and every new object's slot list is
    identical to HEAD 0x006FA4E0's (`evidence/vftable_slots_vs_006fa4e0.txt`). So there is no new BAD content (the R53-2 form; RULINGS_NEEDED).
  - The fix, respelling 0x0099ABD0, is held as uGP (HELD.tsv): binding the PDB name makes the 25 landed objects that define the header-inline GetPosition
    copy NEQ at 0099abd0 (R41-1).
  - ??_7CAFile@@6B@ (0x009B08C0) is OK.
- Relocation symbols (`logs/relocs.txt`): every symbol is PDB and bound, or a bound data / vftable line. The two descriptive globals
  (g_bLoad/SaveBinaryDefinitions) are unchanged; NAME_FIXES carries their Ego_d leads.
- Emitter census (`evidence/census_scan.txt` (rows: `evidence/census_rows_*.txt`)): 196 landed objects compiled at HEAD, namely every source that names CMemoryDataOutputStream and
  every source that defines FABLE_RETAIL_CDISKFILEWIN32. None references `??1CMemoryDataOutputStream@@QAE@XZ`. 0x00AAD150's local model declares its dtor
  under a virtual base dtor (UAE, the bound witness), and 0x00996BE0 inlines its dtor.
- Witness (`logs/witsim_*`; witsim_one.log holds only the last run): land_check post's witness stage (witness501s pre / one / derive / control), run with W501_ROOT on a shadow worktree that
  has this run landed and TABLE_CHANGES applied.
  - The xr JSONs show the new 16-slot vftables.
  - Control reproduces 9 of 9 table lines, 0 NOT_REPRODUCED. Rows with a missing leaf pair: 0 of 3.
  - The derive lists 6 slot adds (`evidence/witsim_derived_slot_lines.tsv`). The 4 "self" lines (GetLength / IsOpen / GetPathname 0x00401670..90 and
    CAFile::GetFileInformation 0x00412090) are the coordinator's to apply. The `??_E` line is never applied.
  - Do NOT apply `?GetPosition@CDiskFileWin32@@UBEJXZ 0099abd0` (the R41-1 census above).
- No stand-in is kept, so there is no link test.

## Table
TABLE_CHANGES.tsv deletes 1 made-up spelling. The tracker (trksim2) shows no move, so EXPECTED_MOVES.tsv has only its header.
