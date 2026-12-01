# WFB1P2 — wfb1 POOL_2 (12 baked_address rows) — 2026-12-01

Verdicts (VERDICTS.tsv; every row probed, probe lines + relocation targets in evidence/probes.txt): **ported 2 / header_lane 7 / held 3**.

- ported (batches/B2, 2 units, each its own unit, kind `-`): 0x005DF8E0, 0x00864600
- header_lane (each overlay-proven, exact header text under ov/): 0x00413480 + 0x00413780 (F-B1P2-1), 0x00B495A0 / 0x0122AD00 / 0x0122AD20
  (F-B1P2-2, one opt-in), 0x00BFD420 (F-B1P2-3), 0x00CD3F40 (F-B1P2-4)
- held: 0x00C3D7B0 (port ready; no PDB vftable spelling: RN-B1P2-1), 0x00C16580 (no identity: RN-B1P2-2), 0x009F5DE9 (catch funclet already
  covered by its landed parent: retire the row, F-B1P2-7)

Every one of the 11 drafts grades RELOCATION_MATCH + test PASS, and purity grades each new source `genuine` with no baked address
(evidence/purity_all_rows.tsv: before `baked_address` for all 12; rule = tools/landed_metrics.py: classify, baked_string_addresses,
baked_symbol_names, baked_data_addresses).

## 0x00413480: pulled from B2 before hand-back
It first sat in B2 with `inline CConsoleInputBase::~CConsoleInputBase() { }` defined in the row (the header declares the destructor
without a body). That is the brief's "inline body" case, the same call I made for 0x00B495A0, and F-B1P2-1 moves the body into the header
anyway, so the row is header_lane: the body is now an add-only opt-in in the overlay (ov/convar/engine/CConsoleCommandBase.h), the draft
and its edited test are in drafts/, and both grade RELOCATION_MATCH + PASS (probes c3 / c4). Its 3-row gate results (5 of 5 vtable slots =
retail, relocation delta = one gained DIR32 at +0x8 to 0x0122E5B0, dry-run move rtti_identified -> agree_pdb) are quoted in F-B1P2-1 as
what to expect, not as B2 evidence. After the pull every B2 gate below was re-run for the 2 rows (B2 evidence was cleared and rebuilt).

## Run dir batches/B2 (land_scripted)
No header change (no includers to regrade). orig/ sources and tests are cmp-equal to the repo files at hand-back; head/payload.json is
recheck.py's read of the repo for the 2 rows. RESULTS.tsv verdict column = ACCEPT. Two edited tests in tests/ (the HEAD tests are standalone
models of the stand-ins that type the same addresses; the new ones model the new form on the engine headers and keep each PassPattern).

Gates (evidence under batches/B2/evidence/):
- vland --recheck-landed HEAD v new (runpair481; vland_head.txt / vland_new.txt): RELOCATION_MATCH + PASS on both sides, both rows.
- strict r449d HEAD v new (strict_*.txt): 005df8e0 HEADER_POLICY -> RELOCATION_MATCH; 00864600 RELOCATION_MATCH both sides. Never worse.
- **Leaf (the wfb1 form of "raw-equal"; relocdelta/<addr>.txt, tools/relocdelta.py):** sizes equal, bytes MASKED_EQUAL, relocations HEAD + exactly
  one, and every raw difference lies inside that one gained DIR32 field:
  - 005df8e0: +0x17 `??_7CAnimComponentStrikeSpeedMultiplier@@6B@` -> 0x01255800 (1 -> 2 relocations)
  - 00864600: +0x5 `?IsAwareOfThing@CTCPerceiveThing@@QBE_NXZ` -> 0x00643B3B (1 -> 2); its other relocation is renamed (h_00864600 ->
    the anonymous-namespace IsAwareOfThingImplementation, target 0x00864250 on both sides)
  Targets: callee/<addr>_new.tsv (nf.py xr) and callee_abs.txt (each new symbol is the target's SELF or TABLE; the `?A0x` callee reads
  NOT_BOUND only because calleeabs compares the raw hash: the hash-merged pair is tabled under 0x00864D00 / 0x008645E0).
