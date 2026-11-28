# NF480 notes (2026-11-28): T1 caller respells, signature tails

Prefix: `BRIEF.md`. Standing brief: `rebuild/candidates/manual/naming/briefs/BRIEF_NF_BATCH.md`. Work list: `ENTRIES.tsv` (566 lines,
380 caller rows, 471 targets). The other agent is NF481; none of its rows, locks or witnesses were compiled (3 census candidates it holds
were left out of the census, which keeps their table lines).

## Reading
BRIEF_NF_BATCH.md in full (with every ruling), EXTRA_RULES (the names-right-the-first-time, stand-in names, anonymous-hash and
relocations-aside sections only), HANDOFF 2026-11-25..28, the 2026-11-28 resume plan, the NF443 and NF479 hand-backs, NF450's README, NF324
RETYPES.tsv (head). NOT read: the NF438, NF442 and NF448 hand-backs (their tools were used through NF443's copies). GOTCHAS: lines 520-588 read in full; lines 1-519 only grepped (rebind / respell / retype / NF43x-NF47x). Say so plainly: not
read word for word.

## Step 1: triage by script (TRIAGE.tsv, work/triage_counts.txt, work/shape.tsv)
- `tools/entries480.py` resolves the 160-character ENTRIES spellings to full ones: 563 resolved, 3 ambiguous (two non-PDB spellings share
  the prefix at 0x00AD6140, 0x00AD5920, 0x00AF5330).
- libclang locator (ast438) over the 380 rows, then the generator (`tools/rebind480.py`, below) over everything.
- Outcomes over the 566 lines (TRIAGE.tsv; generator runs g2, then g3 for the rows that failed clang; first match wins; counts from
  work/triage_counts.txt):

| outcome | lines | main reasons |
|---|---:|---|
| unlocated | 199 | 116 emitted `??_7` vftables; the other 83 are not located (libclang sees no main-file reference); cause not examined |
| generated | 33 | rebind480 plans (32 MEMBER + 1 STATIC). Of these, 21 rows failed clang and 5 of them came back in g3 after E2 |
| residue | 312 | target Codex RESERVED 41; special member / operator 33; name screen 30 (23 data names found only in Ego_d, 7 self-Leaf mismatches); call-site shapes 31 (mostly stand-in container references); local model in another scope ~80; retype changes the code 15; HEAD parse errors 15; stand-in has a body 12; template scope 9; virtual on own model ~15 |
| ast_error | 19 | row source not in the locator output (parse failure) |
| unresolved | 3 | see above |

- By shape (work/shape.tsv): 116 vftable, 91 special, 29 data, 16 unparsed (data), ~150 with a scope change, the rest parameter / return /
  const / access tails.

## Step 2: generator extensions (tools/rebind480.py; tools/README.txt)
Built on NF443's rebind443.py:
- **S1 name screen.** P must be in both PDB name sets, or in one set and equal to the target's landed self Leaf. 30 lines fail: 23 Ego_d-only
  data names, 7 where the tracker self Leaf differs.
- **S2 code-changing retypes.** Scalar swaps other than 4-byte int / enum are residue (15 lines: long -> bool / float, int -> bool, char ->
  bool). By-value class swaps go to objgate instead of the screen.
- **S3 Dinkumware forms** are `done-equivalent` (NF301): 3 lines.
- **S4 target stay-off.** Codex RESERVED targets and other owners' locks: 41 lines (R480-1). T3 lines keyed on targets are reported per
  batch, not blocking. 295 of 471 targets carry one; NF443 and NF450 also resolved them rather than holding.
- **E1 in-place access.** The model's stand-in member is retyped under the PDB access label, the access in effect after it is restored,
  and a friend line is added for non-member callers (q1 form). Used by 0x0083C690 (protected GetPlayerManager).
- **E2 forward declarations** are decided by libclang declaration order, not by bare tokens. 5 rows that failed clang then passed.
- `<out>_BODILESS.tsv` lists every bodiless class the generator adds, with whether `engine/<Q>.h` exists (r3 v r450b). b1 adds none:
  every b1 row retypes its own model in place.
- 21 generated rows failed the clang precheck and were pruned (work/pruned.tsv). 5 came back after E2. The other 16 are ports:
  - by-value stand-in templates: CDefPointer<X> v CDefPointer<const Y>, CIntelligentPointer typedefs, CCountedPointer;
  - nested PDB types such as CFileInstaller::CActiveFile;
  - std containers;
  - incomplete by-value or return types.

## Batch b1 (15 rows graded; 13 ACCEPT; 0x00449CB0 and 0x00962A90 held in b1_hold)
- **Rows:** 00502170 006e1080 00810fe0 00811040 0083c690 00857b70 008c0900 00941550 00b3b6d0 006aeea0 006eb390 008c8180 008cb780.
  13 respells, one per row, onto 9 targets.
- **0x00962A90 is held although every gate passed.** Its target 0x006EDC50 is T3 nf293 `FAMILY UNIT (all-or-nothing, one family per
  hand-back): RegisterCombatant (24 rows ...)`, so one caller may not move alone. Its RegisterCombatant delete went with it. The census found
  no other binder of its old spelling (census pass 1 + 4 NONE), so the family is down to the spellings the tracker still lists.
- **Prechecks:**
  - clang NOWCHAR on every HEAD row, HEAD test and new row (work/pre.log);
  - the HEAD test of 0x00502170 fails clang only in VC7.1 iostream headers, and passed `cl /Zs` in an earlier call (D1, work/pre_zs.log);
  - each of the 12 definers' HEAD sources was prechecked before its object was compiled.
- **vland --recheck-landed, HEAD v new under one LANDVERIFY_WORK path:** 15/15 RELOCATION_MATCH PASS on both sides with the HEAD tests.
  No LITERAL warn and no new warn kind; 3 RELOC_NAME warns gone (warncmp).
- **objgate (gate438):** 14 ALL_EQ: sections, relocations and the DEF set are equal, the UND delta is exactly old -> new, and `.drectve` is
  equal. 0x00449CB0 is NOT_EQ: the row models CPlayer as `struct`, so the new UND is `AAUCPlayer`, not the PDB `AAVCPlayer` (R480-5).
- **Other gates:**
  - name_gate with --test: NO_WORSE 15/15.
  - pk_all + pickany_vs_retail HEAD v new: OK 15/15. The full pk_all lines are identical HEAD v new, so no reach flip.
  - xrcheck: every new callee resolves to its target. The only BAD lines are 0x00449CB0's.
  - /FORCE link with the 12 definer HEAD objects: duplicates 0 -> 0, NEW_UNRESOLVED 0, new names defined 12/12.
    Planted control (one new object copied under a second name): duplicates 0 -> 1, evidence/link_control.txt.
  - The repo was not written: find -newer shows only the coordinator's landing (rename2 batch, the table, other rows).
  - orig/ was re-diffed against the repo at hand-back: 0 drift.
- **Table (`ref_scan` census, `tools/tablescan480.py`):**
  - **Pass 1:** ref_scan's identifier rule, cap 80, with candidates locked and clang-prechecked first.
  - **Pass 2 (raretok480):** for a TOO_MANY symbol, the rarest name component that no header contains. CThing_00810fe0 and
    CThing_00811040 each occur only in their own row.
  - **Pass 3 (witness480):** a sample of retail-referencing rows, used only to prove binders for a rewitness.
  - **Pass 4:** the candidates whose TESTS fail clang in VC7.1 headers, compiled from their row sources only (`--no-tests`).
  - **Census evidence:** batches/b1/evidence/census/ holds every pass's input, the held-out list, the raretok output and REFS.tsv.
  - **TABLE_CHANGES.tsv** (8 lines, every witness a run row):
    - 7 deletes: GetThingFilenameFromLevelFilename (free), GetPItem CThing_00810fe0 / CThing_00811040, OpenShaderBank, IsCreatureValidFollower,
      ApplyBlockResponse and GetPDefinitionManager;
    - 1 add: UpdateGetHitCounterAttack at 0x00733CF0, witness 0x006EB390.
  - **HAND_TABLE_CHANGES.tsv:** 1 rewitness, GetPlayerManager `QAEPAV` at 0x004C7A00 onto 0x0083C800. Its compiled HEAD object binds it.
    0x0083C800 is not in my ENTRIES. If NF481 respells it, this line goes stale again.
  - **evidence/TABLE_OPEN.tsv:** 5 lines are left unchanged. Their witness moves in b1, but the census is TOO_MANY and no other binder was
    proven:
    - GetPItem `QBEPAUCreature` / `QAEPAVCThing` (0x00A01B50);
    - SetPItem `PAX` / `PAVCThing` (0x00A01B90);
    - GetDefinitionManager (0x004C7990).

    See R480-7. These witnesses go stale when b1 lands. The /FORCE link also showed 0x00962A90 (now held) binding
    `?GetPItem@...QAEPAVCThing@@XZ`; that is a follow-up for the row.
- **Screens:**
  - screen438 reports target 0x00733CF0's newest claim as Account B, but that claim line is `released` (COORDINATION_CLAIMS line 610,
    2026-11-25), so it does not block.
  - reserved_check: 0 reserved rows or targets. Its 4 MENTIONS lines (0x006EB390, 0x008C0900, 0x008C8180, 0x008CB780) are the same in the
    HEAD text, and the edits add none. 0x008C8180's HEAD text carries a "stand-in body" note for 0x006E0880 (Codex p27). That is HEAD debt,
    unchanged here; the lander may still hold the row.
  - T3 lines on the targets (evidence/T3_RESOLVES.tsv): nf303 0x004C7990 / 0x00692910 / 0x00733CF0, nf308 0x004FAFF0, nf307 0x006D4E60 and
    nf304 0x00A5D7C0 are resolved fully. nf311 0x004C7A00, nf303 0x00A01B50 and nf374 0x00A01B90 are resolved partly (nf293 0x006EDC50 is no longer touched: 0x00962A90 held).
  - Every row is its own unit, because no table line has two run binders.
  - **Includers:** no landed source includes a b1 row file (grep of rebuild/src/compiled).
  - **Lock side effect:** no 2026-11-28 landing batch names a NF480 lock (grep of RESULTS / rows_held).
