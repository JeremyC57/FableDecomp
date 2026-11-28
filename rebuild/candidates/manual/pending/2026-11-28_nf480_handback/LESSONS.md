# NF480 lessons (2026-11-28)

- The python libclang bindings are not installed on this lane; the NF438 generator needs them. `pip install --target <folder>/pylib clang==18.1.8`
  matches /usr/lib/llvm-18/lib/libclang-18.so.1 and keeps the install inside the agent folder.
- ENTRIES spellings are cut at 160 characters; two table spellings can share the prefix (one is often the PDB spelling itself). Resolve the full
  spelling from reloc_bindings + the tracker spellings column with the PDB spelling excluded; 3 lines stay ambiguous.
- 113 of the 199 "unlocated" lines are emitted `??_7` vftables: libclang never sees a call, the spelling comes from the row's local base-class
  models. Screen vftables out before any generator work (NF308 Q2).
- Do not screen TARGETS against T3_PORT_QUEUE col 2: 295 of 471 T1 targets have a T3 line keyed on them (binder-port notes). Only Codex
  RESERVED targets and other owners' locks block; NF443 / NF450 resolved target-keyed T3 lines rather than holding on them.
- rebind443's forward-declaration test was "the bare token occurs anywhere in the row", so an in-place retype onto a class the row declares
  LATER (or never) failed clang. Decide by libclang declaration order (rebind480 E2): 5 of 21 failing rows then passed.
- The in-place generator still fails clang on by-value stand-in classes (CDefPointer<X> v CDefPointer<const Y>, CShapePointer v
  CCountedPointer<NShape::CShape>), nested PDB types (CFileInstaller::CActiveFile) and std containers: those are model / header ports.
- A local model keyed `struct` where the PDB says `class` makes the respell bind `AAU...` instead of `AAV...`: objgate's UND-delta check
  catches it (0x00449CB0), the vland grade does not.
- ref_scan's identifier rule is useless for common identifiers (GetPItem 3,820 sources, SetPItem 2,909): the cap (80) makes them TOO_MANY.
  A stand-in class token in the spelling (`CThing_00810fe0`) found in no header narrows soundly (raretok480.py): 2 deletes proven that way.
  NEVER lock the candidate set before applying the cap: tablescan480's first run locked 4,686 rows for ~10 minutes (released).
- A rewitness must name a row whose compiled HEAD object binds the symbol (D5). A retail-reference sample (witness480.py) found a binder for
  only 1 of 7 TOO_MANY symbols: most rows that call those targets already use other spellings.
- Census candidates whose landed TEST fails clang only in VC7.1 headers can still be census-compiled from the row source alone
  (ref_scan480 --no-tests); the census reads the object, not the test.
- The coordinator lands while agents run: the repo table and other rows changed mid-run (find -newer shows the landing). Re-diff orig/
  against the repo right before hand-back, and read the table at finalize time, not at generation time.
- llvm-undname needs a trailing newline on stdin, or it prints nothing.
