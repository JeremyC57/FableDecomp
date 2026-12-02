# wfm4 landing (2026-12-02): unit OPIN, new row 0x00700AE0 COpinionReactionManager::GetOpinions + owner 0x004538EB

Round brief: `pending/2026-12-01_wfm4_handback/BRIEF.md`; hand-back `pending/2026-12-01_wfm4_handback/OPIN/`.

- Header: engine/CTCCreatureOpinionOfHero.h gains the size-body COpinionSet constructor opt-in (F-WFM2P1-1; inline ctor under
  `#pragma optimize("s", on)` in the header, add-only). Owner 0x004538EB COpinionSet::COpinionSet ported onto it (land_all run
  `2026-12-02_landing_wfm4_opin_opin`): its object now emits the pick-any form, which removes HEAD's LNK2005 004538EB v 00678760.
- New row 0x00700AE0 `?GetOpinions@COpinionReactionManager@@ABEXPBVCTCCreatureOpinionOfHero@@AAVCOpinionSet@@PBVCTCOpinionSource@@@Z`
  (PDB), no flags: includes the header plainly (the wfm2 draft wrapped its whole #include in a size pragma, the hold); RELOCATION_MATCH
  strict on top of the owner unit, test PASS; its ??0COpinionSet copy is raw-equal to the ported owner. No tracker move (self already
  agree_pdb by its binders).
- Debt (R-WFM4-5): the strong ?GetOpinions pair against landed 0x00701750's visibility-only copy (138 v 1322 bytes) is R3 debt; both
  Option S probes failed (plain inline ctor; /d2inlT40). Follow-up F-WM4OPIN-1: a COpinionReactionManager same-TU unit or object mode.
  R-WFM4-4: name_gate FAIL(1) at 0x004365B0 is the pre-existing LowerBound split. F-WM4OPIN-2: three landed rows still emit a 59-byte
  ??0COpinionSet pick-any copy that differs from the owner (0x00678760, 0x00701750, 0x00771660).
- Verifier: landable, may_land 0x004538EB 0x00700AE0; notes only.
