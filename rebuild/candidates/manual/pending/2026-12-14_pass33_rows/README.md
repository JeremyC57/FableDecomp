# Pass 33 rows: landing kits and reconciliation (2026-12-14)

The Codex pass 33 return (`../2026-12-14_codex_pass33_return/`) brought 128 rows: the union of `verify/BUCKETS.tsv` and
`UNMATCHED_ROWS.tsv`. All 100 UNMATCHED_ROWS lines are BUCKETS rows. This folder holds the four gated landing kits (all landed) for the rows that
pass every gate, the evidence for each row held, and `RECONCILE.tsv`. That file has one line per address of BUCKETS ∪ UNMATCHED_ROWS
(read at c93f6c2da2, before any kit booked), the four UNMATCHED_NOW orphans and the 35 manifest rows in neither list:
167 lines. No script from the Codex package was run; its files were read as evidence only.

## Kits (land in this order)
| Kit | Rows | Base it was gated on | Landed |
|---|---|---|---|
| `g01/` | 24 | c93f6c2da2 | landed 56dc425e6a (+ labels 0bda203336) |
| `g02/` | 22 | c93f6c2da2 + g01 | landed fe0a15508f |
| `g03/` | 17 | fe0a15508f | landed 203d03642c (kit commit 58f524a3d7): rows whose only LNK2005 HEAD already has (`g03/HEAD_DUPLICATES.tsv`) |
| `g04/` | 3 | fe0a15508f + g03 | landed 676471f08e (kit commit 8efe8249b0): two rows with a row-local duplicate definition removed, one `_$E4` row |

Each kit's `land_check.sh` applies the kit and runs every gate. It ends with `P33_<KIT>_GATES_PASS` and books the rows.
- Grade: strict headers + strict leaf, MATCH / RELOCATION_MATCH with test PASS; includers are regraded too.
- pk_all: no gained NEQ.
- vtgate2: OK, or the verdict recorded in `VT_ACCEPT.tsv`.
- Link: no new LNK2005 symbol in a real VC7.1 link against the landed definers.
- Tracker: moves == `EXPECTED_MOVES.tsv`.
- Booking: UNMATCHED_ROWS / UNMATCHED_NOW lines dropped, pass 32 RESERVED marked.
Each kit's README gives its numbers.
One tracker move was accepted as a decision rather than required: g04's 0x01223CB0 takes the per-TU self `_$E4`. That moves landed
0x01224C00 (also `_$E4`) from agree_unverified to standin, which is the convention for these selves (`g04/README.md`).

## RECONCILE.tsv
Columns: `address name sets state where evidence`. The name is the BUCKETS name (else UNMATCHED_ROWS / UNMATCHED_NOW / interior_rows.tsv).
| State | Lines | Meaning |
|---|---|---|
| landed | 71 | 66 kit rows (g01, g02, g03, g04) + 5 E_OPTION_S_HOLD rows already landed as Option S units (c9f8809a1a, 9ef4a61a93) |
| held | 57 | 52 gates, 4 C_IN_PLACE (in-place route, no kit built), 1 asm header (0x00ADE080, `obb/`) |
| interior | 38 | 35 interior rows (`rebuild/manifest/interior_rows.tsv`, owner 2026-12-09, counted through their parents) + 3 orphans inside 0x00419880 / 0x007FA230 / 0x00A43DF0 |
| not_landable | 1 | 0x0132D470, outside .text (`function_partition/ROW_NOT_START.tsv`) |

Completeness checks:
- manifest − catalog − BUCKETS is exactly the 35 interior rows. Each one's parent is a catalog row whose oracle extent contains the address.
- 128 + 4 + 35 = 167 distinct addresses.
- No held line has empty evidence.
- At HEAD 676471f08e (`postcheck`): every landed line has a catalog entry and an oracle line and is in neither UNMATCHED list.
  UNMATCHED_ROWS (49) equals the held lines that came from it. The 56 open RESERVED lines are all held rows. The four orphans are gone
  from UNMATCHED_NOW.
