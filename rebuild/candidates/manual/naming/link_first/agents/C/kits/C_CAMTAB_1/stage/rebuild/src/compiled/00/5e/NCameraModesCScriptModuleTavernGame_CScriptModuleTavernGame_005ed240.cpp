// NCameraModes::CScriptModuleTavernGame::CScriptModuleTavernGame(const C3DVector& goTo, const C3DVector& lookDirection) -- the base constructor with both arguments, then this class's vtable
// Leaf: ??0CScriptModuleTavernGame@NCameraModes@@QAE@ABVC3DVector@@0@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005ED240, 32 bytes (+ int3 padding), thiscall, `ret 8`. Vtable 0x01255FC4.
// Identity (proven): NCameraModes::CScriptModuleTavernGame::CScriptModuleTavernGame(const C3DVector& goTo, const C3DVector& lookDirection); evidence: the stored vtable 0x01255FC4's RTTI is NCameraModes::CScriptModuleTavernGame (<- CScriptModuleGoToLookInDirection <- CScriptModuleBase), the base call 0x005ED190 stores CScriptModuleGoToLookInDirection's vtable 0x01255F9C; its one caller is CTCTavernGame::CameraUseCameraPoint 0x005EBFA0 (new + construct); FableWin.pdb ??0CScriptModuleTavernGame@NCameraModes@@QAE@ABVC3DVector@@0@Z.
// Label: the manifest's "CDrawAutoPickups" is propagated (family J100: five byte-identical two-argument forwarding constructors;
//   retail has no identical-code folding).
// Callees: NCameraModes::CScriptModuleGoToLookInDirection::CScriptModuleGoToLookInDirection(const C3DVector&, const C3DVector&) 0x005ED190.
// Layout: RTTI NCameraModes::CScriptModuleTavernGame <- CScriptModuleGoToLookInDirection <- CScriptModuleBase; the base stores GoTo (+0x4C) and LookDirection (+0x58). Classes: engine/NCameraModes_CScriptModuleTavernGame.h and the headers of its bases
//   (behind FABLE_RETAIL_NCAMERAMODES_CSCRIPTMODULE_CONSTRUCTORS); the class adds no members.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_NCAMERAMODES_CSCRIPTMODULE_CONSTRUCTORS
#include "engine/NCameraModes_CScriptModuleTavernGame.h"

NCameraModes::CScriptModuleTavernGame::CScriptModuleTavernGame(const C3DVector& go_to, const C3DVector& look_direction)
    : CScriptModuleGoToLookInDirection(go_to, look_direction)
{
}
