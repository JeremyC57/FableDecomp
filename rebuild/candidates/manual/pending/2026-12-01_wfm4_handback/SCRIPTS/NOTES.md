# wfm4 SCRIPTS: notes (porter WM4SCRIPTS, 2026-12-02)

Unit rows: 0x00E70460 `NScript::CV_DemonDoorsScript::CDF_BeEvil::Main` and 0x00EBE620 `NScript::CV_OracleScript::CVO_Woman::Main`.
Both are **ready**. Gates: `NEW/GATES.md`. Final stamp: `evidence/final_stamp.log` (01:02 UTC, no landing in progress; HEAD's oracle files unchanged since 00:46).

## Step 1: is the blocker still there at the current HEAD?
- I copied the drafts from `pending/2026-12-01_wfm2_handback/P2/rows` and `tests` into `work/orig/`, then the rows into `NEW/rows/`
  unchanged.
- wfm2's rows were already in their final form: single-row text, no other script's body, no strong duplicate, no named guard. At this
  HEAD they still grade RELOCATION_MATCH, both non-strict and strict.
- The blocker was the test, as F-M2P2-7 and V2 said. The old tests defined `CScriptThing`, `TRetVoid`, `CPredicateBase`, `CIsThingAlive`,
  both resource bases, the pause object, the game interface and the level script locally. Their pasted body was also the old draft
  text (the named `guard` reference), which no longer equals the row.

## Step 2: the hand-authored work (tests only; the rows' bytes needed nothing)
- No instruction of either leaf differs from retail: both grade RELOCATION_MATCH at 1665 / 1482 bytes. So nothing in the row source was
  changed, and no flag, pragma or probe was spent on the rows.
- All the authored work is the two behaviour tests. Each test file is the row file verbatim (byte prefix, checked with `cmp`) followed by
  a fixture.

### Test design (R-WFM4-1, on the pattern of 0x00D89710)
**Real classes.** The body compiles against its own defines and engine headers. The externals it calls are defined as test stubs that
follow the retail behaviour the headers document:
- A `CScriptThing` is a handle whose slots forward to `PImp` (the header's IsAlive / GetPos bodies).
- A scripted-thing handle forwards its slots to `PImp` (`mov ecx,[ecx+8]; test; je; jmp [..]`).
- `IsValid` reads `PImp`, `Release` releases it, and `SetImplementation` resets it (0x008AB960 is `add ecx,8; jmp Reset`).
- `CIsThingAlive` uses the header's inline constructor. Its `operator()` is `Thing.IsAlive()` (vtable comment: `jmp [eax+12Ch]`).
- `CWideScreenMagicPauseEntities` is the header's own inline class, unchanged.

**The things behind the handles** are subclasses of the real classes, not stand-ins:
- `Thing : CScriptThing` gives each thing an id through `GetPThingUniqueID`.
- `Actor : CScriptGameResourceObjectScriptedThingBase` is the entity the game hands out in StartScriptingEntity.

**The game** is a table of the CGameScriptInterfaceBase slots the body uses, filled with member pointers (the 0x00D89710 fixture form).
- 0x00E70460 uses slots 7, 8, 70, 81, 157, 158, 264, 370, 379, 477, 516, 517, 526 and 567.
- 0x00EBE620 uses slots 7, 8, 70, 264, 360, 370, 379, 517, 526 and 599.
- The slot numbers are the header's comments. A wrong slot would crash the run (a null table entry), and both runs pass.

**The parent level script** is raw storage holding the game reference at +0x40 (CLevelScriptBase::Game), as 0x00D89710 does for its quest.
- The entity's constructor `CDF_BeEvil(CV_DemonDoorsScript&, CScriptDataBase*, const CScriptThing&)` /
  `CVO_Woman(CV_OracleScript&, ...)` is declared by the header opt-ins. The test defines it.
- Main is reached through `CEntityScriptBase*`, since the override is private.

**Every call is checked**: its arguments (Me, the hero, the region exit, the strings, the priority, the speech flags, the trigger distance
16.0f, HERO_ABILITY_HEAL_LIFE_SPELL), its state (paused, a movie live, the actor claimed) and its reference counts. Each call appends one
event to a trace.

**The oracle is the reference** (`struct Ref`): an independent statement of each script's control flow, written from the script
semantics. It draws the same per-kind answer streams the stubs draw: near / morality / category / far / talk / health / busy for
BeEvil, and talk / hit / ability / heal / health / busy for Woman.
- It gives the expected trace for every scenario: 40 or 24 seeds × 3 claim-failure counts × a stale handle on/off (× SaidIntro for Woman).
- It also covers every stop point of IsActiveThreadTerminating (1..64), including the unwinding: the pause, the movie, then seh_me.
- I wrote a new reference instead of keeping the Codex trace that F-M2P2-7 suggested. That reference was built for the stale body (the
  named guard) and for local models whose events (handle copies, the guard's construction) do not exist on the real classes. Its event
  alphabet could not be mapped one to one onto the real stubs.

**`stale_handle` is deliberate fault injection.** On a freshly constructed seh_me the faithful `IsValid` is always false, so the row's
`if (seh_me.IsValid()) seh_me.Release();` would never run. The scenario flag makes `IsValid` report true, so the test proves the row
calls Release on that branch. Mutant 10 (0x00E70460) and mutant 13 (0x00EBE620), which drop the Release, are killed.

### How much the tests prove
- **Mutants.** 19 / 19 one-token mutants of each pasted body fail (re-run 01:00–01:01 UTC with no landing in progress; the first run overlapped the SFX landing), each compiled, linked and run the way `behaviour_of` does
  (`work/tools/mutants.py`; `evidence/<addr>/mutants{,_spec}.tsv`). They cover:
  - argument changes: the priority, Persistent, Killable, HasInformation, the strings, the heal ability, an ally pair;
  - condition flips: `>=` -> `>`, `==` -> `!=`, `!at_max`, `!SaidIntro`, `||` -> `&&`, the heal negation, the do-while condition;
  - dropped calls: Release, SetRegionExitAsActive, the second ally, SetPredicate, a terminating check, the pause object;
  - reordered calls: Damageable / Combo, FadeOut / SetRegionExit, Killable / Combo, the ally pair;
  - `break` -> `continue`, and the trigger distance + 1.
- **Coverage assertion.** Each test fails unless every event kind occurs at least once: 29 kinds for BeEvil, including all three speech
  lines, the door opening (240 runs open it) and the Release branch; 26 kinds for Woman.

## Names and headers
- Both selfs are in egor and fablewin: agree_pdb.
- Every relocation symbol is the PDB spelling. Where the target is landed it also equals the landed self (`evidence/target_records.tsv`),
  and all 44 pairs are already in the table.
- The unit adds no descriptive name, no header change and no table line. There is no naming or header work.

## Pick-any pairs and link
- Two pairs sit beside NoDuplicates owners: the pause dtor (owner 0x00CBE0B3, a row-local struct) and the MovieBase ctor (owner 0x006E7B60).
  HEAD carries both pairs, with identical bodies, in 12 and 10 landed rows (`prec.py` over 11 sampled HEAD objects plus the owners). They
  are R-WFM2-DUP debt.
- My first expected link counts (22 / 25 / 27) ignored link order. Order 1 gave 11 / 12 / 13. The explanation, and a second run with the
  owners first, are written in `evidence/link/link_expected.txt` before that run. Order 2 gave 22 / 25 / 27, exactly as stated.

## What was not done
- I did not prune the wfm2 rows' unused opt-in defines. Each removal is a row edit that needs its own grade, a re-paste and new mutants,
  and it changes no byte. They stay as carried DEBT, the same as wfm2's.
- I did not do the owner ports that would close the two pick-any pairs. That is F-WM4S-1, not this unit's blocker.

## Tools (all in `work/tools/`, copies in `evidence/tools/`)
- New: `tbuild.py` (the behaviour_of compile, link and run, for development), `mutants.py`, `relpairs.py` and `final.sh`.
- Adapted from wfm2 P2: `mk.py`, `grade.sh` and `gates.sh`.
- Adapted from the ENEMY unit (paths only): `definer.py`, `ownerkind.py`, `prec.py`, `mk_landed.py`, `dlink.py`, `trk_sandbox25.py`
  and `trkcmp.py`.
- trkcmp's `spellings 0 -> 59 / 54` counts the characters of a string field. The records themselves read n_spellings 1.