- Held-row measurements (grades, pk_all, vtgate2, links, tracker, owners) were taken at c93f6c2da2; `self_symbols.tsv` and the UNMATCHED
  lists are read there too.
- UNMATCHED_NOW at c93f6c2da2 has 239 lines. Besides the 100 pass 33 rows it holds 139 addresses outside BUCKETS ∪ UNMATCHED_ROWS. 135 of
  them are not pass 33 rows. The four orphans this task named (0x004199C0, 0x007FA26C, 0x00A43E30, 0x0132D470) are reconciled here,
  and g01 dropped them from UNMATCHED_NOW.

## Final state (2026-12-15, at 0669736397)

All kits up to g67 are landed (journal `docs/journal/2026-12/2026-12-15_pass33_rows_and_census.md`). `RECONCILE.tsv`: 156 landed,
22 held, 38 interior, 1 not code. Each held row carries its measured reason in column 6. g49 and g59 hold the findings of the two
last agents. g56 (0x00EB5D50) is parked: the respell gains two copies of the existing MovieBase destructor debt, and the 2026-11-24
rule covers new rows only. The delta census (`../2026-12-14_full_census/README.md`) measures 58,519 of 58,621 catalog rows landed.

## Landing update (2026-12-14, after g16)

The coordinator landed g10 (0x00BDC510, bfbf099067), g14 (c6a9ef971e), g20 (0x00BF4570 + ClipPatch owner port + gap 0x00BF5880,
fd8bc231a9), g15 (56763c696d) and g16 (bc11e1fa99). `RECONCILE.tsv` now reads 142 landed, 36 held, 38 interior, 1 not code. The
tables in the rest pass section below are as of dff6b70bd8. Two more agents work the open held rows in kits g40-g49 (link and vtable
rows) and g50-g59 (naming rows).

## Rest pass update (2026-12-14, kits g11-g16)
`RECONCILE.tsv` gives every address's state after the rest pass, as of dff6b70bd8 (g13 landed). It has 217 lines: the 167 above plus 50
census lines (`sets` CENSUS:* / NAME_FIX:*; `../2026-12-14_full_census/`). The state table above is the first reconcile's.
| State | Lines | Meaning |
|---|---|---|
| landed | 134 | 90 pass 33 rows (g01-g08, g13, g09 0x00ADE080 asm path, 5 Option S) + 44 census rows (g11 5 sweep-only flags, g12 39 EH funclets) |
| kit | 6 | staged and gated, not landed yet: g14 (2), g15 (3 census), g16 (0x00878A50 respell) |
| held | 38 | 32 gates, 2 in-place, 2 other agent's kits (0x00BDC510 g10, 0x00BF4570 g20), 2 census (0x0065A5BB, 0x007E2A60) |
| interior | 38 | unchanged |
| not_landable | 1 | 0x0132D470 |