- **Tracker dry run** (sandbox480.py: a shadow repo with the 14 rows and both table files applied, apply_table copy with
  FABLE_ROOT=<sandbox>; 0 misses, multi-target 1 -> 1). Baseline is a fresh HEAD run after the coordinator's landing.
  - 5 addresses go split_fixable -> agree_pdb: 0x004FAFF0, 0x00692910, 0x006D4E60, 0x00733CF0, 0x00A5D7C0.
  - 0x00A01B50 keeps its status with fewer spellings (45 -> 43). (Rerun on the 13-row b1, sandbox2.)
  - Nothing is worse (evidence/TRACKER_EFFECT.tsv). agree_pdb goes 31,026 -> 31,031.
- **Self symbols:** SELF_SYMBOLS.tsv has five columns, and its status is the new vland grade (RELOCATION_MATCH). RESULTS `old` = `new` =
  the unchanged self symbol, and the reason ends `; target <addr>`.
- **Files kept out:** the head/ oracle stays in work/p_b1h/ (retail bytes are not handed back). head/payload.json is filtered to the 14 rows.

## Not done / why the stop rule fired
- What remains needs a ruling or a port (RULINGS_NEEDED.tsv R480-1..7):
  - Codex-reserved targets;
  - vftable names;
  - std / template stand-in parameter types;
  - re-scopes;
  - a class key;
  - Ego_d-only data names;
  - TOO_MANY table lines.
