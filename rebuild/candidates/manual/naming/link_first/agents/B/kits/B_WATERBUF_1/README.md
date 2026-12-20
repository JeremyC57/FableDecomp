# B_WATERBUF_1: 0x00B6D4B0 is CEngineWaterRenderer::DeleteConstantBuffers on the shared header, and two binders stop calling the two-target destructor stand-ins ??1A / ??1B, so 0x00AC1EE0, 0x00A63200 and 0x0099B510 resolve

Account B link-first kit (B2, group 3: unresolved without alias). Built with `respell_batch.py prep / build --headers` (hand row edits;
`logs/B_WATERBUF_1.tsv`, `logs/edits.patch`). Built at 9187a32ad5. Gated at ffa7d5de61: `KIT_B_WATERBUF_1_GATES_PASS` (`logs/land_check.log`).

**Problem.** Two landed rows called four retail destructors / uninitialisers through local stand-in classes `A` and `B`, so the spellings
`??1A@@QAE@XZ` and `??1B@@QAE@XZ` were each bound at two retail addresses (`??1A`: 0x0099EAE0 and 0x00AC1EE0; `??1B`: 0x0099B510 and
0x00A63200). An alias table cannot resolve a spelling with two targets (group 3).

**Rows (3).**
- 0x00B6D4B0 (self respell): landed as a free `_Dest_val` stand-in of a made-up pair, `?Dest_val_CSymbolInfo___@@YIXPAUDestPair@@@Z`.
  It is `CEngineWaterRenderer::DeleteConstantBuffers`, `?DeleteConstantBuffers@CEngineWaterRenderer@@AAEXXZ`: the name is in FableWin.pdb
  and Ego_r.pdb (private member), the retail symbol map places it here (tier P2, bytes and control flow), and the 27 bytes uninitialise
  the Ego_r members ForegroundIndexBuffers +0x0C and ForegroundTextureIndexBuffers +0x20 (CIndexBuffer::Uninitialise 0x00AC1EE0) and
  ForegroundTextureVertexBuffers +0x34 (CVertexBufferWin32::Uninitialise 0x00A63200, tail jump). Retail keeps the one
  out-of-line copy here; the landed ~CEngineWaterRenderer (0x00B71880) defined the same member strongly, so the body moves into a guarded
  default-off opt-in of engine/CEngineWaterRenderer.h and this row emits it through an explicit-instantiation address-of helper (private
  member; scaffolding comment). Its calls name the Uninitialise selves of the landed rows 0x00AC1EE0 / 0x00A63200. LEAFEQ under the self pair and the two callee pairs. The behaviour
  test is rewritten as a standalone model with test-only class names (DESTVAL_OK pattern kept).
- 0x00564870 (binder; out of band, in no pause file): its member types `B` (0x0099B510) and `A` (0x0099EAE0) are the shared
  fable_string.h `CWideString` / `CCharString` (one string-data pointer each; out-of-line destructors by default), so the calls bind
  `??1CWideString@@QAE@XZ` / `??1CCharString@@QAE@XZ`, the landed selves at those addresses. LEAFEQ under the two callee pairs; the row's
  stand-in self is unchanged (not in B's list).
- 0x00B71880 (~CEngineWaterRenderer, owner of the old strong copy; out of band): turns the new opt-in on and drops its own out-of-line
  DeleteConstantBuffers body. Its object still emits the member as a pick-any COMDAT, comdat_cmp IDENTICAL to 0x00B6D4B0's; the row is
  RELOCATION_MATCH as before and proves LEAFEQ (HAND.tsv map-only line: its call already spelt the PDB name).

**Headers.** engine/CEngineWaterRenderer.h: one guarded default-off add-only opt-in,
`FABLE_RETAIL_CENGINEWATERRENDERER_DELETECONSTANTBUFFERS_INLINE`, the inline body of `CEngineWaterRenderer::DeleteConstantBuffers` (three
Uninitialise calls). Only 0x00B6D4B0 and 0x00B71880 define it; every other includer is unchanged.

**Table.** Four deletes (both stand-ins at both targets; no binder left in the census), one add (the PDB self of 0x00B6D4B0).

**Link items cleared (3 addresses, group 3 unresolved without alias).** 0x00AC1EE0, 0x00A63200, 0x0099B510: their two-target stand-in
binders are gone (0x0099EAE0 loses its `??1A` line too). The other stand-in spellings these addresses still have are single-target
(alias-fixable, group 4) and stay.

**Home changes.** 0x00B6D4B0 `CEngineWaterRenderer::DeleteConstantBuffers`: rule-3 form (b), body in a guarded header opt-in plus an
explicit-instantiation address-of helper (private member). Copy retired: 0x00B71880's strong out-of-line definition; its remaining
pick-any copy is comdat_cmp IDENTICAL to the home's. REVIEW: first B2 kit with an inline-body+helper home form.

**Out-of-band rows touched.** 0x00564870 (binder of the in-band targets 0x0099B510 / 0x0099EAE0) and 0x00B71880 (old strong copy owner);
no pause file lists either.

**Moves (3).** 00a63200, 00ac1ee0 split_fixable -> agree_pdb; 00b6d4b0 agree_unverified -> agree_pdb.

**Left.** 0 lines (LEFT.tsv held only the first build's header-policy refusal of the test's old class names; the rebuilt rows prove).

## Landing
- Queue subject: `land: 0x00B6D4B0 is CEngineWaterRenderer::DeleteConstantBuffers on the shared header, and two binders stop calling the two-target destructor stand-ins ??1A / ??1B, so 0x00AC1EE0, 0x00A63200 and 0x0099B510 resolve, 3 rows, 3 tracker moves (B kit B_WATERBUF_1)`
- Body: `Link-first group 3 (account B, B2): the stand-ins ??1A@@QAE@XZ / ??1B@@QAE@XZ were each bound at two addresses. 0x00B6D4B0 takes its PDB name CEngineWaterRenderer::DeleteConstantBuffers (FableWin + Ego_r, symbol map P2) as its home (body in a guarded opt-in of engine/CEngineWaterRenderer.h, emitted by an address-of helper; ~CEngineWaterRenderer 0x00B71880 drops its strong copy) and calls CIndexBuffer / CVertexBufferWin32::Uninitialise; 0x00564870's members become the shared CWideString / CCharString. Leaves equal under the renames. Built at 9187a32ad5: 3 moves expected.`
