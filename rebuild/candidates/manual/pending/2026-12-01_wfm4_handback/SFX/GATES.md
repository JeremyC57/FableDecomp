# wfm4 SFX gates (2026-12-02; no landing marker during any counted grade)

Re-taken after the wfr3 C02+C03 landing: vland (all rows, HEAD and new), tests, name_gate, pk_all (all four objects), the definer
link, the objeq sample, `apply_table --dry`, the tracker, the T3 grep and head/payload.json. Taken before that landing and still valid,
because the landing changed no unit source, test, header or census source (find -newer: 13 files, none of them these):
laymove, equiv_check, the llvm-nm census, the slot reads and `.drectve`. The re-compiled unit objects are symbol-for-symbol RAW_EQUAL
to the pre-landing ones (only the per-TU `?A0x` hash of the owner helper differs).

Scope: NEW 0x00881C90 and one run dir `UNITS/SFX` with two units: `00884b60` {0x00884B60} and `00881780` {0x00881780, 0x00883F10}
(the "DISP" pair below).
- Landing order: UNITS/SFX (apply its relabel.tsv, 0x00883F10, before any strict stage), then NEW.
- After the landing, the stale check showed the unit sources, tests and the header unchanged at HEAD, and both `head/payload.json`
  files equal to a fresh recheck.py payload.
- Every NEW grade below was taken with the DISP header overlay (`FABLE_HDR_OVERLAY`). The name_gate and tracker runs used a sandbox
  with both units applied (trk_sandbox25: unit sources, table changes, self line, relabel).

| gate | NEW 0x00881C90 | SFX 0x00884B60 | DISP 0x00881780 | DISP 0x00883F10 |
|---|---|---|---|---|
| vland non-strict | RELOCATION_MATCH PASS | HEAD RM PASS, new RM PASS | HEAD RM PASS, new RM PASS | HEAD RM PASS, new RM PASS |
| vland strict (HEADERS+LEAF+RELOCS) | RELOCATION_MATCH PASS | HEAD RM PASS, new RM PASS | HEAD **HEADER_POLICY**, new RM PASS (relabel applied) | HEAD LEAF_MISMATCH (no Leaf line), new RM PASS (relabel applied) |
| test | PASS (288 cases) | PASS (HEAD test) | PASS (new test, 45 cases, 2 mutations FAIL) | PASS (new test, 8 cases) |
| leaf HEAD v new | - | RAW_EQUAL 83 B; selection NoDuplicates -> Any | masked EQUAL 157 B; 2 relocation respells | RAW_EQUAL 88 B (vtable relocations respelled) |
| name_gate | HEAD FAIL (1) -> with units **PASS** | PASS -> PASS | FAIL (10) -> PASS | FAIL (8) -> PASS |
| purity (crawl/purity.py) | genuine (row and test) | genuine | genuine | genuine |
| `.drectve` | - | EQUAL | EQUAL | EQUAL |
| pk_all `--leaf` | 17 EQ, 4 EQ_AMBIG (one symbol, equal lengths), 94 NOADDR, 0 NEQ | 2 EQ, 15 NOADDR | 9 EQ, 38 NOADDR, 0 NEQ | 1 EQ, 6 NOADDR |
| laymove r3 | - | - | 7 lines SAME_OFFSET | 5 lines SAME_OFFSET |

Notes on the table:
- The new row's `# leaf` names its self. Leaf-referenced copies are all EQ: `_M_erase` 0x008834F0, `insert_unique` 0x00883FD0 and
  `map::operator[]` 0x00884C70 (y,y); `??F` 0x00882E50 and `_M_insert` 0x00883920 (reach y). `~CScreenFilterEntry` reads EQ at
  0x00884B60 (n,n). `--addrs` = evidence/pk_addrs.tsv.
- The DISP 0x00881780 pk was taken with the decrement size-body opt-in. Without it, `_M_decrement` is NEQ, 64 against 57 bytes, at
  0x004294E2. Its reach-y copies are all EQ: `_M_create_node` 0x00883F10, `insert_unique` 0x00883FD0, `_M_insert` 0x00883920,
  `??F` 0x00882E50.

