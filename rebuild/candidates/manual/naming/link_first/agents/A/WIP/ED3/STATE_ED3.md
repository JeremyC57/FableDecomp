# STATE ED3
2026-12-23: started, base 4deffa4e53.
- main: account C has proven patches for two of my rows: 00800b90 (agents/C/plans, plan C3) and 004d959d (plan C7). Compare when I reach them; carry both findings in one edit.
- H1 (106 headers, without CEnginePrimitiveRenderer.h (B) and CEngineLightingManager.h (C)): 9,256 landed includers, 3,246 preprocess differently (3,230 sources, 377 tests), measured with equiv_check.py, 6 min.
- H1 plan sent to main 16:0x UTC (four kits UI / CTC / ACTION / AISTATE; question: gate step 4b patch for whole-object-equal includers, (a) as is or (b) patch). Until an answer: (a), no gate change.
- CTCDriverBase.h: RS2's block moved behind the size assert, 118 rows less (assert typedef carries __LINE__).
- main: 00854500 and 00854540 (RS1 G07_ENGINE_FILL, finished edits) go into any later table kit; differing ??_G copies (homes 00a01c50 005ed150 00854410) named in DIFFCOPY_OK.txt as "same behaviour" after I have read the RS4 lines.
- 2026-12-23 15:58 main: cut in four kits APPROVED, E3_HDR_UI first as the trial (all 357 rows in the kit, must pass the gate as it is). overlap.py A before each header kit.
- main: gate patch (b) APPROVED as a patch to main (repo gate not edited by me), conditions: (1) the gate finds includers itself, no list from the kit; each is equal in text, a kit row, or passes the object
  comparison; compile error / timeout / missing object stop. (2) gate compiles both objects, same path and flags, both include trees; equal = every section but debug and time stamp (size, selection, characteristics,
  bytes, relocations with offset/type/target name/addend) and every symbol (name, section, value, class); $L names only through a 1:1 map over the whole object. (3) changed test text: test compiled and run by the gate,
  or the row joins the kit. (4) output line: equal in text n, equal objects n, kit rows n, sum = includers; list of object rows into the landing log. (5) refusing tests on real objects: code byte, relocation name, table
  slot, extra symbol, COMDAT selection, label map not 1:1, uncovered includer, failing compile; and one full gate run of the UI kit with and without the patch, same result. (6) at most two compiles at once, step prints its time.
  Rows with a changed class table are kit rows with slot proof, no exception.
- main (from ED2 a0cfaa6f10565a0d1): rows 0093afc0 (home 00668610) and 007865e0 (home 00786a20) hold a differing CCountedPointer<T>::DeleteData; when I edit them put `#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY`
  before their includes. Do not copy RS4's finished file for 007865e0 (it holds a HOME_DIFF edit that is not allowed).
- Gate patch lives in $L/gw/lane_tools/coordinator/kit (eqobj.py, land_check.sh, tests/test_eqobj.py), copies in GATE_EQOBJ/. In the repo tree the gate is untouched.
- First small kit E3_CTCTAB_1: 38 component constructors, rows.txt in keep; tabkit.sh (build), fintab.sh (checks).
- main: row 0x005EDA20 (CTCTavernGame::QuitMidGame) belongs to account B now (kit B_IPTR_1): leave it out of my kits.
