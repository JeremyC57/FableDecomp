# Plan 3 kit N1_DIS: the lib_data_stream unit at 0x00993B50 gives its two constructors their PDB spellings (option (c))

Staged and gated; nothing is landed. This is PLAN3 N1 round 5, item 1: the advisor's option (c), the floor.
- 0x00993B50 holds the lib_data_stream unit in the N1_IDD shape.
- 0x00993AF0 is an Option S thin row of it.
- 0x00993B10 (strong ~CDataStream) and 0x00993B20 (CDataInputStream()) are untouched and stay their own rows. 0x00993B20 is not folded.
- The coordinator's table fix for N1_IDC (census refresh at 0892fbdc83, 210481bd40) rides here as one `rewitness` line.

## Rows and respells (both two-source: Ego_r.pdb and FableWin.pdb)
| row | was | now | PDB evidence |
|---|---|---|---|
| 0x00993B50 (owner, the unit) | `??0CDataInputStream@@QAE@PAXJJ@Z` (a row-local model with no CDataStream base) | `??0CDataInputStream@@QAE@PBEJJ@Z` | Ego_r `Release\lib_data_stream.obj` proc 4 (49 B); FableWin `Debug\lib_data_stream.obj` proc 6 |
| 0x00993AF0 (owner, Option S thin of 0x00993B50) | `??0CDataStream@@QAE@XZ` (a row-local model, public ctor) | `??0CDataStream@@IAE@XZ` (protected, user-declared) | Ego_r proc 1 (18 B); FableWin proc 1 |

- **The unit** (`00/99/CDataInputStream_CDataInputStream_00993b50.cpp`) includes `engine/CDataInputStream.h` with two new opt-ins (below).
  It defines `CDataStream::CDataStream()` out of line first, the PDB proc order, and then the source ctor. /O2 inlines the first into the
  second, so the 49-byte leaf is unchanged.
- **0x00993AF0** (`00/99/CDataStream_CDataStream_00993af0.cpp`) is now `#include "../src/compiled/00/99/CDataInputStream_CDataInputStream_00993b50.cpp"`
  with no code of its own (OPTION_S.tsv).
- **The tests are unchanged.** Both are the rows' existing self-contained behaviour tests, and both PASS at the regrade.
- **Every binder of the old spellings moved: there are none.**
  - Retail has no call, jmp or pointer to 0x00993B50 or 0x00993AF0 anywhere in the image (`callers.py` on both, empty output). Every
    retail caller inlines them.
  - No `reloc_bindings.tsv` line names either old spelling.
  - Step 3b's text census hit 5 sources and 3 tests that name other `CDataInputStream` ctors. Their objects: 0x006F9F90 and 0x009AD6E0
    bind only `??0CDataInputStream@@QAE@XZ` (0x00993B20). 0x00C3E520 and 0x00852710 bind no CDataInputStream ctor. 0x00993B20 is that
    ctor's own row. Recorded in RESIDUAL_OK.tsv.
  - The new-self check read 0 candidate objects: nothing else defines or binds either new spelling.

## Shared header opt-ins (declaration only, no layout change)
- `engine/CDataStream.h` `FABLE_RETAIL_CDATASTREAM_CTOR`: `protected: CDataStream();` (0x00993AF0).
- `engine/CDataInputStream.h` `FABLE_RETAIL_CDATAINPUTSTREAM_SOURCE_CTOR`: `CDataInputStream(const unsigned char*, long, long);` (0x00993B50).
- The header's size and offset asserts were already pinned with `FABLE_STATIC_ASSERT_AT`, so no assert moved.
- 4b: 2,360 includers through 68 headers, and 1 differs, the kit row 0x00993B50 ("kit rows only: yes").
- **No other pending kit** lists either header, 0x00993AF0 or 0x00993B50 in its FILES.tsv or KIT.tsv. This was grepped over
  `pending/2026-12-15_plan3/*/FILES.tsv` and the S2_* KIT.tsv files.

