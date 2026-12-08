# 0x00D07E50 NScript::CQ_BanditCampBossBattleScript::CCampHostage::Main -- MATCHED (B12A run 15): RELOCATION_MATCH, flags none
## What made it match (symptom -> source form)
- Symptom (2016v2068): retail expands the CScriptGameResourceObjectMovieBase dtor at three exit pads, VC7.1 called the COMDAT.
- Form: Main in class (header opt-in FABLE_RETAIL_CQ_BANDITCAMPBOSSBATTLESCRIPT_HOSTAGE_INLINE, ctor + Alloc in the same opt-in,
  EXTRA_RULES 2026-11-27 R1/R2), TRetVoid _Fail_Val returns, Game. reference spelling, compiled in the landed same-TU skeleton of
  CCampHostageGuard::Main 0x00D09010 (same defines, include order, Alloc-address helper, PhaseOne / necklace scaffolding).
  No /d2inl flag needed: the in-class route changed the per-site inline decision by itself.
- Measured: Main in class WITHOUT ctor/Alloc in class -> DIFFER(432v2068) (Main not emitted as the virtual's body);
  without the PhaseOne / necklace scaffolding -> DIFFER(2168v2068) (same as the landed rows' Inferred lines).
- Test: 00d07e50_test.cpp (built from the guard test framework by t/gen_test.py), vt PASS; a mutant (case 3 -> ShoutLevel 3) FAILS.
- addmatch payload.json/oracle.tsv; vland strict: RELOCATION_MATCH PASS, no WARN / RELOC_ lines.
- Pick-any (pk/pickany.txt): 12 copies, all EQ (incl. the in-class Alloc 0x00D07D20 COMDAT); no NEQ.
## Coordinator decisions
- The landed Alloc row 0x00D07D20 is an old local-model row (re-declares the quest class) with a strong out-of-line Alloc; this row's
  object now also emits Alloc as a COMDAT (EQ to retail). Port the Alloc row onto ..._HOSTAGE_FACTORY (alloc/00d07d20.cpp grades
  RELOCATION_MATCH), as was done for CCampHostageGuard 0x00D08E50, so object mode has one definition (R3 / R2).
- The header opt-in is a change to engine/CQ_BanditCampBossBattleScript.h (B-area, not on the A list).

## Earlier orientation (run 14)
# 0x00D07E50 NScript::CQ_BanditCampBossBattleScript::CCampHostage::Main (B12A run 14) -- NOT STARTED (0 grades)

Run 14 ended after 00eeaef0 matched (context heavy, per the brief). Orientation only, for the next run:

## Lessons that apply (from 00eeaef0, the same residue family)
1. "Retail expands an inline body at some sites and calls the COMDAT at others" is a per-site c2 inline-budget decision, not a source
   shape: trace it (00eeaef0/binl/tr.sh + host.py + an.py: copy them, change W and the an.py function filter) across /d2inlT40..80, find
   the window whose decision list equals retail's, grade the smallest N (EXTRA_RULES owner 2026-11-08: `// Inline-budget:` on line 2).
   Decisions are not monotonic in T; trace every value in the window.
2. Before trusting a trace, make sure every needed define is present (00eeaef0 lost 49 hunks to a dropped opt-in).
3. After a match, run pickany_vs_retail.py (args: Fable.exe, rebuild/oracles/reloc_bindings.tsv, obj, addr): a leaf-referenced NEQ COMDAT
   holds the row; inline accessor spelling (`!PImp.IsNull() && PImp->X()` vs `PImp.Data && PImp.Data->X()`) changes the COMDAT bytes.
   The threshold also changes the COMDAT copies' decisions: pick the smallest N that matches the leaf AND the most copies.

## What the prior work says (prior/2026-11-08_linux_hand852__NOTES.md / STATUS.tsv)
- Best DIFFER(2016v2068), 25 lines: retail expands the CScriptGameResourceObjectMovieBase dtor (PImp release 0x006E7AB0, GROBase vtable
  0x0126008C store, ~CBaseObject 0x0099A430) at three exit pads where VC7.1 calls the COMDAT. A T80 meter gave 21 lines (diagnostic),
  so the residue moves with /d2inlT: a candidate for lesson 1.
- Shape: named filter block `{ CIsThingAlive filter(Me); SetPredicate(filter); }` + row-local inline ~CIsThingAlive, a start-scripting
  loop, a CTimer shout loop with a 4-way switch, hero-talk and guard-too-close SAY blocks under a speech movie and a
  CWideScreenMagicPauseEntities.

## Blockers in the draft against the CURRENT repo (fix before the baseline grade)
- differ/00d07e50.cpp lines 39-42 define CTimer's ctor / dtor inline and operator= / GetTime with `__forceinline` in the row. The defines
  are legitimate (CTimer.h's own rule: rows whose retail expands them define them after the include; the header's inline bodies sit
  under FABLE_RETAIL_CQ_HOBBETOOTHCONTESTSCRIPT_ORCHARD_FARMER, which this row does not define, so no redefinition; a copy graded
  DIFFER(2016v2068) on 2026-12-01). Only the `__forceinline` token is banned this run: try plain `inline` (with /d2inlT if needed), and
  read the landed CBanditForger::Main 0x00D0C410 (rebuild/src/compiled/00/d0/NScriptCQBanditCampBossBattleScriptCBanditForger_Main_00d0c410.cpp,
  same retail TU) for how it gets the expanded timer calls (CTimer.h names it as the user of FABLE_RETAIL_BANDIT_FORGER_TIMER_PASS31).
- The draft uses FABLE_RETAIL_CQ_BANDITCAMPBOSSBATTLESCRIPT_HOSTAGE (present in the repo header) and
  FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR.

## Run 15 close
- FableWin.pdb register_scripts.obj line table: CCampHostage::Main at q_banditcampbossbattle.hpp lines 1437+ (R1: body in the
  .hpp). Locals renamed to the FableWin S_BPREL32 names HelpTimer / HelpLevel / Conversation; regrade RELOCATION_MATCH,
  vt PASS, vland strict clean, pick-any rerun 12 EQ / 0 NEQ (pk/pickany2.txt).
- Object defines 36 text symbols (pk/textdefs.txt): the 12 compared are all the ones bound in reloc_bindings.tsv at HEAD;
  the other 24 (PhaseOne, the ctor, ??_G deleting dtors, CTimer::operator= / GetTime, CIsThingAlive members, anon helpers,
  Main itself) have no binding line, so no Pick-any line is owed.
- nf140 landing risk: the landed Alloc 0x00D07D20 is a strong out-of-line definition from a local model; this row emits the
  same symbol pick-any through HOSTAGE_FACTORY. Port alloc/00d07d20.cpp (graded only: no test, no vland) or make the landed
  copy inline. 00d07d20 is not in DO_NOT_TOUCH.txt.
