# Landing def76_to1 (2026-12-09, account A, agent DEF76)

Seven rows, selves unchanged, bytes unchanged (0x0040E910, 0x0040F970, 0x004B8680, 0x00685860, 0x007AD7D0, 0x006859F0, 0x0057F95E): part 1 of
4 of the 0x009E2560 family. Three free stand-in spellings of the callee (`TransferOutLong`, `AppendIntegerText_009e2560`, `@Transfer_9e2560@12`)
become the two-PDB `?TransferOut@CPersistTraitsSLONG@@SIXAAVCPersistContext@@AAVCCharString@@ABJ@Z`, through the existing opt-ins of
engine/CPersistTraits.h. No header change.
- Table: 3 deletes, 0 adds (PDB spelling already bound, witness 0x00566360). No tracker move and no queue line closes in this part: the
  address stays split until the self row 0x009E2560 (T3 nf303 target) is respelled in part 4.
- Source detail: 0x006859F0's four `int` locals and 0x0057F95E's enum-typed local became `long` so the `const long&` binds directly.
- Compile census for the family: 106 sources naming a 0x009E2560 spelling; 30 objects bind six free stand-ins, 17 the PDB symbol.
