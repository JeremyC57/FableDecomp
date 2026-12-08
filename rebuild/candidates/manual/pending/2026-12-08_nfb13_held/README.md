# NFB13 held work (2026-12-08)

Agent NFB13 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB13.md`), coordinator account A.
- Four runs landed, 18 rows: `batches/2026-12-08_landing_nfb13_{b12b17,cam2,b12b18,rsz}`.
- One run is parked (rbt, 3 rows); the rest is held. Agent files: AGENT_*.tsv / AGENT_NOTES.md. Run drafts: runs/.

## Parked: runs/rbt (F-NFB12-4, the 0x00AD3720 half; 3 rows, all strict RELOCATION_MATCH)
- The rows:
  - 0x00AD6B50 fill<CUniqueVertex*>: binder port.
  - 0x00AD6360: self -> std::__copy_backward<CUniqueVertex*,CUniqueVertex*,int>.
  - 0x00AD6FF0: self -> std::__copy<..., int>.
- Its add line binds the 5-argument `_Rb_tree<unsigned long>::operator=` to 0x00AD3720 (CIndexList set<unsigned long>, Ego_r). Today the table binds
  that symbol to 0x00512CE0 (witness 0x00517060), so all three rows grade WARN RELOC_CONFLICT.
- **R-NFB13-3 (coordinator):** 0x00512CE0 is set<long>. Agent NFB14's mapdesc run (PRIORITY nfb14) respells that binding to the long
  spelling. rbt lands after it, re-graded at that HEAD.
  - If the pair is then already in the table, drop rbt's add line.
  - Re-grade recipe: AGENT_NOTES.md.

## Held (AGENT_HELD.tsv)
- H-NFB13-1, 0x0143BDB0 g_OpenAL: needs a 27-row family port off the row-local CAudioContext g_AudioContext. Neither spelling is in a PDB set.
- H-NFB13-2, 0x00A25530: its T3 lines (access1 / access2 / nf317 / nf321) are open.
- H-NFB13-3 / -4, shape3 (0x00762E10 / 0x007624E0):
  - The header port is DIFFER 99 v 101. What remains needs 0x007624E0's body chain in the same object, so it is object mode.
  - The draft (with the `NShape_CClosedShapeBase.h` FABLE_RETAIL_NSHAPE_CSHAPE_GETPOINTSLIST opt-in) is in runs/shape3/held.
  - nf303 waits on it.
- H-NFB13-5, 0x00C19250: this is the virtual `??1PKCTRRedblackTree@@UAE@XZ`. About 55 A binders use QAE through local models; one family port
  (R-NFB13-1).
- H-NFB13-6, 0x00C2C8F0: a CEventScript member. It waits on the libpk/CEventScript.h declaration and B's answer on "HandleEvent" (R-NFB13-2,
  COORDINATION_LOG).
- H-NFB13-7, 0x00C36340:
  - The PDB OnActivate spelling is virtual, but the address is in no vtable.
  - Its only caller 0x00C36430 has to be identified first (F-NFB11-3).
- Not done: the remaining fills (identification holds in NFB12's TRIAGE) and F-NFB12-3 (the CSymbolMap header reconciliation of 0x006F9BE0).
