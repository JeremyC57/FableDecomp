// CAnimateThing::Init(const CAnimInit& init) -- start the animator on `init` as its main animation: forwards (init, 1, 0) to SetMainAnim
// Leaf: ?Init@CAnimateThing@@QAEXABVCAnimInit@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0070D920, thiscall, `ret 4`; `this` stays in ecx for the call.
// Name: Ego_r.pdb / FableWin.pdb ?Init@CAnimateThing@@QAEXABVCAnimInit@@@Z (Ego_r 0x00578140, FableWin 0x01E921A0): the Ego_r donor
//   order SetMainAnim 0x00577F00 / Init 0x00578140 is retail SetMainAnim 0x0070D580 / Init 0x0070D920, and the landed caller 0x00732850
//   already binds ?Init@CAnimateThing@@QAEXABVCAnimInit@@@Z here (engine/CAnimateThing.h FABLE_RETAIL_CANIMATETHING_INIT). The catalog label CTCAnimation::SetMainAnim is propagated; the earlier stand-in
//   (`op_del` / `gd_sub`, __stdcall free functions) is replaced by the member on the engine header.
// Callee: CAnimateThing::SetMainAnim(const CAnimInit&, long, long) @ 0x0070D580 (?SetMainAnim@CAnimateThing@@QAEXABVCAnimInit@@JJ@Z).
#define FABLE_RETAIL_CANIMATETHING_INIT
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/CAnimInit.h"
#include "engine/CAnimateThing.h"

void CAnimateThing::Init(const CAnimInit& init)
{
    SetMainAnim(init, 1, 0);
}
