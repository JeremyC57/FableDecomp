# wfr3 landing (2026-12-02): closure pool C23, 1 binder row, 1 naming move

Hand-back: `pending/2026-12-01_wfr3_handback/C23/` (29 units: 1 ported, 9 header_lane, 19 held; VERDICTS one reason each). No rulings needed.

## Row

0x00A3B730 (CTextureRenderer_DoRenderSample) (u13): the row-local CLockedRect / `CTexture::Lock(long, unsigned long)` stand-ins become engine/CTexture.h (FABLE_RETAIL_CTEXTURE + FABLE_RETAIL_CTEXTURE_LOCK, as landed 0x00B67270) and engine/CSurfaceLockedRect.h. The call binds the PDB `?Lock@CTexture@@QAE?AVCSurfaceLockedRect@@KK@Z`. Leaf RAW_EQUAL 481/481; the self is unchanged.

Gates: lander 1 landed; tracker exactly the 1 expected move; pk 0 NEQ; witness 1 of 1. Purity genuine.

## Move

0x009FA450 `CTexture::Lock` split_fixable -> agree_pdb (agree_pdb 33,001). T3 nf310 line 1026 closed.

## Debt

CVideoSys and CTextureRenderer stay row-local, unchanged from HEAD, though engine/CVideoSys.h and engine/CTextureRenderer.h exist (C23-D2, C23-F11); HEAD test keeps its CLockedRect stand-in (C23-D1).