| Kit | Rows | Gated on | Commit | State |
|---|---|---|---|---|
| `g11/` | 5 census sweep-only rows (CompilerFlags /Os) | HEAD of the day | 11bec0c85d | landed a64275de2e |
| `g12/` | 39 EH funclets 0x012114F4..0x01216E40 (Unwind@ name, proven offsets, `FUNCLET_PROOF.tsv`) | 11bec0c85d | 668cc4661f | landed 1d6e8d36cd |
| `g13/` | 0x00590F0B, 0x0094AB00, 0x00A74180, 0x00E01900, 0x0122A2F0 (8 owner ports) | d4bcd276d5 | 950530ea39 | landed dff6b70bd8 |
| `g14/` | 0x00745840, 0x009397E0 (6 owner ports) | d4bcd276d5 | 160b46546a | kit |
| `g15/` | census 0x00A7A5E0, 0x0088EDB0, 0x0088EDA0 (catalog indentation) | 160b46546a | 6ad4b9137c | kit |
| `g16/` | landed 0x00878A50 respelled to the PDB StatRegisterMode / InvertY (0x00879900's tracker blocker) | 160b46546a | f1a4b05c5c | kit |
No two of g14-g16 replace the same file.

Not landed after the rest pass. The evidence column of each line has the measurement.

Worked in the rest pass, not landable yet:
- 0x00879900: the real link found two more LNK2005 owners, 0x00879070 GetHeightParamForPostionWithPhi and GetLookDirectionFromParams.
  They need owner ports. g16 clears its tracker blocker. GAPS_HELD 0x0087A660 waits for it.
- 0x0070E2A0: its ~CCountedPointer<C3DSkeletalMorph> copies are 5-byte forwarders where retail has 44 bytes. Two spellings were
  tried and both failed, so it stopped by the loop rule. 0x005B9641 has the same copies.
- 0x00A7A0A0: BLOCKED by the 2026-12-08 advisor ruling (OR v XOR region id).
- BlockedNode 0x013D2D2C (in scope): measured, not respelled. Ego_d PUB32 (one PDB) spells it `@0` (private); the table binds
  `@2` (witness 0x012243D0). 53 landed sources and tests use the static: 13 on the public `FABLE_RETAIL_CNAVQUADTREE` block, 40
  with row-local models. They all bind `@2` through the one table line, so the respell is a wide binder change. It is recorded in
  `NAME_FIXES.tsv`.
- 0x00C16580: no original name exists for placeholder class CVtable012b2ab0 (7 landed files). A best-guess name must replace it first.
- census 0x0065A5BB: it passes only with the swept /EHsc, and it fails HEADER_POLICY under strict headers (10 row-local class
  models). It needs a re-author.

Re-measured only, no fix attempted (budget):
- 0x00446EF0: an owner port plus a 0x00447A40 respell.
- 0x005B9641
- 0x00509A20, 0x00605CE0: pk NEQ copies and owners.
- 0x00A7A8D0, 0x00A86B10: vtgate2 BAD. 0x00A86B10 first needs landed 0x00A86100 respelled from its stand-in to the PDB
  `?Sizeof@CPhysicsFacesSegmentLeaf@@MBEJXZ`, the same in-place form as g16. That is the obvious next kit.
- Tracker / naming: 0x00677970, 0x008E5880, 0x0078891D, 0x00A10390, 0x00C61D10, 0x00C64420, 0x00C6AD10, 0x00C72D00, 0x00C733D0,
  0x00CB2590.
- in-place 0x00C22A00
- The NAME_FIXES selves 0x008E52F0, 0x00EB5D50, 0x006FEE20, 0x006FF9A0: each is a binder change, not a name-only edit, and each unblocks only part of its held row (0x008E5880, 0x00677970, out-of-scope 0x00EB55D0).

Out of scope or on hold:
- the 13 compile-order rows (owner ruling: object mode)
- 0x00BDC510 / 0x00BF4570 (another agent's kits g10 / g20)
- census 0x007E2A60 (assert-typedef drift, on hold by the owner)

The 101 LIBRARY_UNPROVEN_LANE stubs have no byte mismatch (`../2026-12-14_full_census/LANDED_STATE.tsv`).

## Held rows by measured reason (a row can have several)
- pk_all NEQ (a gained NEQ copy at a table address, NF532-4): 0x00509A20, 0x005B9641, 0x00605CE0, 0x0070E2A0, 0x00A7A8D0, 0x00A86B10
- vtgate2 BAD (a slot binds another symbol than its landed row): 0x00A7A8D0, 0x00A86B10
- tracker regression (an address loses agreement; no agree -> split move is allowed): 0x00446EF0, 0x005B9641, 0x00605CE0, 0x00677970, 0x0078891D, 0x00879900, 0x008E5880, 0x00A10390, 0x00A7A0A0, 0x00C61D10, 0x00C64420, 0x00C6AD10, 0x00C72D00, 0x00C733D0, 0x00CB2590, 0x00D767F0, 0x00EB55D0, 0x00EE91E0
- NullString family (`?NullString@CScriptThing@@1...` v landed `@2`; open owner decision, HANDOFF 2026-12-14): 0x00E2EC30, 0x00F1EED0
- compile-order scaffolding (owner 2026-12-08: no new uses; own-Alloc-only variants DIFFER or the test fails to link): 0x00CF0D20, 0x00CF4EC0, 0x00CFBDF0, 0x00D9C680, 0x00DB1F00, 0x00DDD430, 0x00E20600, 0x00EB55D0, 0x00EE91E0
- owner ruling on compile-order residue (R-T1B13-1; owner 2026-11-24: waits for object mode): 0x00D0EE70, 0x00D0FE80, 0x00D109F0, 0x00E93EB0
- new LNK2005 against a strong landed owner that no landed row already duplicates (route R-LNK2005-HEADER): 0x00437D10, 0x00446EF0, 0x00509A20, 0x00590F0B, 0x00745840, 0x0089CE70, 0x009397E0, 0x0094AB00, 0x0099C1E0, 0x0099FB60, 0x00A74180, 0x00A7A0A0, 0x00A7A8D0, 0x00AFAE50, 0x00BAA870, 0x00BD3070, 0x00C461E0, 0x00CF0D20, 0x00CF4EC0, 0x00CFBDF0, 0x00DB1F00, 0x00E01900, 0x00E19560, 0x00EB55D0, 0x00EE91E0, 0x00EF9280, 0x0122A2F0
- row-side removal of the local body tried and DIFFERs: 0x00745840, 0x009397E0, 0x00A74180
- C_IN_PLACE rows (catalog rows whose Codex text matches; the route is an in-place respell / regrade, not a new row):
  0x00BDC510, 0x00BF4570, 0x00C16580 (its leaf is the placeholder class `CVtable012b2ab0`: needs a real name first), 0x00C22A00.
- Codex section 3 (failed landing checks of its naming units) stays open; no kit here touches it. The open items are:
  - 0x00447A40 / 0x00502170, which gained non-EQ copies.
  - The particle family under 0x004A1CB0: one owner each for PreparePrimitives, Insert and GetCurrentPos, plus the audits
    0x00AF08D0 v 0x00AEE560 and 0x00AF3FB0 v 0x00AED2F0. Row 0x004A1CB0 itself landed in g01 with every gate passed.
  - 0x013D2D2C / 0x005BBF9D, the BlockedNode static between 0x00A15140 and 0x012243D0, with 0x005BBFD6.
  - 0x00B90270 / 0x00826420, new bad vftable entries.
- 0x00ADE080 `C3DBoundingBox::InitialiseFromOBB`: `obb/README.md`. There were four bounded intrinsic trials; the best is
  DIFFER(2739v2735). The residue is register choice and scheduling, which ASM_RULES rule 2 says never qualifies. Held.

## Extent gaps of held rows (Codex section 7)
`GAPS_HELD.tsv` (the `GAPS.tsv` form) records the code after 0x00879900 (gap 0x0087A660, 352 B) and 0x00BF4570 (gap 0x00BF5880,
432 B). Add each one to `manifest-gaps.tsv` when its row lands. The landed kits already recorded theirs: g01 0x007FF470, 0x00986B20;
g02 0x00A694E0. 0x00D0FE80's follower 0x00D109F0 is itself a row, so it is not a gap.

## NAME_FIXES.tsv
These are four landed selves whose spelling the PDBs prove wrong. They surfaced as the tracker regressions of held rows:
- 0x008E52F0 and 0x00EB5D50: respelling them unblocks part of 0x008E5880 / 0x00EB55D0.
- 0x006FEE20 and 0x006FF9A0: the `...Retail` constructor classes of 0x00677970.
- 0x00C72A40 has no PDB name. Landed descriptive `CAudioSource::SetSourceProperty` v `CSalOpenALVoice::SetBuffer` in held
  0x00C72D00 is an open naming conflict, not a fix.