## Table changes
- `reloc_bindings.tsv`: one line, `rewitness ?IsMapLoading@CWorldMap@@QBE_NJ@Z 004fd000 0088e2a0`, the coordinator's line.
  - The witness was the self 0x004FD000.
  - 0x0088E2A0 CGameScriptInterface::IsLevelLoaded is a binder: its object binds the name, and retail's call at 0x0088E2E4 lies inside it.
  - It adds no tracker move.
- **Multi-target before 44, after 44.**
- `self_symbols.tsv`: the two owner lines are replaced in place. Step 3c: 1,028 -> 1,028, widened or new 0.

## Tracker: 2 moves == EXPECTED_MOVES
- 0x00993B50 agree_unverified -> agree_pdb (`??0CDataInputStream@@QAE@PBEJJ@Z`).
- 0x00993AF0 agree_unverified -> agree_pdb (`??0CDataStream@@IAE@XZ`).
- No address gains a spelling outside EXPECTED_MOVES.

## Gates (`logs/land_check.log`, gated on the origin tip in `logs/GATED_AT.txt`)
| gate | result |
|---|---|
| header policy | 2 staged sources, 0 gained warnings, 0 notes |
| new rows | none (catalog 0, manifest 0, oracle 0, bounds 0) |
| 3 tables | 1 rewitness, misses 0; multi-target 44 -> 44 |
| 3c one name, one address | 1,028 -> 1,028, widened or new 0 |
| 3b residual census | 0 (RESIDUAL_OK.tsv, above) |
| 4 regrade | 2 / 2 MATCH or RELOCATION_MATCH with PASS (strict headers + strict leaf) |
| 4b header equivalence | 2,360 includers, 1 differs (kit rows only) |
| 5 pk_all | NEQ gained 0. EQ 2, NOADDR 4, and the 4 owners' NEQ copies their HEAD objects also have (below) |
| 6 vtgate2 | 2 objects, both as recorded in VT_ACCEPT.tsv (below) |
| 6b | 0 clashes, 0 HEAD debt; selection change 0; new-self check: 2 new selves, 0 candidate objects |
| 7d LEAFEQ | 0x00993B50 PASS (49 bytes, 2 relocations); 0x00993AF0 PASS (18 bytes, 2 relocations) |
| 7b owner link | 2 new owner objects + 4 definers (0x00993B10, 0x00993B20, 0x00996EA0, 0x00996ED0): LNK2005 gained 0 |
| 8 tracker | 2 moves == EXPECTED_MOVES |
| last line | `KIT_N1_DIS_GATES_PASS` |

**LNK2005 (kept apart from LNK1169).** 7b's HEAD side has 4 LNK2005 lines, and the kit side has 1. Each side also has its 1 LNK1169 line.
- The kit removes the 3 lines `??0CDataStream@@QAE@XZ already defined in 00993af0.obj`, from the definers 0x00993B20, 0x00996EA0 and
  0x00996ED0.
- The line left on both sides is the scaffolding `?MakeOne@@YAPAXXZ` between 0x00996ED0 and 0x00996EA0, which predates the kit.
- In the full link, CENSUS_LINK `lists/LNK2005_01.tsv` lines 1172-1179 are the 8 LNK2005 lines of `??0CDataStream@@QAE@XZ` against the
  strong 0x00993AF0. The copy census finds the same 8 emitters. After this kit none of them is an LNK2005, because no strong definer of the
  QAE name is left. The symbol becomes a no-home pick-any copy (T3 line below).

**Rows at or above 0x00840000:** 0x00993B50 and 0x00993AF0. They are lib_data_stream rows assigned to N1, and no `pending/*/S2_*` kit
names them.

## pk_all, vtgate2 and the deleting-destructor copies
**Copy census** (`logs/COPY_CENSUS.tsv`): the 1,440 landed rows whose source names a data stream class, compiled with the kit applied.

