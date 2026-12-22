# PRIVATE_MEMBERS: members whose access differs from both PDBs

## Names
- 00825440 ?SetSizeZAt@CHeightMap@@AAEXABVC2DCoordI@@M@Z. Sources: Ego_r and FableWin agree on every name below.
- 00a02170 ?EndCritical@CHandleBasedMemoryPool@@AAEXXZ. Sources: Ego_r and FableWin agree on every name below.
- 0099b3c0 ?AllocStringData@CWideString@@IAEPAVCWideStringData@@PBGJ@Z (right at HEAD). Sources: Ego_r and FableWin agree on every name below.

## Rows to edit (7; symbols and opt-ins: rows.tsv)
- 00825440 (draft, NOT compiled: /opt/fable_lane/sr/sheets/PRIVATE_MEMBERS/src/00825440.cpp): real parameter type (const C2DCoordI&, two longs) and private; new self.
- 008f60c0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/PRIVATE_MEMBERS/src/008f60c0.cpp): private, and its own name: engine/CHeightMap.h and both PDBs say ?AlterHeightBy@CHeightMap@@AAEXJJM@Z (long, private).
- 00a02170 (draft, NOT compiled: /opt/fable_lane/sr/sheets/PRIVATE_MEMBERS/src/00a02170.cpp): a member of the class instead of a free __fastcall function; new self.
- 00a02140 (draft, NOT compiled: /opt/fable_lane/sr/sheets/PRIVATE_MEMBERS/src/00a02140.cpp): BeginCritical is private too; new self.
- 00a028b0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/PRIVATE_MEMBERS/src/00a028b0.cpp): the helper class CHandleBasedMemoryPool_Methods goes: a narrow CHandleBasedMemoryPool with the protected member; new self.
- 00a62e40 (draft, NOT compiled: /opt/fable_lane/sr/sheets/PRIVATE_MEMBERS/src/00a62e40.cpp): the three members get their PDB access; the derived pool is a friend.
- 0099b9a0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/PRIVATE_MEMBERS/src/0099b9a0.cpp): AllocStringData stands under `public:`; move it to the protected part (home 0099b3c0 is right).

## Settled: do not decide again
- Access letters only (and long v int, pointer v reference): no byte can move, except that 00a028b0 changes its model; the load of +0x438 is the same.
- Private rows need no friend for a declaration-only model of another function of the same class.

## Read or inferred
- Read: both PDB sets, sources, retail bytes of 00a028b0 in its own note.
- Inferred: nothing.

STATUS: READY
