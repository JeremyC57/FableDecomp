# 2026-12-08 Account B: b1208 hand-authoring (two Opus agents, Fable for escalations)

**Ask (owner).** "2 opus 5.5 high agents working on handauthoring the remaining unmatched rows", as expert reverse engineers writing clean
portable C++. Rows still unmatched after 50 or more grades go to a Fable 5.2 agent, which works only escalated rows. Coordination rules apply.
At the end: "As the next two sub agents finish do not relaunch. And for any open questions, ask fable advisor".

**Setup.** The lane is /opt/fable_lane/w22/b1208. Brief, kit, pools and per-row notes are in `rebuild/candidates/manual/pending/2026-12-08_b_authoring/`.
- Pool A: B12A runs 1-18. Pool B: B12B runs 1-20. The Fable agent B12F worked escalated rows only.
- Grading went through fg.py, and landing through land_prep / vland `--land`.
- After every landing, all includers of a changed header were rechecked. For CArray.h, CCamera.h and CSurface.h, which have hundreds or
  thousands of includers and no `__LINE__` text after the insertion, a seeded 40-row sample was rechecked instead.

**Result.** 70 rows matched and landed in 35 `batches/2026-12-08_landing_acctB_b12*` batches. Each batch README lists its rows, opt-ins,
pick-any results and name fixes. Name fixes went to NAME_FIXES_QUEUE.tsv (acctB_b12*), and one-source SDK names to descriptive_names.tsv.

**Findings**
- **Compile order.** A callee compiled before its caller takes c2's heuristic inline path; one not yet compiled takes the budget path (B12A run 16,
  0x00DDD430; tracer `pending/.../00ddd430/binl`). Quest-script rows with mixed paths cannot be spelled in a one-row TU and wait for object
  mode (EXTRA_RULES 2026-11-24).
- **Advisor rulings (owner delegated, EXTRA_RULES 2026-12-08).**
  - The landed PhaseOne / necklace helpers (0x00D07E50, 0x00D0C410, 0x00D09010) are compile-order scaffolding: debt at HEAD, no new uses.
    0x00D07E50 has been relabelled; A is asked to relabel the other two.
  - 0x00A7A0A0: no second ctor text; it needs evidence.
  - 0x00D886B0 is reopened: R1 permits an in-class Main but does not require one (landed script Mains are 680 out of class v 17 in class).
- **2026-11-24 debt rule, first B use.** 0x00AE2E20's leaf-called 0x00464ACE copy is COFF-identical to landed 0x009CCEF0's.
- **R-NFB12-2.** The camera getters moved to the shared opt-in FABLE_RETAIL_CTCCAMERAPOINTGENERALCASE_GETTERS_INLINE. A ports 0x0069E2E0.

**Left open.** See ROADMAP (b1208 leftovers) and the per-row folders. STATUS_A.tsv / STATUS_B.tsv hold the last state of every row.
- B12A run 18's two questions on 0x00E19560 (R1 port, DIFFER 2126v2078) are ruled (advisor, EXTRA_RULES 2026-12-08):
  - a self-address helper is allowed (nf86 form);
  - the shared Movie dtor declaration is not a dropped device. Next session, trace r2 without it.
- The b1208 agent prompts banned `__declspec(noinline)` outright. That was stricter than the owner's 2026-11-08 list, which includes it as
  preference 3. Rows 0x00914D80 / 0x009F39A0 use landed shared opt-ins that carry it (README b12b20).
- 0x00C0B570 and 0x005A94BD are register and schedule residues with no source lever found; they are candidates for the Fable agent if work
  resumes.