| symbol | emitters |
|---|---|
| `??_GCDataStream@@UAEPAXI@Z` | 14 copies of 36 B with ~CDataStream inlined (they call ~CBaseClassNonCopyable), the home 0x00996EA0's own among them; the others are 0x00993B10, 0x00996ED0 and 11 more lib_data_stream rows (not comdat_cmp'd here); 0x00993B20 28 B (/Os); the unit 30 B (calls `??1CDataStream`) |
| `??_GCDataInputStream@@UAEPAXI@Z` | no landed home (0x00996ED0 is still spelt `??_GCDataStream`); 0x00993B20 28 B; the unit 30 B, both calling `??1CDataStream` |
| `??0CDataStream@@QAE@XZ` | 8 pick-any copies, none strong after the kit (T3 no-home line) |
| `??0CDataStream@@IAE@XZ` | the unit only |

- **pk_all.** The unit's 30-byte `??_GCDataStream` copy is NEQ to the homes (30 against 36), as HEAD 0x00993AF0's was.
  - The callee changes: HEAD's row-local model called ~CBaseClassNonCopyable directly, and the shared header calls the out-of-line
    `??1CDataStream`.
  - comdat_cmp of the unit's copy against HEAD 0x00993AF0's: DIFFERENT (bytes equal, relocations differ). Step 5 still reads 0 gained: pk_all
    marks both lines `NEQ_AMBIG` (the name has two homes, 0x00996EA0 and 0x00996ED0), and the gate's gained count reads only column-1 `NEQ`
    lines (land_check.sh line 313), so an ambiguous-home NEQ never counts. Finding N1_DIS-1 below; main rules whether the kit lands as is.
  - CENSUS_LINK `CAUSES_NONHOME.tsv` line 455 (`??_GCDataStream`, kept copy 0x00993AF0, cause "inlined") is therefore restated: the kept
    copy is now the unit's, 30 bytes, calling `??1CDataStream@@UAE@XZ`, still a caller-first pair (catalog 19097, before the home at
    21073). Fixing it is the 0x00996ED0 route below, not this kit.
- **The no-home copies.** pk_all reads `??_GCDataInputStream` and `?GetPosition@CDataInputStream@@UBEKXZ` as NOADDR and passes them
  without grading them (item 7's question; HEAD 0x00993B50 had the same NOADDR `??_GCDataInputStream` line).
- **vtgate2.** Both owner verdicts differ from HEAD, so they are recorded in VT_ACCEPT.tsv with `logs/vt_00993b50.expected` and
  `logs/vt_00993af0.expected`.
  - The unit now constructs through the shared header, so its `??_7CDataInputStream` has the full 11-slot table (HEAD's local model had
    1 slot), and it also emits `??_7CDataStream`.
  - The BAD lines are line for line those of the landed 0x00993B20, the other row on this header that constructs the class. The only
    difference is the copies' 30 bytes against 28:
    - slot 0, the `??_G` NOTE;
    - slots 2 / 4 / 7: landed stand-in selves at 0x00405FA0 / 0x00995FB0 / 0x00994D20 (T3 nf318 / nf321 and alias1; 0x00994D20 is
      booked below).

## 0x00996ED0 does not ride (the ruling's two conditions)
- **Condition 1 fails.** No landed unit emits the retail 36-byte `??_GCDataInputStream`.
  - That body needs ~CDataStream inline. Under option (c), 0x00993B10 keeps its strong out-of-line definition.
  - The unit's copy is 30 bytes. Through its thin row 0x00993AF0 it sits at catalog 19097, ahead of 0x00996ED0 at 21074.
- **Condition 2 fails on order.** The 0x00993B20 copy (28 B) and the unit's copy (30 B) differ from the retail body in size and callee.
  The booked route needs the home to link first, and the unit's thin row 0x00993AF0 (catalog 19097) links before 0x00996ED0 (21074).
  Each object's `??_7CDataInputStream@@6B@` names its copy through the `??_E` alias (`??_ECDataInputStream@@UAEPAXI@Z`, measured
  relocation listing). strongdef_check's `refs()` matches `??_G` by exact name, so it would read these copies as unreferenced. 6b was not
  run on the respell, and no 6b result is claimed.
