# wfr3 landing (2026-12-02): closure pool C16, 5 binder rows, 7 naming moves

Hand-back: `pending/2026-12-01_wfr3_handback/C16/` (31 units: 6 ported, 12 header_lane, 13 held; VERDICTS one reason each). Coordinator ruling C16-R1 is in COORDINATOR_RULING.md there.

## Rows

- 0x006FCE00 `std::for_each<const NAnimationEvents::CEvent*, NAnimationEvents::CFillEvents>` (stlport/fable_algorithm.h); calls `??RCFillEvents@NAnimationEvents@@QAEXABVCEvent@1@@Z` (FableWin only: one-PDB name).
- 0x009B08C0 `CDefinitionManager::Compile`: the stream is engine/CFileDataInputStream.h, so it calls the virtual `??1CFileDataInputStream@@UAE@XZ`.
- 0x009C42F0 `CFileInstaller::ProcessFileReadCompletion` on engine/CFileInstaller.h; calls `?PostFileReadCompletion@CFileInstaller@@IAEXPAVCActiveRead@1@@Z`.
- 0x00BAF9E0 `CEnginePrimitiveManagerSprites::RenderPrimitive` (slot 7) on engine/CEnginePrimitiveManagerSprites.h; the `extern "C" SpriteHelper` stand-in is gone, it calls the protected `RenderSprite`.
- 0x00BE1E70 `CEngineInternalPrimitive2DViewport::Render`; calls `RenderType` with the header enum `ESubPrimitiveType`.

Gates: lander 5 landed, 0 held; tracker exactly the 7 expected moves; pk 0 NEQ; witness 5 of 5, control 8 of 8. Purity genuine on all five.

## Ruling C16-R1: denied, 0x00845270 held

The row's ctor respell still reaches PCreature through the row-local `CBaseIntelligentPointer::operator CThing*()`, which is in no PDB set. That is stand-in debt (as C11-R2), not a rename. engine/CCreatureActionBase.h and CIntelligentPointer.h exist; the row waits for a port onto them. Pulled per the porter's drop list (its two 0x0084AEE0 table lines, the 0x0084AEE0 move, T3 nf297 line 383 left open).

## Moves

split_fixable -> agree_pdb: 0x006FCE00, 0x006FCC80, 0x00B849F0, 0x009C4120, 0x00994780, 0x00BADE40; rtti_identified -> agree_pdb: 0x00BAF9E0. agree_pdb is now 32,987.

## Table

6 deletes + 2 adds (`??RCFillEvents` -> 006fcc80, `RenderSprite` -> 00bade40). T3 closed: nf324 2404, nf300 470, nf295 318, nf303 630 and 631.

## Debt and follow-ups

- C16-D1 mock tests (R-WFB1-TEST); C16-D2 LOCAL_CLASS CFillEvents; C16-D3 the other row-local models kept; C16-D4 no full `??_7` Sprites witness.
- C16-F1..F13: header-lane declarations for the 12 header_lane units; F12 respells landed 0x00BB18B0's made-up self to `??_GCEnginePrimitiveManagerSprites@@UAEPAXI@Z`.
- 0x009C4F20 still keeps a row-local CFileInstaller (duplicate strong `ProcessFileReadCompletion`, as at HEAD).
