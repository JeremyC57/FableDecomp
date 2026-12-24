# C_CMAPSIG_1: CMap's height functions have the access and const of the PDBs

Account C kit (builder CB2): 7 rows, 4 names. The three CWorldMap rows were lent by A. Built with `respell_batch.py prep / build` (names in `logs/HAND.tsv`, edits in `logs/edits.patch`). Built at c680ad8b0e. It needs no other open kit, and no header changes.

## 1. What changes, and why

**Problem.** Four functions of CMap were landed as public and not const. Their callers in CWorldMap declared them public and const. So each function had two names, the callers' calls did not bind to the landed functions, and a link of these rows alone would miss them. One caller also used a wrong name.

**Evidence.** Ego_r.pdb and FableWin.pdb both have the four functions as protected and const:

| Address | Name now | Name at HEAD | Ego_r |
|---|---|---|---|
| 0x0081FB00 | `?HasWaterAt@CMap@@IBE_NABVC2DCoordI@@@Z` | `...@@QAE_N...` | 0x0067AD30 |
| 0x0081FCC0 | `?GetWaterSizeZOffsetAt@CMap@@IBEMABVC2DCoordI@@@Z` | `...@@QAEM...` | 0x0067AF00 |
| 0x0081FEC0 | `?GetWaterSizeZOffsetAt@CMap@@IBEMABVC3DVector@@@Z` | `...@@QAEM...` | 0x0067B0F0 |
| 0x00820080 | `?GetGroundSizeZAt@CMap@@IBEMABVC2DCoordI@@@Z` | `...@@QAEM...` | 0x0067A620 |

**Callers.**

- 0x0081FCC0 calls HasWaterAt, 0x0081FEC0 calls GetWaterSizeZOffsetAt(const C2DCoordI&). Both are in the kit.
- 0x0063A420 CWorldMap::GetWaterSizeZAt, 0x0063A660 GetGroundSizeZAtBlock and 0x0063A850 GetWaterSizeZAtBlock call from another class. CMap makes CWorldMap a friend; engine/CMap.h has that already (FABLE_RETAIL_CMAP_CWORLDMAP_FRIEND, with the evidence). The rows' own class texts say the same now.
- 0x0063A850 called 0x0081FCC0 `GetWaterSizeZAt`. No PDB has such a function in CMap. It is GetWaterSizeZOffsetAt, and the call at retail's address goes to 0x0081FCC0. The first line of that file named a third function; it says what the code does now.

**Rows (7).** 0x0063A420 0x0063A660 0x0063A850 0x0081FB00 0x0081FCC0 0x0081FEC0 0x00820080

**What stays.** The rows keep their own class texts of CMap, CHeightMap and CWorldMap. The shared headers do not have the height map cells and the theme palette yet. The accessor of the rows' vector text is const now, because the functions are.

## 2. Checks

- Each row was compiled at HEAD and with the kit. The row's own function is byte-equal in all seven, and the targets of its calls and data were compared with Fable.exe (`4c`, `4d` of the pre-check).
- Landed rows outside the kit that name one of the four functions: none (census of all objects and `definer_check`).
- **Outside copies.** The four functions are ordinary members, defined once each. Step 6b of the pre-check read the 24 landed objects that could hold one of the new names: none defines it.
- **Copies that differ from retail and stay.** None. `pk_all.py` finds no copy of a landed function with other bytes in the seven objects, at HEAD or with the kit.
- **Class tables.** None of the seven objects holds a class table.
- **COMDAT selection.** Unchanged in all seven rows.
- Names against the PDBs' signatures (`pdb_sig_check.py`): 0 names with another signature.
- EXPECTED_MOVES.tsv: three lines are the tool's prediction, the line of 0x0081FEC0 (split_unknown to agree_pdb) is written by hand. At HEAD this address had two spellings: its own row defined `?GetWaterSizeZOffsetAt@CMap@@QAEMABVC3DVector@@@Z` (public, not const), and its caller 0x0063A420 called `...@@QBEM...` (public, const). The kit respells both to `...@@IBEM...`, the name in Ego_r.pdb and FableWin.pdb. That leaves one spelling, and it is a PDB name. The tracker measures the move.
- Build: 7 rows proven, 13 renames, 0 lines left. The tracker measured the three predicted moves and the one written by hand, and no other. Behaviour tests: 7 PASS (`logs/kit_tests.log`). No test file changes.
- Pre-check with LAND_PRE=1 (`logs/precheck.log`): passed. Full gate: `logs/land_check.log`.

## Landing

- Queue subject: land: CMap's height functions have the access and const of the PDBs
- Body: 7 rows. HasWaterAt, both GetWaterSizeZOffsetAt and GetGroundSizeZAt of CMap are protected and const in both PDBs. The landed rows and their three callers in CWorldMap spelled them in two other ways; now each has one name. One caller named a function that no PDB has.
