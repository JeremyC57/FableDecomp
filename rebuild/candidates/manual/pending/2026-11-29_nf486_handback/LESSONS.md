# NF486 lessons
- nf.py `pre` runs clang with cwd = work/: pass ABSOLUTE paths (a relative batch path "fails" with no such file, which reads like a real FAIL).
- finalize: `'...%s' % args` binds tighter than `+`, so a format string built as `X + '...%s' '...%s' % (...)` formats only the last literal
  (TypeError: not all arguments converted). Keep the template one literal and substitute free text afterwards.
- triage483's block keys use only the header's guard macros; for headers whose guarded model needs other landed opt-ins (CCombatActionBase,
  CEngineInternalPrimitiveBase) the clang slot dump fails (NO_TABLE) and port484 crashes on an empty block (`list index out of range`).
  Use the landed includers' define set filtered to the macros the header's include chain tests (viaspec486 sets_for).
- A pool slot entry can name a SIBLING class's vftable (an identical-code-folded body, e.g. 004df6f4 Transfer): check RTTI ancestry before
  treating it as "the self's own class".
- B-stub rows whose stub is the DECLARING base can still be re-parents: compare TRIAGE `bases` (RTTI primary chain) first element with the
  declaring class before using the declaring header (4 of 21 scan-clean rows were).
- Most "missing header members" in route-B probes are stand-in names (GetInterface, Normalise, slot70, member, field28): check the wanted
  member against the PDB name sets before calling it a header addition; most real PDB members were already under a landed opt-in.
