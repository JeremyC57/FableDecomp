# Plan 3 kit N1_RS: ReadString 0x00996BE0 and the five functions it inlines join the 0x00993B50 lib_data_stream unit

Staged and gated; nothing is landed. PLAN3 N1 round 10, work item 1. This closes the T3 line `n1_disf 0x00996BE0 unit membership`.

- **Route.** Unit membership: EXTRA_RULES "Same-object inlined member settled by unit membership" (2026-12-16) and the N1_DIS amendment.
  A further row joins when both PDBs put it in lib_data_stream.obj and every leaf stays EQ.
  - The coordinator approved the widening from 1 row to 8 before the build round.
  - The gate passed on the first build round. Before that, step 3b stopped twice on bookkeeping only (a RESIDUAL_OK line, and a tree that
    the first run had left dirty), and no build had run.
- **Rows.** 17 owners, every one an in-place landed row, and no new row:
  - the unit 0x00993B50;
  - its 8 existing Option S thin rows (N1_DIS), which only regrade;
  - 8 joiners that become Option S thin rows: 0x00993E00, 0x00993E50, 0x00996AF0, 0x00996B30, 0x00995E70, 0x00996BE0, 0x00996F00,
    0x009973C0.
- **No self respell.** Every leaf keeps its HEAD spelling. One callee binding changes: ReadString's call to 0x009964E0.

## Why 8 rows join, not 1 (the probe)
Retail ReadString (219 B, `ret 8`, no EH frame) inlines five lib_data_stream functions besides CDataStream() (proc 1):

| proc | function | joiner |
|---|---|---|
| 14 | `CDataOutputStream()` | 0x00993E00 |
| 16 | `WriteUBYTE` | 0x00993E50 |
| 92 | `CMemoryDataOutputStream()` | 0x00996AF0 |
| 93 | `~CMemoryDataOutputStream()` | 0x00996B30 |
| 94 | `PeekData` | 0x00995E70 |

- **They inline only because they share the TU.** Retail calls the memory stream's ctor, dtor and PeekData out of line from other objects
  (36 dtor callers, 44 PeekData callers), so they are not inline in the class. Proc 87 / proc 3 is the same pattern.
- **Each had its own landed row.** So the unit defines the five out of line, strong, and their rows become thin rows. Two pick-any deleting
  destructors become reached through the tables the unit now stores, so they become thin rows too:
  - `??_GCDataOutputStream` 0x00996F00 (Ego_r proc 115);
  - `??_GCMemoryDataOutputStream` 0x009973C0 (Ego_r proc 120).
- **The probe passed.** `$S/names12/p1/unit.cpp` was compiled at the catalog flags, which are empty for all 17 rows. `pk_all --addrs` graded
  all 17 functions of the unit object EQ against retail, ReadString's 219 bytes included.
- **Both-PDB membership.** Every joiner is in lib_data_stream.obj (`ghidra_out/egor_obj_functions.tsv`, `fablewin_obj_functions.tsv`):

| joiner | Ego_r Release proc | FableWin Debug proc |
|---|---|---|
| ReadString | 111 | 18 |
| CDataOutputStream() | 14 | 34 |
| WriteUBYTE | 16 | 38 |
| CMemoryDataOutputStream() | 92 | 108 |
| ~CMemoryDataOutputStream() | 93 | 110 |
| PeekData | 94 | 118 |
| `??_GCDataOutputStream` | 115 | 35 |
| `??_GCMemoryDataOutputStream` | 120 | 109 |

- **Source order follows Ego_r.** The unit defines the functions in Ego_r Release order (retail address order). Debug lists ReadString
  early, which is source order; Release emits it after the functions it inlines.
