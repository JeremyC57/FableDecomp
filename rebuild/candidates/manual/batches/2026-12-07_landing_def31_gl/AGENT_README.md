# runs/gl (DEF31, BRIEF_DEF31 scope 1): 0x013B8AA0 = NUISystem::CMenuEntry::GLastInputTime, one unit of 3 rows

| row | self (unchanged) | change |
|---|---|---|
| 0x0053D200 (401 B + jump table) | ?ProcessEvent@CMenuEntry@NUISystem@@UAEXW4EEvent@2@@Z | respell only: `g_MenuTimer` -> `GLastInputTime` + `#define FABLE_RETAIL_CMENUENTRY_GLASTINPUTTIME` |
| 0x0053D720 (585 B) | ?GoForward@CMenuEntry@NUISystem@@MAEXXZ | port: was a row-local model (CManager / CComponent / CMenuEntry stand-ins, descriptive UseUIActionParam / KeepTimer / ForwardSound, g_MenuTimer) |
| 0x0053DDD0 (524 B) | ?GoBackwards@CMenuEntry@NUISystem@@MAEXXZ | port: was a row-local model (made-up LastMenuTime_013b8aa0 / MenuStack_013b8a98, the on-back ExecuteActions spelt SetTargetState); catalog relabel vfunc_156 -> GoBackwards; new test |

- **Name (landing def30_nf ruling):** 0x013B8AA0 is Ego_d.pdb `?GLastInputTime@CMenuEntry@NUISystem@@1NA` (protected static double;
  `ghidra_out/egod_carved_names.tsv`, one PDB, so no descriptive line). The three rows are CMenuEntry members, so the protected access compiles
  as retail's; each object's undefined external reads `...@@1NA` (evidence/RELSYM.txt run + objdump).
- **Header (add-only, HEADERS/ + HEADERS.diff):** engine/NUISystem_CMenuEntry.h `FABLE_RETAIL_CMENUENTRY_GLASTINPUTTIME`, in the class's trailing
  protected section: `static double GLastInputTime;`. DEF30's `extern double g_MenuTimer;` under GOFORWARD_BACKWARDS stays (add-only); after this
  run no landed row uses it (ProcessEvent was its only includer user), so the coordinator can drop it and its "no PDB has it" comment in a cleanup.
  hdrcheck2: default and every existing macro `=same`, the new macro DIFF (evidence/HDRCHECK2.txt); the AT(90) assert needed no re-pin.
  Includers: 50 landed rows preprocess identically (evidence/PPINCLUDERS.txt). NUISystem headers are the DEF set; BRIEF_BEH37 names none.
- **Ports:** GoForward / GoBackwards on engine/NUISystem_CMenuEntry.h (GETACTIONS / GOFORWARD_BACKWARDS / GLASTINPUTTIME), NUISystem_CManager.h
  (Add/RemoveUIActionParam slots 27 / 28, Add/RemoveThingActionParam 24 / 25, PlaySoundW 40, GetMiscThingsDef 42, CObservable::RemoveObserver 5),
  NUISystem_CUIMiscThingsDef.h (SoundBack +0x19C; GoForward's +0x1A4 is SoundError by the header's Transfer-derived asserts, not a "forward" sound),
  NUISystem_CUIDef.h (PartOfListTree +0x20A, PCStyle +0x221), NUISystem_CList.h (PASS22 GetPreviousSelected), NUISystem_CRedefinerList.h (CANCEL).
  GoForward matched at the first compile; GoBackwards needed the PC-style branch as if / else (a `?:` argument compiles branch-free
  `setne / dec / and`, retail branches to `push 0` / `push 6` before one call).
- **Grades:** strict headers + leaf RELOCATION_MATCH PASS x3, no warning (evidence/grade_new_st.txt); HEAD strict: ProcessEvent RM, GoForward /
  GoBackwards HEADER_POLICY. Tests: HEAD's for 0x0053D200 / 0x0053D720 kept (PASS); 0x0053DDD0 gets tests/0053ddd0_test.cpp (HEAD's test spelt
  the two made-up globals), PASS.
- **pk_all v HEAD (evidence/PK.txt):** 0x0053D200 / 0x0053D720 0 NEQ. 0x0053DDD0 gains three not-leaf-referenced NEQ pick-any copies of
  list<CList*> (size 0x0042B707 24 v 16, pop_front 0x0053C7D9 22 v 22, erase 0x0053C7B9 34 v 32): symeq-identical to the same three copies in
  the landed CSlider::ProcessEvent 0x0054AC90 object (evidence/SYMEQ_LISTCOPIES.txt; the RN564-2 debt landing def25_rm recorded for them).
- relsym 0 problems; vtgate: no vftable emitted; ppcheck same.
- **TABLE_CHANGES:** add GLastInputTime (witness 0x0053D720); delete `?g_MenuTimer@@3NA` (0x0053D720), `?LastMenuTime_013b8aa0@NUISystem@@3NA`
  and `?MenuStack_013b8a98@NUISystem@@3UStack@1@A` (0x0053DDD0). Census: no other landed source spells them (the test of 0x00555CF0 spells
  MenuStack_013b8a98 in its own model; tests do not bind). `rebuild/oracles/data_vas.tsv` names g_MenuTimer at 0x013B8AA0 (derived file).
- **EXPECTED_MOVES (gen/trkruns.sh gl v the worktree):** 1 move, 0x013B8AA0 split_unknown -> agree_pdb. 0x013B8A98 stays split: campaign runs
  4-5 (0x0047E07F, 0x0056BE00, 0x00625ED0) and DeleteMenuComponents 0x00587A41 still bind made-up spellings there.
- No derived slot line: no row here emits the CMenuEntry vftable.
- land_check pre: evidence/land_check_pre.txt (stops at the claim check until the coordinator adds the DEF31 claim line) + land_check_rest.txt.
  Catalog flags (no FLAGS.tsv).