- The generator's remaining generated rows all failed clang on port-shaped types. Not attempted: the ~80 re-scope lines (scope438 / NF300 Q2
  was not run; STATUS `residue: re-scope not attempted`) and the 83 non-vftable unlocated lines (cause not examined).
- Only 1 batch, not 4. The certain T1-tail work in this list is small: most "A_tail" lines are vftables, local STL models, scope moves or
  by-value template stand-ins.

## Locks
LOCKS.txt holds the 13 b1 rows (NF480). Every other lock NF480 claimed was released through lock.sh: definers, census candidates, pruned
rows, 0x00449CB0 and 0x00962A90. The first census prep locked 4,686 candidate rows before the cap check, for about 10 minutes; all were released
(LESSONS).

# Round 2 (coordinator message after b1 landed: rulings R480-1..7 in BRIEF_NF_BATCH.md)

## 1. Reading gap
Read the NF438, NF442 and NF448 hand-back READMEs. NF448 is the table-only route followed in step 2: compile the witness, then every landed
object that could emit the spelling, and delete only when none binds or defines it. NF438 q1 / q2 and NF442 q442a match what rebind480 does.
NOTES.md and RESIDUE.tsv of these three were not read.

## 2. The 71 "not located" lines: batch t1 (table-only, no rows)
- 63 of the 71 lines still had a table line, all witnessed by the caller row itself. The other 8 had already lost their line in earlier
  landings.
