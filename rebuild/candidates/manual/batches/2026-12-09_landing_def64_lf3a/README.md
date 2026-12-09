# Landing def64_lf3a (2026-12-09): five long-key find binders drop their made-up map names (nfb21, D-NFB17-1 sub-run 1)

Agent DEF64 (brief `pending/2026-12-06_alloc_factories/BRIEF_DEF64.md`, queue `PRIORITY nfb21`), coordinator account A. Agent README: AGENT_README.md.

- Binder ports, selves unchanged, no header or test change: 0x004CE4E0, 0x006C58F0, 0x00701940, 0x007F98E0, 0x00802890. Each now calls
  its tree find by the callee's own std spelling instead of a local map model.
- Table:
  - 5 deletes: the made-up CIndexTextMap / COpinionDeedMap / CToleranceMap / CDistanceMap / CTargetingRangeMap find lines.
  - 2 adds: the self spellings at 0x004D0980 and 0x006C7830.
- Gates:
  - pre PASS; lander 5 landed, 0 held; multi-target 21 -> 21.
  - Tracker: exactly the 4 expected moves (004d0980, 006c7830, 00701fc0, 007f9830: split_unknown -> agree_std).
  - pk --leaf OK (1 NEQ debt line, also NEQ at HEAD); re-witness 5 of 5; post PASS.
  - Strict is identical to HEAD (R-NFB11-3).
