# APPEARANCEENTRY_RESIZE: std::vector<CAppearanceModifierGraphics::CEntry>::resize and CAppearanceModifierGraphics::TransferBinaryIn

## Names
- 0046ffd0 ?resize@?$vector@UCEntry@CAppearanceModifierGraphics@@V?$allocator@UCEntry@CAppearanceModifierGraphics@@@std@@@std@@QAEXIABUCEntry@CAppearanceModifierGraphics@@@Z. The callees 00470019 (erase) and 0047005b (_M_fill_insert) are landed under this element type; ?TransferBinaryIn@CAppearanceModifierGraphics@@.. is in Ego_r.pdb and FableWin.pdb, and landed 0046fe40 binds it at 0046fee9. Claim 0046fee9.
- 0046fee9 ?TransferBinaryIn@CAppearanceModifierGraphics@@QAEXAAVCMemoryDataInputStream@@@Z. The callees 00470019 (erase) and 0047005b (_M_fill_insert) are landed under this element type; ?TransferBinaryIn@CAppearanceModifierGraphics@@.. is in Ego_r.pdb and FableWin.pdb, and landed 0046fe40 binds it at 0046fee9. Claim 0046fee9.

## Rows to edit (2; symbols and opt-ins: rows.tsv)
- 0046ffd0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/APPEARANCEENTRY_RESIZE/src/0046ffd0.cpp): STLport form on the real element type; new self.
- 0046fee9 (draft, NOT compiled: /opt/fable_lane/sr/sheets/APPEARANCEENTRY_RESIZE/src/0046fee9.cpp): the shared class with a new declaration opt-in; new self.

## Settled: do not decide again
- If the shared vector does not expand size() under the size pragma, keep the row's own three-word model as member type inside a local class named CAppearanceModifierGraphics: only the self and the callee name matter for the link.

## Read or inferred
- Read: both rows, both callees, the header.
- Inferred: the member expression in 0046fee9 (it was a bare three-word vector).

STATUS: READY TO TRY (0046fee9 is the shape question)
