# drawbox (NFB8, acctB_b12b8) -- the landed callers of 0x0048E0A2 now call CSubtitleRenderer::DrawBox

**Serves B's matched 0x0048E0A2 CSubtitleRenderer::DrawBox** (held READY for an owner ruling, `pending/2026-12-08_b_authoring/0048e0a2/`): after
this run 0x0048E0A2 has one bound spelling, B's PDB one, and no landed object references the made-up free one. No B address is touched (B's
row, its self and its catalog label are B's to set when it lands).

| row | change |
|---|---|
| 00643eb2 NPlayerGui::CDrawQuestInfo::DrawBox (self unchanged) | ported onto the shared headers: engine/NPlayerGui_CDrawQuestInfo.h (`FABLE_RETAIL_CDRAWQUESTINFO_DRAWMINIGAMEINFO` declares the member), NPlayerGui_CDrawBase.h (`_HANDLES`: PrimitiveHandles +0x1c as `std::vector<CEnginePrimitiveHandle>`; `_SETASDRAWING`), C2DBoxF.h (`FABLE_RETAIL_C2DBOXF_INITIALISE`), CSubtitleRenderer.h (`SUBTITLE_DRAW_TEXT_BOX_PASS30` declares `static void FABLE_FASTCALL DrawBox(...)`). Local C2DVector / C2DBoxF / CRetailHandleVector / CDrawQuestInfo models dropped. |
| 005ec990 CTCTavernGame::DrawBox (self unchanged; **second binder found by the census**, not named in the brief) | callee respelt through engine/CSubtitleRenderer.h; local C2DVector / C2DBoxF dropped for the shared headers (4-float ctor `FABLE_RETAIL_C2DBOXF`), the local CRetailHandleVector token dropped (BoxHandles is `std::vector<CEnginePrimitiveHandle>`, the resize 0x00443F90 symbol unchanged), layer `ENGINE_2D_LAYER_4` (0x47). Local CTCTavernGame / CThing / C2DExtentsI / CDisplayManager stay (the row's own retail-offset model; a port onto engine/CTCTavernGame.h is out of scope). |

## Name evidence (callee 0x0048E0A2)
FableWin.pdb 0x01A652F6 + Ego_r.pdb name set 0x0049713F
`?DrawBox@CSubtitleRenderer@@SIXABVCEnginePrimitivePrepareInfo@@AAV?$vector@VCEnginePrimitiveHandle@@V?$allocator@VCEnginePrimitiveHandle@@@std@@@std@@ABVC2DBoxF@@W4EEngine2DLayer@@@Z`
(B's NAME_FIXES.tsv / NOTES.md; public static __fastcall). Already bound from B's landed 0x0048FAA0 (witness), so no add. Retail callers
(evidence/CALLERS.txt): 0x0048FAAE (B's 0x0048FAA0), 0x005ECA28 (0x005EC990), 0x00643F0A (0x00643EB2): this run covers both A callers.

## Port notes
- 00643eb2: the box copy is `C2DBoxF border; border.Initialise(box);` (FableWin.pdb ?Initialise@C2DBoxF@@QAEXABV1@@Z, inline in release;
  the header's add-only `FABLE_RETAIL_C2DBOXF_INITIALISE`): RELOCATION_MATCH. Tried: the `FABLE_RETAIL_C2DBOXF_COPY` copy ctor (stays out of
  line in this /Os TU: DIFFER 90v97 best pragma variant) and the implicit POD copy (DIFFER 89v97); four explicit member stores also match.
  `SetAsDrawing(true)` (FableWin, inline in retail) for HEAD's `Drawing = true`. Row-head pragmas `optimize("y", off)` / `("s", on)` kept as
  HEAD; no included header carries an optimize pragma (preprocessed check), so the 2026-11-20 size-pragma rule does not apply.
- Both rows: macros for the CSubtitleRenderer path `CSUBTITLERENDERER_EMBEDDED`, `SUBTITLE_TEXT_DRAW_PASS29`, `SUBTITLE_DRAW_PREPARE_PASS30`,
  `SUBTITLE_DRAW_TEXT_BOX_PASS30`, `CSUBTITLERENDERER_DRAWPREPAREPRIMITIVES`, with `CENGINEPERSISTENTPRIMITIVEBASE`, `CIVCOUNTEDPOINTER`,
  `DEF_CLASS_BASE` for CEnginePrimitiveHandle.h; EEngine2DLayer from engine/NUISystem_CManager.h. **No header change** (no HEADERS/, no ppid).
- Tests: HEAD's (both self-contained models; unchanged, PASS).
- No `// Flags:` line (catalog default, as HEAD).

## Gates (evidence/)
- GRADE_head_*: both RELOCATION_MATCH PASS non-strict; strict HEADER_POLICY (both).
- GRADE_new_*: **00643eb2 RELOCATION_MATCH PASS strict and non-strict, no warning**; 005ec990 RELOCATION_MATCH PASS non-strict, strict
  HEADER_POLICY as HEAD (warnings down from 6 to 4: C2DExtentsI, CDisplayManager, CThing, CTCTavernGame). GRADE_after_* (sandbox with the
  table delete applied): the same.
- RELSYM 0 problems. pk (pk_new / PK_MAIN, worktree and main tables): no NEQ, no EQ change; 00643eb2 3 NOADDR pick-any copies
  (`??0C2DBoxF@@QAE@XZ`, `?Initialise@C2DBoxF@@QAEXABV1@@Z`, `?SetAsDrawing@CDrawBase@NPlayerGui@@QAEX_N@Z`; HEAD had 2 NOADDR, its local
  copy ctors; none has a retail copy), 005ec990 4 EQ + 15 NOADDR (HEAD 4 EQ + 16 NOADDR: the local C2DVector(float,float) is gone).
- PPCHECK 2 same; VTGATE2 / vtmi GATE2 OK (new and HEAD); PURITY genuine / genuine.
- CENSUS_drawbox.txt: 240 landed sources naming DrawBox / CRetailHandleVector / CSubtitleRenderer / 0x0048E0A2, compiled, 0 CLFAIL: the
  made-up spelling is referenced only by 0x005EC990 and 0x00643EB2 (both ported here), the PDB spelling only by B's 0x0048FAA0.
- TRACKER_drawbox.txt: exactly 1 move, 0x0048E0A2 split_fixable -> agree_pdb (B's address; status only).
- None of the rows is in UNMATCHED_ROWS.tsv; reserved_check (shim git) 0. land_check pre stops at the claim (coordinator's); lcrest **PASS**.

## Tables
- TABLE_CHANGES.tsv: **1 delete**: `?DrawBox@@YIXPAVCEnginePrimitivePrepareInfo@@PAUCRetailHandleVector@@ABVC2DBoxF@@W4EEngine2DLayer@@@Z 0048e0a2`
  (witness 00643eb2). Kept: `?DrawBox@CSubtitleRenderer@@SIX... 0048e0a2 0048faa0` (B's). No add, no self / relabel change (relabel.tsv empty).