- **Neither `??_G` joiner was already a thin row.** Neither 0x00996F00 nor 0x009973C0 is a thin row of another parent (K02, N1_E1A/B/C,
  N1_DIS / N1_DISF: grep of every pending kit's OPTION_S.tsv, rows.txt and OWNERS.tsv), nor a TWO_HOMES entry
  (CENSUS_LINK/TWO_HOMES_TRIAGE.tsv). N1_DISF changed 0x00996F00 in place, declaration-only, and it is landed.
  - No thin-row parent is ported, so the N1_TCP0 rule does not apply.

## Rows
| row | leaf (unchanged) | bytes | change |
|---|---|---|---|
| 0x00993B50 (the unit) | `??0CDataInputStream@@QAE@PBEJJ@Z` | 49 | defines procs 14, 16, 92, 93, 94 and 111 in addition to N1_DIS's six |
| 0x00993AF0 / 0x00993B10 / 0x00993B20 / 0x00996EA0 / 0x00996ED0 / 0x00995DC0 / 0x00995DF0 / 0x00997240 | as N1_DIS | 18 / 11 / 35 / 36 / 36 / 44 / 52 / 73 | none (regrade: the unit's object changes) |
| 0x00993E00 | `??0CDataOutputStream@@QAE@XZ` | 33 | row-local model -> thin row |
| 0x00993E50 | `?WriteUBYTE@CDataOutputStream@@QAEXE@Z` | 15 | pick-any form (NF535-1 inline_depth(0) helper) -> thin row; the unit's definition is strong, as retail's TU is |
| 0x00996AF0 | `??0CMemoryDataOutputStream@@QAE@XZ` | 53 | row-local model -> thin row; bare `// Leaf:` line completed |
| 0x00996B30 | `??1CMemoryDataOutputStream@@UAE@XZ` | 47 | row-local model -> thin row |
| 0x00995E70 | `?PeekData@CMemoryDataOutputStream@@QBEPBXXZ` | 15 | row-local model -> thin row |
| 0x00996BE0 | `?ReadString@CDataInputStream@@QAE?AVCCharString@@K@Z` | 219 | row-local model -> thin row; bare `// Leaf: ReadString` line completed; the 0x009964E0 callee now binds the PDB `?CopyTo@CDataInputStream@@QAEXAAVCDataOutputStream@@K@Z` (Ego_r proc 105) instead of the made-up `?ReadWithChunking@CDataInputStream@@...` |
| 0x00996F00 | `??_GCDataOutputStream@@UAEPAXI@Z` | 46 | the never-called `MakeStream_00996f00` (`new CDataOutputStream`) retires -> thin row |
| 0x009973C0 | `??_GCMemoryDataOutputStream@@UAEPAXI@Z` | 68 | row-local model -> thin row |

- **Tests are unchanged.** All 17 are self-contained behaviour tests that link no row object, and all 17 PASS at the regrade.

## Shared header opt-in: engine/CDataOutputStream.h (guarded, declaration only, no layout change)
- **The opt-in.** `FABLE_RETAIL_CDATAOUTPUTSTREAM_CTOR` declares `CDataOutputStream();` (0x00993E00) and drops the out-of-line
  `virtual ~CDataOutputStream();`, so the destructor is implicit. Only the unit defines it.
- **Evidence that retail's destructor is implicit:**
  - **Retail bytes.** ReadString 0x00996BE0, ~CMemoryDataOutputStream 0x00996B30, `??_GCMemoryDataOutputStream` 0x009973C0 and
    `??_GCDataOutputStream` 0x00996F00 store no 0x0129A6E0 on destruction. They go straight from ~CCharString (NewLine) to the
    0x0129A69C store of the inline ~CDataStream.
  - **A user-declared destructor would differ.** A user-declared destructor, even an empty inline one, stores its vptr: ~CDataStream
    does exactly that.
  - **Ego_r.** No `??1CDataOutputStream` in Ego_r.pdb (`egor_obj_functions.tsv`: 0 lines).
  - **Ego_d.** `egod_carved_names.tsv` has 0 lines for it.
  - **FableWin.pdb.** It lists `??1CDataOutputStream@@UAE@XZ` as Debug lib_data_stream.obj proc 36 (75 B), directly after the ctor
    (34) and the `??_G` (35). That is the first-use emission slot of a Debug compiler-generated destructor, behind the `??_G` that
    references it. FableWin names it but cannot say whether it is user-written.
  - So two sources are positive (retail bytes, Ego_r absence) and one is neutral (FableWin).
- **No home exists for it at HEAD.** `??1CDataOutputStream@@UAE@XZ` appears in:
  - self_symbols.tsv: 0 lines;
  - reloc_bindings.tsv, nohome_copies.tsv, descriptive_names.tsv: 0;
  - the census cache, `$S/census/cache` (59,333 entries): 0 binders;
  - `$S/orphan_cache`: 0 entries.
  So no landed row or table line is its home and no identity T3 line is needed. The unit emits an unreferenced pick-any 25-byte copy.
  Step 5 lists it as `listed: unbooked, unreached`, as expected. Retail keeps no body for it, because every use is inlined.
- **Asserts pinned.** The header's four `FABLE_STATIC_ASSERT`s are pinned to their HEAD lines with `FABLE_STATIC_ASSERT_AT` (55, 97, 98,
  99) before the lines were added.
- **4b: 2,761 includers through 100 headers; 1 differs, 0x00993B50, a kit row ("kit rows only: yes").**
  - Every other landed includer of CDataOutputStream.h, direct or through engine/CDefString.h, CBufferedFileDataOutputStream.h,
    CPersistTraits.h, CPersistContext.h, CMemoryDataOutputStream.h and the others, has exact equivalent text without the opt-in. So each
    compiles to the same object.
  - The list is `logs/INCLUDERS_4b.txt`; the one differing file is in `logs/EQUIV.tsv`.
- **Exit.** T3_ADD `n1_rs 0x00993E00 header default`: the opt-in is the retail-true branch. Flip the default once every includer of the
  retail branch is checked, then retire the opt-in.
- **Overlap: none.** No other pending kit's FILES.tsv or KIT.tsv lists CDataOutputStream.h, CMemoryDataOutputStream.h,
  CDataInputStream.h, CArray.h or any of the 17 addresses. N1_DIS and N1_DISF are landed (a6167a3eb1, 03073c7117).
- **The other opt-ins are existing nested ones.** The unit also turns on FABLE_RETAIL_CDATAOUTPUTSTREAM, _WRITEUBYTE,
  FABLE_RETAIL_CMEMORYDATAOUTPUTSTREAM, FABLE_RETAIL_CDATAINPUTSTREAM_READSTRING, _COPYTO and FABLE_RETAIL_CCHARSTRING. The 9 N1_DIS
  leaves stay LEAFEQ.

## Tables
- **reloc_bindings.tsv: 1 delete.** `?ReadWithChunking@CDataInputStream@@QAEXAAVCDataOutputStream@@K@Z 009964e0 00996be0`.
  - Its only binder was 0x00996BE0, which now binds `?CopyTo@CDataInputStream@@QAEXAAVCDataOutputStream@@K@Z`; that line already exists,
    with witness 0x00AE3C30.
  - Step 3d: 0 landed objects define or reference the removed symbol.
  - Step 3b: the residual text hits are the stand-in class `CDataInputStreamReader` (0x009964E0 and its test) and a comment
    (0x009CD330), RESIDUAL_OK.tsv.
- **Multi-target: 44 before, 44 after.**
- **self_symbols.tsv.**
  - 12 lines replaced in place, all with the same spelling: the 9 N1_DIS rows and 0x00993E50 / 0x00996AF0 / 0x00996BE0.
  - 5 lines added, for joiners that had no self line: 0x00993E00, 0x00996B30, 0x00995E70, 0x00996F00, 0x009973C0.
  - **Step 3c: 1,027 -> 1,027, widened or new 0.**
- **nohome_copies.tsv: no bookings** (NOHOME_BOOK.tsv is empty).
  - After this kit no landed object emits `??0CDataStream@@QAE@XZ`. The unit declares the protected `??0CDataStream@@IAE@XZ`, and the
    unit object emits no QAE copy (pk_all listing).
  - So the booking `??0CDataStream@@QAE@XZ emitter:00996be0` (N1_DIS) is stale but never consulted, and steps 3n and 5 did not stop on
    it. **The coordinator strikes it by hand after landing** (step 3n cannot delete).
  - The T3 line `n1_disf 0x00996BE0 unit membership` is closed by this kit. Its strike, and the `n1_dis 0x00993AF0 no-home copy`
    line's "strike that booking when 0x00996BE0 joins" clause, go to the coordinator.

## Tracker: 0 moves == EXPECTED_MOVES (empty)
All 17 addresses keep their HEAD status:
- 15 are agree_pdb.
- 0x00996AF0 and 0x00996B30 stay split_fixable through the X_00a99840 / X_00a9ba70 stand-in binders (T3 nf289 / nf311).
- No address gains a spelling.
- 0x009964E0 (split_fixable) loses the `?ReadWithChunking@CDataInputStream@@...` spelling witnessed by 0x00996BE0 and stays split_fixable
  (T3_ADD `n1_rs 0x009964E0`).

| tracker move | count |
|---|---|
| per kit (N1_RS) | 0 |

## Gates (`logs/land_check.log`, gated on origin tip 12f6a614a3, `logs/GATED_AT.txt`)
| gate | result |
|---|---|
| header policy | 9 staged sources, 0 gained warnings, 0 notes |
| new rows | none (catalog 0, manifest 0, oracle 0, bounds 0) |
| 3 tables | 1 delete, misses 0; multi-target 44 -> 44 |
| 3c one name, one address | 1,027 -> 1,027, widened or new 0 |
| 3n no-home bookings | 0 added |
| 3d orphans | 1 symbol loses its last address; 2 candidate objects; 0 not cleared |
| 3b residual census | 0 left (RESIDUAL_OK.tsv: 1 line) |
| 4 regrade | 17 / 17 MATCH or RELOCATION_MATCH with PASS (strict headers + strict leaf) |
| 4b header equivalence | 2,761 includers, 1 differs (kit rows only) |
| 5 pk_all | EQ 272, NOADDR 357, NEQ 0 (NEQ_AMBIG included); debt copies changed 0; no-home copies gained: 0 stopping, 285 listed |
| 6 vtgate2 | 17 objects, all as recorded in VT_ACCEPT.tsv (`logs/vt_*.expected`) |
| 6b strong definitions | 0 clashes; 5 new selves, 51 candidate objects, 0 define them |
| 7 / 7b link | in-place kit (no row link); owner link of the 17 new owner objects: rc=0 |
| 7d LEAFEQ | 17 / 17 PASS (0x00996BE0 with the CopyTo map line) |
| 8 tracker | moves 0 == expected 0; 0 addresses gain a spelling |
| 8b T3 | 2 lines added |

- **vtgate2.** The unit's verdict is N1_DIS's BAD lines unchanged plus two OK tables:
  - the BAD lines are slots 2 / 4 / 7 of 0x0129A6B0 and 2 / 4 / 7 / 10 of 0x0129A758, where the landed selves are stand-ins (T3 nf318 /
    nf321, n1_dis 0x00994D20, 0x00996990);
  - the OK tables are `??_7CDataOutputStream@@6B@` 0x0129A6E0 (5 slots) and `??_7CMemoryDataOutputStream@@6B@` 0x0129A788 (5 slots).
- **LNK2005, kept apart from LNK1169.**
  - The new owner link has LNK2005 0 and LNK1169 0.
  - The HEAD owner link has LNK2005 58 and LNK1169 0. Those are the Option S artifact: 17 objects of one unit linked together, GOTCHAS
    2026-11-24 Option S line. They are not real clashes.
  - LNK2005 symbols or definers gained: 0.
  - The kit removes the HEAD pick-any WriteUBYTE pair: 0x00993E50 and 0x00996BE0 both emitted it, and the unit is now its one strong
    definer.
- **N1_TOOLS3 lines.**
  - Step 5: NEQ 0 (NEQ_AMBIG counted), debt copies changed 0.
  - 285 gained pick-any copies with no table home, all unreached and listed. They are STLport / boost / CArray helpers and the 25-byte
    `??1CDataOutputStream@@UAE@XZ` (`logs/NOHOME_gained.txt`).
  - 0 stopping.
  - Each joiner's object also grades the existing `?GetPosition@CDataInputStream@@UBEKXZ addr:00405fa0` booking EQ.
  - Step 3d: 0 uncleared.
- **Rows at or above 0x00840000: 17 / 17** (all at 0x00993AF0..0x009973C0).

## T3 lines
- **Fixed by this kit** (grep of every row address in T3_PORT_QUEUE.tsv):
  - `n1_disf 0x00996BE0 unit membership`: closed, strike requested.
  - `n1_dis 0x00993AF0 no-home copy`: its booking clause is now satisfied, so the coordinator rewords or strikes it.
  - The other hits are unrelated, kept: `nf289 0x00996af0` and `nf311 0x00996B30` (the X_ Methods stand-in binders).
- **Added (T3_ADD.tsv):**
  - `n1_rs 0x009964E0 self respell`: the made-up self `?ReadWithChunking@CDataInputStreamReader@@...` -> PDB
    `?CopyTo@CDataInputStream@@QAEXAAVCDataOutputStream@@K@Z`. A class change on another row; likely a thin row of this unit.
  - `n1_rs 0x00993E00 header default`: flip FABLE_RETAIL_CDATAOUTPUTSTREAM_CTOR to the default.

## Findings
- **0x009964E0's self is a stand-in.** Ego_r has no ReadWithChunking anywhere. 0x009964E0 is Ego_r lib_data_stream.obj proc 105
  `?CopyTo@CDataInputStream@@QAEXAAVCDataOutputStream@@K@Z` (236 B), which the table already binds (witness 0x00AE3C30).
- **Out-of-line source order is not enough.** VC7.1 /O2 inlines an out-of-line same-TU function into a caller whose source comes before
  it (Debug proc 18, ReadString, inlines Debug procs 34 / 38 / 108 / 110 / 118), and emits the caller after its inlinees (Release proc
  111). So an inlined callee being defined later in source does not rule out a same-TU unit.

## Landing block
Queue subject: `land: ReadString and the five lib_data_stream functions it inlines join the 0x00993B50 unit as thin rows, with the two deleting destructors the unit now emits (PLAN3 kit N1_RS)`

Body:
> 0x00996BE0 CDataInputStream::ReadString inlines CDataOutputStream(), WriteUBYTE, CMemoryDataOutputStream(), its destructor and PeekData
> (Ego_r lib_data_stream.obj procs 14 / 16 / 92 / 93 / 94), so the unit defines them out of line in proc order. Their rows (0x00993E00,
> 0x00993E50, 0x00996AF0, 0x00996B30, 0x00995E70), ReadString itself, and the two pick-any deleting destructors the unit then emits
> (0x00996F00, 0x009973C0) become Option S thin rows. The guarded engine/CDataOutputStream.h opt-in FABLE_RETAIL_CDATAOUTPUTSTREAM_CTOR
> declares the ctor and leaves the retail destructor implicit. Every leaf keeps its spelling and is LEAFEQ to HEAD. ReadString's call to
> 0x009964E0 now binds the PDB CopyTo, and the stale ReadWithChunking table line is deleted. Tracker moves 0; 3c 1,027 -> 1,027; multi-target
> 44 -> 44; LNK2005 gained 0. After landing, strike the nohome_copies line ??0CDataStream@@QAE@XZ emitter:00996be0 and the T3 line
> n1_disf 0x00996BE0.