- The respell waits for the 0x00993B20 fix (T3 line).

## T3 lines (T3_ADD.tsv, 7 added; none struck)
1. **0x00993B20 pragma review (suspected fit).**
   - The leaf compiles comdat_cmp IDENTICAL without its `#pragma optimize("s",on)` under plain /O2 (35 bytes, 2 relocations). Retail
     inlines CDataStream(), and Ego_r proc 3 is 35 bytes.
   - The pragma only shrinks the unit's pick-any `??_G` copies to 28 bytes (30 under /O2).
   - So the size-optimised shape may not be retail's. Dropping the pragma is a kit that rereads pk_all and 6b.
2. **0x00996EA0 `pick-any debt (copy)`:** the 28-byte `??_GCDataStream` copy from 0x00993B20. No line existed.
   - It is DIFFERENT from the home.
   - Its only referrer is the object's own pick-any `??_7CDataStream` (slot 0 relocates to the `??_E` alias). That table is stored only
     by the object's pick-any `??0CDataStream@@QAE@XZ` copy, which no section of the object references (measured relocation listing).
   - The home links first (21073 < 37225).
3. **0x00996ED0 identity research:** why the respell waits (above).
4. **0x00993AF0 no-home copy:** `??0CDataStream@@QAE@XZ`, the 8 emitters listed by address, and the fix route through
   `FABLE_RETAIL_CDATASTREAM_CTOR`.
5. **0x00995DF0 port** (nf378 follow-on, the coordinator's text).
6. **0x0083B7F0 header round** (N1_TCP-1: CRightHandedSet.h's default GetRight needs `C3DVector::operator^`).
7. **0x00994D20 self respell:** vftable 0x0129A6B0 slot 7.
   - The landed self is a stand-in, `?ReadNullTerminatedWString@CDataInputStreamReader@@QAE?AVCWideString@@XZ`.
   - Ego_r proc 72 and FableWin proc 22 name it `?ReadNullTerminatedWString@CDataInputStream@@UAE?AVCWideString@@XZ`.
   - It needs a body port.

## Findings
- **N1_DIS-1 (gate hole).** Step 5's gained count (`awk '$1=="NEQ"'`, land_check.sh line 313) skips pk_all's `NEQ_AMBIG` lines, which pk_all
  writes when a symbol has two landed homes. Here it hides a changed kept copy: the unit's `??_GCDataStream` (catalog 19097, ahead of the
  homes, so the full link keeps it) now calls `??1CDataStream@@UAE@XZ` where HEAD 0x00993AF0's called `~CBaseClassNonCopyable`. No T3 line
  covers that caller-first copy yet (CENSUS_LINK CAUSES_NONHOME line 455 is the census line).
- **N1_DIS-2 (a ruling to ask).** The 8 `??0CDataStream@@QAE@XZ` copies are three bodies (18 B x5, 35 B in 0x00995DC0, 9 B in 0x00996EA0 /
  0x00996ED0). The respell turns their 8 loud LNK2005 lines into a silent link-order pick, the S2_SELFIX-5 pattern reached by a respell.
- **N1_DIS-3.** pk_all reads no-home pick-any copies as NOADDR and passes them without grading (item 7's tools patch).

## Landing
Independent of the other pending kits (no shared file).

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh N1_DIS \
      "land: the lib_data_stream unit at 0x00993B50 defines CDataStream() ahead of the memory-source ctor, and both take their PDB spellings ??0CDataInputStream@@QAE@PBEJJ@Z and ??0CDataStream@@IAE@XZ (PLAN3 kit N1_DIS)" \
      "PLAN3 N1 N1_DIS: 2 self respells (two PDBs; 0x00993AF0 an Option S thin row), 2 header opt-ins, 1 rewitness (multi-target 44 -> 44), 2 tracker moves to agree_pdb, 7 T3 lines."
