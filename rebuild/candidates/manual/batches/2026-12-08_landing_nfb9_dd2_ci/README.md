# Landing nfb9 (2026-12-08): agent NFB9's runs ondiecd, dd2_ci, dd2_psc, dd2_shared, dd2_hlb, dd2_snd, inv581, unsheathe2

Agent NFB9 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB9.md`, queue line `PRIORITY nfb9`), coordinator account A. A's own naming
debt after NFB7; no account-B address is touched. 17 rows landed in 8 records, 16 tracker moves (exactly the expected set), 3 add-only header
opt-ins (logs/ppid.txt: 67 includers, 0 differ), 7 derived witness adds (logs/HAND_TABLE_CHANGES_applied.tsv). Agent files: AGENT_* in this
folder; each run's README is its record's AGENT_README.md.

## Records
- `_ondiecd` (0x00668ED0 `??$checked_delete@VCThingBodyReorienter@@@boost@@YIXPAVCThingBodyReorienter@@@Z`, FableWin, one PDB): opt-in
  FABLE_RETAIL_CTHINGBODYREORIENTER_DTOR_DECL (H-NFB7-1, granted in RN-NFB7-2). Lands NFB7's held delete `??1CTCMapwho@@QAE@XZ 00863790`.
  Supersedes `pending/2026-12-08_nfb7_ondiecd_held`.
- `_dd2_ci` (4 rows): DeleteData / Reset <CCreatureInteraction>, ~CCreatureInteraction, binder 0x00662970. Opt-in
  FABLE_RETAIL_CCREATUREINTERACTION_DTOR_DECL.
- `_dd2_psc` (2 rows), `_dd2_shared` (2 rows), `_dd2_hlb` (2 rows; opt-in FABLE_RETAIL_CHEROLOGBOOK_DTOR_DECL, its two trailing static
  asserts pinned with FABLE_STATIC_ASSERT_AT): DeleteData / Reset for NParticleEngine::CPSCManager, C3DSkeletalMorphParameter::CShared, CHeroLogBook.
- `_dd2_snd` (0x009A6C00, 0x009A72D0): DeleteData / Reset <CASoundManager>, **descriptive** (no PDB has the instantiation; T from the
  CSystemManager +0x7C member and retail RTTI). Two descriptive_names lines added (basis `style`).
- `_inv581` (0x00581D8E): self QAE -> QBE (three PDBs), ported onto engine/CTCInventory.h. Unblocks T1B6's 0x0062A180.
- `_unsheathe2` (binders 0x008CD820 / 0x008CDA30 / 0x00AF1600): they now call `??1CCreatureAction_UnsheatheItemFromInventory@@UAE@XZ` and
  `??1CSymbolMap@@UAE@XZ`. The first land was refused: the rewitness of `??1CSymbolMap@@QAE@XZ 006fd040` from 0x00AF1600 to 0x006F9BE0 names a
  witness outside the run. The coordinator moved that line to the record's HAND_TABLE_CHANGES.tsv, applied it by hand, and re-landed the run:
  3 landed, pk + witness + hand stages PASS.

ICF: none (one name per address in each PDB; each body is its own call or store target).

## Coordinator rulings
- **R-NFB9-1 (accepted).** inv581's port emits three unreferenced, reloc-free STLport COMDATs from engine/CTCInventory.h (vector<long> const
  operator[] / size / begin). They are accepted under GOTCHAS R1 (pick-any helper COMDATs; census only for NoDuplicates). The T3 line nf317
  0x00581D8E is pulled.
- **T3 pulls (5, exact lines, each run's T3_PULL.tsv):** flatten2 0x0048D890 / 0x00AECBF0 / 0x00A47040, nf311 0x00AECA80, nf317 0x00581D8E.
- **Derived witness adds:** 7 of 8 applied (each symbol is its target's own self). Not applied: the STLport vector dtor add for 0x00AECA80,
  whose target has no landed self.

## Left open (queue line `PRIORITY nfb9b`)
- Held binders: 0x0048A1A0 (needs CHeroLogBook's inline STLport ctor), 0x009A6610 (engine/CSoundManagerLH.h is abstract and has no ctor
  declaration), 0x006DF970 (T3 route4-identity).
- The four binders still calling the QAE CSymbolMap dtor spelling: 0x006F9BE0, 0x006FD330, 0x006FD400, 0x00AF2160. The line
  `??1CSymbolMap@@QAE@XZ 006fd040` goes when they are ported.
- Name fixes found in passing: 0x008CD820 / 0x008CDA30 FinishAction are virtual (UAE) in their headers (AGENT_NAME_FIXES.tsv).
- Debt: D-NFB9-1 (0x00AEBE20), D-NFB9-2 (0x00A454F0 / 0x00A455A0), both NEQ at HEAD and unchanged.
- Brief item 4 (H-NFB3-2 0x007713C0; GetDef candidates 0x007719C0 / 0x0056D0C0 / 0x00771510): not started.