## Definer link
- Expected counts were written first (UNITS/SFX/evidence/link/EXPECT.txt).
- ext2 = 97 HEAD objects:
  - every source naming the classes or reaching the header (90 census objects, minus the 3 unit rows);
  - plus the 10 landed definers of any symbol the four new objects define, from self_symbols / Leaf lines (definers.py).
- Results:
  - A2 (HEAD units + NEW): added 1, `??1CScreenFilterEntry` NEW v HEAD 00884b60. This is the V1 blocker, reproduced.
  - B2 (new units + NEW): **added 0**.
  - Control C2 (B2 + HEAD 00884b60.obj): added 1, as expected.
- The 4 duplicates in every set 0 are outside the unit (DEBT.tsv).

## Header (DISP)
- HEADERS_DISP.diff: +16 / -0, every line inside the new `#ifdef FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_DISPLACEMENT_ENTRY_CTOR`.
- Includer closure (hclosure.py): 38 rows. equiv_check HEAD v overlay: **0 / 38 differ**. The planted token (overlay plus one typedef)
  flags 38 / 38.
- Stratified objeq sample under the overlay, symcmp against the HEAD objects: every symbol RAW_EQUAL, none gained or lost.
  - 0x00881690 (FULL branch sibling): 52 symbols.
  - 0x00881A40 (SCREENFILTERENTRY branch): 56.
  - 0x0079D7E0 (CTCBulletTime): 103.
  - 0x008A9880 (ARGPASSER branch): 43.
  - 0x006B85D0 (interpolator): 5.
- No new header, so RHP37-3 does not apply.

## Table, census, tracker, T3
- TABLE_CHANGES (DISP; witnesses are run rows): 3 deletes and 1 add.
- HAND_TABLE_CHANGES: 1 rewitness, `??_ECStackEntry@@UAEPAXI@Z` -> 0x008808E0, witness 00883f10 -> 00880900. witness501s slots_obj
  shows 00880900 and 00882d00 still emit that slot.
- `apply_table --dry` after the landing: `{'delete': 3, 'add': 1}` misses 0; `{'rewitness': 1}` misses 0; multi-target 21 -> 21.
- SFX: its one witnessed line reproduces, so there are no changes.
- Old-spelling census (llvm-nm of all 90 census objects; any emitter must spell the class name, and the grep found every such
  source):
  - `_Buynode` and `CKeySet::insert`: only HEAD 00881780.
  - `??_7CDisplacementMonochromeEffectColourEntry@@6B@` and `?BuyNode@CRetailList_00883f10`: only HEAD 00883f10.
  - New spelling `_M_create_node@?$list<CDisplacement...>`: no HEAD emitter.
  - `??1CScreenFilterEntry` defined: only 00884b60.
- Tracker, sandbox HEAD v sandbox HEAD + units + NEW (post-landing tree): exactly the 3 EXPECTED_MOVES, **0 new splits**.
  - 0x00883F10 split_unknown -> agree_std.
  - 0x00883FD0 split_unknown -> agree_std.
  - 0x01277FF8 split_fixable -> agree_pdb.
  - Counts: agree_pdb 32,879 -> 32,880, agree_std 5,355 -> 5,357, split_fixable 3,639 -> 3,638, split_unknown 6,163 -> 6,161.
  - Three records change with equal status and count: 0x00881C90 (landed n -> y), 0x008808E0, 0x00884770.
  - The pre-landing run gave the same 3 moves against the base (base drift 0 then).
- T3:
  - nf374 line 2863 (0x00881780) is in UNITS/SFX/T3_PULL.tsv.
  - The new row's relocation targets have 4 lines: 570, 571, 2796, 2833. They are in NEW/T3_PULL.tsv; all pull_and_restore, none
    answered.
- No hash-keyed list names a unit address. `reloc_audit.tsv` is a snapshot, not a gate.
- No landed row `#include`s a unit row file.

## Not met / caveats
- DISP strict grade of 0x00881780 reads RELOC_IDENTITY until the 0x00883F10 relabel is applied: RELOC_NAME against the old catalog
  label `CRetailList_00883f10::BuyNode`. land_scripted's own recheck is non-strict (only option S rows get STRICT_LEAF), so the land
  stage passes either way.
- 0x006B85D0 warns RELOC_NAME on the PDB InsertScreenFilterEntry against the old 0x00881C90 label (F-WFM2P1-6). NEW/CATALOG.tsv
  clears it when the row lands.
