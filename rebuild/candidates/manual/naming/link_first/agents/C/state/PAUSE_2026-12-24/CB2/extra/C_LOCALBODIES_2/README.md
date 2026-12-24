# C_LOCALBODIES_2: SetupRenderModeShadersAndConstants joins the unit of RenderMeshPrimitive

Account C kit (builder CB2), from plan C6, group LOCAL_DECL: 1 row, 0x00BA2350. It joins the landed unit 0x00BA5260, which does not change. No name, flag or header changes. Built with `respell_batch.py prep / build` (identity line in `logs/HAND.tsv`, edit in `logs/edits.patch`). Built at fbdbb63ea5. It needs no other open kit.

## 1. What changes, and why

**Problem.** Retail compiled 0x00BA2350 SetupRenderModeShadersAndConstants and 0x00BA5260 RenderMeshPrimitive in one file. Ego_r and FableWin both have them in Engine_Primitive_Manager_Static_Meshes.obj. Our two rows had one file each, with the same text of about 970 lines.

**Edit.** 0x00BA5260 is the unit. 0x00BA2350 has no code of its own any more and includes that file (Option S, `OPTION_S.tsv`). The file of 0x00BA5260 is not in the kit. Two comment sentences in it still say that both files carry the same code; they can be corrected when the file changes for another reason.

**Eleven functions with a landed row of their own lose one copy each.** A link takes one object of a unit, so 0x00BA2350's own copies go. The copies in 0x00BA5260 stay as at HEAD, with the bytes of the landed rows. Step 6b of the gate lists them as HEAD's debt, because the parent unit carries them.

## 2. Open work: 0x00BA50A0 and 0x00BA6240

Both come from the same retail file. They are not in this kit.

**Why not.** At HEAD 0x00BA50A0, 0x00BA5260 and 0x00BA6240 all define SetupStaticBlocks as a strong function. If 0x00BA50A0 joins the unit, 0x00BA6240 is still left with a second definition, and step 6b stops. So the two rows have to be solved together.

**What 0x00BA50A0 has wrong today.** Its object defines five functions with other bytes than their landed rows:

| Landed row | Function | Bytes in the copy / landed row | Used by 0x00BA50A0 |
|---|---|---|---|
| 0x00BA4A40 | SetupStaticBlocksBlankTextures | 304 / 463 | yes |
| 0x00BA9360 | GetDiffuseTexture | 544 / 613 | yes |
| 0x00BA95D0 | GetBumpTexture | 535 / 597 | yes |
| 0x00BA9830 | GetReflectionTexture | 494 / 570 | no |
| 0x00BA9A70 | Get2DAlphaMaskTexture | 496 / 563 | no |

As a thin row of 0x00BA5260 it matches and has none of them.

**What stops 0x00BA6240.** It does not match with the text of the unit. The difference is the inline function CRenderManagerCore::FlushRender. 0x00BA5260 calls `PD3DDevice->SetStreamSource(0, 0, 0, 0)` there; 0x00BA6240 has `SelectVertexBuffer(0, 0)`.

- FableWin has FlushRender out of line at 0x02CABE80, 909 bytes, and Ego_d has it with the same length. Ego_r has none. The code at 0x02CABE80 calls SetStreamSource directly, keeps the result in a variable with an assert, does the same with SetIndices(0), and runs through the texture stages. The other branch of that loop is a debug check with GetTexture and Release. So the body in 0x00BA5260 is the right one, and the text of 0x00BA6240 is wrong.
- With the right body 0x00BA6240 has 2937 bytes, as retail, but adds two sums of squares in another order. Tried: six forms and places of the body, 24 forms of C3DVector::GetMagnitude, and five spellings after the FableWin code (the plain calls, the result variable, the asserts, the constant condition, the other branch). All give 2937 bytes with the same difference.
- Next place to look: the caller or an accessor, that is the order of the members in the two sums, a named local, or GetX() against the member itself.

0x00AC8A60 and 0x00AC96E0 of the same plan group become part of the unit of the quadric optimiser in a later kit, C_QUADRICS_2.

## 3. Checks

- The row's own function is byte-equal before and after.
- Copies that differ from their landed row: none in the row's object, at HEAD and now (`pk_all.py`). No landed object outside the kit is changed.
- The object holds no class table. The name agrees with both PDBs (`pdb_sig_check.py`). No new local class (`local_models.py`).
- Build: 1 row proven, 0 lines left. Behaviour test: 1 PASS (`logs/kit_tests.log`), test file unchanged.
- Pre-check with LAND_PRE=1 (`logs/precheck.log`): passed. Full gate: `logs/land_check.log`.

## Landing

- Queue subject: land: SetupRenderModeShadersAndConstants shares the unit of RenderMeshPrimitive
- Body: 0x00BA2350 includes the file of 0x00BA5260 instead of carrying the same 970 lines again, as retail compiled both in one file. No code, name or header changes. 0x00BA50A0 and 0x00BA6240 of the same file stay open; the README has the measurements.
