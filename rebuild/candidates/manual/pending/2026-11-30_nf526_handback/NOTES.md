# NF526 notes (2026-11-30)

Folder: /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF526 (A below). Lock owner NF526.
Tools: NF524's tools/ + tracker/ + hp18tools/ copied (agentNF524 -> agentNF526, NF524 -> NF526); HP30's tools/ copied to hptools/ (paths
-> agentNF526/hptools, W501_OWNER=NF526, NF526_TOKEN_). New: tools/gen526.py (item 1 row generator), probeall526.sh, gsrc526.sh, slotcmp526.py,
gained526.py, job_o1.sh / job_g1.sh / job_g2.sh / job_h.sh / job_trk526.sh / job_e2.sh.

## HEAD
Brief: 52361dc093. At orientation the ref read 1bfd0b2c6e; the coordinator's "HEAD moved" named 612dcb5e1f (HP30 landed); later reads
f8b6cb5178 and d092006618. Between my base tracker (612dcb5e1f) and the last read only rebuild/COVERAGE.*, landed_metrics.json,
COORDINATION_CLAIMS.tsv and naming/HEADER_QUEUE.tsv changed (find -newer); oracles, sources and headers unchanged; base1 / u1 both REPO_STABLE.
orig/ files equal the repo at d092006618 (8 of 8 rows; cmp). apply_table --dry ran at f8b6cb5178 (same table bytes).

## Departures (recorded)
- One `pgrep -f run_trk` (a read; the brief forbids pgrep -f). Not repeated; jobs checked with done files / kill -0 since.
- No git, no rm, no sleep; every grade under timeout 900; one heavy job at a time.

