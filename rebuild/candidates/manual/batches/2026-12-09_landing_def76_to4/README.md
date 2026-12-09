# Landing def76_to4 (2026-12-09, account A, agent DEF76)

Five rows, selves unchanged, bytes unchanged (0x004AA340, 0x0077FDC0, 0x007B41A0, 0x00CDCC00, 0x00CDCF60): part 4 of 4 of the 0x009E2560
family. The callee goes from the made-up `TransferOut_009e2560` to `CPersistTraitsSLONG::TransferOut` (Ego_r.pdb + FableWin.pdb) through the
existing opt-ins of engine/CPersistTraits.h. No header change.
- Table: 1 delete (`?TransferOut_009e2560@@YIXPAVCPersistContext@@JPAJ@Z`, witness 0x004AA340). No tracker move, no queue line change.
- No T3 pull: three CPersistContext::TransferMap rows (0x00463334, 0x00475026, 0x0047550F) still bind a stand-in line at 0x009E2560 and are
  held behind T3 nf291 (RN76-3: no waiver, port nf291 first), so T3 nf303 0x009E2560 stays open and the address stays split.
