# wfr3 landing (2026-12-02): closure pool C04, 5 binder rows, 5 naming moves

Hand-back: `pending/2026-12-01_wfr3_handback/C04/`.

- Rows: 0x004364C0 (calls ?GetFadeInOutAlpha@CFadeInFadeOutBase@@QBEMXZ; its self keeps the CDisplayEngine_Methods carrier, a
  header-lane case), 0x00513830 (__uninitialized_copy<CMapInfo>, calls ??0CMapInfo@@QAE@ABV0@@Z), 0x008EAC30 (self
  CModeHoverBase::AnimUpdate, calls UpdateHoverAnim; row-local CModeHoverBase gains a vfptr: no engine header, siblings 0x008EA9B0 /
  0x008EACB0 model it the same way, DEBT), 0x00895DB0 + co-row 0x00895DE0 (??RCOpenDoor@@QBEXPAVCThing@@@Z).
- Moves: 0x004348D0 0x005110B0 0x008AD530 0x008EA9F0 split_fixable -> agree_pdb, 0x008EAC30 standin -> agree_pdb; agree_pdb 32,885.
- Pulled by the verifier (blocks): 0x008658B0, 0x009F6FE0, 0x00A2D6C0 each emit an implicit copy ctor / operator= as pick-any beside a
  landed out-of-line NoDuplicates owner (0x00864F80, 0x009F69B0, 0x00A2CF50): header lane needs an out-of-line declaration opt-in
  (CFlash in engine/CTCCreatureHitNotification.h, CInputEventPackage, CMeshBankStateBlock::CLODStateBlock). 0x00967650 typed the pub
  pointer CIntelligentPointer<CThing>; the PDB and engine header say CThingBuilding: re-port.
- Gates: land_all pre / land / relabel / tracker (exactly 5 moves) / pk / witness OK; purity genuine; multi-target 21 -> 21.
