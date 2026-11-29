# NF505 hand-back (2026-11-29): virtual letters, the 0x013CA818 binders, the anchored thunks, small items

**Status:** items 1, 2 and 3 are done; item 4 is done for 0x00AEE940, and 0x00AEDDC0 / 0x00B7EEC0 / 0x00B7F3B0 wait on rulings.
The other open tp datums' binders are listed (F505-1 / F505-2), not respelled.

| Batch | Rows | Lands on | Tracker dry run (catalog lines first; same-tree run without the change) |
|---|---:|---|---|
| S1 | 4 virtual letters | nothing further | 4 agree_unverified -> agree_pdb |
| V1 | 33 virtual letters (3 held in V1_hold, layout) | nothing further | 33 agree_unverified -> agree_pdb |
| V2 | 9 virtual letters (scoped census) | R497-4 as ruled (headers declare them `virtual`) | 9 agree_unverified -> agree_pdb |
| B2 | 0x00404440 + 0x0042E3CE (unit 0x013CA818) | R505-1 (pull nf340 for the run) | 0x013CA818 split_fixable -> agree_pdb; 0x01224090 / 0x0122A740 standin -> agree_std |
| T3 | 15 thin thunks + their 15 unchanged owners | the tracker patch (tracker/anchor_thunk504.py) in the same landing | 15 standin -> agree_std (0 with the rows alone, 0 with the rule alone) |
| HS | 0x00AEE940 | nothing further | 1 split_fixable -> agree_pdb |
| E1 | 0x00B7F0F0 | ruling R505-2 | 1 agree_unverified -> agree_pdb (with its 3 replace lines) |
| F2 | 0x00B7EEC0, 0x00B7F3B0 | ruling R505-4 (hold) | not run |
| HS hold | 0x00AEDDC0 | ruling R505-3 | not run |

0 new splits in every dry run. **Rows that can land now: 64** (S1 4, V1 33, V2 9, B2 2, T3 15 thin rows (+15 unchanged owners), HS 1).

## Ground rules followed
- Repo read only, no git, no rm (naming_batch/clean.py only), nothing written outside this folder, no header edits.
- Tools copied from NF504's hand-back into tools/ and tracker/, agentNF504 paths and the NF504 lock owner changed to agentNF505 / NF505.
- Own sandboxes built fresh from the working tree (tools/setup489.sh: work/rsroot, work/trk, work/fakeS); tracker copy tracker/ns505.py
  (mkns502.py), regenerated before each compare.

## HEAD state
- 2026-11-29 17:40: NF504's d1 / hs / i1 / i2 / tp batches are landed (batches/2026-11-29_landing_nf504_*); the tp hand line
  `?Instance@?$CTBaseSingleton@VCFileInstaller@@@@2V...A 013ca818 00404440` is in reloc_bindings.tsv; einit_thunks.tsv has the 6 tp
  lines. Items 2 and 3 can run.
- 0x00404440 is the column-2 target of T3 line nf340 (pick-any Get copy in 0x009C4440): ruling R505-1.

## Item 3 design (batch T3, tools/thin505.py, tools/einitev505.py, tools/chainT3_505.sh)
- Every one of the 15 owners already defines its datum at namespace scope with a destructor, so its HEAD object already emits `_$E2`;
  no owner edit. Each thunk becomes a thin row `// Leaf: _$E2` + `#include "../src/compiled/<owner>"`, and keeps its standalone test.
- Thunk addresses (owner retail `push offset` before `call _atexit`, one landed stand-in thunk row each) agree with NF504's list.
- Labels: the PDB proc string, one and equal in the Ego_r and FableWin object lists of the anchor's object
  (`` `anonymous namespace'::`dynamic atexit destructor for '<X>'' `` for the tc_* objects, `` `dynamic atexit destructor for '<X>'' ``
  for Engine_World_Map).
- No reloc_bindings line is witnessed by any of the 15 stand-in thunks.

## Item 2 design (batch B2, tools/datum505.py, tools/chainB2_505.sh)
- 0x00404440 (CTBaseSingleton<CFileInstaller>::Get) and 0x0042E3CE (InstallationComplete) each model CTBaseSingleton locally with a
  public static `Instance`; both bind 0x013CA818 as `?Instance@?$CTBaseSingleton@VCFileInstaller@@@@2V?$CCountedPointer@VCFileInstaller@@@@A`.
- Edit (smallest, in each row's own model): the member becomes `private: static CCountedPointer<T> PClass;` and its uses are renamed;
  the datum's PDB spelling `?PClass@?$CTBaseSingleton@VCFileInstaller@@@@0V?$CCountedPointer@VCFileInstaller@@@@A` (Ego_d carved,
  engine/CTBaseSingleton.h, bound by the landed 0x00599E3F / 0x0098E320 / 0x0059A238 / 0x00404490 and the tp thunk 0x0122A740).
- 0x00404440's standalone test models the same class with `Instance`: it takes the same edit (R490-3). 0x0042E3CE's test models a
  different stand-in class (CFileInstallerSingleton) and is left as it is.