- Each of the 52 distinct witnesses was compiled from its HEAD source: clang precheck first, no locks, `ref_scan480 --no-tests`.
  - 62 witnesses still reference the old spelling. libclang missed the reference (header / template / implicit uses), so those lines stay
    and the callers stay port-blocked.
  - 1 witness is stale: `?UpdateEvents@CKeyboardDX@@QAEXXZ` at 0x00AB6240, witness 0x00AB69F0. The witness object binds only the PDB
    `?UpdateKeyEvents@CKeyboardDX@@IAE_NXZ`, which already has a line with that witness. A second census, compiling all 6 other landed
    sources that name UpdateEvents, is NONE.
- So t1 is one delete. The tracker should take 0x00AB6240 split_fixable -> agree_pdb.

## 3a. R480-5 pilot: batch k1_1 (0x00449CB0)
- The row's local `struct CPlayer {` becomes `class CPlayer { public:`, on top of the b1 generator respell.
- Full rename map, as objgate's UND delta shows: exactly the two intended renames.
  - `?GetPlayer@CPlayerManager@@QAEPAUCPlayer@@J@Z` -> `...QAEAAVCPlayer@@J@Z` (0x004498C0);
  - `?SwitchPlayerCharactersWith@CPlayer@@QAE_NPAU1@@Z` -> `..._NAAV1@@Z` (0x004888C0).

  Both new spellings are the targets' tracker PDB names, in both PDB name sets. No other symbol of the TU changes: CPlayer's own member
  names do not carry the class key, and no other emitted or referenced symbol takes CPlayer as a parameter.
- Gates: vland RELOCATION_MATCH PASS both sides, objgate ALL_EQ, name_gate NO_WORSE, pk OK, link PASS (2 definers), xrcheck OK.

## 3b. rename2 rejects: batch r2a_1 (7 rows, VIRTUAL_SCREEN_WIDTH / HEIGHT, T3 `rename2`, land with --release-t3 rename2)
- 5 caller rows: 0x0048DBC3, 0x00499880, 0x00644424, 0x009BE980, 0x009BECE0. Each one's width global is renamed to
  `?VIRTUAL_SCREEN_WIDTH@@3NA` (0x013961E8).
  - Their HEIGHT halves were already landed by rename2.
  - The rename2 rejects were measured before that, so objsec saw the half-renamed pair.
- 2 rows, 0x009E1D00 and 0x009E1D50, rename their whole global, and their test's definition of it too (q2). rename2's LINK_FAIL was that
  unrenamed test stub.
  - 0x009E1D50 binds `?VIRTUAL_SCREEN_HEIGHT@@3NA` (0x013961F0).
- Name evidence: the Ego_d carved set (third PDB set, R480-6), plus the existing table lines at 0x013961E8 / 0x013961F0.
- Gates:
  - vland HEAD v new: 7/7 RELOCATION_MATCH PASS. The 0x00499880 test needed `cl /Zs`, which passed on both its HEAD and new texts.
  - objgate: 7/7 ALL_EQ. name_gate: NO_WORSE. pk: OK. xrcheck: 7 OK.
  - Link: no landed row defines either global. Each old name was unresolved at HEAD, and each PDB name is unresolved after (NF302 Q2 shape),
    with duplicates 0 -> 0. finalize480 records this as the link note.
