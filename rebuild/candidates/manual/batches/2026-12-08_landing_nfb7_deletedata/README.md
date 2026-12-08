# Landing nfb7 (2026-12-08): agent NFB7's runs deletedata, ondie (+ ondie2), libpk (+ libpk2), unsheathe; ondiecd held

Agent NFB7 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB7.md`), coordinator account A. 19 rows landed, 14 selves respelt to PDB
spellings (one descriptive: 0x00C3A950), 6 add-only header opt-ins (logs/ppid.txt: 395 includers, 0 differ), 18 reloc_bindings deletes,
4 derived witness adds (logs/HAND_TABLE_CHANGES_applied.tsv). Agent files: AGENT_* in this folder; each run's README is its record's
AGENT_README.md. No account-B address is touched.

## Records
- `_deletedata` (7 rows): CCountedPointer<T>::DeleteData / Reset for CLightningBranch, CLightningBeam, CProfileManager; ~CLightningBranch.
  Opt-ins FABLE_RETAIL_CTCLIGHTNINGNODE_BRANCH_DTOR_DECL, FABLE_RETAIL_CTCWILLLIGHTNING_BEAM_DTOR_DECL.
- `_ondie` (5 rows) + `_ondie2` (0x00AECCA0): ~CParticleEmitterDatabase, ~CRandomAppearanceMorph and their DeleteData / Reset. Opt-ins
  FABLE_RETAIL_CPARTICLEEMITTERDATABASE_DTOR_DECL, FABLE_RETAIL_CRANDOMAPPEARANCEMORPH_DTOR_DECL. 0x00AECCA0 was held at the first land
  because the agent's new test printed `OK_00aecca0`, not the catalog PassPattern `00aecca0_TEST PASS` (the bytes matched); the coordinator
  changed only that printf and re-landed it as `_ondie2`.
- `_libpk` (0x00C3A950) + `_libpk2` (the four callers 0x00C2D210 / 0x00C2D5E0 / 0x00C38CD0 / 0x00C118E0): the agent's RESULTS.tsv wrote
  `unchanged` in the old / new columns for the callers, which the lander compares with the object's symbol; `_libpk2` carries the real
  symbols (RELOCATION_MATCH PASS, pk + witness PASS). `_libpk`'s post pk FAIL lines ("`# leaf` line does not name unchanged") are that artifact.
  New descriptive line 0x00C3A950 `?SetTarget@CInterpolatedFloat@@QAEXMM@Z` (style), so it tracks agree_descriptive, not agree_unverified.
  Opt-in FABLE_RETAIL_CFADER_SETVALUE_DECL (libpk/CFader.h).
- `_unsheathe` (0x005CC091 `??1CCreatureAction_UnsheatheItemFromInventory@@UAE@XZ`, Ego_r + FableWin): opt-in
  FABLE_RETAIL_CCREATUREACTION_UNSHEATHE_IMPLICIT_DTOR (wraps the user-declared dtor in #ifndef; same form as sibling 0x0048C950).

## Coordinator rulings
- **RN-NFB7-1 (T3 pulls).** nf291 (0x006753B0, line 210: 0x00675B10's local CMember_006753b0 stand-in, now ported) and nf423 (0x005CC091,
  line 2904) are pulled. The 5-byte `??1?$CCountedPointer@VCCreatureActionBase@@@@QAE@XZ` copy is not leaf-bound and was bound at HEAD:
  debt under the 2026-11-21 rule, re-booked as T3 line `nfb7 0x0048C5C0` (D-NFB7-4). The ondie copy `??1?$CArray@VCBodyPartMesh...` is
  booked the same way (`nfb7 0x006755A0`, D-NFB7-1).
- **RN-NFB7-2 (H-NFB7-1 granted).** engine/CThingBodyReorienter.h is in T1B5's former header set; T1B5 is done, so account A takes it:
  the next naming agent lands ondiecd (`pending/2026-12-08_nfb7_ondiecd_held`) with FABLE_RETAIL_CTHINGBODYREORIENTER_DTOR_DECL after a regrade.
- **Not applied:** the slot witness `??_E?$CParticleUpdateParameters@KK@NParticleEngine@@UAEPAXI@Z` (never ??_E), and two leaf witnesses whose
  targets have no landed self (0x007A0770 ~CLightningBeam, 0x009F9020 ~CProfileManager): the gates pass without them.
- R-NFB7-1..3 (libpk virtual-slot signatures in shared headers) stay open: `PRIORITY nfb9`.

## Tracker
17 moves; one differs from AGENT_EXPECTED_MOVES_ALL: 0x00C3A950 lands at agree_descriptive (its new descriptive line), not agree_unverified.
