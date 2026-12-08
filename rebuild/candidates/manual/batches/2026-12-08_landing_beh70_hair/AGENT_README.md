# BEH70 run hair (land_scripted, PRIORITY beh70): 0x00893C00's EClothingCoversArea enumerators -> the PDB spellings, on one shared definition
| row | change | self |
|---|---|---|
| 0x00893C00 CGameScriptInterface::MsgOnHeroHairTypeChanged | row-local `enum EClothingCoversArea { CLOTHING_COVERS_HAIR = 0x10, CLOTHING_COVERS_FACIAL_HAIR = 0x80 }` (made-up, marked descriptive) removed; `#define FABLE_RETAIL_ECLOTHINGCOVERSAREA_ENUM` + `#include "engine/fable_nscript_forward.h"`; the two tests read `COVERS_BODY_AREA_HEAD` / `COVERS_BODY_AREA_FACE` | unchanged Leaf; gains its first self_symbols line (the Leaf), as the lander appends one |
| 0x00E50150 / 0x00E50210 / 0x00E502E0 CV_BeardyBaldyScript::WatchForNewHairdo / Beard / Tash | brought along: their row-local (already PDB-spelt) definition removed; `#define FABLE_RETAIL_ECLOTHINGCOVERSAREA_ENUM` before the includes (they reach fable_nscript_forward.h through the NScript headers) | unchanged |

## Header (HEADERS/engine/fable_nscript_forward.h, add-only)
- New opt-in `FABLE_RETAIL_ECLOTHINGCOVERSAREA_ENUM`: in both branches (MSVC forward declaration / the g++ empty placeholder) the enum gets its
  PDB definition under the macro; without it each branch is exactly as at HEAD (the ECameraOp / FABLE_RETAIL_CONVERSATION_CAMERA_PASS29 form).
- Enumerators: NULL 0, FEET 1, LEGS 2, ARSE 4, BODY 8, HEAD 16, ARMS 32, HANDS 64, FACE 128, MOUSTACHE 256, HORN 512, all `COVERS_BODY_AREA_`,
  underlying int. **Three PDBs agree** (evidence/PDB_ENUM.txt): Ego_r.pdb LF_ENUM 0xD04F / fieldlist 0xD04E, FableWin.pdb 0xCE11 / 0xCE10
  (both read after the 4 KB repack, anniv/repack4k.py), Ego_d.pdb 0xCE11 / 0xCE10, unique name `W4EClothingCoversArea@@`.
- hdrcheck2: `default=same`, every pre-existing macro `=same`, the new macro `=DIFF` (evidence/hdrcheck2.txt). No static assert in the header.
- ppid (evidence/PPID_includers.txt): all 7,259 landed sources / tests that include it transitively preprocess identically (7,258 byte-same;
  0x00CBFB7D differs only in fable_string.h's `__FILE__` path inside a dead `if (0)` assert, the symlink-tree path: same once normalised);
  positive control: the 4 run rows differ. No includer moves.

## Gates
- **No byte change** (evidence/OBJEQ_head_v_new.txt): every row object, HEAD v run, equal in every non-debug section (bytes, characteristics,
  relocations by symbol name) and in its symbol table, non-strict and strict; negative control (two different rows) reads DIFF.
- vland --recheck-landed, strict leaf: all 4 RELOCATION_MATCH + PASS non-strict. Strict headers: 0x00E50150 / 0x00E50210 / 0x00E502E0
  RELOCATION_MATCH + PASS; 0x00893C00 HEADER_POLICY, **exactly as at HEAD** (same six SHARED_HEADER_AVAILABLE warnings: CFilter_Bind2,
  CDefString, CDefinitionManager, CDefStringTable, CWorld, CGameScriptInterface: its local models are older debt, DEBT.tsv). Logs logs/vland_*.
- pk_all (leaf = self): 0x00893C00 NOADDR 4 / EQ 0 / NEQ 0, the BeardyBaldy rows nothing pick-any; same as HEAD, nothing gained or lost.
- vtgate2: GATE2 OK. land_check pre (no claim; against the worktree): PASS. Witness (witsim, compile-only): 0 rows with a missing pair, 0 add lines.
- Tracker: no move (EXPECTED_MOVES.tsv header only).
- Tests: HEAD's (unchanged; standalone, they do not name the enum).

## Tables
- TABLE_CHANGES / HAND_TABLE_CHANGES: none. reloc_bindings lines deleted or respelt: none. relabel / CATALOG_CHANGES / T3_PULL: none.
- SELF_SYMBOLS.tsv: the three BeardyBaldy lines, unchanged, and 0x00893C00 (first line, = its Leaf).

## Note
- Four other landed rows define the same enum with a made-up placeholder `enum EClothingCoversArea { ClothingAreaUnspecified=0 }` (0x00DA6240,
  0x00DA6740, 0x00E7B970, 0x00E33B00 and two tests): not in this run (no queue line), FLAGS.tsv.
- R-NFB11-3: 0x00893C00 lands with strict headers exactly as at HEAD (HEADER_POLICY, the same six warnings); the change is enumerator spelling only.
- SELF_SYMBOLS.tsv also carries 0x00893C00's first self line (its Leaf, RELOCATION_MATCH): the lander's step 4b appends one for a landed row with none.
  trksim2 with it: no move (0x00893C00 stays agree_pdb).
- Structural check: `FABLE_RETAIL_ECLOTHINGCOVERSAREA_ENUM` appears nowhere under the worktree's rebuild/ at HEAD (0 hits), so no landed includer can
  take the new branch; with hdrcheck2's `default=same` the ppid result is not vacuous.