- objgate is not ALL_EQ by design (SUMMARY.txt: LEAF RAW_DIFF, RELOC_OFFSETS_DIFF = the gained relocation; DRECTVE_EQUAL both). Symbol diffs
  in syms/<addr>_diff.txt: each row loses its stand-in self and gains its PDB self; 005df8e0 gains the vtable set below.
- **Vtables the new 005df8e0 object defines, slots against retail (witness501s slots_obj + derive; slots/PAIRS_new.tsv):**
  - `??_7CAnimComponentStrikeSpeedMultiplier@@6B@` (0x01255800): 9 of 9 slot targets = retail, and the (symbol, target) list per slot is
    identical to the one the LANDED 0x005DD670 object emits (slots/control_005dd670.txt: SLOT_SYMBOL_TARGET_LISTS_IDENTICAL). Slot 4 is the
    row itself, so 0x005DD670's `missing / other_spelling` slot-4 pair becomes a self pair. Slots 0 and 5 point at rows with another self
    (0x005E0010 landed as ??_GCIVCountedPointeeBase, 0x005DB470 a free Clone stand-in): those two slot pairs are NOT tabled (R527-1,
    DEBT.tsv, F-B1P2-8); slot 6 (TransferBinaryIn, the target's PDB self) is the one add in TABLE_CHANGES.
  - `??_7CIVCountedPointeeBase@@6B@`: 2 of 2 (both tabled under other witnesses). `??_7CAnimComponentBase@@6B@` has no retail address in the table.
  - No NEQ vtable and no NEQ copy of a landed function: pk_all --leaf on both new objects reads 0 NEQ (pk/pk_n_*.txt; HEAD 0 too). Gained
    pick-any copies of 005df8e0 are all `leafref n, reach n`: ??_GCIVCountedPointeeBase EQ at its tabled addresses,
    ??_GCAnimComponentStrikeSpeedMultiplier EQ at its retail slot address 0x005E0010 (pk_n_005df8e0_addrs.txt, --addrs), the ??0 / ??1 /
    ??_GCAnimComponentBase copies NOADDR. 00864600 gains nothing.
- name_gate HEAD v new (name_gate/): 005df8e0 FAIL(3) -> PASS, 00864600 FAIL(4) -> FAIL(1). The one line left is the 0x00864250 callee:
  the gate compares the raw `?A0x` hash of its own build path. Control: the gate on the LANDED twin 0x008645E0 shows the same line on
  0x00864250 (name_gate/control_008645e0.txt), so it is like for like; the dry run closes that target.
- laymove r3 (layout/laymove.tsv, 3 lines, all numeric): SAME_OFFSET for 005df8e0 field4 -> IVRefCount 4, field8 ->
  AnimationSpeedMultiplier 8, sizeof 12 = 12. 00864600's HEAD has no class model (void*), so it has no layout line.
- definer link with a planted control (link_B2.txt; expectation written first in link_B2_expected.txt; link_B2_finding.txt): stated 2 / 2,
  got 3 / 3. The plant (old self / new self) and the landed-v-landed ?IsAwareOfThing@NCreatureAI duplicate (0x008645E0 v 0x00864250) are as
  stated; the third is that same symbol once more, from the control 0x00864D00 I added for this run (its TU carries the wrapper too).
  Identical on both sides, no unit row involved: 0 duplicates over HEAD. The new set resolves ?Alloc@CAnimComponentStrikeSpeedMultiplier
  (unresolved at HEAD); ?IsAwareOfThing@CTCPerceiveThing@@QBE_NXZ stays unresolved because the landed 0x00643B3B defines it under a stand-in
  class (as for the landed binder 0x00864700).
- table re-derive (rederive.txt) and apply_table --dry (apply_table_dry.txt): delete 1, add 1, misses 0, multi-target 21 -> 21. The two baked
  targets need NO add: each new (symbol, target) pair is already tabled under another witness (NF517): (??_7CAnimComponentStrikeSpeedMultiplier@@6B@,
  01255800) under 0x005DD670, (?IsAwareOfThing@CTCPerceiveThing@@QBE_NXZ, 00643b3b) under 0x00864700. Both are PDB spellings
  (evidence/pdb_sets.txt). The callee's table line is deleted, not replaced: the anonymous-namespace hash depends on the build path
  (vland 0x237302df, name_gate 0xcdf975c2), and the hash-merged PDB pair is already tabled. HAND_TABLE_CHANGES: header only.
- census (census.txt, sources only): no other landed source uses CAnimComponentStrikeSpeedMultiplier_Alloc, fn_00864600 or h_00864600, and
  no table line binds them except the deleted one. New selfs: the two other sources naming IsAwareOfThingMoreGenerous do so in comments
  (llvm-nm on their objects: no such symbol); nothing else defines Alloc. The stand-in ?IsAICreatureAwareOfMoreGenerous_00864600@@..
  (witness 0x007F6DF0, target 0x00864600) is not touched.
- tracker dry run (trk_sandbox25 against a same-tree base; tracker/trkdiff_B2.txt, tracker/run_B2.txt; REPO_STABLE stamp equal across both
  runs): agree_pdb 32,802 -> 32,804 (the base is the tree as it stood at my run; the brief's 32,798 is older). Moves, derived from the dry
  run: 0x005DF8E0 rtti_identified -> agree_pdb, 0x00864250 split_fixable -> agree_pdb, 0x00864600 split_unknown -> split_fixable (2
  spellings before and after: the stand-in self becomes the PDB self, a narrowing, R513-2). 0 new splits. 0x005DBEE0 gains a witness
  (agree_pdb, unchanged). The two baked targets are unchanged (0x01255800 agree_pdb, 0x00643B3B split_fixable).
- T3 (T3_PULL.tsv, evidence/T3_SCAN.txt): close nf324 0x005DF8E0 and nf311 0x00864250; pull_and_restore `baked_address 0x00864600
  0x009F5DE9` (restore for 0x009F5DE9 alone). The queue lost a line during my run, so match by tag + address, not by line number.
- names: every new self, callee and table symbol is in a PDB set (evidence/pdb_sets.txt): Alloc, IsAwareOfThingMoreGenerous, IsAwareOfThing,
  TransferBinaryIn in Ego_r + FableWin; ??_7CAnimComponentStrikeSpeedMultiplier@@6B@ in Ego_d only (one PDB). No descriptive name
  (DESCRIPTIVE.tsv empty). relabel.tsv / CATALOG.tsv: 0x00864600 module + name.

## Things the coordinator should know
- **00864600** is defined inside `namespace NCreatureAI { }` because engine/NCreatureAI.h has no declaration of it; a later header
  declaration is compatible with the row as written (F-B1P2-10, optional). The landed 0x00864700 does the same for IsAwareOfThingIndirectly.
- **header_lane rows are proven, not landed:** each draft compiles only with its overlay (FABLE_HDR_OVERLAY=ov/<name>, new side only). The
  heap opt-in's constructor needs FABLE_FORCEINLINE (control h2: plain inline grades 0x012246E0 DIFFER 24 v 72; forced, RELOCATION_MATCH).
  Only probe gates (vland parity + test, purity, relocation targets) were run for the 10 rows not in B2.
- **0x0122AD00 / 0x0122AD20 are the second half of the landed initializer rows' TUs** (0x012246E0 / 0x01224730): the initializer's +0x37
  relocation (the atexit argument) resolves to them (evidence/probes.txt, xrstatic). They need Option S units with those rows, and a leaf
  that is a static symbol (`_$E2`), which nf.py xr cannot read (tools/xrstatic.py does). The heap opt-in also serves the four sibling
  rows in POOL_3 / POOL_4 by shape (F-B1P2-2), which I did not draft.
- **0x009F5DE9 cannot be fixed in source.** Its only honest fix is retiring the row.
- tools/: WN2A's kit with the folder path changed, plus relocdelta.py, xrstatic.py and job_trk2.sh (new). No shared tool was edited
  (tools/PATCHES/README.txt). work/rec/*_rec.json are the tracker record dumps (not in the hand-back). Lock owner WFB1P2; locks released
  (LOCKS.txt).