- Table: decided by the census in `evidence/census/` (see RESULTS / TABLE_CHANGES).
- Not done from RENAME2_REJECTS.tsv:
  - 0x00936070 (CThingFilter_OnFire -> IsOnFire): the respell moves the caller's own graded template self, so it needs a self-identity check.
  - 0x00C3DFD0, 0x00C3EC80, 0x00C3EE10, 0x00C56860, 0x00C56CD0 (GameCODA, "no object" in rename2): not attempted.

## 3c. R480-3 pilot: not done
The std-template forward-declaration device was not piloted this round, for lack of context budget. Candidates (reference only, no stlport
header in the row; check that first):
- 0x00658020 / 0x00658ACB (vector<long>);
- 0x00820790 / 0x008209C0 (list<unsigned __int64>);
- 0x004B2510 (set<CCharString>).

## 4. Class-port route: ranking only (CLASS_RANK.tsv)
- 481 port-blocked lines (my STATUS skipped-port / re-scope / not located, plus COORD_NEXT_ROUND.tsv) fall into 245 PDB classes; the
  tail is very flat.
- Top of the list:

| class | lines | header |
|---|---:|---|
| CScriptThing | 16 (14 coordinator) | yes |
| NInventory::CTCInventoryBase | 15 | yes |
| CBaseIntelligentPointer | 12 | no |
| NUISystem::CChangingStateComponent | 9 | yes |
| NGraphicAppearance::CTCGraphicAppearance | 8 | yes |
| CCharString | 8 | no |
| NUISystem::CKeyRedefiner | 7 | yes |
| CAIStateGroupBase | 7 | yes |
| NUISystem::CScrollingViewport / CSwappingStateComponent / CDraggable | 6 each | yes |

- 16 more lines group under `?`: STL member specials (deque / vector / map) with no class scope.
- No class was ported. A genmodel opt-in, slot probe and whole-catalog equiv_check per class is a fresh agent's job; my context is nearly
  spent. CTCInventoryBase (15 lines, 13 targets, one row family 0x0056E5xx) and the NUISystem component family (sharing CActionParam /
  CObserver bases across ~40 vftable lines) give the best yield per port.

## R480-2 booking
`T3_LINES.tsv` holds 5 family lines, one per vftable shape. None matches nf459's short-COMDAT shape.

| shape | lines |
|---|---:|
| base named after another real class | 58 |
| address-suffixed stand-in base | 19 |
| made-up interface base | 15 |
| `_Retail` base | 14 |
| class or scope of the vftable differs | 10 |

## Round 2 table and tracker
- **r2a_1 TABLE_CHANGES:** 5 deletes (g_screenWidth, g_CoordinateWidth, g_VirtualScreenWidth_013961e8, g_FableVirtualWidth_013961E8,
  g_FableVirtualHeight_013961F0). The census found NONE for each: pass 1, plus pass 4 for the held-out candidates whose tests fail only in
  VC7.1 headers.
- **r2a_1 HAND_TABLE_CHANGES:** 2 rewitnesses onto proven binders: g_ProgressScreenWidth -> 0x00499D90 and g_virtualScreenWidth -> 0x009EAD60.
- **k1_1:** add `?SwitchPlayerCharactersWith@CPlayer@@QAE_NAAV1@@Z` and delete its `PAU` form (census NONE). The GetPlayer `PAU` line is
  TOO_MANY: it stays with a stale witness (TABLE_OPEN, booked debt under R480-7).
- **Tracker dry run** (sandbox3: t1 + r2a_1 + k1_1 on today's HEAD, which already has b1; every table file applied, 0 misses, multi-target
  1 -> 1):
  - 0x004888C0 and 0x00AB6240 go split_fixable -> agree_pdb;
  - 0x013961E8 goes 10 -> 6 spellings and 0x013961F0 goes 6 -> 5;
  - nothing is worse, and agree_pdb goes 31,042 -> 31,044 (evidence/TRACKER_EFFECT_round2.tsv).
- **Locks:** LOCKS.txt holds the 8 rows of r2a_1 and k1_1. Census compiles took no locks.
- **Land order:** t1 (apply_table only), r2a_1 (`--release-t3 rename2`), k1_1.
  - The batches share no row, target or table line.
  - k1_1's row 0x00449CB0 was held in b1 and is unchanged at HEAD.
