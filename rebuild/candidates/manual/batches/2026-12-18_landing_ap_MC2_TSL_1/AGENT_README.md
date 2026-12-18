# MC2_TSL_1: NUISystem::CTextSlider::ChangeState 0x00548F40

Gated KIT_MC2_TSL_1_GATES_PASS on origin/FullDecomp f8cb64a010 (logs/land_check.log): regrade 1/1, pk_all NEQ 0, 0 LNK2005, moves 1 expected 1.

- New row 0x00548F40 CTextSlider::ChangeState(unsigned long): 599 B, RELOCATION_MATCH, test PASS.
- Identity: CTextSlider's primary vtable 0x01248A8C slot 48 (0x01248B4C, the CComponent::ChangeState(unsigned long) slot). The name and leaf come from Ego_r.pdb 0x005C2B70 and FableWin.pdb 0x022753A0.
- Built on the shared headers (engine/NUISystem_CTextSlider.h, NUISystem_CManager.h, NUISystem_CAction.h, NUISystem_CActionParamSLONG.h). It has no local models and no header changes.
- It follows the same shape as the landed sibling CSlider::ChangeState 0x0054A990.
- Tracker: 00548f40 - -> agree_pdb.

## Landing
- Queue subject: `land: MC2_TSL_1, the front-end text slider's state change gets its body, 1 row (missing-code kit MC2_TSL_1)`
- Body: `Adds NUISystem::CTextSlider::ChangeState 0x00548F40 (vtable slot 48, named in both PDBs), RELOCATION_MATCH with a passing test, on the shared CTextSlider / CManager headers with no header change. It mirrors the landed CSlider::ChangeState. Move: 00548f40 - -> agree_pdb.`