- Census: scoped (the identifier `Instance` is too common): the 22 landed sources that name 0x013CA818 / 0x013CA81C, or both
  CTBaseSingleton and CFileInstaller, or CFileInstallerSingleton, compiled (tools/tcensus504.sh b2), every symbol hit read.

## Gates run on every batch (tools/chain505.sh; B2 / T3 have their own chains)
vland HEAD = new; r449d strict HEAD v new; objgate ALL_EQ with `.drectve` (gate505; T3 by R503-1, batches/T3/evidence/GATES_R503-1.md);
the R484-1 clang layout HEAD v new (layout505); name_gate like for like (namegate505); compiled census of old and new spellings;
pk; batch /FORCE link; callee differential and absolute + table re-derivation + `??_7` / `??_G` definers with a planted control
(rgate504); the RHP8-6 definer link with every row naming a new name (deflink505 + deflink504), the planted object's strong
definitions stated before each run (R504-8; `evidence/deflink_expect*.txt`); tracker dry run per batch.

| Batch | definer link HEAD -> new | planted (expected) |
|---|---|---|
| S1 | 0 -> 0 | +1 (1) |
| V1 | 1 -> 1 (HEAD) | +1 (1) |
| V2 | 0 -> 0 | +2 (2) |
| HS | 3 -> 3 (HEAD) | +1 (1) |
| B2 | 5 -> 5 (HEAD, the CFileInstaller rows) | +1 (1; rerun with 0x00599E3F, the first plant had 0 strong definitions) |
| F2 | **0 -> 2** (R505-4) | +1 (1) |

## Final checks (after the advisor's review)
- **Stay-off screen** (lgen505 screen: T3 column 2 / unit column, Codex reserved, open claims, locks, research holds, thin / included) over
  every batch row: one hit, 0x00404440 in nf340 (R505-1). None in S1 / V1 / V2 / HS / T3 / E1 / F2.
- **Identity:** all 46 virtual letters are in both PDB name sets (basis pdb2, work/pre_V/SCREEN.tsv; no one-set row, so DESCRIPTIVE.tsv
  is empty). Slot rule on all 46 (evidence SLOT_CHECK_ALL46.tsv in S1 / V1 / V2): one slot index across every vftable that holds the
  address, and every holder is the self's class or derives from it (rtti_bases.tsv): 46 / 46.
- **Leaf raw-equal** (evidence/LEAF_RAW_EQUAL.tsv): the leaf's section bytes and relocation list HEAD v new under the renames are equal for
  all 52 non-thunk rows (S1 4, V1 33, V2 9, B2 2, HS 1, E1 1, F2 2); no vland "matches no symbol" warning on any batch row. T3's leaves
  are checked thin v owner (`_$E2` bytes equal, T3GATE.tsv).
- **V2's headers:** every HDR_DECL line is a bodiless declaration, so a header includer emits no copy of these members (the F2 failure
  cannot occur); 0x00852FD0 is the one census hit outside a self (it held 0x00852160).
- **T3 s_unit_check** (repo coordinator tool, owners' objects): 239 units OK including the 15; the planted `_$E9` control FAILs exactly
  the 15 (batches/T3/evidence/s_unit_check_T3.txt).
- **Freshness:** rgate504 rerun on a fresh tree tracker record (work/trk_an_A) for all 8 batches: the accepted rows' verdicts are
  unchanged. Hash lists: no landing row has a datum_witnesses or einit_thunks line; the 15 T3 owners have einit_anchors lines whose
  hashes still match (owners unchanged). lint499: S1 / V1 / B2 / HS / T3 / F2 OK; V2 flags only the hash in a landed test's comment;
  E1 flags its 3 replace lines' witness (a HOLD row, by design until R505-2).
- **Not started:** the 50-row scaling batches. The pilot passed at 92%, and 94 prescreened rows remain (work/pre_V/PRESCREEN.tsv minus
  the 50), with their census cached; the next agent can run them with the same tools.

## Departures (RHP4-7)
- One `sleep 0` (zero seconds) in a status check; no other sleep or wait.
- The census compiles (V1pre / C2 / C3, b2, t3own: about 1,000 unchanged HEAD rows, no locks, objects only) had no separate precheck,
  as NF504's. Every source a grade compiled (rows, tests, the 15 owners) was prechecked in an earlier call (evidence/prechecks/).
- B2's census is the scoped tcensus (the identifier `Instance` is too common); its REFS.tsv is the transcription of that census.
- B2's and T3's finalize files are written by script (datum binder / thin-row units; finalize491 is for self respells), and E1 / F2
  carry RESULTS lines marked HOLD.
- T3 lists each owner unchanged in rows.txt (unit kind S, the tp form), and locks only the 15 thunks.
- V2's lint flags a "hex run" in orig/tests/00816000_test.cpp: it is a 48-hex-digit hash in the landed test's own comment, the same file as
  the tree's (no retail bytes).
- Two stray commands touched /dev/null in a harmless way (a `sed -i` that failed on it, a `cp` onto it); /dev/null is still the device.

## Locks
All NF505 locks are released at hand-back (land_scripted holds rows under a live lock).
