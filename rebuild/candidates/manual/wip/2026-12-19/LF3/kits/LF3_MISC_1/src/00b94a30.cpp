// CEngineScene::FrameEnd() -- end-of-frame housekeeping: run the per-frame update over the scene, then clear the non-persistent primitives
// Leaf: ?FrameEnd@CEngineScene@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B94A30, 17 bytes: push esi ; mov esi,ecx ; call 0x00B948E0 ; mov ecx,esi ; pop esi ; jmp 0x00B91980.
// Name (LF3 link-first, 2026-12-19): Ego_r.pdb + FableWin.pdb ?FrameEnd@CEngineScene@@QAEXXZ (public), MAP P1; the landed caller 0x00B32820 binds this
//   spelling here. Callees: 0x00B948E0 under its landed self spelling ?ForEachUpdate@CEngineScene@@QAEXXZ (no PDB name found) and the private
//   ?ClearNonPersistent@CEngineScene@@AAEXXZ 0x00B91980 (Ego_r.pdb + FableWin.pdb), tail-called.
//   Was the shared stand-in ?Close@@YIXPAUS@@@Z (also defined by 0x005FAD30 and 0x00AF5890, a strong duplicate).
#define FABLE_RETAIL_CENGINESCENE_FRAMEEND
#include "engine/CEngineScene.h"

void CEngineScene::FrameEnd()
{
    ForEachUpdate();
    ClearNonPersistent();
}
