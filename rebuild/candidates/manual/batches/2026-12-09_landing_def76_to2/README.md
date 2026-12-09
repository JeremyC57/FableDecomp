# Landing def76_to2 (2026-12-09, account A, agent DEF76)

Eight rows, selves unchanged, bytes unchanged (0x0040FBA0, 0x0040FA20, 0x004AA410, 0x004CBD30, 0x004CBE00, 0x0057F78F, 0x005CC6C0, 0x005D8185):
part 2 of 4 of the 0x009E2560 family. The free stand-in `?TransferOutLong@@YIXPAVCPersistContext@@PAVCCharString@@PAJ@Z` becomes the two-PDB
`?TransferOut@CPersistTraitsSLONG@@SIXAAVCPersistContext@@AAVCCharString@@ABJ@Z` through the existing opt-ins of engine/CPersistTraits.h.
- No table change here (the stand-in line's witness 0x00405A10 is in part 3). No tracker move, no queue line change.
- Test shipped for 0x0057F78F: a linked test whose callee definition is respelled with the same body (the row would not link without it).
- 0x0057F78F's pick-any copy of `CPersistTraits<long>::TransferOut` is NEQ at HEAD and new alike; evidence/COPYCMP_head_new.txt shows equal
  bytes and one relocation symbol substitution.
