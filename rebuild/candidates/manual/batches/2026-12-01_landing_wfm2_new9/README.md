# 2026-12-01 landing wfm2_new9: nine parked rows landed as new rows

Owner order (2026-12-01): rows that match retail but are not landed get fixed. Source: the wfm1 batch grade of the 421 parked rows
(`pending/2026-12-01_wfm1_matches`) and the wfm2 finisher + verifier workflow (`pending/2026-12-01_wfm2_handback`).

Rows (all RELOCATION_MATCH, test PASS, stock strict grade at HEAD 04dc4d250d; purity genuine):
0x009F3DA0 CSurface::CopyToMemoryB8G8R8A8, 0x0096A3C0 CAIStateGroup_WhisperPotionCombat::GetValidJumpPosition,
0x00A1B5A0 CNavigatorAStar::GetRandomNavigablePos, 0x00A4CEC0 / 0x00A4D330 C3DAnimation2::CalcLocalTransformations /
CalcLocalBoneTransformation, 0x00A6CC10 CPhysicsMesh::GetMeshDataFromFileData, 0x00AB4BB0 CMouseDX::GetNonExclusiveModeDeviceMouseEvent,
0x00B4EF80 CEngineShadowRenderer::UpdateSpotLightShadowSpace, 0x00D89710 NScript::CQ_HeroSoulsNostroScript::DealWithCreatureGeneration.

- Tracker against the wfn2 base: 0x009F3DA0 and 0x00A1B5A0 enter as agree_pdb; no other status moves; agree_pdb 32,800.
- 0x009F3DA0 lands under R-LINKORDER-1 (its 58-byte `??_GCSurface` copy; owner 0x004979A0 has the 36-byte EQ copy). DEBT: its
  GetWidth / GetHeight copies equal landed 0x009F3B00's HEAD copies.
- 0x0096A3C0: landed binder 0x0096AAD0 still binds the stand-in FindValidCombatPositions here. PRIORITY respell (F-WFM2P1-4).
- 0x00A1B5A0: the anonymous-namespace datum at 0x013D27D0 carries a per-TU hash (same form as landed 0x00A1AD40 / 0x00A1E110).
- Flags: 0x0096A3C0 /Gr; 0x00A6CC10 /Gr /GS; 0x00B4EF80 /d2inlT314; 0x00D89710 /d2inlT64.
- Held from the same workflow (10 rows): `pending/2026-11-29_research/HOLDS.tsv`.
