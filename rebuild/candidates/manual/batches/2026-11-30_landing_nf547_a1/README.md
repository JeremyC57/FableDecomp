# NF547 landing (2026-11-30): fifteen rows at CF and above: CRenderManagerCore draws, the CTCPerceiveThing sight setters, ReadAsStringUntilWholeString

The hand-back is in `pending/2026-11-30_nf547_handback/`, with its screens in `screen/` and its probes and rival check in `evidence/`.
The rulings are NF547-1 and NF547-2 in BRIEF_NF_BATCH.md. Batches: `_a1/` (this one) and `../2026-11-30_landing_nf547_{a2,u1,i2}/`.
15 rows; agree_pdb 32,408 -> 32,422 (14 moves). Landed with `land_all.sh` against NF546's post rec dump.

## Runs
- **I2 (1 row): 0x009BA170 -> `?ReadAsStringUntilWholeString@CStringParser@@QAE_NABVCCharString@@AAVCParsedItem@@@Z`** (NF545-1).
  - The name rests on Ego_r order plus the elimination test.
  - NF547's rival listing covers 0x009B9530..0x009BA900 and includes the CParsedItem entries; no rival.
  - The catalog is relabelled from 0x009BA110's leaf name.
  - The strict warning set is the same as HEAD's (HEADER_POLICY on both sides, as the landed 0x009BA110 reads).
  - No table line held the old PAV / PAV spelling.
- **U1 (3 rows, unit 0x00744ED0): SetExtendedSightRadius 0x00744500 and SetSightRadius 0x00744540**, with their owner
  CTCPerceiveThing::OnCreate 0x00744ED0, which keeps its self. Under NF547-2:
  - OnCreate's same-TU copies take plain `inline`, so its 157-byte leaf stays raw-equal.
  - The rows are in the row-carried pick-any form.
  - The landing's own pk reads both copies EQ at 0x00744500 / 0x00744540.
  - The definer link adds 0. The strong-row form (v1) added 2.
- **A2 (2 rows): CRenderManagerCore DrawCurrentBuffersAsTris / Indexed, texture-array overloads.** These land under NF545-2. The link
  adds 0 by symbol; its two extra lines are both `?AttachTextureToStage@CRenderManagerCore@@QAEXJPBVCTexture@@@Z`, which 41 landed
  objects already define.
- **A1 (9 rows):**
  - CRenderManagerCore SetVertexFormat, DrawCurrentBuffersAsIndexedTris, AsTriFan, AsPointList and BeginRender;
  - CTCPhysicsBase::CalculateRadius 0x006AFE20 (self-only);
  - CHandleBasedMemoryPool::UpdateLargestFreeArea 0x00A01F80;
  - CThingGameObject 0x008389A0;
  - CTCWife::IsOfferingSex 0x006CEEA0.

## Not landed
- **0x009FC4F0:** held on the callee gate; it lands with 0x009FC210 after F547-8.
- **The CHandleBasedMemoryPool unit (NF547-1):** goes to NF549 as an Option S unit.
- **0x007305F0:** F547-4.

## Before landing
- **Marker:** written by hand first.
- **orig/:** renamed to `<addr>.cpp` in the landing copy.
- **Census:** precheck's class-token hits outside the rows are other overloads (0x009BA440, 0x00A0AE10, 0x00A0AD40) and callers
  declaring the PDB spelling (0x006D0410, 0x006D0590).
- **pk evidence:** no `leaf=y` NEQ.

## Checks
- **land_all.sh:**
  - The first run stopped at the claim check because the claim was not yet done; nothing landed.
  - On the second run, pre was OK on all four runs. Land: 1 + 3 + 2 + 9, 0 held; multi-target 21 -> 21; relabel 1.
- **Tracker:** exactly the 14 expected moves, giving agree_pdb 32,422.
- **pk:** 0 leaf-referenced NEQ and 0 reach-only NEQ.
- **Re-witness:** 0 missing pairs.
