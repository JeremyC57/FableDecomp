# NE3_VOLUME_TEXTURE_1: two volume-texture rows on the shared headers and under their PDB names, 2 rows

Built with `respell_batch.py prep / build --headers` (hand row edits: `logs/edits.patch`).

**Problem.** 0x00A68060 asked for `RemoveTexture@CRenderStatistics`, a name no object defines; 0x00A0AA70 is `CRenderManagerCore::WaitWhileResourceIsBusy` (Ego_r and FableWin, landed). 0x00A68250 stood as a public CreateTexture with stand-in types. Both rows carried local models of classes that have shared headers.

**Rows.**
- 0x00A68060 `CVolumeTexture::Uninitialise`: on engine/CVolumeTexture.h, CSystemManager.h, CDisplayManager.h and CRenderManager.h. ReleaseTexture 0x00A67F60 is declared there under a new opt-in.
- 0x00A68250 `CVolumeTexture::CreateTexture(const C3DExtentsI&, long, unsigned long, const CPixelFormat&, EVolumePool, bool)`, protected. The signature is the same in Ego_r and FableWin; Ego_d's list does not have it.

**Rule 3 home change.** Home: 0x00A68250 CVolumeTexture::CreateTexture, shape (b): the body in the guarded opt-in of engine/CVolumeTexture.h, emitted through a helper that is never called. Copies retired: none.
0x00A68370 and 0x00A68690 expand that body and emit it as a pick-any copy, so a strong definition here would be a duplicate for the linker. Both copies were compiled and compared with the home: comdat_cmp IDENTICAL (selection, 80 bytes, 3 relocations).

**The one new local struct.** `SReferenceCreateTexture` in 0x00A68250 models no game class. CreateTexture is protected, so a free function cannot take its address; an empty name derived from the shared CVolumeTexture can. It has no members, sits in an anonymous namespace and is never called.

**Header.** engine/CVolumeTexture.h: one declaration under FABLE_RETAIL_CVOLUMETEXTURE_UNINITIALISE, which only 0x00A68060 and its test define.

**Tests.** Both tests link the row's own object against the shared headers (before, they held a copy of the body). 14 wrong bodies (9 of 0x00A68060, 5 of 0x00A68250) were compiled and all 14 fail their test; the unchanged sources pass.

## Landing
- Queue subject: `land: two volume-texture rows take the shared headers and their PDB names, 2 rows (NE3_VOLUME_TEXTURE_1)`
- Body: `Link-first (NE4, kit NE3_VOLUME_TEXTURE_1): CVolumeTexture::Uninitialise 0x00A68060 calls CRenderManagerCore::WaitWhileResourceIsBusy 0x00A0AA70 by its PDB name, and CreateTexture 0x00A68250 takes the signature of Ego_r and FableWin and becomes the pick-any home of the header body that 0x00A68370 and 0x00A68690 expand. Built at 5598af7756.`
