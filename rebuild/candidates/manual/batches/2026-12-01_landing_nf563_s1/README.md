# NF563 landing (2026-12-01): twelve slot-named engine rows and the F561-8 CTCCreatureOpinionOfHero unit

The hand-back is in `pending/2026-12-01_nf563_handback/`. Rulings NF563-1..3 are in BRIEF_NF_BATCH.md.
Batches: `_s1/` (this one), `_f8/`. 15 rows; agree_pdb 32,587 -> 32,602 (15 moves).
Landed with `land_all.sh` against NF562's post-landing tracker dump; every stage passed on the first run.

## Runs
- **S1 (12 rows, NF554-1 slot rows):** 0x00A0D400 CAInputProcess::IsInputEventToBeSentToThisInputProcess, 0x006B7320
  CEnvironment::PeekWindSpeed, 0x00A76290 CNavBlockedQuadTreeNode::GetMemoryUsage, 0x006CB5F0
  CGroundNavigatorExternalInterface::IsPlayer, 0x004E1225 CDecapitationDef::Copy, 0x004DF6F4 CFireheartMinigameDef::Transfer,
  0x00BCDF50 / 0x00BACF90 / 0x00BBCEB0 (the three CEnginePrimitiveManager*::CreateInternalPrimitive rows, NF557's 0x00BAA820 form),
  0x00A4E150 C3DAnimation2::GetMovementAtTime, 0x00ABCF40 C3DMeshFilePrimitiveChunk::ReadFromFile, 0x0087EBD0
  CCombatAction_KickThingOnGround::FinishAction.
- **F8 (3 rows, F561-8):** 0x00958CB0 / 0x00958E20 / 0x00930EE0 onto engine/CTCCreatureOpinionOfHero.h, calling the
  FindMostRecentDeed template instance 0x006610C7; their three same-TU stand-in table lines are deleted.

## Pulled at landing
0x00BEAA50 (CWaterPatchMesh::CanRelocateData; RN563-2): it carried a row-local one-member CEngineLandscapeMap model while
`engine/_quarantine/CEngineLandscapeMap.h` exists and declares the member, so NF561-2 applies. It is reissued with that include.
Held at hand-back: the four RN561-1 sort rows (NF563-1, a pk_all tools item), 0x00BABF70 (F563-4, R499-2); 0x00401690 moved to
NF564's CDiskFileWin32 unit; header lane 0x00A00940 (F563-2) and 0x00B481E0 (F563-3), now HP34 items. See HOLDS.tsv.