## Item 1: HP30's 41 new "yes" pairs. Yield in ITEM1_YIELD.tsv (bucket, emitter ??_G copy, disposition)
- Probe (tools/gen526.py: screen config + `delete new T` / `p->T::~T()` anonymous-namespace harness; probe524 = cc.py + pk `# leaf`):
  - probe_pass 8: 0x0046EF6B, 0x0046F483, 0x0046F760, 0x00477943, 0x00478512, 0x004E0D62, 0x0087FEA0, 0x009AC870 (witness501s grade_src
    RELOCATION_MATCH each);
  - abstract_on_screen_config 14 (C2259: the overrides sit under opt-ins the screen's minimal config leaves off);
  - no_vftable_emission 15 (only an out-of-line user ctor: `delete new` impossible; `p->T::~T()` emits ??1 but VC7.1 elides the vfptr store,
    so no ??_7 / ??_G): RULINGS_NEEDED NF526-1;
  - leaf_differs 3 (0x004E2D89, 0x007B3E50, 0x00B98A10 on the screen config);
  - false_pair 1 (0x00834CC0: slot 0 is operator(); FOLLOWUPS).
- Of the 8: 0x004E0D62 HELD (link +2), 0x009AC870 HELD (leaf-referenced NEQ ??1), 0x0087FEA0 HELD (2 v 5 slots, NEQ ??_GCEventBase copy):
  HOLDS.tsv. **5 gated in batches/A1.**
- Emitter probe (advisor; job_e2.sh, evidence/emitter/SUMMARY.txt): HEAD object of each remaining pair's vftable emitter, pk --addrs with every
  ??_G<T> mapped to its row: EQ 21, NEQ 9, unread 2. **This says little about the engine headers**: split by whether the emitter source includes
  engine/<T>.h (evidence/emitter/EMITTER_HEADER.tsv): header + EQ 3, header + unread 1, row-local + EQ 18, row-local + NEQ 9, row-local + unread 1.
  An EQ / NEQ in a row-local emitter proves that model only; the 9 NEQ are NOT header-queue evidence. A1's own emitters are row-local abstract
  models too (slots 18-20 __purecall), so the A1 rows were built on the headers, not on emitter preambles.

## Batch A1 (5 rows, each its own unit): GATED, ready
- Rows (batches/A1/rows): `#define` screen macros, `#include "engine/<T>.h"`, HEAD `#pragma optimize("s", on)` after the includes (F519-3),
  anonymous-namespace `delete new T` harness (HP29 0x004A9710 form). No header edit. Names: each ??_G in one PDB set (used as proven), each
  ??_E slot spelling in another; DESCRIPTIVE.tsv empty.
- Tests: three HEAD tests (0x0046EF6B / 0x0046F483 / 0x0046F760) link against the row's stand-in symbol, so vland new read LINK_FAIL with them;
  batches/A1/rows/<a>_test.cpp (where apply_rows.py reads replaced tests) ships self-contained replacements (same PassPattern): vland new RELOCATION_MATCH PASS. RULINGS_NEEDED NF526-2.
- grade_src RELOCATION_MATCH 28 B each; **leaf raw-equal HEAD v new** (objcmp, 5/5). Strict vland (root_head both): 0x0046F483 HEADER_POLICY ->
  RELOCATION_MATCH PASS, the rest PASS -> PASS; WARN 2/1/3/2/2 -> 1/1/1/1/1, the remaining WARN is STANDIN_LEAF from the catalog label
  `scalar_deleting_destructor'; batches/A1/CATALOG.tsv relabels it (not in the tracker run; name only).
- objcmp: strong DEF change = the stand-in gone; gained pick-any ??_G / ??_7 / ??0T (+ ??0C2DVector, ??0CRGBColour) and the strong harness (?A0x).
- pk_all --leaf --addrs (evidence/pk): 0 NEQ; ??0CRGBColour EQ 0x004048E0; the rest NOADDR, leaf n reach n.
- Gained-symbol census (tools/gained526.py v rec, self / self_leaf leg; its `spellings` leg iterated a string and matched nothing, so only
  self_leaf is claimed): no A1 / A3 gained DEF is a landed row's self_leaf except the pick-any stat-bar ??1 copies (EQ, pick-any on both sides)
  and the held rows' hits.
- .drectve: HEAD v new equal for all 8 rows (evidence/drectve.txt; /DEFAULTLIB LIBC + OLDNAMES only; no STLport token gained by A3).
- clang layout (R484-1): NOT run as a tool. The HEAD models are opaque stand-ins (a vptr-only CLandscapeBackgroundPatch, `void*`, or no class);
  the leaf uses `this` only and the header classes assert their retail sizes; the A3 classes are HP30's landed models unchanged.
- name_gate: NOT run as a tool. Like-for-like by hand: each new self is a PDB name (one set, used as proven), defined by no other landed row
  (self_symbols grep: 0 each), and the ??_E slot spellings are in a PDB set.
- Slots: witness501s slots_obj on fresh HEAD objects of the 6 emitters (cen_w) -> derive: each ??_E<T> slot 0 `missing` -> HAND_TABLE_CHANGES
  5 adds. On the proposed table: 5 same_witness; planted (slot-0 symbols of the first two adds swapped): exactly those 2 `missing`
  (evidence/slots). New-object ??_7 v emitter ??_7: 0x00477943 identical; the other 4 emitters are abstract local models (slots 18-20 __purecall,
  an extra v00 at 25) while the new rows name the class's Transfer / Copy / GetSizeofClass at the retail targets (25 slots = retail).
- Table: re-derived from the new grade pairs: every leaf pair present (??1CParentDefClassBase 0x00430300, ??3 0x00BFE9BC). Slot pairs of the
  rows' own new ??_7 (slots_obj cen_n + derive on the proposed table, evidence/slots/PAIRS_new_objects.tsv): the class-specific slots 18-20 bind
  pairs no landed object recorded (the emitters put __purecall there): 11 whose target self is that spelling -> TABLE_CHANGES 11 adds (1 -> 1
  spelling each); 1 (0x004784E4 Transfer, stand-in self) NOT added: RULINGS_NEEDED NF526-3. The base-class slot pairs the new ??_7 shares with
  the landed emitters (e.g. ?Delete@CIVCountedPointeeBase 0x0042D930) are the emitters' existing unrecorded bindings, not this unit's.
  apply_table --dry at de8e00603e: TABLE_CHANGES {'add': 11}, HAND {'add': 5}, misses 0, multi 21 = 21.
- Census: the 5 old spellings occur only in their own sources (grep rebuild/src); no table line names them.

## Batch A3 (item 3; 3 rows; units 0x004431C0 and 0x00443BD0 (+ 0x00443C10)): GATED, ready
- 0x004431C0 ??1CCrimeStatBar@NPlayerGui@@QAE@XZ, 0x00443BD0 ??_GCStatBar@NPlayerGui@@QAEPAXI@Z, 0x00443C10 ??_GCCrimeStatBar@NPlayerGui@@QAEPAXI@Z
  (FableWin, one PDB set each: used as proven). HP30's binder form on HP30's FABLE_RETAIL_NPLAYERGUI_CCRIMESTATBAR_IMPLICIT_DTOR.
- grade_src RELOCATION_MATCH 38 / 59 / 59; leaf raw-equal HEAD v new (built sha1 equal; 0x004431C0's objcmp line compares the harness because
  its HEAD Leaf line is unmangled: the grade sha is the proof). Strict PASS -> PASS, WARN 0/1/1 -> 0/1/1 (STANDIN_LEAF; CATALOG.tsv relabels).
- pk_all: 0 NEQ; gained ??1CStatBar EQ 0x00443190 (all three), ??1CCrimeStatBar EQ 0x004431C0 (in 0x00443C10's object).
- Table: TABLE_CHANGES 2 deletes (clear<UCListEntry> witness 0x004431C0; SortTreeRecursively witness 0x00443BD0): census, no other source
  emits either; the new clear<CChangeText> pair is under witness 0x00444D90 (NF517). apply_table --dry {'delete': 2} misses 0, 21 = 21.

## Definer link (evidence/link, EXPECT_link.txt stated first)
X = HEAD objects of the 6 emitters + 0x004E0D7E + 0x00443190 + 0x0043B570. Unit (A1 6 incl. 0x004E0D62 + A3): duplicates 0 -> 2, both
0x004E0D62 (??0CBossDef v 0x004DE8C2, ??1CBossDef v 0x004E0D7E), as stated -> 0x004E0D62 held; the 8 batched rows add 0. Control (+ byte copy of
the new 0x0046F483): exactly +1, the harness ?EmitCAbilityButtonGuiDefDeletingDestructor@?A0x4273b0b4@@YAXXZ, as stated.

## Tracker (evidence/tracker): one combined A1 + A3 run, separable by trkdiff's touched_by column
Run 2 (EXPECT_trk2.txt stated first; HEAD de8e00603e; spec adds the 11 slot lines; base2 / u2 REPO_STABLE): exactly as stated: the 8 rows
-> agree_pdb, 0x004407B0 SPLIT_CLOSED (split_unknown 3 -> agree_std 1), the 11 slot targets agree_pdb 1 -> 1 (listed CHANGED for the added
witness only). **0 NEW_SPLIT; agree_pdb 32,054 -> 32,062 (+8).** HEAD read fa6e12ca55 at hand-back: orig/ 16 of 16 files equal the repo.
Run 1 (EXPECT_trk.txt; base1 v u1 at 612dcb5e1f-equivalent tree, REPO_STABLE both):
Exactly as stated: 5 A1 rows rtti_identified -> agree_pdb; 3 A3 rows agree_unverified -> agree_pdb; 0x004407B0 SPLIT_CLOSED (split_unknown 3 ->
agree_std 1). **0 NEW_SPLIT; agree_pdb 32,045 -> 32,053.**

## T3 / lists
No T3 line names an A1 / A3 row or 0x004407B0 (the split A3 closes) or any slot-add target (T3_PULL.tsv empty). nf489 line 2850 (0x004E0D62) stays open (held). Hash-keyed lists (datum_witnesses,
einit_anchors, einit_thunks, descriptive_names): no line names any batched row.

## 0x00454F7C (item 3): NOT ported, header-lane declaration needed (FOLLOWUPS.tsv)
engine/CThingPhysicalSwitchDef.h declares neither Transfer (slot 18) nor GetSizeofClass (slot 20) for the class. A probe with an overlay copy that
adds them (evidence/i3b, PROBE ONLY) grades the leaf OK and reads the gained ??_GCThingPhysicalSwitchDef copy EQ to 0x0045951B.

## Item 2: NOT STARTED (context).

## Locks
Taken: 0046ef6b 0046f483 0046f760 00477943 00478512 004e0d62 0087fea0 009ac870 004431c0 00443bd0 00443c10 00454f7c. All released at hand-back
(LOCKS.txt).
