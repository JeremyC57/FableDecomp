# 00645853 NPlayerGui::CStatBar::DrawStatBox -- RUN 8 (B12B): not graded (0 grades); orientation only, context spent on row 1
Name: ?DrawStatBox@CStatBar@NPlayerGui@@KIXABVCEnginePrimitivePrepareInfo@@AAV?$vector@VCEnginePrimitiveHandle@@V?$allocator@VCEnginePrimitiveHandle@@@std@@@std@@ABVC2DVector@@JABVCWideString@@JE_N44@Z
  (FableWin.pdb 0x02100D3B: protected static __fastcall, KIX). reloc_bindings binds 0x00645853 as ...SIX (public) from the landed callers
  0x00645CE9 (virtual DrawStatBox, which re-declares a LOCAL class CStatBar with a public static DrawStatBox over CRetailVector) and
  0x00646A46 (bound as free ?DrawStatBoxWithText@@YIX..; FableWin 0x02100BC5 names it ?DrawStatBoxWithText@CStatBar@NPlayerGui@@SIX..).
  -> NAME_FIXES candidates for the coordinator (both callers); engine/NPlayerGui_CStatBar.h declares only the virtual 10-arg DrawStatBox:
  the row needs an additive opt-in (protected static __fastcall overload with std::vector<CEnginePrimitiveHandle>&).
Draft (differ/00645853.cpp) is the Codex pass-11 probe against Codex macros (FABLE_RETAIL_STATBOX, C2DVECTOR_UI ToC2DCoordF, ...): SRC_FAIL
  on today's headers, and it defines CDisplayManager::GetRenderTargetDimensions locally (strong duplicate of 0x009BEDC0: drop it, retail calls it).
FableWin structure (fw.txt, fwcalls.txt = resolved callee names): PeekGuiDef; Get().PeekGraphicBank(); Get().PeekFontBank() (retail: CPlayerGui
  +0x138 PFont, inline); `C2DVector draw_pos(tl_pos)`; [mirror] GetRenderTargetDimensions; `C2DVector mid_pos;` default-constructed BEFORE
  GetStringWidth (0x0048DA62, CFontBank.h STRING_HELPERS); draw_pos += StatBoxLeftOffset (??Y); sprites take NPlayerGui::GFToScreen(pos) /
  GFToScreen(box) (NPlayerGui_Graphics.h, inline identity in retail); ScaleAlpha per sprite; the middle box is C2DBoxF(C2DVector(..),
  C2DExtentsF(..)) (NOT the draft's two-corner form) through GFToScreen(box); the end / right-icon positions are middle_box.GetTRPos() +
  C2DVector(..) (??H) -- C2DBoxF.h GETTRPOS_PASS30 opt-in. Retail: biased frame lea ebp,[esp-58h], sub esp,0ECh, ret 20h; TU pragmas as
  landed 0x00645CE9 (optimize("y", off) + ("s", on)); _ftol 0x00BFEA70 for ScaleAlpha; mid_width lives in the tl_pos param slot [ebp+60h].
Next: write the port from FableWin's statement list (read fw.txt between the calls for the arithmetic), shared headers only, then baseline.
